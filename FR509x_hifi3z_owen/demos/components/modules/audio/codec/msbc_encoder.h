/*
 * msbc_encoder.h
 *
 *  Created on: 2018-1-7
 *      Author: Administrator
 */

#ifndef _MSBC_ENCODER_H
#define _MSBC_ENCODER_H

#include "codec.h"

#include "xa_type_def.h"

#define MSBC_FRAME_LENGTH           57
#define MSBC_SUB_FRAME_COUNT        4
#define MSBC_MAX_STORED_COUNT       400

#define MSBC_ENCODER_MAX_MEM_ALLOCS              100

struct codec_encoder_api *msbc_encoder_get_api(void);

#endif /* _MSBC_ENCODER_H */
