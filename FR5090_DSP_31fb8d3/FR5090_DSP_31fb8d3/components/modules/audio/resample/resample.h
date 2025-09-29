#ifndef _RESAMPLE_H
#define _RESAMPLE_H

#include <stdint.h>

#include "FreeRTOS.h"   // for malloc
#include "NatureDSP_Signal.h"
#include <xtensa/tie/xt_hifi2.h>

#define resample_alloc          pvPortMalloc
#define resample_free           vPortFree

enum resample_type {
    RESAMPLE_TYPE_D_48000_44100,
    RESAMPLE_TYPE_D_64000_8000,
    RESAMPLE_TYPE_D_64000_32000,
    RESAMPLE_TYPE_D_32000_16000,
    RESAMPLE_TYPE_D_16000_8000,
    RESAMPLE_TYPE_D_44100_16000,

    RESAMPLE_TYPE_U_8000_16000,
    RESAMPLE_TYPE_U_8000_64000,
    RESAMPLE_TYPE_U_8000_16000_CVSD,
    RESAMPLE_TYPE_U_16000_32000,
    RESAMPLE_TYPE_U_32000_64000,

    RESAMPLE_TYPE_D_48000_16000,
};

#define DOWNSAMPLE_2_INPUT_SIZE     240
#define DOWNSAMPLE_2_OUTPUT_SIZE    DOWNSAMPLE_2_INPUT_SIZE

struct downsample_2_env {
    int16_t fir_output[2][DOWNSAMPLE_2_INPUT_SIZE + 7];
    int16_t *fir_out_l;
    int16_t *fir_out_r;
    void *objmem[2];
    bkfir16x16_handle_t fir_handle[2];
    int16_t output[DOWNSAMPLE_2_OUTPUT_SIZE*4 + 7];
    int8_t input_L[DOWNSAMPLE_2_INPUT_SIZE * 2 + 7];
    int8_t input_R[DOWNSAMPLE_2_INPUT_SIZE * 2 + 7];
    int16_t *pinput_L;
    int16_t *pinput_R;
    int16_t *output_aligned;
    int32_t input_index;
    uint8_t channel;
};

#define UPSAMPLE_2_INPUT_SIZE     16
#define UPSAMPLE_2_OUTPUT_SIZE    32


struct upsample_2_env {
    void *objmem[2];
    bkfir16x16_handle_t fir_handle[2];
    int16_t output[UPSAMPLE_2_OUTPUT_SIZE*4 + 7];
    int8_t input_L[UPSAMPLE_2_OUTPUT_SIZE * 2 + 7];
    int8_t input_R[UPSAMPLE_2_OUTPUT_SIZE * 2 + 7];
    int16_t *pinput_L;
    int16_t *pinput_R;
    int32_t input_index;
    uint8_t channel;
};

struct resample_itf {
    void *(*init)(uint8_t channels);
    void (*destroy)(void *handle);
    void (*exec)(void *env, const uint8_t *indata, uint32_t *insize, uint8_t **out_buf, uint32_t *out_length);
};

struct resample_handle {
    struct resample_itf *itf;
    void *env;
};

void *resample_init(enum resample_type type, uint8_t channels);
void resample_destroy(struct resample_handle *handle);
void resample_exec(struct resample_handle *handle, const uint8_t *indata, uint32_t *insize, uint8_t **out_buf, uint32_t *out_length);

#endif  // _RESAMPLE_H
