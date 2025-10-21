/*
 * audio_webrtc.c
 *
 *  Created on: 2023��1��5��
 *      Author: Administrator
 */
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "aec_core.h"
#include "defines.h"
#include "echo_cancellation.h"
#include "gain_control.h"
#include "noise_suppression.h"
#include "audio_webrtc.h"
#include "FreeRTOS.h"   // for malloc

#ifndef MIN
#define  MIN(A, B)        ((A) < (B) ? (A) : (B))
#endif

#define printf(...)

struct webrtc_env{
    uint8_t algo_sel;

    void *aecInst;
    void *agcInst;
    NsHandle *NsHandles;

    size_t samples;

    int16_t *output_1;
    int16_t *output_2;

    /*aec param*/
    int32_t skew;
    int16_t msInSndCardBuf;
};

void *audio_webrtc_init(uint8_t algo_sel, uint32_t sampleRate, uint8_t ns_level, uint16_t agcMode, uint32_t *frame_size)
{
    struct webrtc_env *env;
    int status;

    env = pvPortMalloc(sizeof(struct webrtc_env));
    memset(env, 0, sizeof(struct webrtc_env));
    env->algo_sel = algo_sel;

	/*-------------aec initialize ----------*/
    if (algo_sel & AUDIO_WEBRTC_ALGO_SEL_AEC) {
        if(WebRtcAec_Create(&env->aecInst) != 0)
        {
            printf("WebRtcAec_Create fail\r\n");
            goto __ERR;
        }

        if(WebRtcAec_Init(env->aecInst, sampleRate, 8000) != 0)
        {
            WebRtcAec_Free(env->aecInst);
            printf("WebRtcAec_Init fail\r\n");
            goto __ERR;
        }
    }

	env->samples = MIN(160, sampleRate/100);
	env->output_1 = pvPortMalloc(env->samples * 2);
	env->output_2 = pvPortMalloc(env->samples * 2);
	env->skew = 0;
	env->msInSndCardBuf = 0;

	if (frame_size) {
	    *frame_size = env->samples;
	}

	/*-------------ns initialize -----------*/
	if (algo_sel & AUDIO_WEBRTC_ALGO_SEL_NS) {
        WebRtcNs_Create(&env->NsHandles);
        status = WebRtcNs_Init(env->NsHandles, sampleRate);
        if (status != 0) {
            WebRtcNs_Free(env->NsHandles);
            env->NsHandles = NULL;
            goto __ERR;
        } else {
            status = WebRtcNs_set_policy(env->NsHandles, ns_level);
            if (status != 0) {
                WebRtcNs_Free(env->NsHandles);
                env->NsHandles = NULL;
                goto __ERR;
            }
        }
	}

    /*-------------agc initialize -----------*/
	if (algo_sel & AUDIO_WEBRTC_ALGO_SEL_AGC) {
        WebRtcAgc_config_t agcConfig;
        agcConfig.compressionGaindB = 9;//default 9 db
        agcConfig.limiterEnable = 1;//default kAgcTrue(on)
        agcConfig.targetLevelDbfs = 3;//default 3 (-3 dBOv)

        if(WebRtcAgc_Create(&env->agcInst) != 0)
        {
            printf("WebRtcAgc_Create fail\r\n");
            goto __ERR;
        }
        status = WebRtcAgc_Init(env->agcInst, 0/*minLevel*/, 255/*maxLevel*/, agcMode, sampleRate);
        if (status != 0) {
            printf("WebRtcAgc_Init fail\n");
            WebRtcAgc_Free(env->agcInst);
            goto __ERR;
        }
        status = WebRtcAgc_set_config(env->agcInst, agcConfig);
        if (status != 0) {
            printf("WebRtcAgc_set_config fail\n");
            WebRtcAgc_Free(env->agcInst);
            goto __ERR;
        }
	}

    return env;

__ERR:
    while(1);
    return NULL;
}

#define out_int16(x)        do { \
                                *(volatile uint32_t *)0x50018000 = (x>>8); \
                                *(volatile uint32_t *)0x50018000 = x; \
                            } while(0)

int audio_webrtc_handle(void *handle, const int16_t *farend, const int16_t *nearend, int16_t **output)
{
    struct webrtc_env *env = handle;
    int ret;
    int outMicLevel = -1;
    uint8_t saturationWarning = 1;//whether overflow have hanppend, after gain if over the max value 65536
    int16_t echo = 1;//gain whether consider the echo
    const WebRtc_Word16 *ns_input;
    WebRtc_Word16 *agc_input;

//    for (uint32_t i=0; i<env->samples; i++) {
//        out_int16(nearend[i]);
//        out_int16(farend[i]);
//        while((*(volatile uint32_t *)0x5001807c & (1<<2)) == 0);
//    }

    /*-------------------aec handle-------------------------*/
    if (env->algo_sel & AUDIO_WEBRTC_ALGO_SEL_AEC) {
        if(WebRtcAec_BufferFarend(env->aecInst, farend, env->samples))
        {
            printf("WebRtcAecm_BufferFarend() failed \r\n");
            goto __ERR;
        }
        ret = WebRtcAec_Process(env->aecInst, nearend,
                NULL, (WebRtc_Word16 *)&env->output_1[0], NULL,
                env->samples, env->msInSndCardBuf, env->skew);
        if(ret != 0)
        {
            printf("failed in WebRtcAec_Process\r\n");
            goto __ERR;
        }
        ns_input = &env->output_1[0];
    }
    else {
        ns_input = nearend;
    }

    /*-------------------ns handle------------------------------*/
    if (env->algo_sel & AUDIO_WEBRTC_ALGO_SEL_NS) {
        WebRtcNs_Process(env->NsHandles, (short *)ns_input, NULL, (short *)env->output_2, NULL);
        agc_input = env->output_2;
    }
    else {
        agc_input = ns_input;
    }

    /*-------------------agc handle------------------------------*/
    if (env->algo_sel & AUDIO_WEBRTC_ALGO_SEL_AGC) {
        ret = WebRtcAgc_Process(env->agcInst, (const WebRtc_Word16 *)agc_input, NULL, env->samples,
                (WebRtc_Word16 *)env->output_1, NULL, 0/*inMicLevel*/, &outMicLevel, echo,
                &saturationWarning);
        if (ret != 0) {
            printf("failed in WebRtcAgc_Process\n");
            goto __ERR;
        }
        *output = env->output_1;
    }
    else {
        *output = agc_input;
    }

//    int16_t *alg_out = *output;
//    for (uint32_t i=0; i<env->samples; i++) {
//        out_int16(alg_out[i]);
//        out_int16(farend[i]);
//        while((*(volatile uint32_t *)0x5001807c & (1<<2)) == 0);
//    }

    return 0;
__ERR:
	while(1);
	return 0;
}

void audio_webrtc_destroy(void *handle)
{
	struct webrtc_env *env = (struct webrtc_env *)handle;

	WebRtcAgc_Free(env->agcInst);
	WebRtcAec_Free(env->aecInst);
	WebRtcNs_Free(env->NsHandles);

	vPortFree(env->output_1);
    vPortFree(env->output_2);
    vPortFree(env);
}
