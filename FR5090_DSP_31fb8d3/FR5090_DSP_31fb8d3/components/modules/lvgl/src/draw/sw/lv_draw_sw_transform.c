/**
 * @file lv_draw_sw_tranform.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_draw_sw.h"
#include "../../misc/lv_assert.h"
#include "../../misc/lv_area.h"
#include "../../core/lv_refr.h"

#ifndef __XTENSA__
#include "lvgl_rpmsg.h"
#include "dsp.h"
#include "dsp_mem.h"
#endif

#include "fr509x.h"

#if LV_DRAW_COMPLEX
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    int32_t x_in;
    int32_t y_in;
    int32_t x_out;
    int32_t y_out;
    int32_t sinma;
    int32_t cosma;
    int32_t zoom;
    int32_t angle;
    int32_t pivot_x_256;
    int32_t pivot_y_256;
    lv_point_t pivot;
} point_transform_dsc_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
/**
 * Transform a point with 1/256 precision (the output coordinates are upscaled by 256)
 * @param t         pointer to n initialized `point_transform_dsc_t` structure
 * @param xin       X coordinate to rotate
 * @param yin       Y coordinate to rotate
 * @param xout      upscaled, transformed X
 * @param yout      upscaled, transformed Y
 */
static void transform_point_upscaled(point_transform_dsc_t * t, int32_t xin, int32_t yin, int32_t * xout,
                                     int32_t * yout);

static void argb_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                       int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                       int32_t x_end, lv_color_t * cbuf, uint8_t * abuf);

#ifdef __XTENSA__
static void rgb_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                      int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                      int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck);
#else
static void rgb_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                      int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                      int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf);
#endif

#if LV_COLOR_DEPTH == 16
static void rgb565a8_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                           int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                           int32_t x_end, lv_color_t * cbuf, uint8_t * abuf);
#endif

#ifdef __XTENSA__
static void argb_and_rgb_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck);
#else
static void argb_and_rgb_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf);
#endif

#ifdef FAST_SCR_BUFFER
#ifdef __XTENSA__
void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck);
#else
static void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf);
#endif

#ifdef __XTENSA__
static uint32_t dsp_fast_scr[2][DECODE_BUFFER_SIZE /4];
#else
static uint8_t *dsp_fast_scr = NULL;
#endif

static const void *curr_src_buf = NULL;
static int curr_buf_group_id = 0;
static int32_t src_offset;
static uint8_t * src_addr;

extern DMA_HandleTypeDef dma_psram_handle;
#endif

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/
/* group by cm33, single line by cm33, read data from psram to sram by CM33 */
#define LV_TRANSFOR_TYPE_TOTAL_CM33                 0
/* group by cm33, single by dsp, read data from psram to dram by DMA */
#define LV_TRANSFOR_TYPE_GROUP_CM33_SINGLE_DSP_V1   0
/* group by cm33, single by dsp, DSP access psram directly in 0x7000_0000 space */
#define LV_TRANSFOR_TYPE_GROUP_CM33_SINGLE_DSP_V2   0
/* group by dsp, single by dsp, DSP access psram directly in 0x7000_0000 space */
#define LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V1   0
/* group by dsp, single by dsp, read data from psram to dram by DMA with single buffer */
#define LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V2   0
/* group by dsp, single by dsp, read data from psram to dram by DMA with double buffer */
#define LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V3   0
/* group by dsp, single by dsp, DSP access sram directly in 0x2000_0000 space */
#define LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V4   1

#define out_int8(x)        do { \
                                *(volatile uint32_t *)0x50018000 = x; \
                            } while(0)
#define out_int16(x)        do { \
                                *(volatile uint32_t *)0x50018000 = (x>>8); \
                                *(volatile uint32_t *)0x50018000 = x; \
                            } while(0)
#define out_int32(x)        do { \
		                        *(volatile uint32_t *)0x50018000 = (x>>24); \
		                        *(volatile uint32_t *)0x50018000 = (x>>16); \
                                *(volatile uint32_t *)0x50018000 = (x>>8); \
                                *(volatile uint32_t *)0x50018000 = x; \
                            } while(0);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

#ifdef __XTENSA__
void lv_draw_sw_transform_dsp(lv_draw_ctx_t * draw_ctx, const lv_area_t * dest_area, const void * src_buf,
                          lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                          const lv_draw_img_dsc_t * draw_dsc, lv_img_cf_t cf, lv_color_t * cbuf, lv_opa_t * abuf, uint32_t _ck)
#else
LV_IMG_FAST_MEM void lv_draw_sw_transform(lv_draw_ctx_t * draw_ctx, const lv_area_t * dest_area, const void * src_buf,
                          lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                          const lv_draw_img_dsc_t * draw_dsc, lv_img_cf_t cf, lv_color_t * cbuf, lv_opa_t * abuf)
