/**
 * @file lv_draw_sw_blend.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_draw_sw.h"
#include "../../misc/lv_math.h"
#include "../../hal/lv_hal_disp.h"
#include "../../core/lv_refr.h"

#include "fr509x.h"

/*********************
 *      DEFINES
 *********************/
#define BLEND_HW_ENABLE                 (0)
#define BLEND_FIFO_DEPTH                (32)
#define BLEND_DMA_ENABLE                (0)
#define BLEND_DMA_SCATTER_GATHER_ENABLE (0)

/**********************
 *      TYPEDEFS
 **********************/
#if BLEND_HW_ENABLE
enum blend_mode_t {
    /* (1-alpha) * bg + alpha * fg */
    BLEND_MODE_0,
    /* (1-alpha) * bg + alpha * (bg + fg) */
    BLEND_MODE_1,
    /* (1-alpha) * bg + alpha * (bg - fg) */
    BLEND_MODE_2,
    /* (1-alpha) * bg + alpha * ((bg * fg)>>8) */
    BLEND_MODE_3,
};
#endif

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void fill_set_px(lv_color_t * dest_buf, const lv_area_t * blend_area, lv_coord_t dest_stride,
                        lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stide);

LV_ATTRIBUTE_FAST_MEM static void fill_normal(lv_color_t * dest_buf, const lv_area_t * dest_area,
                                              lv_coord_t dest_stride, lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride);


#if LV_COLOR_SCREEN_TRANSP
LV_ATTRIBUTE_FAST_MEM static void fill_argb(lv_color_t * dest_buf, const lv_area_t * dest_area,
                                            lv_coord_t dest_stride, lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride);
#endif /*LV_COLOR_SCREEN_TRANSP*/

#if LV_DRAW_COMPLEX
static void fill_blended(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride, lv_color_t color,
                         lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride, lv_blend_mode_t blend_mode);
#endif  /*LV_DRAW_COMPLEX*/

static void map_set_px(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                       const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride);

LV_ATTRIBUTE_FAST_MEM static void map_normal(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                                             const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride);

#if LV_COLOR_SCREEN_TRANSP
LV_ATTRIBUTE_FAST_MEM static void map_argb(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                                           const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa,
                                           const lv_opa_t * mask, lv_coord_t mask_stride, lv_blend_mode_t blend_mode);

#endif /*LV_COLOR_SCREEN_TRANSP*/

#if LV_DRAW_COMPLEX
static void map_blended(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                        const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa,
                        const lv_opa_t * mask, lv_coord_t mask_stride, lv_blend_mode_t blend_mode);

static inline lv_color_t color_blend_true_color_additive(lv_color_t fg, lv_color_t bg, lv_opa_t opa);
static inline lv_color_t color_blend_true_color_subtractive(lv_color_t fg, lv_color_t bg, lv_opa_t opa);
static inline lv_color_t color_blend_true_color_multiply(lv_color_t fg, lv_color_t bg, lv_opa_t opa);
#endif /*LV_DRAW_COMPLEX*/

#if BLEND_HW_ENABLE
static void blend_single_init(uint8_t blend_mode, uint8_t mask_en, lv_opa_t opa);
#endif

/**********************
 *  STATIC VARIABLES
 **********************/
#if BLEND_DMA_ENABLE
static DMA_HandleTypeDef dma_blend_orgb_handle;
static DMA_HandleTypeDef dma_blend_rgb0_handle;
static DMA_HandleTypeDef dma_blend_rgb1_handle;
static DMA_HandleTypeDef dma_blend_mask_handle;
#endif    
                        
/**********************
 *      MACROS
 **********************/
#define FILL_NORMAL_MASK_PX(color)                                                          \
    if(*mask == LV_OPA_COVER) *dest_buf = color;                                 \
    else *dest_buf = lv_color_mix(color, *dest_buf, *mask);            \
    mask++;                                                         \
    dest_buf++;

#define MAP_NORMAL_MASK_PX(x)                                                          \
    if(*mask_tmp_x) {          \
        if(*mask_tmp_x == LV_OPA_COVER) dest_buf[x] = src_buf[x];                                 \
        else dest_buf[x] = lv_color_mix(src_buf[x], dest_buf[x], *mask_tmp_x);            \
    }                                                                                               \
    mask_tmp_x++;

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_draw_sw_blend(lv_draw_ctx_t * draw_ctx, const lv_draw_sw_blend_dsc_t * dsc)
{
    /*Do not draw transparent things*/
    if(dsc->opa <= LV_OPA_MIN) return;

    lv_area_t blend_area;
    if(!_lv_area_intersect(&blend_area, dsc->blend_area, draw_ctx->clip_area)) return;

#ifdef __XTENSA__
    lv_draw_sw_blend_basic(draw_ctx, dsc);
#else
    if(draw_ctx->wait_for_finish) draw_ctx->wait_for_finish(draw_ctx);

    ((lv_draw_sw_ctx_t *)draw_ctx)->blend(draw_ctx, dsc);
#endif
}

LV_ATTRIBUTE_FAST_MEM void lv_draw_sw_blend_basic(lv_draw_ctx_t * draw_ctx, const lv_draw_sw_blend_dsc_t * dsc)
{
    const lv_opa_t * mask;
    if(dsc->mask_buf == NULL) mask = NULL;
    if(dsc->mask_buf && dsc->mask_res == LV_DRAW_MASK_RES_TRANSP) return;
    else if(dsc->mask_res == LV_DRAW_MASK_RES_FULL_COVER) mask = NULL;
    else mask = dsc->mask_buf;

    lv_coord_t dest_stride = lv_area_get_width(draw_ctx->buf_area);

    lv_area_t blend_area;
    if(!_lv_area_intersect(&blend_area, dsc->blend_area, draw_ctx->clip_area)) return;

#ifdef __XTENSA__
    lv_color_t * dest_buf = draw_ctx->buf;
    dest_buf += dest_stride * (blend_area.y1 - draw_ctx->buf_area->y1) + (blend_area.x1 - draw_ctx->buf_area->x1);
#else
    lv_disp_t * disp = _lv_refr_get_disp_refreshing();
    lv_color_t * dest_buf = draw_ctx->buf;
    if(disp->driver->set_px_cb == NULL) {
        if(disp->driver->screen_transp == 0) {
            dest_buf += dest_stride * (blend_area.y1 - draw_ctx->buf_area->y1) + (blend_area.x1 - draw_ctx->buf_area->x1);
        }
        else {
            /*With LV_COLOR_DEPTH 16 it means ARGB8565 (3 bytes format)*/
            uint8_t * dest_buf8 = (uint8_t *) dest_buf;
            dest_buf8 += dest_stride * (blend_area.y1 - draw_ctx->buf_area->y1) * LV_IMG_PX_SIZE_ALPHA_BYTE;
            dest_buf8 += (blend_area.x1 - draw_ctx->buf_area->x1) * LV_IMG_PX_SIZE_ALPHA_BYTE;
            dest_buf = (lv_color_t *)dest_buf8;
        }
    }
#endif


    const lv_color_t * src_buf = dsc->src_buf;
    lv_coord_t src_stride;
    if(src_buf) {
        src_stride = lv_area_get_width(dsc->blend_area);
        src_buf += src_stride * (blend_area.y1 - dsc->blend_area->y1) + (blend_area.x1 - dsc->blend_area->x1);
    }
    else {
        src_stride = 0;
    }

    lv_coord_t mask_stride;
    if(mask) {
        mask_stride = lv_area_get_width(dsc->mask_area);
        mask += mask_stride * (blend_area.y1 - dsc->mask_area->y1) + (blend_area.x1 - dsc->mask_area->x1);
    }
    else {
        mask_stride = 0;
    }

    lv_area_move(&blend_area, -draw_ctx->buf_area->x1, -draw_ctx->buf_area->y1);


#ifdef __XTENSA__
    if(0) {
    }
#else
    if(disp->driver->set_px_cb) {
        if(dsc->src_buf == NULL) {
            fill_set_px(dest_buf, &blend_area, dest_stride, dsc->color, dsc->opa, mask, mask_stride);
        }
        else {
            map_set_px(dest_buf, &blend_area, dest_stride, src_buf, src_stride, dsc->opa, mask, mask_stride);
        }
    }
#endif
#if LV_COLOR_SCREEN_TRANSP
    else if(disp->driver->screen_transp) {
        if(dsc->src_buf == NULL) {
            fill_argb(dest_buf, &blend_area, dest_stride, dsc->color, dsc->opa, mask, mask_stride);
        }
        else {
            map_argb(dest_buf, &blend_area, dest_stride, src_buf, src_stride, dsc->opa, mask, mask_stride, dsc->blend_mode);
        }
    }
#endif
    else if(dsc->blend_mode == LV_BLEND_MODE_NORMAL) {
        if(dsc->src_buf == NULL) {
            fill_normal(dest_buf, &blend_area, dest_stride, dsc->color, dsc->opa, mask, mask_stride);
        }
        else {
            map_normal(dest_buf, &blend_area, dest_stride, src_buf, src_stride, dsc->opa, mask, mask_stride);
        }
    }
    else {
#if LV_DRAW_COMPLEX
        if(dsc->src_buf == NULL) {
            fill_blended(dest_buf, &blend_area, dest_stride, dsc->color, dsc->opa, mask, mask_stride, dsc->blend_mode);
        }
        else {
            map_blended(dest_buf, &blend_area, dest_stride, src_buf, src_stride, dsc->opa, mask, mask_stride, dsc->blend_mode);
        }
#endif
    }
}


