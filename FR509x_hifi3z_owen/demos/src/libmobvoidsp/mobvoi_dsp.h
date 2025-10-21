/***
 * @Author: jieying.nong jieying.nong@mobvoi.com
 * @Date: 2025-03-18 09:40:27
 * @LastEditors: jieying.nong jieying.nong@mobvoi.com
 * @LastEditTime: 2025-03-18 09:44:07
 * @FilePath: \dsp\sdk\pipeline\shiding\mobvoi_shiding_pipeline.h
 * @Description: 世鼎
 * @
 * @Copyright (c) 2025 by Mobvoi/jieying.nong, All Rights Reserved.
 */
#ifndef __MOBVOI_DSP_H__
#define __MOBVOI_DSP_H__

#ifdef __cplusplus
extern "C" {
#endif

int init_mobvoidsp(void);
void run_mobvoidsp(int16_t **src, int16_t *dst);
#ifdef __cplusplus
}
#endif

#endif