#endif
{
#ifdef __XTENSA__
    LV_UNUSED(draw_ctx);

#ifdef __XTENSA__
    lv_color_t ck;
    ck.full = _ck;
#endif

    void *org_draw_buffer = draw_ctx->buf;
//#if 1
//    if ((uint32_t)org_draw_buffer < 0x200c0000) {
//        draw_ctx->buf = (void *)((uint32_t)draw_ctx->buf | 0x60000000);
//    }
//    else if(((uint32_t)org_draw_buffer < 0x20100000)) {
//        draw_ctx->buf = (void *)(((uint32_t)org_draw_buffer - 0x200c0000) + 0x781e0000);
//    }
//    else {
//        draw_ctx->buf = (void *)((uint32_t)draw_ctx->buf | 0x60000000);
//    }
//
//    if ((uint32_t)src_buf < 0x200c0000) {
//        src_buf = (void *)((uint32_t)src_buf | 0x60000000);
//    }
//    else if(((uint32_t)src_buf < 0x20100000)) {
//        src_buf = (void *)(((uint32_t)src_buf - 0x200c0000) + 0x781e0000);
//    }
//    else {
//        src_buf = (void *)(((uint32_t)src_buf & 0xf0ffffff) | 0x60000000);
//    }
//
//    if ((uint32_t)cbuf < 0x200c0000) {
//        cbuf = (void *)((uint32_t)cbuf | 0x60000000);
//    }
//    else if((uint32_t)cbuf < 0x20100000) {
//        cbuf = (void *)(((uint32_t)cbuf - 0x200c0000) + 0x781e0000);
//    }
//    else {
//        cbuf = (void *)((uint32_t)cbuf | 0x60000000);
//    }
//
//    if ((uint32_t)abuf < 0x200c0000) {
//        abuf = (void *)((uint32_t)abuf | 0x60000000);
//    }
//    else if((uint32_t)abuf < 0x20100000) {
//        abuf = (void *)(((uint32_t)abuf - 0x200c0000) + 0x781e0000);
//    }
//    else {
//        abuf = (void *)((uint32_t)abuf | 0x60000000);
//    }
//
//#else
//    if (((uint32_t)org_draw_buffer >= 0x200c0000)
//        && ((uint32_t)org_draw_buffer < 0x20100000)) {
//        draw_ctx->buf = (void *)(((uint32_t)org_draw_buffer - 0x200c0000) + 0x781e0000);
//    }
//    if (((uint32_t)src_buf >= 0x200c0000)
//        && ((uint32_t)src_buf < 0x20100000)) {
//        src_buf = (void *)(((uint32_t)src_buf - 0x200c0000) + 0x781e0000);
//    }
//    if (((uint32_t)cbuf >= 0x200c0000)
//        && ((uint32_t)cbuf < 0x20100000)) {
//        cbuf = (void *)(((uint32_t)cbuf - 0x200c0000) + 0x781e0000);
//    }
//    if (((uint32_t)abuf >= 0x200c0000)
//        && ((uint32_t)abuf < 0x20100000)) {
//        abuf = (void *)(((uint32_t)abuf - 0x200c0000) + 0x781e0000);
//    }
//#endif

//    out_int16(dest_area->x1);
//    out_int16(dest_area->x2);
//    out_int16(dest_area->y1);
//    out_int16(dest_area->y2);
//    out_int16(src_w);
//    out_int16(src_h);
//    out_int16(src_stride);
//    out_int16(draw_dsc->angle);
//    out_int16(draw_dsc->antialias);
//    out_int16(draw_dsc->blend_mode);
//    out_int16(draw_dsc->opa);
//    out_int16(draw_dsc->zoom);
//    out_int16(draw_dsc->pivot.x);
//    out_int16(draw_dsc->pivot.y);

    point_transform_dsc_t tr_dsc;
    tr_dsc.angle = -draw_dsc->angle;
    tr_dsc.zoom = (256 * 256) / draw_dsc->zoom;
    tr_dsc.pivot = draw_dsc->pivot;

    int32_t angle_low = tr_dsc.angle / 10;
    int32_t angle_high = angle_low + 1;
    int32_t angle_rem = tr_dsc.angle  - (angle_low * 10);

    int32_t s1 = lv_trigo_sin(angle_low);
    int32_t s2 = lv_trigo_sin(angle_high);

    int32_t c1 = lv_trigo_sin(angle_low + 90);
    int32_t c2 = lv_trigo_sin(angle_high + 90);

    tr_dsc.sinma = (s1 * (10 - angle_rem) + s2 * angle_rem) / 10;
    tr_dsc.cosma = (c1 * (10 - angle_rem) + c2 * angle_rem) / 10;
    tr_dsc.sinma = tr_dsc.sinma >> (LV_TRIGO_SHIFT - 10);
    tr_dsc.cosma = tr_dsc.cosma >> (LV_TRIGO_SHIFT - 10);
    tr_dsc.pivot_x_256 = tr_dsc.pivot.x * 256;
    tr_dsc.pivot_y_256 = tr_dsc.pivot.y * 256;

    lv_coord_t dest_w = lv_area_get_width(dest_area);
    lv_coord_t dest_h = lv_area_get_height(dest_area);
    lv_coord_t y;

    for(y = 0; y < dest_h; y++) {
        int32_t xs1_ups, ys1_ups, xs2_ups, ys2_ups;

        transform_point_upscaled(&tr_dsc, dest_area->x1, dest_area->y1 + y, &xs1_ups, &ys1_ups);
        transform_point_upscaled(&tr_dsc, dest_area->x2, dest_area->y1 + y, &xs2_ups, &ys2_ups);

        int32_t xs_diff = xs2_ups - xs1_ups;
        int32_t ys_diff = ys2_ups - ys1_ups;
        int32_t xs_step_256 = 0;
        int32_t ys_step_256 = 0;
        if(dest_w > 1) {
            xs_step_256 = (256 * xs_diff) / (dest_w - 1);
            ys_step_256 = (256 * ys_diff) / (dest_w - 1);
        }
        int32_t xs_ups = xs1_ups;
        int32_t ys_ups = ys1_ups;

        if(draw_dsc->antialias == 0) {
            switch(cf) {
                case LV_IMG_CF_TRUE_COLOR_ALPHA:
                    argb_no_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf);
                    break;
                case LV_IMG_CF_TRUE_COLOR:
                case LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED:
#ifdef __XTENSA__
                    rgb_no_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf, ck);
#else
                    rgb_no_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf);
#endif
                    break;

#if LV_COLOR_DEPTH == 16
                case LV_IMG_CF_RGB565A8:
                    rgb565a8_no_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf);
                    break;
