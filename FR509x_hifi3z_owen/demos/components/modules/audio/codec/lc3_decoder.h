/*
 * lc3_decoder.h
 *
 *  Created on: 2022Äê5ÔÂ23ÈÕ
 *      Author: Administrator
 */

#ifndef _LC3_DECODER_H_
#define _LC3_DECODER_H_

#include "xa_type_def.h"
#include "xa_lc3_codec_api.h"
#include "codec.h"

#define LC3_PARSE_HEADER_ERROR      0XFFFF5555

int lc3_read_header(uint8_t *data, UWORD32 *samplerate, WORD32 *bitrate, WORD16 *channels,UWORD32 *signal_len, float *frame_ms, int *epmode,int *hrmode);
struct codec_decoder_api *lc3_hifi3z_decoder_get_api(void);

#endif /* _LC3_DECODER_H_ */
