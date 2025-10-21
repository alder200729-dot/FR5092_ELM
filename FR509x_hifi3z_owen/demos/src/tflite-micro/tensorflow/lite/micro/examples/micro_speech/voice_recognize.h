/*
 * voice_recognize.h
 *
 *  Created on: 2022年7月29日
 *      Author: Administrator
 */

#ifndef __VOICE_RECOGNIZE_H__
#define __VOICE_RECOGNIZE_H__

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif  //__cplusplus

void *voice_recognize_init(int32_t average_window_duration_ms, uint8_t detection_thd, int32_t suppression_ms, int32_t minimum_count);
void voice_recognize_destroy(void *);
int voice_recognize_entity(const int16_t *pcm, uint32_t *_samples);

#ifdef __cplusplus
}
#endif  //__cplusplus

#endif /* __VOICE_RECOGNIZE_H__ */