/**********************
 *   STATIC FUNCTIONS
 **********************/

static void fill_set_px(lv_color_t * dest_buf, const lv_area_t * blend_area, lv_coord_t dest_stride,
                        lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stide)
{
    lv_disp_t * disp = _lv_refr_get_disp_refreshing();

    int32_t x;
    int32_t y;

    if(mask == NULL) {
        for(y = blend_area->y1; y <= blend_area->y2; y++) {
            for(x = blend_area->x1; x <= blend_area->x2; x++) {
                disp->driver->set_px_cb(disp->driver, (void *)dest_buf, dest_stride, x, y, color, opa);
            }
        }
    }
    else {
        int32_t w = lv_area_get_width(blend_area);
        int32_t h = lv_area_get_height(blend_area);

        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                if(mask[x]) {


                    disp->driver->set_px_cb(disp->driver, (void *)dest_buf, dest_stride, blend_area->x1 + x, blend_area->y1 + y, color,
                                            (uint32_t)((uint32_t)opa * mask[x]) >> 8);
                }
            }
            mask += mask_stide;
        }
    }
}

#define BLEND_WAIT_DMA_DONE()           while ((BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 0) \
                                            || (0))

LV_ATTRIBUTE_FAST_MEM static void fill_normal(lv_color_t * dest_buf, const lv_area_t * dest_area,
                                              lv_coord_t dest_stride, lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride)
{
    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;

#if BLEND_HW_ENABLE
    /*No mask*/
    if(mask == NULL) {
        if(opa >= LV_OPA_MAX) {
#if 0//BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
            blend_single_init(0, 0, 0);
            __DMA_DATA_FLOW_CONTROL_SET(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, DMA_M2M_DMAC);
            __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
            __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
            dma_start(&dma_blend_orgb_handle, (uint32_t)&color.full, (uint32_t)&dest_buf[0], w * h);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            __DMA_DATA_FLOW_CONTROL_SET(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, DMA_P2M_DMAC);
#else
            for(y = 0; y < h; y++) {
                lv_color_fill(dest_buf, color, w);
                dest_buf += dest_stride;
            }
#endif
        }
        /*Has opacity*/
        else {
            blend_single_init(BLEND_MODE_0, 0, opa);
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
            __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
            __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
            __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
            __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
#else
            for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
                dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
                dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
                dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
                
                while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
                dma_clear_tfr_Status(&dma_blend_orgb_handle);
                dest_buf += dest_stride;
#else
                x = w;
                while ( x >= BLEND_FIFO_DEPTH ) {
                    for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                        BLEND_AHB0->RGB0_DATA = color.full;
                        BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    }
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                    for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                        dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                    }
                    dest_buf += BLEND_FIFO_DEPTH;
                    x -= BLEND_FIFO_DEPTH;
                }
                if (x) {
                    for ( uint32_t i=0; i< x; i++) {
                        BLEND_AHB0->RGB0_DATA = color.full;
                        BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    }
                    for ( uint32_t i=0; i< x; i++) {
                        while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                        dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                    }
                    dest_buf += x;
                    x -= x;
                }
                dest_buf += (dest_stride - w);
#endif
            }
#endif  //BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
        }
    }
    /*Masked*/
    else {
        if(opa >= LV_OPA_MAX) {
            blend_single_init(BLEND_MODE_0, 1, 255);
        }
        else {
            blend_single_init(BLEND_MODE_0, 1, opa);
        }
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
            __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
            __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
            __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
            __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
            __DMA_GATHER_INTERVAL(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, mask_stride-w);
            __DMA_GATHER_COUNT(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, w);
            dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w * h);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
#else
        for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
            dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            dest_buf += dest_stride;
            mask += mask_stride;
#else
            x = w;
            while ( x >= BLEND_FIFO_DEPTH ) {
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    BLEND_AHB0->RGB0_DATA = color.full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += BLEND_FIFO_DEPTH;
                dest_buf += BLEND_FIFO_DEPTH;
                x -= BLEND_FIFO_DEPTH;
            }
            if (x) {
                for ( uint32_t i=0; i< x; i++) {
                    BLEND_AHB0->RGB0_DATA = color.full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                for ( uint32_t i=0; i< x; i++) {
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += x;
                dest_buf += x;
                x -= x;
            }
            mask += (mask_stride - w);
            dest_buf += (dest_stride - w);
#endif
        }
#endif
    }
#else
    /*No mask*/
    if(mask == NULL) {
        if(opa >= LV_OPA_MAX) {
            for(y = 0; y < h; y++) {
                lv_color_fill(dest_buf, color, w);
                dest_buf += dest_stride;
            }
        }
        /*Has opacity*/
        else {
            lv_color_t last_dest_color = lv_color_black();
            lv_color_t last_res_color = lv_color_mix(color, last_dest_color, opa);

#if LV_COLOR_MIX_ROUND_OFS == 0 && LV_COLOR_DEPTH == 16
            /*lv_color_mix work with an optimized algorithm with 16 bit color depth.
             *However, it introduces some rounded error on opa.
             *Introduce the same error here too to make lv_color_premult produces the same result */
            opa = (uint32_t)((uint32_t)opa + 4) >> 3;
            opa = opa << 3;
#endif

            uint16_t color_premult[3];
            lv_color_premult(color, opa, color_premult);
            lv_opa_t opa_inv = 255 - opa;

            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    if(last_dest_color.full != dest_buf[x].full) {
                        last_dest_color = dest_buf[x];
                        last_res_color = lv_color_mix_premult(color_premult, dest_buf[x], opa_inv);
                    }
                    dest_buf[x] = last_res_color;
                }
                dest_buf += dest_stride;
            }
        }
    }
    /*Masked*/
    else {
#if LV_COLOR_DEPTH == 16
        uint32_t c32 = color.full + ((uint32_t)color.full << 16);
#endif
        /*Only the mask matters*/
        if(opa >= LV_OPA_MAX) {
            int32_t x_end4 = w - 4;
            for(y = 0; y < h; y++) {
                for(x = 0; x < w && ((lv_uintptr_t)(mask) & 0x3); x++) {
                    FILL_NORMAL_MASK_PX(color)
                }

                for(; x <= x_end4; x += 4) {
                    uint32_t mask32 = *((uint32_t *)mask);
                    if(mask32 == 0xFFFFFFFF) {
#if LV_COLOR_DEPTH == 16
                        if((lv_uintptr_t)dest_buf & 0x3) {
                            *(dest_buf + 0) = color;
                            uint32_t * d = (uint32_t *)(dest_buf + 1);
                            *d = c32;
                            *(dest_buf + 3) = color;
                        }
                        else {
                            uint32_t * d = (uint32_t *)dest_buf;
                            *d = c32;
                            *(d + 1) = c32;
                        }
#else
                        dest_buf[0] = color;
                        dest_buf[1] = color;
                        dest_buf[2] = color;
                        dest_buf[3] = color;
#endif
                        dest_buf += 4;
                        mask += 4;
                    }
                    else if(mask32) {
                        FILL_NORMAL_MASK_PX(color)
                        FILL_NORMAL_MASK_PX(color)
                        FILL_NORMAL_MASK_PX(color)
                        FILL_NORMAL_MASK_PX(color)
                    }
                    else {
                        mask += 4;
                        dest_buf += 4;
                    }
                }

                for(; x < w ; x++) {
                    FILL_NORMAL_MASK_PX(color)
                }
                dest_buf += (dest_stride - w);
                mask += (mask_stride - w);
            }
        }
        /*With opacity*/
        else {
            /*Buffer the result color to avoid recalculating the same color*/
            lv_color_t last_dest_color;
            lv_color_t last_res_color;
            lv_opa_t last_mask = LV_OPA_TRANSP;
            last_dest_color.full = dest_buf[0].full;
            last_res_color.full = dest_buf[0].full;
            lv_opa_t opa_tmp = LV_OPA_TRANSP;

            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    if(*mask) {
                        if(*mask != last_mask) opa_tmp = *mask == LV_OPA_COVER ? opa :
                                                             (uint32_t)((uint32_t)(*mask) * opa) >> 8;
                        if(*mask != last_mask || last_dest_color.full != dest_buf[x].full) {
                            if(opa_tmp == LV_OPA_COVER) last_res_color = color;
                            else last_res_color = lv_color_mix(color, dest_buf[x], opa_tmp);
                            last_mask = *mask;
                            last_dest_color.full = dest_buf[x].full;
                        }
                        dest_buf[x] = last_res_color;
                    }
                    mask++;
                }
                dest_buf += dest_stride;
                mask += (mask_stride - w);
            }
        }
    }
