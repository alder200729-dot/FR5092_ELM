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
#ifndef __MOBVOI_SHIDING_PIPELINE_H__
#define __MOBVOI_SHIDING_PIPELINE_H__

#ifdef __cplusplus
extern "C" {
#endif

unsigned int mobvoi_dsp_get_memory_needed(void);
void mobvoi_set_memory_base(void *base, unsigned int total);
void *mobvoi_shiding_init(int sample_rate, float frame_len,float agc_gain,float drc_gain,int nr_level);
int mobvoi_shiding_process(void *instance, short **in, short *out);
void mobvoi_shiding_cleanup(void *instance);
int test_mobvoidsp(void);

#ifdef __cplusplus
}
#endif

#endif
