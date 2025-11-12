#include "audio_rpmsg.h"

#include "codec.h"
#include "resample.h"
#include "audio_webrtc.h"
#include "voice_recognize.h"

void audio_rpmsg_handler(struct rpmsg_lite_instance *rpmsg, struct rpmsg_msg_t *msg)
{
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
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_RESAMPLE_INIT)
//    {
//        struct rpmsg_sync_msg_resample_init_t *param =  msg->p.sync_func.param;
//        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)resample_init(param->resample_type, param->channels));
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_RESAMPLE_EXEC) {
//        struct rpmsg_sync_msg_resample_exec_t *param =  msg->p.sync_func.param;
//        resample_exec(param->handle, \
//                param->in_buffer,   \
//                param->in_length,   \
//                param->out_buffer,  \
//                param->out_length);
//        rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_RESAMPLE_DESTROY)
//    {
//        struct rpmsg_sync_msg_resample_destroy_t *param = msg->p.sync_func.param;
//        resample_destroy(param->handle);
//        rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
//    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_VOICE_RECOGNIZE_INIT) {
//        struct rpmsg_sync_msg_voice_recognize_init_t *param = msg->p.sync_func.param;
//        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)voice_recognize_init(param->average_window_duration_ms,
//                                                                        param->detection_threshold,
//                                                                        param->suppression_ms,
//                                                                        param->minimum_count));
//    }
//    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_VOICE_RECOGNIZE_LAUNCH) {
//        struct rpmsg_sync_msg_voice_recognize_launch_t *param = msg->p.sync_func.param;
//        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)voice_recognize_entity(param->mic_pcm, param->samples));
//    }
//    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_VOICE_RECOGNIZE_RELEASE) {
//        voice_recognize_destroy(NULL);
//        rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_ALGO_INIT) {
//        struct rpmsg_sync_msg_algorithm_init *param = msg->p.sync_func.param;
//        void *ret = audio_webrtc_init(param->algo_sel,
//                                        param->sample_rate,
//                                        param->ns_level,
//                                        param->agc_mode,
//                                        param->frame_size);
//        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)ret);
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_ALGO_LAUNCH) {
//        struct rpmsg_sync_msg_algorithm_launch *param = msg->p.sync_func.param;
//        int ret = audio_webrtc_handle(param->handle, param->farend, param->nearend, param->out);
//        rpmsg_send_sync_ret(rpmsg, 0, ret);
//    }
//    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_ALGO_RELEASE) {
//        struct rpmsg_sync_msg_algorithm_destroy_t *param = msg->p.sync_func.param;
//        audio_webrtc_destroy(param->handle);
//        rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_NS_INIT) {
        struct rpmsg_sync_msg_audio_ns_init *param = msg->p.sync_func.param;
        void *handle = ns_init(param->sample_rate, param->ns_level, param->frame_size,(uint8_t *)param->libm_state);
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)handle);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_NS_EXEC) {
        struct rpmsg_sync_msg_audio_ns_exec *param = msg->p.sync_func.param;
        ns_execute(param->handle, param->mic_in, param->out);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_AUDIO_NS_DESTROY) {
        struct rpmsg_sync_msg_audio_ns_destroy *param = msg->p.sync_func.param;
        ns_destroy(param->handle);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
}