#endif
}

#if LV_COLOR_SCREEN_TRANSP
static inline void set_px_argb(uint8_t * buf, lv_color_t color, lv_opa_t opa)
{
    lv_color_t bg_color;
    lv_color_t res_color;
    lv_opa_t bg_opa = buf[LV_IMG_PX_SIZE_ALPHA_BYTE - 1];
#if LV_COLOR_DEPTH == 8
    bg_color.full = buf[0];
    lv_color_mix_with_alpha(bg_color, bg_opa, color, opa, &res_color, &buf[1]);
    if(buf[1] <= LV_OPA_MIN) return;
    buf[0] = res_color.full;
#elif LV_COLOR_DEPTH == 16
    bg_color.full = buf[0] + (buf[1] << 8);
    lv_color_mix_with_alpha(bg_color, bg_opa, color, opa, &res_color, &buf[2]);
    if(buf[2] <= LV_OPA_MIN) return;
    buf[0] = res_color.full & 0xff;
    buf[1] = res_color.full >> 8;
#elif LV_COLOR_DEPTH == 32
    bg_color = *((lv_color_t *)buf);
    lv_color_mix_with_alpha(bg_color, bg_opa, color, opa, &res_color, &buf[3]);
    if(buf[3] <= LV_OPA_MIN) return;
    buf[0] = res_color.ch.blue;
    buf[1] = res_color.ch.green;
    buf[2] = res_color.ch.red;
#endif
}

static inline void set_px_argb_blend(uint8_t * buf, lv_color_t color, lv_opa_t opa, lv_color_t (*blend_fp)(lv_color_t,
                                                                                                           lv_color_t, lv_opa_t))
{
    static lv_color_t last_dest_color;
    static lv_color_t last_src_color;
    static lv_color_t last_res_color;
    static uint32_t last_opa = 0xffff; /*Set to an invalid value for first*/

    lv_color_t bg_color;

    /*Get the BG color*/
#if LV_COLOR_DEPTH == 8
    if(buf[1] <= LV_OPA_MIN) return;
    bg_color.full = buf[0];
#elif LV_COLOR_DEPTH == 16
    if(buf[2] <= LV_OPA_MIN) return;
    bg_color.full = buf[0] + (buf[1] << 8);
#elif LV_COLOR_DEPTH == 32
    if(buf[3] <= LV_OPA_MIN) return;
    bg_color = *((lv_color_t *)buf);
#endif

    /*Get the result color*/
    if(last_dest_color.full != bg_color.full || last_src_color.full != color.full || last_opa != opa) {
        last_dest_color = bg_color;
        last_src_color = color;
        last_opa = opa;
        last_res_color = blend_fp(last_src_color, last_dest_color, last_opa);
    }

    /*Set the result color*/
#if LV_COLOR_DEPTH == 8
    buf[0] = res_color.full;
#elif LV_COLOR_DEPTH == 16
    buf[0] = last_res_color.full & 0xff;
    buf[1] = last_res_color.full >> 8;
#elif LV_COLOR_DEPTH == 32
    buf[0] = last_res_color.ch.blue;
    buf[1] = last_res_color.ch.green;
    buf[2] = last_res_color.ch.red;
#endif

}

LV_ATTRIBUTE_FAST_MEM static void fill_argb(lv_color_t * dest_buf, const lv_area_t * dest_area,
                                            lv_coord_t dest_stride, lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride)
{
    uint8_t * dest_buf8 = (uint8_t *) dest_buf;
    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;

    uint8_t ctmp[LV_IMG_PX_SIZE_ALPHA_BYTE];
    lv_memcpy(ctmp, &color, sizeof(lv_color_t));
    ctmp[LV_IMG_PX_SIZE_ALPHA_BYTE - 1] = opa;

    /*No mask*/
    if(mask == NULL) {
        if(opa >= LV_OPA_MAX) {
            for(x = 0; x < w; x++) {
                lv_memcpy(dest_buf8, ctmp, LV_IMG_PX_SIZE_ALPHA_BYTE);
                dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
            }

            dest_buf8 += (dest_stride - w) * LV_IMG_PX_SIZE_ALPHA_BYTE;

            for(y = 1; y < h; y++) {
                lv_memcpy(dest_buf8, (uint8_t *) dest_buf, w * LV_IMG_PX_SIZE_ALPHA_BYTE);
                dest_buf8 += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
            }
        }
        /*Has opacity*/
        else {
            uint8_t * dest_buf8_row = dest_buf8;
            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    set_px_argb(dest_buf8, color, opa);
                    dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                }
                dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                dest_buf8 = dest_buf8_row;
            }
        }
    }
    /*Masked*/
    else {
        /*Only the mask matters*/
        if(opa >= LV_OPA_MAX) {
            uint8_t * dest_buf8_row = dest_buf8;
            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    set_px_argb(dest_buf8, color,  *mask);
                    mask++;
                    dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                }
                dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                dest_buf8 = dest_buf8_row;
            }
        }
        /*With opacity*/
        else {
            /*Buffer the result color to avoid recalculating the same color*/
            lv_opa_t last_mask = LV_OPA_TRANSP;
            lv_opa_t opa_tmp = LV_OPA_TRANSP;

            uint8_t * dest_buf8_row = dest_buf8;
            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    if(*mask) {
                        if(*mask != last_mask) opa_tmp = *mask == LV_OPA_COVER ? opa :
                                                             (uint32_t)((uint32_t)(*mask) * opa) >> 8;

                        set_px_argb(dest_buf8, color,  opa_tmp);
                    }
                    dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    mask++;
                }
                dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                dest_buf8 = dest_buf8_row;
                mask += (mask_stride - w);
            }
        }
    }
}
#endif

#if LV_DRAW_COMPLEX
static void fill_blended(lv_color_t * dest_buf, const lv_area_t * dest_area,
                         lv_coord_t dest_stride, lv_color_t color, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride,
                         lv_blend_mode_t blend_mode)
{

    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;
#if BLEND_HW_ENABLE
    uint8_t mode;
    switch(blend_mode) {
        case LV_BLEND_MODE_NORMAL:
            mode = BLEND_MODE_0;
            break;
        case LV_BLEND_MODE_ADDITIVE:
            mode = BLEND_MODE_1;
            break;
        case LV_BLEND_MODE_SUBTRACTIVE:
            mode = BLEND_MODE_2;
            break;
        case LV_BLEND_MODE_MULTIPLY:
            mode = BLEND_MODE_3;
            break;
        default:
            LV_LOG_WARN("fill_blended: unsupported blend mode");
            return;
    }

    /*No mask*/
    if(mask == NULL) {
        blend_single_init(mode, 0, opa);
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
        __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
        dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
        dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
        dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
        
        while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
        dma_clear_tfr_Status(&dma_blend_orgb_handle);
#else
        for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            dest_buf += dest_stride;
#else
            x = w;
            while ( x >= BLEND_FIFO_DEPTH ) {
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    BLEND_AHB0->RGB0_DATA = color.full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                }
                while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                dest_buf += BLEND_FIFO_DEPTH;
                x -= BLEND_FIFO_DEPTH;
            }
            if (x) {
                for ( uint32_t i=0; i< x; i++) {
                    BLEND_AHB0->RGB0_DATA = color.full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                }
                for ( uint32_t i=0; i< x; i++) {
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                dest_buf += x;
                x -= x;
            }
            dest_buf += (dest_stride - w);
#endif
        }
#endif
    }
    /*Masked*/
    else {
        blend_single_init(mode, 1, opa);
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
        __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
        dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
        dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
        dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, mask_stride-w);
        __DMA_GATHER_COUNT(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, w);
        dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w * h);
        
        while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
        dma_clear_tfr_Status(&dma_blend_orgb_handle);
