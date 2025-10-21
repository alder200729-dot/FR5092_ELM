/*
 * codec.c
 *
 *  Created on: 2018-3-28
 *      Author: Administrator
 */
#include <stdio.h>
#include <stdlib.h>

#include "codec.h"

#include "mp3_decoder.h"
#include "cvsd_decoder.h"
#include "cvsd_encoder.h"
#include "lc3_decoder.h"
#include "lc3_encoder.h"
#include "msbc_decoder.h"
#include "msbc_encoder.h"
#include "sbc_decoder.h"
#include "sbc_encoder.h"
#include "sbc_decoder_v2.h"
#include "sbc_encoder_v2.h"
#include "opus_decoder.h"
#include "opus_encoder.h"
#include "aac_decoder.h"
#include "aac_encoder.h"
#include "pcm_decoder.h"
#include "pcm_encoder.h"
#include "opus_decoder_v2.h"
#include "opus_encoder_v2.h"
#include "opus_decoder_v3.h"
#include "opus_encoder_v3.h"

#define printf(...)

struct codec_decoder_handle *codec_decoder_init(uint8_t decoder_type, void *param)
{
    struct codec_decoder_handle *decode_handle = codec_alloc(sizeof(struct codec_decoder_handle));

    switch(decoder_type) {
//    case CODEC_DECODER_TYPE_MP3:
//    	decode_handle->api = mp3_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_CVSD:
//    	decode_handle->api = cvsd_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_LC3:
//    	decode_handle->api = lc3_hifi3z_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_MSBC:
//    	decode_handle->api = msbc_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_SBC:
//    	decode_handle->api = sbc_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_OPUS:
//    	decode_handle->api = opus_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_AAC:
//    	decode_handle->api = aac_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_PCM:
//        decode_handle->api = pcm_decoder_get_api();
//        break;
//    case CODEC_DECODER_TYPE_SBC_V2:
//        decode_handle->api = sbc_decoder_v2_get_api();
//        break;
    case CODEC_DECODER_TYPE_OPUS_V2:
        decode_handle->api = opus_decoder_v2_get_api();
        break;
    case CODEC_DECODER_TYPE_OPUS_V3:
        decode_handle->api = opus_decoder_v3_get_api();
        break;
    default:
        return NULL;
    }

    decode_handle->decoder_env = decode_handle->api->init(param);
    return decode_handle;
}

void codec_decoder_destroy(struct codec_decoder_handle *handle)
{
    handle->api->destroy(handle->decoder_env);
    codec_free(handle);
}

int codec_decoder_decode(struct codec_decoder_handle *handle,
                            const uint8_t *in_buf,
                            uint32_t *in_length,
                            uint8_t **out_buf,
                            uint32_t *out_length)
{
    return handle->api->decode(handle->decoder_env, in_buf, in_length, out_buf, out_length);
}

int codec_decoder_plc(struct codec_decoder_handle *handle,
        uint8_t **out_buf,
        uint32_t *out_length)
{
    if (handle->api->plc) {
        return handle->api->plc(handle->decoder_env, out_buf, out_length);
    }
    else {
        *out_length = 0;
        return CODEC_ERROR_FAILED;
    }
}

int codec_decoder_input_over(struct codec_decoder_handle *handle,
        uint8_t **out_buf,
        uint32_t *out_length,
        uint8_t *exec_done)
{
    if (handle->api->input_over) {
        return handle->api->input_over(handle->decoder_env, out_buf, out_length, exec_done);
    }
    else {
        *exec_done = 1;
        *out_length = 0;
        return CODEC_ERROR_NO_ERROR;
    }
}

int codec_decoder_set_resample_rate(struct codec_decoder_handle *handle, uint32_t sample_rate)
{
    if (handle->api->set_resample_rate) {
        return handle->api->set_resample_rate(handle->decoder_env, sample_rate);
    }
    else {
        return CODEC_ERROR_NO_ERROR;
    }
}

int codec_decoder_get_param(struct codec_decoder_handle *handle, uint32_t *sample_rate, uint8_t *channels)
{
    return handle->api->get_param(handle->decoder_env, sample_rate, channels);
}

struct codec_encoder_handle *codec_encoder_init(uint8_t encoder_type, void *param)
{
    struct codec_encoder_handle *encode_handle = codec_alloc(sizeof(struct codec_encoder_handle));

    switch(encoder_type) {
//    case CODEC_ENCODER_TYPE_CVSD:
//    	encode_handle->api = cvsd_encoder_get_api();
//        break;
//    case CODEC_ENCODER_TYPE_LC3:
//    	encode_handle->api = lc3_hifi3z_encoder_get_api();
//        break;
//    case CODEC_ENCODER_TYPE_MSBC:
//    	encode_handle->api = msbc_encoder_get_api();
//        break;
//    case CODEC_ENCODER_TYPE_SBC:
//    	encode_handle->api = sbc_encoder_get_api();
//        break;
//    case CODEC_ENCODER_TYPE_OPUS:
//    	encode_handle->api = opus_encoder_get_api();
//    	break;
//    case CODEC_ENCODER_TYPE_AAC:
//    	encode_handle->api = aac_encoder_get_api();
//    	break;
//    case CODEC_ENCODER_TYPE_PCM:
//    	encode_handle->api = pcm_encoder_get_api();
//        break;
//    case CODEC_ENCODER_TYPE_SBC_V2:
//        encode_handle->api = sbc_encoder_v2_get_api();
//        break;
    case CODEC_ENCODER_TYPE_OPUS_V2:
        encode_handle->api = opus_encoder_v2_get_api();
        break;
    case CODEC_ENCODER_TYPE_OPUS_V3:
        encode_handle->api = opus_encoder_v3_get_api();
        break;
    default:
        return NULL;
    }

    encode_handle->encoder_env = encode_handle->api->init(param);
    return encode_handle;
}

void codec_encoder_destroy(struct codec_encoder_handle *handle)
{
    handle->api->destroy(handle->encoder_env);
    codec_free(handle);
}

int codec_encoder_encode(struct codec_encoder_handle *handle,
                            const uint8_t *in_buf,
                            uint32_t *in_length,
                            uint8_t **out_buf,
                            uint32_t *out_length)
{
	return handle->api->encode(handle->encoder_env, in_buf, in_length, out_buf, out_length);
}

