/*
 * audio_webrtc.h
 *
 *  Created on: 2023��1��31��
 *      Author: Administrator
 */

#ifndef _AUDIO_WEBRTC_H_
#define _AUDIO_WEBRTC_H_

#include <stdint.h>

enum audio_webrtc_algo_sel {
    AUDIO_WEBRTC_ALGO_SEL_AEC = 0x01,
    AUDIO_WEBRTC_ALGO_SEL_NS = 0x02,
    AUDIO_WEBRTC_ALGO_SEL_AGC = 0x04,
};

void *audio_webrtc_init(uint8_t algo_sel, uint32_t sampleRate, uint8_t ns_level, uint16_t agcMode, uint32_t *frame_size);

int audio_webrtc_handle(void *handle, const int16_t *farend, const int16_t *nearend, int16_t **output);

void audio_webrtc_destroy(void *handle);

//void *ns_init(uint32_t sample_rate, uint8_t ns_level, uint32_t *samples_per_frame);
//void ns_destroy(void *handle);
//void ns_execute(void *handle, const int16_t *in, int16_t **out);

#endif /* _AUDIO_WEBRTC_H_ */