#else
        for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&color.full, (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
            dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            dest_buf += dest_stride;
            mask += mask_stride;
#else
            x = w;
            while ( x >= BLEND_FIFO_DEPTH ) {
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    BLEND_AHB0->RGB0_DATA = color.full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += BLEND_FIFO_DEPTH;
                dest_buf += BLEND_FIFO_DEPTH;
                x -= BLEND_FIFO_DEPTH;
            }
            if (x) {
                for ( uint32_t i=0; i< x; i++) {
                    BLEND_AHB0->RGB0_DATA = color.full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                for ( uint32_t i=0; i< x; i++) {
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += x;
                dest_buf += x;
                x -= x;
            }
            mask += (mask_stride - w);
            dest_buf += (dest_stride - w);
#endif
        }
#endif
    }
#else
    lv_color_t (*blend_fp)(lv_color_t, lv_color_t, lv_opa_t);
    switch(blend_mode) {
        case LV_BLEND_MODE_ADDITIVE:
            blend_fp = color_blend_true_color_additive;
            break;
        case LV_BLEND_MODE_SUBTRACTIVE:
            blend_fp = color_blend_true_color_subtractive;
            break;
        case LV_BLEND_MODE_MULTIPLY:
            blend_fp = color_blend_true_color_multiply;
            break;
        default:
            LV_LOG_WARN("fill_blended: unsupported blend mode");
            return;
    }

    /*Simple fill (maybe with opacity), no masking*/
    if(mask == NULL) {
        lv_color_t last_dest_color = dest_buf[0];
        lv_color_t last_res_color = blend_fp(color, dest_buf[0], opa);
        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                if(last_dest_color.full != dest_buf[x].full) {
                    last_dest_color = dest_buf[x];
                    last_res_color = blend_fp(color, dest_buf[x], opa);
                }
                dest_buf[x] = last_res_color;
            }
            dest_buf += dest_stride;
        }
    }
    /*Masked*/
    else {
        /*Buffer the result color to avoid recalculating the same color*/
        lv_color_t last_dest_color;
        lv_color_t last_res_color;
        lv_opa_t last_mask = LV_OPA_TRANSP;
        last_dest_color = dest_buf[0];
        lv_opa_t opa_tmp = mask[0] >= LV_OPA_MAX ? opa : (uint32_t)((uint32_t)mask[0] * opa) >> 8;
        last_res_color = blend_fp(color, last_dest_color, opa_tmp);

        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                if(mask[x] == 0) continue;
                if(mask[x] != last_mask || last_dest_color.full != dest_buf[x].full) {
                    opa_tmp = mask[x] >= LV_OPA_MAX ? opa : (uint32_t)((uint32_t)mask[x] * opa) >> 8;

                    last_res_color = blend_fp(color, dest_buf[x], opa_tmp);
                    last_mask = mask[x];
                    last_dest_color.full = dest_buf[x].full;
                }
                dest_buf[x] = last_res_color;
            }
            dest_buf += dest_stride;
            mask += mask_stride;
        }
    }
#endif
}
#endif

static void map_set_px(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                       const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride)

{
    lv_disp_t * disp = _lv_refr_get_disp_refreshing();

    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;

    if(mask == NULL) {
        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                disp->driver->set_px_cb(disp->driver, (void *)dest_buf, dest_stride, dest_area->x1 + x, dest_area->y1 + y, src_buf[x],
                                        opa);
            }
            src_buf += src_stride;
        }
    }
    else {
        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                if(mask[x]) {
                    disp->driver->set_px_cb(disp->driver, (void *)dest_buf, dest_stride, dest_area->x1 + x, dest_area->y1 + y, src_buf[x],
                                            (uint32_t)((uint32_t)opa * mask[x]) >> 8);
                }
            }
            mask += mask_stride;
            src_buf += src_stride;
        }
    }
}

LV_ATTRIBUTE_FAST_MEM static void map_normal(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                                             const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa, const lv_opa_t * mask, lv_coord_t mask_stride)

{
    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;

#if BLEND_HW_ENABLE
    /*No mask*/
    if(mask == NULL) {
        if(opa >= LV_OPA_MAX) {
            //#ifdef FAST_SCR_BUFFER
            #if 0
                if(((uint32_t)src_buf & 0xf0000000) == 0x30000000)
                {
                    int32_t data_size = h * w * sizeof(lv_color_t);
                    int32_t line_bytes = (w * sizeof(lv_color_t));
                    int32_t buf_len = line_bytes * (DECODE_BUFFER_SIZE / line_bytes);
                    while(true)
                    {
                        memcpy(fast_scr,src_buf,(data_size > buf_len ? buf_len : data_size));
                        src_buf += buf_len;
                        lv_color_t * src_new_buf = fast_scr;
                        for(y = 0; y < h; y++) {
                            lv_memcpy(dest_buf, src_new_buf, w * sizeof(lv_color_t));
                            dest_buf += dest_stride;
                            src_new_buf += src_stride;
                        }
                        data_size -= buf_len;
                        if(data_size < 0)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    for(y = 0; y < h; y++) {
                        lv_memcpy(dest_buf, src_buf, w * sizeof(lv_color_t));
                        dest_buf += dest_stride;
                        src_buf += src_stride;
                    }
                }
            #else
            for(y = 0; y < h; y++) {
                lv_memcpy(dest_buf, src_buf, w * sizeof(lv_color_t));
                dest_buf += dest_stride;
                src_buf += src_stride;
            }
            #endif
        }
        /*Has opacity*/
        else {
            blend_single_init(BLEND_MODE_0, 0, opa);
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
                __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
                __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
                dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
                __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
                __DMA_GATHER_INTERVAL(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, src_stride-w);
                __DMA_GATHER_COUNT(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, w);
                if ((uint32_t)&src_buf[0] < 0x20000000) {
                    __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
                }
                dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
                __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
                __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
                dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
                
                while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
                dma_clear_tfr_Status(&dma_blend_orgb_handle);
                __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
                if ((uint32_t)&src_buf[0] < 0x20000000) {
                    __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
                }
#else
            for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
                dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
                __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
                if ((uint32_t)&src_buf[0] < 0x20000000) {
                    __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
                }
                dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
                dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
                
                while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
                dma_clear_tfr_Status(&dma_blend_orgb_handle);
                dest_buf += dest_stride;
                src_buf += src_stride;
                __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
                if ((uint32_t)&src_buf[0] < 0x20000000) {
                    __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
                }
#else
                x = w;
                while ( x >= BLEND_FIFO_DEPTH ) {
                    for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                        BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                        BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    }
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                    for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                        dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                    }
                    src_buf += BLEND_FIFO_DEPTH;
                    dest_buf += BLEND_FIFO_DEPTH;
                    x -= BLEND_FIFO_DEPTH;
                }
                if (x) {
                    for ( uint32_t i=0; i< x; i++) {
                        BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                        BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    }
                    for ( uint32_t i=0; i< x; i++) {
                        while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                        dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                    }
                    src_buf += x;
                    dest_buf += x;
                    x -= x;
                }
                src_buf += (src_stride - w);
                dest_buf += (dest_stride - w);
#endif
            }
#endif
        }
    }
    /*Masked*/
    else {
        if(opa >= LV_OPA_MAX) {
            blend_single_init(BLEND_MODE_0, 1, 255);
        }
        else {
            blend_single_init(BLEND_MODE_0, 1, opa);
        }
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
        __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
        dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
        __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
        __DMA_GATHER_INTERVAL(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, src_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, w);
        if ((uint32_t)&src_buf[0] < 0x20000000) {
            __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
        }
        dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
        dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, mask_stride-w);
        __DMA_GATHER_COUNT(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, w);
        dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w * h);
        
        while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
        dma_clear_tfr_Status(&dma_blend_orgb_handle);
        __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
        if ((uint32_t)&src_buf[0] < 0x20000000) {
            __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
        }
