#include "audio_rpmsg.h"

#include "codec.h"
#include "resample.h"
#include "audio_webrtc.h"

uint8_t* convert_uint16_to_uint8(const uint16_t* src, size_t samples) {
    uint8_t* dst = malloc(samples * 2); // 每个uint16转2个uint8
    if (!dst) return NULL;

    for (size_t i = 0; i < samples; i++) {
        dst[2*i] = src[i] & 0xFF;      // 低字节
        dst[2*i+1] = src[i] >> 8;      // 高字节
    }
    return dst;
}

void convert_uint8_to_uint16(uint8_t* src, uint16_t** dst, size_t *length) {
    // 分配目标内存 (每个uint16_t占2个字节)
    *dst = (uint16_t*)malloc(*length * sizeof(uint16_t));
    if (!*dst) return;
    
    // 执行转换 (假设小端序)
    for (size_t i = 0; i < *length; i++) {
        (*dst)[i] = (uint16_t)src[i] << 8;  // 左移8位扩展为16位
    }
}

void audio_rpmsg_handler(struct rpmsg_lite_instance *rpmsg, struct rpmsg_msg_t *msg)
{
    printf("func_id %08X \r\n",msg->p.sync_func.func_id);
    if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEC_INIT) {
        struct rpmsg_sync_msg_decoder_init_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)codec_decoder_init(param->decoder_type, param->param));
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEC_EXEC) {
        struct rpmsg_sync_msg_decoder_exec_t *param =  msg->p.sync_func.param;
        int ret = codec_decoder_decode(param->handle, \
                param->in_buffer,   \
                param->in_length,   \
                param->out_buffer,  \
                param->out_length);
        rpmsg_send_sync_ret(rpmsg, 0, ret);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEC_PLC) {
        struct rpmsg_sync_msg_decoder_plc_t *param =  msg->p.sync_func.param;
        int ret = codec_decoder_plc(param->handle, \
                param->out_buffer,  \
                param->out_length);
        rpmsg_send_sync_ret(rpmsg, 0, ret);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEC_INPUT_OVER) {
        struct rpmsg_sync_msg_decoder_input_over_t *param =  msg->p.sync_func.param;
        int ret = codec_decoder_input_over(param->handle, \
                param->out_buffer,  \
                param->out_length,  \
                param->exec_done);
        rpmsg_send_sync_ret(rpmsg, 0, ret);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEC_GET_PARAM) {
        struct rpmsg_sync_msg_decoder_get_param_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, codec_decoder_get_param(param->handle, param->sample_rate, param->channels));
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEC_DESTROY) {
        struct rpmsg_sync_msg_decoder_destroy_t *param =  msg->p.sync_func.param;
        codec_decoder_destroy(param->handle);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_ENC_INIT)
    {
        printf("55\r\n");
        struct rpmsg_sync_msg_encoder_init_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)codec_encoder_init(param->encoder_type, param->param));
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_ENC_EXEC)
    {
        struct rpmsg_sync_msg_encoder_exec_t *param =  msg->p.sync_func.param;
        int ret = codec_encoder_encode(param->handle, \
                param->in_buffer,   \
                param->in_length,   \
                param->out_buffer,  \
                param->out_length);
        rpmsg_send_sync_ret(rpmsg, 0, ret);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_ENC_DESTROY)
    {
        struct rpmsg_sync_msg_encoder_destroy_t *param =  msg->p.sync_func.param;
        codec_encoder_destroy(param->handle);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_RESAMPLE_INIT)
    {
        struct rpmsg_sync_msg_resample_init_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)resample_init(param->resample_type, param->channels));
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_RESAMPLE_EXEC) {
        struct rpmsg_sync_msg_resample_exec_t *param =  msg->p.sync_func.param;
        resample_exec(param->handle, \
                param->in_buffer,   \
                param->in_length,   \
                param->out_buffer,  \
                param->out_length);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_RESAMPLE_DESTROY)
    {
        struct rpmsg_sync_msg_resample_destroy_t *param = msg->p.sync_func.param;
        resample_destroy(param->handle);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_ALGO_INIT) {
    	printf("==DSP alg init==\r\n");
        struct rpmsg_sync_msg_algorithm_init *param = msg->p.sync_func.param;
        /*void *ret = audio_webrtc_init(param->algo_sel,
                                        param->sample_rate,
                                        param->ns_level,
                                        param->agc_mode,
                                        param->frame_size);*/
        void *ret = codec_decoder_init(CODEC_ENCODER_TYPE_OPUS_V2,(void*)param);
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)ret);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_ALGO_LAUNCH) {
        printf("44\r\n");
        struct rpmsg_sync_msg_algorithm_launch *param = msg->p.sync_func.param;
        uint8_t* converted_nearend = convert_uint16_to_uint8(param->nearend, 32);
        uint8_t* converted_farend = NULL;
        uint16_t* uint16_output = NULL;
        uint32_t nearend_size = 64;
        uint32_t farend_size = 0;

        //int ret = audio_webrtc_handle(param->handle, param->farend, param->nearend, param->out);
        int ret = codec_encoder_encode(param->handle,converted_nearend,&nearend_size,&converted_farend, &farend_size);

        convert_uint8_to_uint16(converted_farend, &uint16_output, &farend_size);

        param->farend = uint16_output;

        rpmsg_send_sync_ret(rpmsg, 0, ret);
        
        free(converted_nearend);
        free(converted_farend);
        free(uint16_output);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_ALGO_RELEASE) {
        struct rpmsg_sync_msg_algorithm_destroy_t *param = msg->p.sync_func.param;
        //audio_webrtc_destroy(param->handle);
        codec_encoder_destroy(param->handle);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_NS_INIT) {
//        struct rpmsg_sync_msg_audio_ns_init *param = msg->p.sync_func.param;
//        void *handle = ns_init(param->sample_rate, param->ns_level, param->frame_size);
//        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)handle);
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_NS_EXEC) {
//        struct rpmsg_sync_msg_audio_ns_exec *param = msg->p.sync_func.param;
//        ns_execute(param->handle, param->mic_in, param->out);
//        rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_NS_DESTROY) {
//        struct rpmsg_sync_msg_audio_ns_destroy *param = msg->p.sync_func.param;
//        ns_destroy(param->handle);
//        rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
}
