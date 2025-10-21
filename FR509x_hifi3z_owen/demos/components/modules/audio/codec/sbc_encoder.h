/*
 * sbc_encoder.h
 *
 *  Created on: 2018-3-29
 *      Author: Administrator
 */

#ifndef _SBC_ENCODER_H
#define _SBC_ENCODER_H

#include "codec.h"

#include "xa_type_def.h"
#define SBC_ENCODER_MAX_MEM_ALLOCS              6

struct codec_encoder_api *sbc_encoder_get_api(void);

#endif /* _SBC_ENCODER_H */