#else
        for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
            __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
            if ((uint32_t)&src_buf[0] < 0x20000000) {
                __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
            }
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
            dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            dest_buf += dest_stride;
            src_buf += src_stride;
            mask += mask_stride;
            __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
            if ((uint32_t)&src_buf[0] < 0x20000000) {
                __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
            }
#else
            x = w;
            while ( x >= BLEND_FIFO_DEPTH ) {
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += BLEND_FIFO_DEPTH;
                src_buf += BLEND_FIFO_DEPTH;
                dest_buf += BLEND_FIFO_DEPTH;
                x -= BLEND_FIFO_DEPTH;
            }
            if (x) {
                for ( uint32_t i=0; i< x; i++) {
                    BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                for ( uint32_t i=0; i< x; i++) {
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += x;
                src_buf += x;
                dest_buf += x;
                x -= x;
            }
            mask += (mask_stride - w);
            src_buf += (src_stride - w);
            dest_buf += (dest_stride - w);
#endif
        }
#endif
    }
#else
    /*Simple fill (maybe with opacity), no masking*/
    if(mask == NULL) {
        if(opa >= LV_OPA_MAX) {
            for(y = 0; y < h; y++) {
                lv_memcpy(dest_buf, src_buf, w * sizeof(lv_color_t));
                dest_buf += dest_stride;
                src_buf += src_stride;
            }
        }
        else {
            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    dest_buf[x] = lv_color_mix(src_buf[x], dest_buf[x], opa);
                }
                dest_buf += dest_stride;
                src_buf += src_stride;
            }
        }
    }
    /*Masked*/
    else {
        /*Only the mask matters*/
        if(opa > LV_OPA_MAX) {
            int32_t x_end4 = w - 4;

            for(y = 0; y < h; y++) {
                const lv_opa_t * mask_tmp_x = mask;
#if 0
                for(x = 0; x < w; x++) {
                    MAP_NORMAL_MASK_PX(x);
                }
#else
                for(x = 0; x < w && ((lv_uintptr_t)mask_tmp_x & 0x3); x++) {
                    MAP_NORMAL_MASK_PX(x)
                }

                uint32_t * mask32 = (uint32_t *)mask_tmp_x;
                for(; x < x_end4; x += 4) {
                    if(*mask32) {
                        if((*mask32) == 0xFFFFFFFF) {
                            dest_buf[x] = src_buf[x];
                            dest_buf[x + 1] = src_buf[x + 1];
                            dest_buf[x + 2] = src_buf[x + 2];
                            dest_buf[x + 3] = src_buf[x + 3];
                        }
                        else {
                            mask_tmp_x = (const lv_opa_t *)mask32;
                            MAP_NORMAL_MASK_PX(x)
                            MAP_NORMAL_MASK_PX(x + 1)
                            MAP_NORMAL_MASK_PX(x + 2)
                            MAP_NORMAL_MASK_PX(x + 3)
                        }
                    }
                    mask32++;
                }

                mask_tmp_x = (const lv_opa_t *)mask32;
                for(; x < w ; x++) {
                    MAP_NORMAL_MASK_PX(x)
                }
#endif
                dest_buf += dest_stride;
                src_buf += src_stride;
                mask += mask_stride;
            }
        }
        /*Handle opa and mask values too*/
        else {
            for(y = 0; y < h; y++) {
                for(x = 0; x < w; x++) {
                    if(mask[x]) {
                        lv_opa_t opa_tmp = mask[x] >= LV_OPA_MAX ? opa : ((opa * mask[x]) >> 8);
                        dest_buf[x] = lv_color_mix(src_buf[x], dest_buf[x], opa_tmp);
                    }
                }
                dest_buf += dest_stride;
                src_buf += src_stride;
                mask += mask_stride;
            }
        }
    }
#endif
}



#if LV_COLOR_SCREEN_TRANSP
LV_ATTRIBUTE_FAST_MEM static void map_argb(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                                           const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa,
                                           const lv_opa_t * mask, lv_coord_t mask_stride, lv_blend_mode_t blend_mode)

{
    uint8_t * dest_buf8 = (uint8_t *) dest_buf;

    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;

    lv_color_t (*blend_fp)(lv_color_t, lv_color_t, lv_opa_t);
    switch(blend_mode) {
        case LV_BLEND_MODE_ADDITIVE:
            blend_fp = color_blend_true_color_additive;
            break;
        case LV_BLEND_MODE_SUBTRACTIVE:
            blend_fp = color_blend_true_color_subtractive;
            break;
        case LV_BLEND_MODE_MULTIPLY:
            blend_fp = color_blend_true_color_multiply;
            break;
        default:
            blend_fp = NULL;
    }

    /*Simple fill (maybe with opacity), no masking*/
    if(mask == NULL) {
        if(opa >= LV_OPA_MAX) {
            if(blend_fp == NULL && LV_COLOR_DEPTH == 32) {
                for(y = 0; y < h; y++) {
                    lv_memcpy(dest_buf, src_buf, w * sizeof(lv_color_t));
                    dest_buf += dest_stride;
                    src_buf += src_stride;
                }
            }
            else {
                uint8_t * dest_buf8_row = dest_buf8;
                for(y = 0; y < h; y++) {
                    if(blend_fp == NULL) {
                        for(x = 0; x < w; x++) {
                            set_px_argb(dest_buf8, src_buf[x], LV_OPA_COVER);
                            dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                        }
                    }
                    else {
                        for(x = 0; x < w; x++) {
                            set_px_argb_blend(dest_buf8, src_buf[x], LV_OPA_COVER, blend_fp);
                            dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                        }
                    }

                    dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                    dest_buf8 = dest_buf8_row;
                    src_buf += src_stride;
                }
            }
        }
        /*No mask but opacity*/
        else {
            uint8_t * dest_buf8_row = dest_buf8;
            for(y = 0; y < h; y++) {
                if(blend_fp == NULL) {
                    for(x = 0; x < w; x++) {
                        set_px_argb(dest_buf8, src_buf[x], opa);
                        dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    }
                }
                else {
                    for(x = 0; x < w; x++) {
                        set_px_argb_blend(dest_buf8, src_buf[x], opa, blend_fp);
                        dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    }
                }

                dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                dest_buf8 = dest_buf8_row;
                src_buf += src_stride;
            }
        }
    }
    /*Masked*/
    else {
        /*Only the mask matters*/
        if(opa > LV_OPA_MAX) {
            uint8_t * dest_buf8_row = dest_buf8;
            for(y = 0; y < h; y++) {
                if(blend_fp == NULL) {
                    for(x = 0; x < w; x++) {
                        set_px_argb(dest_buf8, src_buf[x], mask[x]);
                        dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    }
                }
                else {
                    for(x = 0; x < w; x++) {
                        set_px_argb_blend(dest_buf8, src_buf[x], mask[x], blend_fp);
                        dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    }
                }
                dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                dest_buf8 = dest_buf8_row;
                src_buf += src_stride;
                mask += mask_stride;
            }
        }
        /*Handle opa and mask values too*/
        else {
            uint8_t * dest_buf8_row = dest_buf8;
            for(y = 0; y < h; y++) {
                if(blend_fp == NULL) {
                    for(x = 0; x < w; x++) {
                        if(mask[x]) {
                            lv_opa_t opa_tmp = mask[x] >= LV_OPA_MAX ? opa : ((opa * mask[x]) >> 8);
                            set_px_argb(dest_buf8, src_buf[x], opa_tmp);
                        }
                        dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    }
                }
                else {
                    for(x = 0; x < w; x++) {
                        if(mask[x]) {
                            lv_opa_t opa_tmp = mask[x] >= LV_OPA_MAX ? opa : ((opa * mask[x]) >> 8);
                            set_px_argb_blend(dest_buf8, src_buf[x], opa_tmp, blend_fp);
                        }
                        dest_buf8 += LV_IMG_PX_SIZE_ALPHA_BYTE;
                    }
                }
                dest_buf8_row += dest_stride * LV_IMG_PX_SIZE_ALPHA_BYTE;
                dest_buf8 = dest_buf8_row;
                src_buf += src_stride;
                mask += mask_stride;
            }
        }
    }
}
#endif


