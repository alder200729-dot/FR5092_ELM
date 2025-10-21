/*
 * cvsd_decoder.h
 *
 *  Created on: 2018-1-7
 *      Author: Administrator
 */

#ifndef _CVSD_DECODER_H
#define _CVSD_DECODER_H

#include "codec.h"

#define CVSD_DECODER_BUF_SIZE  256

struct codec_decoder_api *cvsd_decoder_get_api(void);

#endif /* _CVSD_DECODER_H */
