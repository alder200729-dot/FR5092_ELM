#include "lvgl_rpmsg.h"

#include "FreeRTOS.h"

void lv_draw_sw_transform_dsp(void * draw_ctx, const void * dest_area, const void * src_buf,
                          int16_t src_w, int16_t src_h, int16_t src_stride,
                          const void * draw_dsc, uint8_t cf, void * cbuf, void * abuf, uint32_t ck);

void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, int16_t src_w, int16_t src_h, int16_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, void * cbuf, uint8_t * abuf, uint8_t cf, uint32_t ck);

void lv_draw_sw_img_decoded_dsp(void * draw_ctx, const void * draw_dsc,
                                                  const void * coords, const uint8_t * src_buf, uint8_t cf,
                                                  uint8_t mask_any, uint32_t max_buf_size, uint32_t ck);

void lv_draw_sw_blend(void * draw_ctx, const void * dsc);

void lvgl_rpmsg_handler(struct rpmsg_lite_instance *rpmsg, struct rpmsg_msg_t *msg)
{
    if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_LVGL_DRAW_SW_TRANSFORM) {
        struct rpmsg_sync_msg_lvgl_draw_sw_transform_t *param = msg->p.sync_func.param;
        lv_draw_sw_transform_dsp(param->draw_ctx, param->dest_area, param->src_buf,
                                param->src_w, param->src_h, param->src_stride,
                                param->draw_dsc, param->cf, param->cbuf, param->abuf, param->ck);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_LVGL_ARGB_AND_RGB_AA) {
        struct rpmsg_sync_msg_lvgl_argb_and_rgb_aa_t *param = msg->p.sync_func.param;
        argb_and_rgb_aa_(param->src, param->src_offset, param->src_w, param->src_h, param->src_stride,
                param->xs_ups, param->ys_ups, param->xs_step,param-> ys_step,
                param->x_end, param->cbuf, param->abuf, param->cf, param->ck);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_LVGL_DRAW_SW_IMG_DECODED) {
        struct rpmsg_sync_msg_lvgl_draw_sw_img_decoded_t *param = msg->p.sync_func.param;
        lv_draw_sw_img_decoded_dsp(param->draw_ctx, param->draw_dsc,
                                param->coords, param->src_buf, param->cf,
                                param->mask_any, param->max_buf_size, param->ck);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_LVGL_DRAW_SW_BLEND) {
        struct rpmsg_sync_msg_lvgl_draw_sw_blend_t *param = msg->p.sync_func.param;
        lv_draw_sw_blend(param->draw_ctx, param->dsc);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
}