#if LV_DRAW_COMPLEX
static void map_blended(lv_color_t * dest_buf, const lv_area_t * dest_area, lv_coord_t dest_stride,
                        const lv_color_t * src_buf, lv_coord_t src_stride, lv_opa_t opa,
                        const lv_opa_t * mask, lv_coord_t mask_stride, lv_blend_mode_t blend_mode)
{

    int32_t w = lv_area_get_width(dest_area);
    int32_t h = lv_area_get_height(dest_area);

    int32_t x;
    int32_t y;

#if BLEND_HW_ENABLE
    uint8_t mode;
    switch(blend_mode) {
        case LV_BLEND_MODE_ADDITIVE:
            mode = BLEND_MODE_1;
            break;
        case LV_BLEND_MODE_SUBTRACTIVE:
            mode = BLEND_MODE_2;
            break;
        case LV_BLEND_MODE_MULTIPLY:
            mode = BLEND_MODE_3;
            break;
        default:
            LV_LOG_WARN("fill_blended: unsupported blend mode");
            return;
    }

    /*No mask*/
    if(mask == NULL) {
        blend_single_init(mode, 0, opa);
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
        __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
        dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
        __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
        __DMA_GATHER_INTERVAL(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, src_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, w);
        if ((uint32_t)&src_buf[0] < 0x20000000) {
            __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
        }
        dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
        dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
        
        while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
        dma_clear_tfr_Status(&dma_blend_orgb_handle);
        __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
        if ((uint32_t)&src_buf[0] < 0x20000000) {
            __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
        }
#else
        for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
            __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
            if ((uint32_t)&src_buf[0] < 0x20000000) {
                __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
            }
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            dest_buf += dest_stride;
            src_buf += src_stride;
            __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
            if ((uint32_t)&src_buf[0] < 0x20000000) {
                __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
            }
#else
            x = w;
            while ( x >= BLEND_FIFO_DEPTH ) {
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                }
                while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += BLEND_FIFO_DEPTH;
                dest_buf += BLEND_FIFO_DEPTH;
                x -= BLEND_FIFO_DEPTH;
            }
            if (x) {
                for ( uint32_t i=0; i< x; i++) {
                    BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                }
                for ( uint32_t i=0; i< x; i++) {
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += x;
                dest_buf += x;
                x -= x;
            }
            dest_buf += (dest_stride - w);
            src_buf += (src_stride - w);
#endif
        }
#endif
    }
    /*Masked*/
    else {
        blend_single_init(mode, 1, opa);
#if BLEND_DMA_ENABLE && BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_SCATTER_INTERVAL(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, dest_stride-w);
        __DMA_SCATTER_COUNT(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel, w);
        dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w * h);
        __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
        __DMA_GATHER_INTERVAL(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, src_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, w);
        if ((uint32_t)&src_buf[0] < 0x20000000) {
            __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
        }
        dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, dest_stride-w);
        __DMA_GATHER_COUNT(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel, w);
        dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w * h);
        __DMA_GATHER_INTERVAL(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, mask_stride-w);
        __DMA_GATHER_COUNT(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel, w);
        dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w * h);
        
        while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
        dma_clear_tfr_Status(&dma_blend_orgb_handle);
        __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
        if ((uint32_t)&src_buf[0] < 0x20000000) {
            __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
        }
#else
        for(y = 0; y < h; y++) {
#if BLEND_DMA_ENABLE
            dma_start(&dma_blend_orgb_handle, (uint32_t)&BLEND_AHB1->ORGB_DATA, (uint32_t)&dest_buf[0], w);
            __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_INC);
            if ((uint32_t)&src_buf[0] < 0x20000000) {
                __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_4);
            }
            dma_start(&dma_blend_rgb0_handle, (uint32_t)&src_buf[0], (uint32_t)&BLEND_AHB0->RGB0_DATA, w);
            dma_start(&dma_blend_rgb1_handle, (uint32_t)&dest_buf[0], (uint32_t)&BLEND_AHB0->RGB1_DATA, w);
            dma_start(&dma_blend_mask_handle, (uint32_t)&mask[0], (uint32_t)&BLEND_AHB1->MASK_DATA, w);
            
            while (dma_get_tfr_Status(&dma_blend_orgb_handle) == false);
            dma_clear_tfr_Status(&dma_blend_orgb_handle);
            dest_buf += dest_stride;
            src_buf += src_stride;
            mask += mask_stride;
            __DMA_SRC_ADDR_INC_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_ADDR_INC_NO_CHANGE);
            if ((uint32_t)&src_buf[0] < 0x20000000) {
                __DMA_SRC_MASTER_SET(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel, DMA_AHB_MASTER_3);
            }
#else
            x = w;
            while ( x >= BLEND_FIFO_DEPTH ) {
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
                for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += BLEND_FIFO_DEPTH;
                dest_buf += BLEND_FIFO_DEPTH;
                x -= BLEND_FIFO_DEPTH;
            }
            if (x) {
                for ( uint32_t i=0; i< x; i++) {
                    BLEND_AHB0->RGB0_DATA = src_buf[x].full;
                    BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
                    BLEND_AHB1->MASK_DATA = mask[i];
                }
                for ( uint32_t i=0; i< x; i++) {
                    while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_EMPTY == 1);
                    dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
                }
                mask += x;
                dest_buf += x;
                x -= x;
            }
            mask += (mask_stride - w);
            dest_buf += (dest_stride - w);
            src_buf += (src_stride - w);
#endif
        }
#endif
    }
#else
    lv_color_t (*blend_fp)(lv_color_t, lv_color_t, lv_opa_t);
    switch(blend_mode) {
        case LV_BLEND_MODE_ADDITIVE:
            blend_fp = color_blend_true_color_additive;
            break;
        case LV_BLEND_MODE_SUBTRACTIVE:
            blend_fp = color_blend_true_color_subtractive;
            break;
        case LV_BLEND_MODE_MULTIPLY:
            blend_fp = color_blend_true_color_multiply;
            break;
        default:
            LV_LOG_WARN("fill_blended: unsupported blend mode");
            return;
    }

    lv_color_t last_dest_color;
    lv_color_t last_src_color;
    /*Simple fill (maybe with opacity), no masking*/
    if(mask == NULL) {
        last_dest_color = dest_buf[0];
        last_src_color = src_buf[0];
        lv_color_t last_res_color = blend_fp(last_src_color, last_dest_color, opa);
        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                if(last_src_color.full != src_buf[x].full || last_dest_color.full != dest_buf[x].full) {
                    last_dest_color = dest_buf[x];
                    last_src_color = src_buf[x];
                    last_res_color = blend_fp(last_src_color, last_dest_color, opa);
                }
                dest_buf[x] = last_res_color;
            }
            dest_buf += dest_stride;
            src_buf += src_stride;
        }
    }
    /*Masked*/
    else {
        last_dest_color = dest_buf[0];
        last_src_color = src_buf[0];
        lv_opa_t last_opa = mask[0] >= LV_OPA_MAX ? opa : ((opa * mask[0]) >> 8);
        lv_color_t last_res_color = blend_fp(last_src_color, last_dest_color, last_opa);
        for(y = 0; y < h; y++) {
            for(x = 0; x < w; x++) {
                if(mask[x] == 0) continue;
                lv_opa_t opa_tmp = mask[x] >= LV_OPA_MAX ? opa : ((opa * mask[x]) >> 8);
                if(last_src_color.full != src_buf[x].full || last_dest_color.full != dest_buf[x].full || last_opa != opa_tmp) {
                    last_dest_color = dest_buf[x];
                    last_src_color = src_buf[x];
                    last_opa = opa_tmp;
                    last_res_color = blend_fp(last_src_color, last_dest_color, last_opa);
                }
                dest_buf[x] = last_res_color;
            }
            dest_buf += dest_stride;
            src_buf += src_stride;
            mask += mask_stride;
        }
    }
#endif
}

