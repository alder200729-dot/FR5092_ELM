#include "freetype_rpmsg.h"

void freetype_rpmsg_handler(struct rpmsg_lite_instance *rpmsg, struct rpmsg_msg_t *msg)
{
    if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_FREETYPE_GRAY_RASTER_NEW) {
        struct rpmsg_sync_msg_freetype_gray_raster_new_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)gray_raster_new(param->memory, param->araster));
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_FREETYPE_GRAY_RASTER_RESET) {
        struct rpmsg_sync_msg_freetype_gray_raster_reset_t *param =  msg->p.sync_func.param;
        gray_raster_reset(param->raster, param->pool_base, param->pool_size);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_FREETYPE_GRAY_RASTER_SET_MODE) {
        struct rpmsg_sync_msg_freetype_gray_raster_set_mode_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)gray_raster_set_mode(param->raster, param->mode, param->args));
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_FREETYPE_GRAY_RASTER_RENDER) {
        struct rpmsg_sync_msg_freetype_gray_raster_render_t *param =  msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)gray_raster_render(param->raster, param->params));
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_FREETYPE_GRAY_RASTER_DONE) {
        struct rpmsg_sync_msg_freetype_gray_raster_done_t *param =  msg->p.sync_func.param;
        gray_raster_done(param->raster);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
}