#endif
                default:
                    break;
            }
        }
        else {
#ifdef FAST_SCR_BUFFER
            //if((src_w == lv_disp_get_hor_res(lv_disp_get_default())) && (src_h == lv_disp_get_ver_res(lv_disp_get_default())))
//            if(((uint32_t)src_buf & 0xf0000000) == 0x30000000)

            if(((uint32_t)src_buf & 0xf0000000) == 0x20000000) {
                src_buf = (void *)((uint32_t)src_buf | 0x60000000);
            }
            if (0)
            {
                int32_t ys_group_id = (ys_ups >> 8) / PSRAM_LINE_NUMBER;
                if ((curr_buf_group_id != ys_group_id)
                    || (curr_src_buf != src_buf))
                {
                    curr_buf_group_id = ys_group_id;
                    curr_src_buf = src_buf;

#if LV_TRANSFOR_TYPE_TOTAL_CM33
                    /* read data to sram from psram by CPU */
                    memcpy(fast_scr,src_buf+PSRAM_BUFFER_SIZE*curr_buf_group_id - PSRAM_BUFFER_OFFSET/2,PSRAM_BUFFER_SIZE+PSRAM_BUFFER_OFFSET);
                    src_addr = ((uint8_t *)fast_scr + PSRAM_BUFFER_OFFSET/2);
                    src_offset = curr_buf_group_id * PSRAM_LINE_NUMBER;
#endif
#if LV_TRANSFOR_TYPE_GROUP_CM33_SINGLE_DSP_V1
                    /* read data to dram from psram by DMA, single buffer is used */
                    if (dsp_fast_scr == NULL) {
                        dsp_fast_scr = (void *)MCU_SRAM_2_DSP_DRAM((uint32_t)dsp_mem_alloc(DECODE_BUFFER_SIZE));
                    }
                    dma_start(&dma_psram_handle, (uint32_t)(src_buf+PSRAM_BUFFER_SIZE*curr_buf_group_id - PSRAM_BUFFER_OFFSET/2), (uint32_t)dsp_fast_scr, (PSRAM_BUFFER_SIZE+PSRAM_BUFFER_OFFSET)/4);
                    while(dma_get_tfr_Status(&dma_psram_handle) == false);
                    dma_clear_tfr_Status(&dma_psram_handle);
                    src_addr = ((uint8_t *)dsp_fast_scr + PSRAM_BUFFER_OFFSET/2);
                    src_offset = curr_buf_group_id * PSRAM_LINE_NUMBER;
#endif
#if LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V2
                    dma_start(&dma_psram_handle, (uint32_t)(src_buf+PSRAM_BUFFER_SIZE*curr_buf_group_id - PSRAM_BUFFER_OFFSET/2), (uint32_t)&dsp_fast_scr[0], (PSRAM_BUFFER_SIZE+PSRAM_BUFFER_OFFSET)/4);
                    while(dma_get_tfr_Status(&dma_psram_handle) == false);
                    dma_clear_tfr_Status(&dma_psram_handle);
                    src_addr = ((uint8_t *)&dsp_fast_scr[0] + PSRAM_BUFFER_OFFSET/2);
                    src_offset = curr_buf_group_id * PSRAM_LINE_NUMBER;
#endif
#if LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V3
                    /* read data to dram from psram by DMA, double buffer is used */
                    static int buffered_buf_group_id = 0;
                    static const void *buffered_src_buf = NULL;
                    static uint8_t buf_toggle = 0;
                    static uint8_t buffering = 0;
                    if ((buffered_buf_group_id != curr_buf_group_id)
                            || (buffered_src_buf != src_buf)){
                        buffered_buf_group_id = curr_buf_group_id;
                        buffered_src_buf = src_buf;
                        if (buffering) {
                            buffering = 0;
                            while(dma_get_tfr_Status(&dma_psram_handle) == false);
                            dma_clear_tfr_Status(&dma_psram_handle);
                        }
                        dma_start(&dma_psram_handle, (uint32_t)(src_buf+PSRAM_BUFFER_SIZE*curr_buf_group_id - PSRAM_BUFFER_OFFSET/2), (uint32_t)&dsp_fast_scr[buf_toggle], (PSRAM_BUFFER_SIZE+PSRAM_BUFFER_OFFSET)/4);
                    }
                    while(dma_get_tfr_Status(&dma_psram_handle) == false);
                    dma_clear_tfr_Status(&dma_psram_handle);
                    src_addr = ((uint8_t *)&dsp_fast_scr[buf_toggle] + PSRAM_BUFFER_OFFSET/2);
                    src_offset = curr_buf_group_id * PSRAM_LINE_NUMBER;
                    /* prefetch next group */
                    buf_toggle ^= 0x01;
                    dma_start(&dma_psram_handle, (uint32_t)(src_buf+PSRAM_BUFFER_SIZE*(curr_buf_group_id+1) - PSRAM_BUFFER_OFFSET/2), (uint32_t)&dsp_fast_scr[buf_toggle], (PSRAM_BUFFER_SIZE+PSRAM_BUFFER_OFFSET)/4);
                    buffered_buf_group_id = curr_buf_group_id+1;
                    buffering = 1;
#endif
#if LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V1 || LV_TRANSFOR_TYPE_GROUP_CM33_SINGLE_DSP_V2
                    /* read data from psram directly with cache is enabled */
                    src_addr = (uint8_t *)src_buf + PSRAM_BUFFER_SIZE*curr_buf_group_id + (0x70000000-PSRAM_DAC_BASE);
                    src_offset = curr_buf_group_id * PSRAM_LINE_NUMBER;
#endif
#if LV_TRANSFOR_TYPE_GROUP_DSP_SINGLE_DSP_V4
                    /* read data from sram directly */
                    src_addr = (uint8_t *)src_buf + PSRAM_BUFFER_SIZE*curr_buf_group_id;
                    src_offset = curr_buf_group_id * PSRAM_LINE_NUMBER;
#endif

//                    out_int16(src_w);
//                    out_int16(src_h);
//                    out_int16(src_stride);
//                    out_int32(xs_ups);
//                    out_int32(ys_ups);
//                    out_int32(xs_step_256);
//                    out_int32(ys_step_256);
//                    out_int16(dest_w);
                }

#ifdef __XTENSA__
                argb_and_rgb_aa_(src_addr, src_offset, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf, ck);
#else
                argb_and_rgb_aa_(src_addr, src_offset, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf);
#endif
            }
            else
            {
#ifdef __XTENSA__
                if ((draw_dsc->angle != 0)
                        || (cf != LV_IMG_CF_TRUE_COLOR)) {
                    argb_and_rgb_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf, ck);
                }
                else {
                    argb_and_rgb_aa_(src_buf, 0, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf, ck);
                }
#else
                argb_and_rgb_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf);
#endif
            }
#else // FAST_SCR_BUFFER
#ifdef __XTENSA__
            argb_and_rgb_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf, ck);
#else
            argb_and_rgb_aa(src_buf, src_w, src_h, src_stride, xs_ups, ys_ups, xs_step_256, ys_step_256, dest_w, cbuf, abuf, cf);
#endif
#endif // FAST_SCR_BUFFER
        }

        cbuf += dest_w;
        abuf += dest_w;
    }