static inline lv_color_t color_blend_true_color_additive(lv_color_t fg, lv_color_t bg, lv_opa_t opa)
{

    if(opa <= LV_OPA_MIN) return bg;

    uint32_t tmp;
#if LV_COLOR_DEPTH == 1
    tmp = bg.full + fg.full;
    fg.full = LV_MIN(tmp, 1);
#else
    tmp = bg.ch.red + fg.ch.red;
#if LV_COLOR_DEPTH == 8
    fg.ch.red = LV_MIN(tmp, 7);
#elif LV_COLOR_DEPTH == 16
    fg.ch.red = LV_MIN(tmp, 31);
#elif LV_COLOR_DEPTH == 32
    fg.ch.red = LV_MIN(tmp, 255);
#endif

#if LV_COLOR_DEPTH == 8
    tmp = bg.ch.green + fg.ch.green;
    fg.ch.green = LV_MIN(tmp, 7);
#elif LV_COLOR_DEPTH == 16
#if LV_COLOR_16_SWAP == 0
    tmp = bg.ch.green + fg.ch.green;
    fg.ch.green = LV_MIN(tmp, 63);
#else
    tmp = (bg.ch.green_h << 3) + bg.ch.green_l + (fg.ch.green_h << 3) + fg.ch.green_l;
    tmp = LV_MIN(tmp, 63);
    fg.ch.green_h = tmp >> 3;
    fg.ch.green_l = tmp & 0x7;
#endif

#elif LV_COLOR_DEPTH == 32
    tmp = bg.ch.green + fg.ch.green;
    fg.ch.green = LV_MIN(tmp, 255);
#endif

    tmp = bg.ch.blue + fg.ch.blue;
#if LV_COLOR_DEPTH == 8
    fg.ch.blue = LV_MIN(tmp, 4);
#elif LV_COLOR_DEPTH == 16
    fg.ch.blue = LV_MIN(tmp, 31);
#elif LV_COLOR_DEPTH == 32
    fg.ch.blue = LV_MIN(tmp, 255);
#endif
#endif

    if(opa == LV_OPA_COVER) return fg;

    return lv_color_mix(fg, bg, opa);
}

static inline lv_color_t color_blend_true_color_subtractive(lv_color_t fg, lv_color_t bg, lv_opa_t opa)
{
    if(opa <= LV_OPA_MIN) return bg;

    int32_t tmp;
    tmp = bg.ch.red - fg.ch.red;
    fg.ch.red = LV_MAX(tmp, 0);

#if LV_COLOR_16_SWAP == 0
    tmp = bg.ch.green - fg.ch.green;
    fg.ch.green = LV_MAX(tmp, 0);
#else
    tmp = (bg.ch.green_h << 3) + bg.ch.green_l + (fg.ch.green_h << 3) + fg.ch.green_l;
    tmp = LV_MAX(tmp, 0);
    fg.ch.green_h = tmp >> 3;
    fg.ch.green_l = tmp & 0x7;
#endif

    tmp = bg.ch.blue - fg.ch.blue;
    fg.ch.blue = LV_MAX(tmp, 0);

    if(opa == LV_OPA_COVER) return fg;

    return lv_color_mix(fg, bg, opa);
}

static inline lv_color_t color_blend_true_color_multiply(lv_color_t fg, lv_color_t bg, lv_opa_t opa)
{
    if(opa <= LV_OPA_MIN) return bg;

#if LV_COLOR_DEPTH == 32
    fg.ch.red = (fg.ch.red * bg.ch.red) >> 8;
    fg.ch.green = (fg.ch.green * bg.ch.green) >> 8;
    fg.ch.blue = (fg.ch.blue * bg.ch.blue) >> 8;
#elif LV_COLOR_DEPTH == 16
    fg.ch.red = (fg.ch.red * bg.ch.red) >> 5;
    fg.ch.blue = (fg.ch.blue * bg.ch.blue) >> 5;
    LV_COLOR_SET_G(fg, (LV_COLOR_GET_G(fg) * LV_COLOR_GET_G(bg)) >> 6);
#elif LV_COLOR_DEPTH == 8
    fg.ch.red = (fg.ch.red * bg.ch.red) >> 3;
    fg.ch.green = (fg.ch.green * bg.ch.green) >> 3;
    fg.ch.blue = (fg.ch.blue * bg.ch.blue) >> 2;
#endif

    if(opa == LV_OPA_COVER) return fg;

    return lv_color_mix(fg, bg, opa);
}

#endif

#if BLEND_HW_ENABLE
static void blend_single_init(uint8_t blend_mode, uint8_t mask_en, lv_opa_t opa)
{
    static bool blend_inited = false;

    if (blend_inited == false) {
        blend_inited = true;

#if BLEND_DMA_ENABLE
        dma_blend_orgb_handle.DMAx                       = DMA0;
        dma_blend_orgb_handle.Channel                    = DMA_Channel6;
        dma_blend_orgb_handle.Init.Data_Flow             = DMA_P2M_DMAC;
        dma_blend_orgb_handle.Init.Request_ID            = 3;
        system_dmac_request_id_config(BLEND_ORGB, DMA0_REQUEST_ID_3);
        dma_blend_orgb_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_2;
        dma_blend_orgb_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_2;
        dma_blend_orgb_handle.Init.Source_Inc            = DMA_ADDR_INC_NO_CHANGE;
        dma_blend_orgb_handle.Init.Desination_Inc        = DMA_ADDR_INC_INC;
#if LV_COLOR_DEPTH == 32
        dma_blend_orgb_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_32;
        dma_blend_orgb_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_32;
#else
        dma_blend_orgb_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_16;
        dma_blend_orgb_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_16;
#endif
        dma_blend_orgb_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_8;
        dma_blend_orgb_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_8;
        dma_init(&dma_blend_orgb_handle);
#if BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_SCATTER_FUNC_ENABLE(dma_blend_orgb_handle.DMAx, dma_blend_orgb_handle.Channel);
#endif

        dma_blend_rgb1_handle.DMAx                       = DMA0;
        dma_blend_rgb1_handle.Channel                    = DMA_Channel2;
        dma_blend_rgb1_handle.Init.Data_Flow             = DMA_M2P_DMAC;
        dma_blend_rgb1_handle.Init.Request_ID            = 4;
        system_dmac_request_id_config(BLEND_RGB1, DMA0_REQUEST_ID_4);
        dma_blend_rgb1_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
        dma_blend_rgb1_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_4;
        dma_blend_rgb1_handle.Init.Source_Inc            = DMA_ADDR_INC_INC;
        dma_blend_rgb1_handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;
#if LV_COLOR_DEPTH == 32
        dma_blend_rgb1_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_32;
        dma_blend_rgb1_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_32;
#else
        dma_blend_rgb1_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_16;
        dma_blend_rgb1_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_16;
#endif
        dma_blend_rgb1_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_8;
        dma_blend_rgb1_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_8;
        dma_init(&dma_blend_rgb1_handle);
#if BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_GATHER_FUNC_ENABLE(dma_blend_rgb1_handle.DMAx, dma_blend_rgb1_handle.Channel);
#endif

        dma_blend_rgb0_handle.DMAx                       = DMA1;
        dma_blend_rgb0_handle.Channel                    = DMA_Channel1;
        dma_blend_rgb0_handle.Init.Data_Flow             = DMA_M2P_DMAC;
        dma_blend_rgb0_handle.Init.Request_ID            = 5;
        system_dmac_request_id_config(BLEND_RGB0, DMA1_REQUEST_ID_5);
        dma_blend_rgb0_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
        dma_blend_rgb0_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_2;
        dma_blend_rgb0_handle.Init.Source_Inc            = DMA_ADDR_INC_NO_CHANGE;
        dma_blend_rgb0_handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;
#if LV_COLOR_DEPTH == 32
        dma_blend_rgb0_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_32;
        dma_blend_rgb0_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_32;
#else
        dma_blend_rgb0_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_16;
        dma_blend_rgb0_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_16;
#endif
        dma_blend_rgb0_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_8;
        dma_blend_rgb0_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_8;
        dma_init(&dma_blend_rgb0_handle);
#if BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_GATHER_FUNC_ENABLE(dma_blend_rgb0_handle.DMAx, dma_blend_rgb0_handle.Channel);
#endif

        dma_blend_mask_handle.DMAx                       = DMA0;
        dma_blend_mask_handle.Channel                    = DMA_Channel4;
        dma_blend_mask_handle.Init.Data_Flow             = DMA_M2P_DMAC;
        dma_blend_mask_handle.Init.Request_ID            = 6;
        system_dmac_request_id_config(BLEND_MASK, DMA0_REQUEST_ID_6);
        dma_blend_mask_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
        dma_blend_mask_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_4;
        dma_blend_mask_handle.Init.Source_Inc            = DMA_ADDR_INC_INC;
        dma_blend_mask_handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;
        dma_blend_mask_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_8;
        dma_blend_mask_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_8;
        dma_blend_mask_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_8;
        dma_blend_mask_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_8;
        dma_init(&dma_blend_mask_handle);
#if BLEND_DMA_SCATTER_GATHER_ENABLE
        __DMA_GATHER_FUNC_ENABLE(dma_blend_mask_handle.DMAx, dma_blend_mask_handle.Channel);
#endif
#endif  //BLEND_DMA_ENABLE

#if LV_COLOR_DEPTH == 32
        BLEND_AHB0->CONFIG.Bits.RGB0_FORMAT = BLEND_RGB_TYPE_888;
        BLEND_AHB0->CONFIG.Bits.RGB1_FORMAT = BLEND_RGB_TYPE_888;
        BLEND_AHB0->CONFIG.Bits.ORGB_FORMAT = BLEND_RGB_TYPE_888;
#else
        BLEND_AHB0->CONFIG.Bits.RGB0_FORMAT = BLEND_RGB_TYPE_565;
        BLEND_AHB0->CONFIG.Bits.RGB1_FORMAT = BLEND_RGB_TYPE_565;
        BLEND_AHB0->CONFIG.Bits.ORGB_FORMAT = BLEND_RGB_TYPE_565;
#endif

#if BLEND_DMA_ENABLE
        BLEND_AHB0->DMAC.Bits.MASK_DMA_EN = 1;
        BLEND_AHB0->DMAC.Bits.RGB0_DMA_EN = 1;
        BLEND_AHB0->DMAC.Bits.RGB1_DMA_EN = 1;
        BLEND_AHB0->DMAC.Bits.ORGB_DMA_EN = 1;
        BLEND_AHB0->INFIFOMASK_THR_CTL.Bits.MASK_ALFULL_THR = 30;
        BLEND_AHB0->INFIFO0_THR_CTL.Bits.RGB0_ALFULL_THR = 30;
        BLEND_AHB0->INFIFO1_THR_CTL.Bits.RGB1_ALFULL_THR = 30;
        BLEND_AHB0->OUTFIFO_THR_CTL.Bits.ORGB_ALFULL_THR = 30;
        BLEND_AHB0->INFIFOMASK_THR_CTL.Bits.MASK_DMA_THR = 8;
        BLEND_AHB0->INFIFO0_THR_CTL.Bits.RGB0_DMA_THR = 8;
        BLEND_AHB0->INFIFO1_THR_CTL.Bits.RGB1_DMA_THR = 8;
        BLEND_AHB0->OUTFIFO_THR_CTL.Bits.ORGB_DMA_THR = 8;
        BLEND_AHB0->OUTFIFO_THR_CTL.Bits.ORGB_FLOW_THR = 24;
#endif  // BLEND_DMA_ENABLE

        BLEND_AHB0->CONFIG.Bits.ORGB_MODE = 1;

        BLEND_AHB0->CONFIG.Bits.RGB0_CAL_EN = 1;   // enable RGB0 for fg
        BLEND_AHB0->CONFIG.Bits.RGB1_CAL_EN = 1;   // enable RGB1 for bg
    }

    if (mask_en) {
        BLEND_AHB0->CONFIG.Bits.MASK_CAL_EN = 1;
    }
    else {
        BLEND_AHB0->CONFIG.Bits.MASK_CAL_EN = 0;
    }
        
    BLEND_AHB0->CONFIG.Bits.BLEND_MODE = blend_mode;
    
    BLEND_AHB0->SRC_ALPHA.Word = opa;
    
    BLEND_AHB0->CTRL.Word = 0x1;
}
#endif

