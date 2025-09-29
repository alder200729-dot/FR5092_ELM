/*
 * msbc_decoder.h
 *
 *  Created on: 2018-1-7
 *      Author: Administrator
 */

#ifndef _MSBC_DECODER_H
#define _MSBC_DECODER_H

#include "codec.h"

#include "xa_type_def.h"

#define MSBC_DECODER_MAX_MEM_ALLOCS                  100

#define MSBC_SINGLE_FRAME_SIZE          57

/* send IPC_MSG_RAW_BUFFER_SPACE to request more data after MSBC_DECODER_REQUEST_DATA_THD bytes have been consumed */
#define MSBC_DECODER_REQUEST_DATA_THD   (MSBC_SINGLE_FRAME_SIZE*8)

/* MP3 decoder input buffer size */
#define MSBC_DECODER_BUFFER_SIZE         (MSBC_SINGLE_FRAME_SIZE*64)
/* Start decoder after how many bytes have been received */
#define MSBC_DECODER_BUFFERING_LIMIT     (MSBC_SINGLE_FRAME_SIZE*16)
/* indicate the limitation of apply size */
#define MSBC_DECODER_APPLY_LIMIT         (MSBC_SINGLE_FRAME_SIZE*32)

struct codec_decoder_api *msbc_decoder_get_api(void);

#endif /* _MSBC_DECODER_H */
