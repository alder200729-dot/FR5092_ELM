/*
 * main_webrtc.c
 *
 *  Created on: 2023��3��2��
 *      Author: owen
 */

#include <stdint.h>
#include <stdio.h>

#include "audio_webrtc.h"
#include "FreeRTOS.h"

#define FAREND_FILE         "Z:\\workspace\\hifi3z_509x\\examples\\demos\\samples\\01_DL_16K.pcm"
#define NEAREND_FILE        "Z:\\workspace\\hifi3z_509x\\examples\\demos\\samples\\01_UL_16K.pcm"
#define OUTPUT_FILE         "Z:\\workspace\\hifi3z_509x\\examples\\demos\\samples\\01_OUTPUT_16K.pcm"

void main_webrtc(void)
{
    void *handle;
    uint32_t frame_samples;
    int16_t *output, *farend, *nearend;
    FILE *f_farend, *f_nearend, *f_output;
    uint32_t counter = 0;

    f_farend = fopen(FAREND_FILE, "rb");
    if (f_farend == NULL) {
        return;
    }
    f_nearend = fopen(NEAREND_FILE, "rb");
    if (f_nearend == NULL) {
        fclose(f_farend);
        return;
    }
    f_output = fopen(OUTPUT_FILE, "wb");

    handle = audio_webrtc_init(AUDIO_WEBRTC_ALGO_SEL_AEC|AUDIO_WEBRTC_ALGO_SEL_NS|AUDIO_WEBRTC_ALGO_SEL_AGC, 16000, 3, 3, &frame_samples);

    farend = pvPortMalloc(sizeof(int16_t) * frame_samples);
    nearend = pvPortMalloc(sizeof(int16_t) * frame_samples);

    do {
        if (fread(farend, sizeof(int16_t), frame_samples, f_farend) != frame_samples) {
            break;
        }
        if (fread(nearend, sizeof(int16_t), frame_samples, f_nearend) != frame_samples) {
            break;
        }
        audio_webrtc_handle(handle, farend, nearend, &output);

        fwrite(output, 2, frame_samples, f_output);
        printf("%d\n", counter++);
        if (counter >= 1000) {
            break;
        }
    } while (1);

    vPortFree(farend);
    vPortFree(nearend);

    fclose(f_farend);
    fclose(f_nearend);
    fclose(f_output);

    audio_webrtc_destroy(handle);
}