#else
    struct rpmsg_sync_msg_lvgl_draw_sw_transform_t *sync_msg;
    int result;
    uint32_t ret;

    sync_msg = lv_mem_alloc(sizeof(struct rpmsg_sync_msg_lvgl_draw_sw_transform_t));
    if (sync_msg == NULL) {
        return;
    }
    
    lv_disp_t *d = _lv_refr_get_disp_refreshing();
    lv_color_t ck = d->driver->color_chroma_key;
    
    void * _src_buf;
    static void * __src_buf = NULL;
    static const void *src_buf_org = NULL;
    static lv_coord_t src_w_org, src_h_org;
    
    if (((uint32_t)src_buf & 0xf0000000) != 0x20000000) {
        if ((src_buf_org != src_buf) || (src_w_org != src_w) || (src_h_org != src_h)) {
            if (__src_buf) {
                lv_mem_free(__src_buf);
            }
            __src_buf = lv_mem_alloc(sizeof(lv_color_t) * src_w * src_h);
            lv_memcpy(__src_buf, src_buf, sizeof(lv_color_t) * src_w * src_h);
            src_buf_org = src_buf;
            src_w_org = src_w;
            src_h_org = src_h;
        }
        _src_buf = __src_buf;
    }
    else {
        _src_buf = src_buf;
    }
    
    sync_msg->draw_ctx = draw_ctx;
    sync_msg->dest_area = dest_area;
    sync_msg->src_buf = _src_buf;
    sync_msg->src_w = src_w;
    sync_msg->src_h = src_h;
    sync_msg->src_stride = src_stride;
    sync_msg->draw_dsc = draw_dsc;
    sync_msg->cf = cf;
    sync_msg->cbuf = cbuf;
    sync_msg->abuf = abuf;
    sync_msg->ck = ck.full;

    ret = rpmsg_sync_invoke(rpmsg_get_remote_instance(), RPMSG_SYNC_FUNC_LVGL_DRAW_SW_TRANSFORM, sync_msg, (uint32_t *)&result);
    
    lv_mem_free(sync_msg);
#endif

    draw_ctx->buf = org_draw_buffer;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
#ifdef __XTENSA__
static void rgb_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                      int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                      int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck)
#else
static void rgb_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                      int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                      int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf)
#endif
{
    int32_t xs_ups_start = xs_ups;
    int32_t ys_ups_start = ys_ups;
#ifndef __XTENSA__
    lv_disp_t * d = _lv_refr_get_disp_refreshing();
    lv_color_t ck = d->driver->color_chroma_key;
#endif

    lv_memset_ff(abuf, x_end);

    lv_coord_t x;
    for(x = 0; x < x_end; x++) {
        xs_ups = xs_ups_start + ((xs_step * x) >> 8);
        ys_ups = ys_ups_start + ((ys_step * x) >> 8);

        int32_t xs_int = xs_ups >> 8;
        int32_t ys_int = ys_ups >> 8;
        if(xs_int < 0 || xs_int >= src_w || ys_int < 0 || ys_int >= src_h) {
            abuf[x] = 0x00;
        }
        else {

#if LV_COLOR_DEPTH == 1 || LV_COLOR_DEPTH == 8
            const uint8_t * src_tmp = src;
            src_tmp += ys_int * src_stride + xs_int;
            cbuf[x].full = src_tmp[0];
#elif LV_COLOR_DEPTH == 16
            const lv_color_t * src_tmp = (const lv_color_t *)src;
            src_tmp += ys_int * src_stride + xs_int;
            cbuf[x] = *src_tmp;
#elif LV_COLOR_DEPTH == 32
            const uint8_t * src_tmp = src;
            src_tmp += (ys_int * src_stride * sizeof(lv_color_t)) + xs_int * sizeof(lv_color_t);
            cbuf[x].full = *((uint32_t *)src_tmp);
#endif
        }
        if(cf == LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED && cbuf[x].full == ck.full) {
            abuf[x] = 0x00;
        }
    }
}

static void argb_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                       int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                       int32_t x_end, lv_color_t * cbuf, uint8_t * abuf)
{
    int32_t xs_ups_start = xs_ups;
    int32_t ys_ups_start = ys_ups;

    lv_coord_t x;
    for(x = 0; x < x_end; x++) {
        xs_ups = xs_ups_start + ((xs_step * x) >> 8);
        ys_ups = ys_ups_start + ((ys_step * x) >> 8);

        int32_t xs_int = xs_ups >> 8;
        int32_t ys_int = ys_ups >> 8;
        if(xs_int < 0 || xs_int >= src_w || ys_int < 0 || ys_int >= src_h) {
            abuf[x] = 0;
        }
        else {
            const uint8_t * src_tmp = src;
            src_tmp += (ys_int * src_stride * LV_IMG_PX_SIZE_ALPHA_BYTE) + xs_int * LV_IMG_PX_SIZE_ALPHA_BYTE;

#if LV_COLOR_DEPTH == 1 || LV_COLOR_DEPTH == 8
            cbuf[x].full = src_tmp[0];
#elif LV_COLOR_DEPTH == 16
            cbuf[x].full = src_tmp[0] + (src_tmp[1] << 8);
#elif LV_COLOR_DEPTH == 32
            cbuf[x].full = *((uint32_t *)src_tmp);
#endif
            abuf[x] = src_tmp[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
        }
    }
}

#if LV_COLOR_DEPTH == 16
static void rgb565a8_no_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                           int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                           int32_t x_end, lv_color_t * cbuf, uint8_t * abuf)
{
    int32_t xs_ups_start = xs_ups;
    int32_t ys_ups_start = ys_ups;

    lv_coord_t x;
    for(x = 0; x < x_end; x++) {
        xs_ups = xs_ups_start + ((xs_step * x) >> 8);
        ys_ups = ys_ups_start + ((ys_step * x) >> 8);

        int32_t xs_int = xs_ups >> 8;
        int32_t ys_int = ys_ups >> 8;
        if(xs_int < 0 || xs_int >= src_w || ys_int < 0 || ys_int >= src_h) {
            abuf[x] = 0;
        }
        else {
            const lv_color_t * src_tmp = (const lv_color_t *)src;
            src_tmp += ys_int * src_stride + xs_int;
            cbuf[x] = *src_tmp;

            const lv_opa_t * a_tmp = src + src_stride * src_h * sizeof(lv_color_t);
            a_tmp += ys_int * src_stride + xs_int;
            abuf[x] = *a_tmp;
        }
    }
}
#endif