//#define BLEND_TEST_SIZE         128
//lv_color_t _dest_buf[BLEND_TEST_SIZE], *dest_buf;
//lv_color_t _src_buf[BLEND_TEST_SIZE], *src_buf;
//uint8_t _mask[BLEND_TEST_SIZE], *mask;

//void blend_test(void)
//{
//    volatile lv_color_t result;
//    lv_color_t bg, fg;
//    uint32_t x;
//    
//    bg.ch.blue = 10;
//    bg.ch.red = 10;
//    bg.ch.green = 10;
//    
//    fg.ch.blue = 30;
//    fg.ch.red = 30;
//    fg.ch.green = 30;

//    for (uint32_t i=0; i<BLEND_TEST_SIZE; i++) {
//        _dest_buf[i].ch.blue = i;
//        _dest_buf[i].ch.red = i;
//        _dest_buf[i].ch.green = i;
//    }
//    for (uint32_t i=0; i<BLEND_TEST_SIZE; i++) {
//        _src_buf[i].ch.blue = i;
//        _src_buf[i].ch.red = i;
//        _src_buf[i].ch.green = i;
//    }
//    for (uint32_t i=0; i<BLEND_TEST_SIZE; i++) {
//        _mask[i] = i;
//    }
//    
//    blend_single_init(0, 0, 0xFF);
//    x = BLEND_TEST_SIZE;
//    dest_buf = &_dest_buf[0];
//    while ( x >= BLEND_FIFO_DEPTH ) {
//        for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
//            BLEND_AHB0->RGB0_DATA = fg.full;
//            BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
//        }
//        while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
//        for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
//            dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
//        }
//        dest_buf += BLEND_FIFO_DEPTH;
//        x -= BLEND_FIFO_DEPTH;
//    }    
//    
//    blend_single_init(0, 1, 0x3F);
//    x = BLEND_TEST_SIZE;
//    mask = &_mask[0];
//    dest_buf = &_dest_buf[0];
//    src_buf = &_src_buf[0];
//    while ( x >= BLEND_FIFO_DEPTH ) {
//        for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
//            BLEND_AHB0->RGB0_DATA = src_buf[i].full;
//            BLEND_AHB0->RGB1_DATA = dest_buf[i].full;
//            BLEND_AHB1->MASK_DATA = mask[i];
//        }
//        while (BLEND_AHB0->FIFO_STATUS.Bits.ORGB_FULL == 0);
//        for ( uint32_t i=0; i< BLEND_FIFO_DEPTH; i++) {
//            dest_buf[i].full = BLEND_AHB1->ORGB_DATA;
//        }
//        dest_buf += BLEND_FIFO_DEPTH;
//        x -= BLEND_FIFO_DEPTH;
//    }
//}



//LV_BLEND_MODE_NORMAL,     /**< Simply mix according to the opacity value*/
//LV_BLEND_MODE_ADDITIVE,   /**< Add the respective color channels*/
//LV_BLEND_MODE_SUBTRACTIVE,/**< Subtract the foreground from the background*/
typedef lv_color_t (*ret_func)(lv_color_t fg, lv_color_t bg, lv_opa_t opa);
ret_func blend_test(lv_opa_t opa, lv_color_t *_display_buffer, lv_color_t *_fg_buffer, lv_opa_t *_mask, lv_coord_t display_x_width, lv_coord_t test_x_width, lv_coord_t test_y_width, lv_blend_mode_t blend_mode)
{
    lv_area_t blend_area;
    lv_coord_t dest_stride, src_stride, mask_stride;
    lv_color_t *dest_buf;
    lv_color_t *src_buf;
    lv_color_t color;
    
    blend_area.x1 = 0;
    blend_area.x2 = test_x_width-1;
    blend_area.y1 = 0;
    blend_area.y2 = test_y_width-1;
    
    dest_buf = _display_buffer;
    dest_stride = display_x_width;
    
    src_buf = _fg_buffer;
    src_stride = test_x_width;
    
    mask_stride = test_x_width;
    
    color.full = 0x9081;

    fill_normal(dest_buf, &blend_area, dest_stride, color, opa, _mask, mask_stride);
//    fill_blended(dest_buf, &blend_area, dest_stride, color, opa, _mask, mask_stride, blend_mode);
//    map_blended(dest_buf, &blend_area, dest_stride, src_buf, src_stride, opa, _mask, mask_stride, blend_mode);
    
    switch(blend_mode) {
        case LV_BLEND_MODE_ADDITIVE:
            return color_blend_true_color_additive;
            break;
        case LV_BLEND_MODE_SUBTRACTIVE:
            return color_blend_true_color_subtractive;
            break;
        case LV_BLEND_MODE_MULTIPLY:
            return color_blend_true_color_multiply;
            break;
        default:
            return NULL;
    }
}
