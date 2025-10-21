/*
 * aac_encoder.h
 *
 *  Created on: 2023-1-31
 *      Author: Administrator
 */

#ifndef _AAC_ENCODER_H
#define _AAC_ENCODER_H

#include "codec.h"


enum aac_enc_chmode {
  AAC_ENC_CHMODE_MONO   = 0,
  AAC_ENC_CHMODE_DUAL   = 1,
  AAC_ENC_CHMODE_STEREO = 2,
  AAC_ENC_CHMODE_JOINT  = 3
};

#include "xa_type_def.h"
#define AAC_ENCODER_MAX_MEM_ALLOCS              6

struct codec_encoder_api *aac_encoder_get_api(void);

#endif /* _SBC_ENCODER_H */
