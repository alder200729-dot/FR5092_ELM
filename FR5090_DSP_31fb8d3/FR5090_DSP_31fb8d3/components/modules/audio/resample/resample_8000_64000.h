/*
 * us_8000_64000.h
 *
 *  Created on: 2022-4-24
 *      Author: Administrator
 */

#ifndef _US_8000_64000_H
#define _US_8000_64000_H

#include <stdint.h>

void *upsample_8k_64k_entity(uint8_t *indata, uint32_t insize, resample_cb callback);

void *down_sample_8k_64k_entity(uint8_t *indata, uint32_t insize, resample_cb callback);

#endif /* _US_8000_64000_H */
