/*
 * sbc_decoder.h
 *
 *  Created on: 2018-1-7
 *      Author: Administrator
 */

#ifndef _SBC_DECODER_H
#define _SBC_DECODER_H

#include "codec.h"

#include "xa_type_def.h"

#define SBC_DECODER_BUFFER_SIZE         4096    // encoded data buffer size
#define SBC_DECODER_BUFFERING_LIMIT     2048    // start decoder after receive SBC_DECODER_BUFFERING_LIMIT bytes encoded data

#define SBC_DECODER_MAX_MEM_ALLOCS                  100


struct codec_decoder_api *sbc_decoder_get_api(void);

#endif /* _SBC_DECODER_H */