#ifdef __XTENSA__
static void argb_and_rgb_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck)
#else
static void argb_and_rgb_aa(const uint8_t * src, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf)
#endif
{
    int32_t xs_ups_start = xs_ups;
    int32_t ys_ups_start = ys_ups;
    bool has_alpha;
    int32_t px_size;
#ifndef __XTENSA__
    lv_color_t ck = {0};
#endif  
    switch(cf) {
        case LV_IMG_CF_TRUE_COLOR:
            has_alpha = false;
            px_size = sizeof(lv_color_t);
            break;
        case LV_IMG_CF_TRUE_COLOR_ALPHA:
            has_alpha = true;
            px_size = LV_IMG_PX_SIZE_ALPHA_BYTE;
            break;
        case LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED: {
                has_alpha = true;
                px_size = sizeof(lv_color_t);
#ifndef __XTENSA__
                lv_disp_t * d = _lv_refr_get_disp_refreshing();
                ck = d->driver->color_chroma_key;
#endif
                break;
            }
#if LV_COLOR_DEPTH == 16
        case LV_IMG_CF_RGB565A8:
            has_alpha = true;
            px_size = sizeof(lv_color_t);
            break;
#endif
        default:
            return;
    }

    lv_coord_t x;
    for(x = 0; x < x_end; x++) {
        xs_ups = xs_ups_start + ((xs_step * x) >> 8);
        ys_ups = ys_ups_start + ((ys_step * x) >> 8);

        int32_t xs_int = xs_ups >> 8;
        int32_t ys_int = ys_ups >> 8;

        /*Fully out of the image*/
        if(xs_int < 0 || xs_int >= src_w || ys_int < 0 || ys_int >= src_h) {
            abuf[x] = 0x00;
            continue;
        }

        /*Get the direction the hor and ver neighbor
         *`fract` will be in range of 0x00..0xFF and `next` (+/-1) indicates the direction*/
        int32_t xs_fract = xs_ups & 0xFF;
        int32_t ys_fract = ys_ups & 0xFF;

        int32_t x_next;
        int32_t y_next;
        if(xs_fract < 0x80) {
            x_next = -1;
            xs_fract = (0x7F - xs_fract) * 2;
        }
        else {
            x_next = 1;
            xs_fract = (xs_fract - 0x80) * 2;
        }
        if(ys_fract < 0x80) {
            y_next = -1;
            ys_fract = (0x7F - ys_fract) * 2;
        }
        else {
            y_next = 1;
            ys_fract = (ys_fract - 0x80) * 2;
        }

        const uint8_t * src_tmp = src;
        src_tmp += (ys_int * src_stride * px_size) + xs_int * px_size;


        if(xs_int + x_next >= 0 &&
           xs_int + x_next <= src_w - 1 &&
           ys_int + y_next >= 0 &&
           ys_int + y_next <= src_h - 1) {

            const uint8_t * px_base = src_tmp;
            const uint8_t * px_hor = src_tmp + x_next * px_size;
            const uint8_t * px_ver = src_tmp + y_next * src_stride * px_size;
            lv_color_t c_base;
            lv_color_t c_ver;
            lv_color_t c_hor;

            if(has_alpha) {
                lv_opa_t a_base;
                lv_opa_t a_ver;
                lv_opa_t a_hor;
                if(cf == LV_IMG_CF_TRUE_COLOR_ALPHA) {
                    a_base = px_base[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    a_ver = px_ver[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    a_hor = px_hor[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                }
#if LV_COLOR_DEPTH == 16
                else if(cf == LV_IMG_CF_RGB565A8) {
                    const lv_opa_t * a_tmp = src + src_stride * src_h * sizeof(lv_color_t);
                    a_base = *(a_tmp + (ys_int * src_stride) + xs_int);
                    a_hor = *(a_tmp + (ys_int * src_stride) + xs_int + x_next);
                    a_ver = *(a_tmp + ((ys_int + y_next) * src_stride) + xs_int);
                }
#endif
                else if(cf == LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED) {
                    if(((lv_color_t *)px_base)->full == ck.full ||
                       ((lv_color_t *)px_ver)->full == ck.full ||
                       ((lv_color_t *)px_hor)->full == ck.full) {
                        abuf[x] = 0x00;
                        continue;
                    }
                    else {
                        a_base = 0xff;
                        a_ver = 0xff;
                        a_hor = 0xff;
                    }
                }
                else {
                    a_base = 0xff;
                    a_ver = 0xff;
                    a_hor = 0xff;
                }

                if(a_ver != a_base) a_ver = ((a_ver * ys_fract) + (a_base * (0x100 - ys_fract))) >> 8;
                if(a_hor != a_base) a_hor = ((a_hor * xs_fract) + (a_base * (0x100 - xs_fract))) >> 8;
                abuf[x] = (a_ver + a_hor) >> 1;

                if(abuf[x] == 0x00) continue;

#if LV_COLOR_DEPTH == 1 || LV_COLOR_DEPTH == 8
                c_base.full = px_base[0];
                c_ver.full = px_ver[0];
                c_hor.full = px_hor[0];
#elif LV_COLOR_DEPTH == 16
                c_base.full = px_base[0] + (px_base[1] << 8);
                c_ver.full = px_ver[0] + (px_ver[1] << 8);
                c_hor.full = px_hor[0] + (px_hor[1] << 8);
#elif LV_COLOR_DEPTH == 32
                c_base.full = *((uint32_t *)px_base);
                c_ver.full = *((uint32_t *)px_ver);
                c_hor.full = *((uint32_t *)px_hor);
#endif
            }
            /*No alpha channel -> RGB*/
            else {
                c_base = *((const lv_color_t *) px_base);
                c_hor = *((const lv_color_t *) px_hor);
                c_ver = *((const lv_color_t *) px_ver);
                abuf[x] = 0xff;
            }

            if(c_base.full == c_ver.full && c_base.full == c_hor.full) {
                cbuf[x] = c_base;
            }
            else {
                c_ver = lv_color_mix(c_ver, c_base, ys_fract);
                c_hor = lv_color_mix(c_hor, c_base, xs_fract);
                cbuf[x] = lv_color_mix(c_hor, c_ver, LV_OPA_50);
            }
        }
        /*Partially out of the image*/
        else {
#if LV_COLOR_DEPTH == 1 || LV_COLOR_DEPTH == 8
            cbuf[x].full = src_tmp[0];
#elif LV_COLOR_DEPTH == 16
            cbuf[x].full = src_tmp[0] + (src_tmp[1] << 8);
#elif LV_COLOR_DEPTH == 32
            cbuf[x].full = *((uint32_t *)src_tmp);
#endif
            lv_opa_t a;
            switch(cf) {
                case LV_IMG_CF_TRUE_COLOR_ALPHA:
                    a = src_tmp[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    break;
                case LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED:
                    a = cbuf[x].full == ck.full ? 0x00 : 0xff;
                    break;
#if LV_COLOR_DEPTH == 16
                case LV_IMG_CF_RGB565A8:
                    a = *(src + src_stride * src_h * sizeof(lv_color_t) + (ys_int * src_stride) + xs_int);
                    break;
#endif
                default:
                    a = 0xff;
            }

            if((xs_int == 0 && x_next < 0) || (xs_int == src_w - 1 && x_next > 0))  {
                abuf[x] = (a * (0xFF - xs_fract)) >> 8;
            }
            else if((ys_int == 0 && y_next < 0) || (ys_int == src_h - 1 && y_next > 0))  {
                abuf[x] = (a * (0xFF - ys_fract)) >> 8;
            }
            else {
                abuf[x] = 0x00;
            }
        }
    }
}

#ifdef FAST_SCR_BUFFER
#if 0
#ifdef __XTENSA__
LV_IMG_FAST_MEM void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck)
#else
LV_IMG_FAST_MEM static void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf)
#endif
{
#ifdef __XTENSA__
    int32_t xs_ups_start = xs_ups;
    int32_t ys_ups_start = ys_ups;
    bool has_alpha;
    int32_t px_size;
#ifndef __XTENSA__
    lv_color_t ck = {0};
#endif
    switch(cf) {
        case LV_IMG_CF_TRUE_COLOR:
            has_alpha = false;
            px_size = sizeof(lv_color_t);
            break;
        case LV_IMG_CF_TRUE_COLOR_ALPHA:
            has_alpha = true;
            px_size = LV_IMG_PX_SIZE_ALPHA_BYTE;
            break;
        case LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED: {
                has_alpha = true;
                px_size = sizeof(lv_color_t);
#ifndef __XTENSA__
                lv_disp_t * d = _lv_refr_get_disp_refreshing();
                ck = d->driver->color_chroma_key;
#endif
                break;
            }
#if LV_COLOR_DEPTH == 16
        case LV_IMG_CF_RGB565A8:
            has_alpha = true;
            px_size = sizeof(lv_color_t);
            break;
#endif
        default:
            return;
    }

    lv_coord_t x;
    for(x = 0; x < x_end; x++) {
        xs_ups = xs_ups_start + ((xs_step * x) >> 8);
        ys_ups = ys_ups_start + ((ys_step * x) >> 8);

        int32_t xs_int = xs_ups >> 8;
        int32_t ys_int = ys_ups >> 8;

        /*Fully out of the image*/
        if(xs_int < 0 || xs_int >= src_w || ys_int < 0 || ys_int >= src_h) {
            abuf[x] = 0x00;
            continue;
        }

        /*Get the direction the hor and ver neighbor
         *`fract` will be in range of 0x00..0xFF and `next` (+/-1) indicates the direction*/
        int32_t xs_fract = xs_ups & 0xFF;
        int32_t ys_fract = ys_ups & 0xFF;

        int32_t x_next;
        int32_t y_next;
        if(xs_fract < 0x80) {
            x_next = -1;
            xs_fract = (0x7F - xs_fract) * 2;
        }
        else {
            x_next = 1;
            xs_fract = (xs_fract - 0x80) * 2;
        }
        if(ys_fract < 0x80) {
            y_next = -1;
            ys_fract = (0x7F - ys_fract) * 2;
        }
        else {
            y_next = 1;
            ys_fract = (ys_fract - 0x80) * 2;
        }

        const uint8_t * src_tmp = src;
        src_tmp += ((ys_int - src_offset) * src_stride * px_size) + xs_int * px_size;

        if(xs_int + x_next >= 0 &&
           xs_int + x_next <= src_w - 1 &&
           ys_int + y_next >= 0 &&
           ys_int + y_next <= src_h - 1) {

            const uint8_t * px_base = src_tmp;
            const uint8_t * px_hor = src_tmp + x_next * px_size;
            const uint8_t * px_ver = src_tmp + y_next * src_stride * px_size;
            lv_color_t c_base;
            lv_color_t c_ver;
            lv_color_t c_hor;

            if(has_alpha) {
                lv_opa_t a_base;
                lv_opa_t a_ver;
                lv_opa_t a_hor;
                if(cf == LV_IMG_CF_TRUE_COLOR_ALPHA) {
                    a_base = px_base[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    a_ver = px_ver[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    a_hor = px_hor[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                }
#if LV_COLOR_DEPTH == 16
                else if(cf == LV_IMG_CF_RGB565A8) {
                    const lv_opa_t * a_tmp = src + src_stride * src_h * sizeof(lv_color_t);
                    a_base = *(a_tmp + (ys_int * src_stride) + xs_int);
                    a_hor = *(a_tmp + (ys_int * src_stride) + xs_int + x_next);
                    a_ver = *(a_tmp + ((ys_int + y_next) * src_stride) + xs_int);
                }
#endif
                else if(cf == LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED) {
                    if(((lv_color_t *)px_base)->full == ck.full ||
                       ((lv_color_t *)px_ver)->full == ck.full ||
                       ((lv_color_t *)px_hor)->full == ck.full) {
                        abuf[x] = 0x00;
                        continue;
                    }
                    else {
                        a_base = 0xff;
                        a_ver = 0xff;
                        a_hor = 0xff;
                    }
                }
                else {
                    a_base = 0xff;
                    a_ver = 0xff;
                    a_hor = 0xff;
                }

                if(a_ver != a_base) a_ver = ((a_ver * ys_fract) + (a_base * (0x100 - ys_fract))) >> 8;
                if(a_hor != a_base) a_hor = ((a_hor * xs_fract) + (a_base * (0x100 - xs_fract))) >> 8;
                abuf[x] = (a_ver + a_hor) >> 1;

                if(abuf[x] == 0x00) continue;

#if LV_COLOR_DEPTH == 8
                c_base.full = px_base[0];
                c_ver.full = px_ver[0];
                c_hor.full = px_hor[0];
#elif LV_COLOR_DEPTH == 16
                c_base.full = px_base[0] + (px_base[1] << 8);
                c_ver.full = px_ver[0] + (px_ver[1] << 8);
                c_hor.full = px_hor[0] + (px_hor[1] << 8);
#elif LV_COLOR_DEPTH == 32
                c_base.full = *((uint32_t *)px_base);
                c_ver.full = *((uint32_t *)px_ver);
                c_hor.full = *((uint32_t *)px_hor);
#endif
            }
            /*No alpha channel -> RGB*/
            else {
                c_base = *((const lv_color_t *) px_base);
                c_hor = *((const lv_color_t *) px_hor);
                c_ver = *((const lv_color_t *) px_ver);
                abuf[x] = 0xff;
            }

            if(c_base.full == c_ver.full && c_base.full == c_hor.full) {
                cbuf[x] = c_base;
            }
            else {
                c_ver = lv_color_mix(c_ver, c_base, ys_fract);
                c_hor = lv_color_mix(c_hor, c_base, xs_fract);
                cbuf[x] = lv_color_mix(c_hor, c_ver, LV_OPA_50);
            }
        }
        /*Partially out of the image*/
        else {
#if LV_COLOR_DEPTH == 8
            cbuf[x].full = src_tmp[0];
#elif LV_COLOR_DEPTH == 16
            cbuf[x].full = src_tmp[0] + (src_tmp[1] << 8);
#elif LV_COLOR_DEPTH == 32
            cbuf[x].full = *((uint32_t *)src_tmp);
#endif
            lv_opa_t a;
            switch(cf) {
                case LV_IMG_CF_TRUE_COLOR_ALPHA:
                    a = src_tmp[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    break;
                case LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED:
                    a = cbuf[x].full == ck.full ? 0x00 : 0xff;
                    break;
#if LV_COLOR_DEPTH == 16
                case LV_IMG_CF_RGB565A8:
                    a = *(src + src_stride * src_h * sizeof(lv_color_t) + (ys_int * src_stride) + xs_int);
                    break;
#endif
                default:
                    a = 0xff;
            }

            if((xs_int == 0 && x_next < 0) || (xs_int == src_w - 1 && x_next > 0))  {
                abuf[x] = (a * (0xFF - xs_fract)) >> 8;
            }
            else if((ys_int == 0 && y_next < 0) || (ys_int == src_h - 1 && y_next > 0))  {
                abuf[x] = (a * (0xFF - ys_fract)) >> 8;
            }
            else {
                abuf[x] = 0x00;
            }
        }
    }
#else
    struct rpmsg_sync_msg_lvgl_argb_and_rgb_aa_t sync_msg;
    int result;
    uint32_t ret;

    lv_disp_t *d = _lv_refr_get_disp_refreshing();
    lv_color_t ck = d->driver->color_chroma_key;

    sync_msg.src        = src;//(void *)0x781e0000;
    sync_msg.src_offset = src_offset;
    sync_msg.src_w      = src_w;
    sync_msg.src_h      = src_h;
    sync_msg.src_stride = src_stride;
    sync_msg.xs_ups     = xs_ups;
    sync_msg.ys_ups     = ys_ups;
    sync_msg.xs_step    = xs_step;
    sync_msg.ys_step    = ys_step;
    sync_msg.x_end      = x_end;
    sync_msg.cbuf       = cbuf;
    sync_msg.abuf       = abuf;
    sync_msg.cf         = cf;
    sync_msg.ck         = ck.full;

    fputc('<', &__stdout);
    ret = rpmsg_sync_invoke(rpmsg_get_remote_instance(), RPMSG_SYNC_FUNC_LVGL_ARGB_AND_RGB_AA, (void *)&sync_msg, (uint32_t *)&result);
    fputc('>', &__stdout);
#endif
}
#else
#ifdef __XTENSA__
LV_IMG_FAST_MEM void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf, lv_color_t ck)
#else
LV_IMG_FAST_MEM static void argb_and_rgb_aa_(const uint8_t * src, int32_t src_offset, lv_coord_t src_w, lv_coord_t src_h, lv_coord_t src_stride,
                            int32_t xs_ups, int32_t ys_ups, int32_t xs_step, int32_t ys_step,
                            int32_t x_end, lv_color_t * cbuf, uint8_t * abuf, lv_img_cf_t cf)
#endif
{
#ifdef __XTENSA__
    int32_t xs_ups_start = xs_ups;
    int32_t ys_ups_start = ys_ups;
    bool has_alpha;
    int32_t px_size;
#ifndef __XTENSA__
    lv_color_t ck = {0};
#endif

    has_alpha = false;
    px_size = sizeof(lv_color_t);

    ys_ups = ys_ups_start + ((ys_step * 0) >> 8);
    int32_t ys_int = ys_ups >> 8;
    if (ys_int < 0 || ys_int >= src_h) {
        memset(abuf, 0, x_end);
        return;
    }
    int32_t ys_fract = ys_ups & 0xFF;
    int32_t y_next;
    if(ys_fract < 0x80) {
        y_next = -1;
        ys_fract = (0x7F - ys_fract) * 2;
    }
    else {
        y_next = 1;
        ys_fract = (ys_fract - 0x80) * 2;
    }
    uint32_t hor_offset = ((ys_int - src_offset) * src_stride * px_size);
    bool y_in_range = ys_int + y_next >= 0 &&
                        ys_int + y_next <= src_h - 1;

    lv_coord_t x;
    for(x = 0; x < x_end; x++) {
        xs_ups = xs_ups_start + ((xs_step * x) >> 8);

        int32_t xs_int = xs_ups >> 8;

        /*Get the direction the hor and ver neighbor
         *`fract` will be in range of 0x00..0xFF and `next` (+/-1) indicates the direction*/
        int32_t xs_fract = xs_ups & 0xFF;

        int32_t x_next;
        if(xs_fract < 0x80) {
            x_next = -1;
            xs_fract = (0x7F - xs_fract);
        }
        else {
            x_next = 1;
            xs_fract = (xs_fract - 0x80) * 2;
        }

        const uint8_t * src_tmp = src;
        src_tmp += hor_offset + xs_int * px_size;

        if(xs_int + x_next >= 0 &&
           xs_int + x_next <= src_w - 1 &&
           y_in_range) {

            const uint8_t * px_base = src_tmp;
            const uint8_t * px_hor = src_tmp + x_next * px_size;
            const uint8_t * px_ver = src_tmp + y_next * src_stride * px_size;
            lv_color_t c_base;
            lv_color_t c_ver;
            lv_color_t c_hor;

            {
                c_base = *((const lv_color_t *) px_base);
                c_hor = *((const lv_color_t *) px_hor);
                c_ver = *((const lv_color_t *) px_ver);
                abuf[x] = 0xff;
            }

            if(c_base.full == c_ver.full && c_base.full == c_hor.full) {
                cbuf[x] = c_base;
            }
            else {
//                c_ver = lv_color_mix(c_ver, c_base, ys_fract);
//                c_hor = lv_color_mix(c_hor, c_base, xs_fract);
//                cbuf[x] = lv_color_mix(c_hor, c_ver, LV_OPA_50);

                uint32_t u32_1, u32_2, u32_3;
                uint8_t mix_1, mix_2;
                u32_1 = (uint32_t)((uint32_t)c_ver.full | ((uint32_t)c_ver.full << 16)) & 0x7E0F81F;
                u32_2 = (uint32_t)((uint32_t)c_hor.full | ((uint32_t)c_hor.full << 16)) & 0x7E0F81F;
                u32_3 = (uint32_t)((uint32_t)c_base.full | ((uint32_t)c_base.full << 16)) & 0x7E0F81F;

                mix_1 = (ys_fract + 4) >> 3;
                mix_2 = (xs_fract + 4) >> 3;
                u32_2 = (((u32_2-u32_3) * mix_2) >> 5) + u32_3;
                u32_2 &= 0x7E0F81F;
                u32_1 = (((u32_1-u32_3) * mix_1) >> 5) + u32_3;
                u32_1 &= 0x7E0F81F;
                u32_3 = ((u32_2 + u32_1) >> 1) & 0x7E0F81F;

                cbuf[x].full = (uint16_t)((u32_3 >> 16) | u32_3);
            }
        }
        /*Partially out of the image*/
        else {
#if LV_COLOR_DEPTH == 8
            cbuf[x].full = src_tmp[0];
#elif LV_COLOR_DEPTH == 16
            cbuf[x].full = src_tmp[0] + (src_tmp[1] << 8);
#elif LV_COLOR_DEPTH == 32
            cbuf[x].full = *((uint32_t *)src_tmp);
#endif
            lv_opa_t a;
            switch(cf) {
                case LV_IMG_CF_TRUE_COLOR_ALPHA:
                    a = src_tmp[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
                    break;
                case LV_IMG_CF_TRUE_COLOR_CHROMA_KEYED:
                    a = cbuf[x].full == ck.full ? 0x00 : 0xff;
                    break;
#if LV_COLOR_DEPTH == 16
                case LV_IMG_CF_RGB565A8:
                    a = *(src + src_stride * src_h * sizeof(lv_color_t) + ((ys_int - src_offset) * src_stride) + xs_int);
                    break;
#endif
                default:
                    a = 0xff;
            }

            if((xs_int == 0 && x_next < 0) || (xs_int == src_w - 1 && x_next > 0))  {
                abuf[x] = (a * (0xFF - xs_fract)) >> 8;
            }
            else if((ys_int == 0 && y_next < 0) || (ys_int == src_h - 1 && y_next > 0))  {
                abuf[x] = (a * (0xFF - ys_fract)) >> 8;
            }
            else {
                abuf[x] = 0x00;
            }
        }
    }
#else
    struct rpmsg_sync_msg_lvgl_argb_and_rgb_aa_t sync_msg;
    int result;
    uint32_t ret;
    
    lv_disp_t *d = _lv_refr_get_disp_refreshing();
    lv_color_t ck = d->driver->color_chroma_key;
    
    sync_msg.src        = src;//(void *)0x781e0000;
    sync_msg.src_offset = src_offset;
    sync_msg.src_w      = src_w;
    sync_msg.src_h      = src_h;
    sync_msg.src_stride = src_stride;
    sync_msg.xs_ups     = xs_ups;
    sync_msg.ys_ups     = ys_ups;
    sync_msg.xs_step    = xs_step;
    sync_msg.ys_step    = ys_step;
    sync_msg.x_end      = x_end;
    sync_msg.cbuf       = cbuf;
    sync_msg.abuf       = abuf;
    sync_msg.cf         = cf;
    sync_msg.ck         = ck.full;

    fputc('<', &__stdout);
    ret = rpmsg_sync_invoke(rpmsg_get_remote_instance(), RPMSG_SYNC_FUNC_LVGL_ARGB_AND_RGB_AA, (void *)&sync_msg, (uint32_t *)&result);
    fputc('>', &__stdout);
#endif
}
#endif
#endif

LV_IMG_FAST_MEM static void transform_point_upscaled(point_transform_dsc_t * t, int32_t xin, int32_t yin, int32_t * xout,
                                     int32_t * yout)
{
    if(t->angle == 0 && t->zoom == LV_IMG_ZOOM_NONE) {
        *xout = xin * 256;
        *yout = yin * 256;
        return;
    }

    xin -= t->pivot.x;
    yin -= t->pivot.y;

    if(t->angle == 0) {
        *xout = ((int32_t)(xin * t->zoom)) + (t->pivot_x_256);
        *yout = ((int32_t)(yin * t->zoom)) + (t->pivot_y_256);
    }
    else if(t->zoom == LV_IMG_ZOOM_NONE) {
        *xout = ((t->cosma * xin - t->sinma * yin) >> 2) + (t->pivot_x_256);
        *yout = ((t->sinma * xin + t->cosma * yin) >> 2) + (t->pivot_y_256);
    }
    else {
        *xout = (((t->cosma * xin - t->sinma * yin) * t->zoom) >> 10) + (t->pivot_x_256);
        *yout = (((t->sinma * xin + t->cosma * yin) * t->zoom) >> 10) + (t->pivot_y_256);
    }
}

#endif

