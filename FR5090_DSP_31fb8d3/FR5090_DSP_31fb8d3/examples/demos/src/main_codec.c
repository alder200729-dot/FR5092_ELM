/*
 * main_codec.c
 *
 *  Created on: 2024年7月30日
 *      Author: Administrator
 */

#include "codec.h"

#define ENABLE_FILE
#define PCM_FRAME_SIZE      120

static int16_t mono_pcm[120] = {
    0,1714,3425,5125,6812,8480,10125,11742,13327,14875,16383,17846,19259,20620,21925,23169,
    24350,25464,26509,27480,28377,29195,29934,30590,31163,31650,32050,32363,32587,32722,32767,32722,
    32587,32363,32050,31650,31163,30590,29934,29195,28377,27480,26509,25464,24350,23169,21925,20620,
    19259,17846,16383,14875,13327,11742,10125,8480,6812,5125,3425,1714,0,-1714,-3425,-5125,
    -6812,-8480,-10125,-11742,-13327,-14875,-16383,-17846,-19259,-20620,-21925,-23169,-24350,-25464,-26509,-27480,
    -28377,-29195,-29934,-30590,-31163,-31650,-32050,-32363,-32587,-32722,-32767,-32722,-32587,-32363,-32050,-31650,
    -31163,-30590,-29934,-29195,-28377,-27480,-26509,-25464,-24350,-23169,-21925,-20620,-19259,-17846,-16383,-14875,
    -13327,-11742,-10125,-8480,-6812,-5125,-3425,-1714,
};

static void lc3_test(void)
{
    struct lc3_hifi3z_encoder_param encoder_param = {
        .frame_duration_ms = 10,
        .sample_rate = 48000,
        .bit_rate = 320000,
        .sample_bitwidth = 16,
        .ch_num = 1,
    };
    struct lc3_hifi3z_decoder_param decoder_param = {
        .bips_out = 16,
        .nchannels = 1,
        .sample_rate = 48000,
        .frame_ms = 10,
    };
    void *encoder_handle = codec_encoder_init(CODEC_ENCODER_TYPE_LC3, &encoder_param);
    void *decoder_handle = codec_decoder_init(CODEC_DECODER_TYPE_LC3, &decoder_param);

#ifdef ENABLE_FILE
    FILE *bitInFile, *bitOutFile;
    char *bitOutFileName = ".\\sweep_20_20K_10s_mono_decoder.pcm";
    char *bitInFileName = ".\\sweep_20_20K_10s_mono.pcm";

    bitInFile = fopen( bitInFileName, "rb" );
    bitOutFile = fopen( bitOutFileName, "wb" );

    fseek(bitInFile, 0, SEEK_END);
    size_t total_size = ftell(bitInFile);
    fseek(bitInFile, 0, SEEK_SET);
#endif

#ifdef ENABLE_FILE
    volatile uint32_t counter = 100000;
    volatile uint32_t i=0;
#else
    volatile uint32_t counter = 100;
#endif
    while (counter--) {
        uint8_t *encoded_ptr = NULL;
        uint32_t encoded_length;
        uint32_t encoder_input_length = sizeof(mono_pcm);
        uint8_t *decoded_ptr = NULL;
        uint32_t decoded_length;
#ifdef ENABLE_FILE
        int16_t in_buffer[PCM_FRAME_SIZE];
        size_t in_length = fread((void *)&in_buffer[0], sizeof(int16_t), PCM_FRAME_SIZE, bitInFile);
        if (in_length != PCM_FRAME_SIZE) {
            break;
        }
        printf("%d/%d.\r\n", i++,  total_size/ (PCM_FRAME_SIZE * sizeof(int16_t)));
        encoder_input_length = sizeof(in_buffer);
        codec_encoder_encode(encoder_handle, (void *)&in_buffer[0], &encoder_input_length, &encoded_ptr, &encoded_length);
#else
        codec_encoder_encode(encoder_handle, (void *)mono_pcm, &encoder_input_length, &encoded_ptr, &encoded_length);
#endif
        if (encoded_length) {
            codec_decoder_decode(decoder_handle, encoded_ptr, &encoded_length, &decoded_ptr, &decoded_length);
#ifdef ENABLE_FILE
            if (decoded_length) {
                fwrite(decoded_ptr, sizeof(uint8_t), decoded_length, bitOutFile);
            }
#else
            uint16_t *ptr = (void *)decoded_ptr;
            for(uint32_t i=0; i<decoded_length/2; i++) {
                printf("%04x", (*ptr++)&0xffff);
            }
            printf("\r\n");
#endif
        }
    }

#ifdef ENABLE_FILE
    fclose(bitInFile);
    fclose(bitOutFile);
#endif

    codec_encoder_destroy(encoder_handle);
    codec_decoder_destroy(decoder_handle);
}

static void aac_test(void)
{
    struct aac_encoder_param encoder_param = {
        .i_samp_freq = 48000,
        .i_pcm_wdsz = 16,
        .i_num_chan = 1,
    };
    struct aac_decoder_param decoder_param = {
        .PcmWidth = 16,
    };
    void *encoder_handle = codec_encoder_init(CODEC_ENCODER_TYPE_AAC, &encoder_param);
    void *decoder_handle = codec_decoder_init(CODEC_DECODER_TYPE_AAC, &decoder_param);

    FILE *bitInFile, *bitOutFile;
    char *bitOutFileName = ".\\592_01.aac_decoder.pcm";
    char *bitInFileName = ".\\592_01.aac";

    bitInFile = fopen( bitInFileName, "rb" );
    bitOutFile = fopen( bitOutFileName, "wb" );

    fseek(bitInFile, 0, SEEK_END);
    size_t total_size = ftell(bitInFile);
    fseek(bitInFile, 0, SEEK_SET);

    volatile uint32_t counter = 100000;
    volatile uint32_t i=0;
    while (counter--) {
        uint8_t *encoded_ptr = NULL;
        uint32_t encoded_length;
        uint32_t encoder_input_length = sizeof(mono_pcm);
        uint8_t *decoded_ptr = NULL;
        uint32_t decoded_length;
#define FRAME_SIZE      120
        uint8_t in_buffer[FRAME_SIZE];
        size_t in_length = fread((void *)&in_buffer[0], sizeof(uint8_t), FRAME_SIZE, bitInFile);
        if (in_length != FRAME_SIZE) {
            break;
        }
        printf("%d/%d.\r\n", i++,  total_size/ (FRAME_SIZE * sizeof(uint8_t)));
        encoder_input_length = sizeof(in_buffer);
        while (encoder_input_length != 0) {
            uint32_t consumed_len = encoder_input_length;
            codec_decoder_decode(decoder_handle, (void *)&in_buffer[0], &consumed_len, &decoded_ptr, &decoded_length);
            encoder_input_length -= consumed_len;
            if (decoded_length) {
                fwrite(decoded_ptr, sizeof(uint8_t), decoded_length, bitOutFile);
            }
        }
    }

#ifdef ENABLE_FILE
    fclose(bitInFile);
    fclose(bitOutFile);
#endif

    codec_encoder_destroy(encoder_handle);
    codec_decoder_destroy(decoder_handle);
}

static void opus_v2_test(void)
{
    opus_encoder_v2_param_t encoder_param = {
        .sample_rate = 48000,
        .frame_size = 120,
        .bitrate = 64000,
        .complexity = 1,
        .channels = 1,
    };
    opus_decoder_v2_param_t decoder_param = {
        .sample_rate = 48000,
        .frame_size = 120,
        .channels = 1,
    };
    void *encoder_handle = codec_encoder_init(CODEC_ENCODER_TYPE_OPUS_V2, &encoder_param);
    void *decoder_handle = codec_decoder_init(CODEC_DECODER_TYPE_OPUS_V2, &decoder_param);

    volatile uint32_t counter = 100;
    while (counter--) {
        uint8_t *encoded_ptr = NULL;
        uint32_t encoded_length;
        uint32_t encoder_input_length = sizeof(mono_pcm);
        uint8_t *decoded_ptr = NULL;
        uint32_t decoded_length;
        codec_encoder_encode(encoder_handle, (void *)mono_pcm, &encoder_input_length, &encoded_ptr, &encoded_length);
        codec_decoder_decode(decoder_handle, encoded_ptr, &encoded_length, &decoded_ptr, &decoded_length);
        uint16_t *ptr = (void *)decoded_ptr;
        for(uint32_t i=0; i<decoded_length/2; i++) {
            printf("%04x", (*ptr++)&0xffff);
        }
        printf("\r\n");
    }
}

static void sbc_test(void)
{
    struct sbc_encoder_param encoder_param = {
        .i_samp_freq = 48000,
        .i_num_chan = 1,
        .i_subbands = 8,
        .i_blocks = 16,
        .i_bitpool = 35,
        .i_snr= 0,
    };

    void *encoder_handle = codec_encoder_init(CODEC_ENCODER_TYPE_SBC_V2, &encoder_param);
    void *decoder_handle = codec_decoder_init(CODEC_DECODER_TYPE_SBC_V2, NULL);

    volatile uint32_t counter = 100;
    while (counter--) {
        uint8_t *encoded_ptr = NULL;
        uint32_t encoded_length;
        uint32_t encoder_input_length = sizeof(mono_pcm);
        uint8_t *decoded_ptr = NULL;
        uint32_t decoded_length = 0;
        codec_encoder_encode(encoder_handle, (void *)mono_pcm, &encoder_input_length, &encoded_ptr, &encoded_length);
        if (encoded_length) {
            codec_decoder_decode(decoder_handle, encoded_ptr, &encoded_length, &decoded_ptr, &decoded_length);
            uint16_t *ptr = (void *)decoded_ptr;
            for(uint32_t i=0; i<decoded_length/2; i++) {
                printf("%04x", (*ptr++)&0xffff);
            }
            printf("\n");
        }
    }

    codec_encoder_destroy(encoder_handle);
    codec_decoder_destroy(decoder_handle);
}

//#define EQ_STEPS        5
//struct eq_param_t {
//    bool enabled;
//    int16_t coeff[5];
//    int16_t history[4];
//};
//
//struct eq_param_t eq_params[EQ_STEPS];
//uint8_t eq_param_enabled_count = 0;
//
//static int16_t do_filter(const int16_t *coeff, int16_t *history, int16_t data)
//{
//    int32_t result = coeff[0] * data + coeff[1] * history[0] + coeff[2] * history[1] + coeff[3] * history[2] + coeff[4] * history[3];
//    if ((result & 0x3fff) >= 0x2000) {
//        result += 0x4000;
//    }
//    result >>= 14;
//    if ( result > 32767) {
//        result = 32767;
//    }
//    else if (result < -32768) {
//        result = -32768;
//    }
//
//    history[1] = history[0];
//    history[0] = data;
//    history[3] = history[2];
//    history[2] = result;
//
//    return result;
//}
//
//static int16_t do_eq(int16_t data)
//{
//    for (uint32_t i=0; i<eq_param_enabled_count; i++) {
//        data = do_filter(&eq_params[i].coeff[0], &eq_params[i].history[0], data);
//    }
//
//    return data;
//}
//
//static void eq_generate_coeff(uint32_t *coeffs, uint8_t groups)
//{
//    uint32_t i=0, j=0;
//    for (i=0, eq_param_enabled_count=0; i<groups; i++) {
//        if ((coeffs[5*i] == 0x4000)
//            &&(coeffs[5*i+1] == 0x0000)
//            &&(coeffs[5*i+2] == 0x0000)
//            &&(coeffs[5*i+3] == 0x0000)
//            &&(coeffs[5*i+4] == 0x0000))
//        {
//
//        }
//        else {
//            eq_params[eq_param_enabled_count].enabled = true;
//            eq_params[eq_param_enabled_count].coeff[0] = coeffs[5*i];
//            eq_params[eq_param_enabled_count].coeff[1] = coeffs[5*i+1];
//            eq_params[eq_param_enabled_count].coeff[2] = coeffs[5*i+2];
//            eq_params[eq_param_enabled_count].coeff[3] = coeffs[5*i+3];
//            eq_params[eq_param_enabled_count].coeff[4] = coeffs[5*i+4];
//            eq_param_enabled_count++;
//            if (eq_param_enabled_count >= EQ_STEPS) {
//                break;
//            }
//        }
//    }
//
//    for (j=eq_param_enabled_count; j<EQ_STEPS; j++) {
//        eq_params[j].enabled = false;
//    }
//}
//
//const uint32_t eq_coeffs[] = {
//    0x00004000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00004000, 0x00000000, 0x00000000,
//    0x00000000, 0x00000000, 0x000040b9, 0x000081f4, 0x00003d6c, 0x00007e0c, 0x0000c1db, 0x00003b73,
//    0x00008e4b, 0x0000373d, 0x000071b5, 0x0000cd4f, 0x0000392f, 0x0000eaf4, 0x00001823, 0x0000150c,
//    0x0000eeae, 0x0000469b, 0x0000c594, 0x0000195d, 0x00003a6c, 0x0000e008, 0x00004000, 0x00000000,
//    0x00000000, 0x00000000, 0x00000000, 0x00004000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
//    0x00004000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00004000, 0x00000000, 0x00000000,
//    0x00000000, 0x00000000, 0x00004000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00004000,
//    0x00000000, 0x00000000, 0x00000000, 0x00000000,
//};
//
//void eq_test(void)
//{
//    eq_generate_coeff(eq_coeffs, sizeof(eq_coeffs)/(sizeof(eq_coeffs[0])*5));
//
//    FILE *bitInFile, *bitOutFile;
//    char *bitOutFileName = ".\\sweep_20_20K_2s_mono_eq.pcm";
//    char *bitInFileName = ".\\sweep_20_20K_2s_mono.pcm";
//
//    bitInFile = fopen( bitInFileName, "rb" );
//    bitOutFile = fopen( bitOutFileName, "wb" );
//
//    uint32_t counter = 0;
//    while(1) {
//        int16_t data;
//        size_t in_length = fread((void *)&data, sizeof(int16_t), 1, bitInFile);
//        if (in_length != 1) {
//            break;
//        }
//        data = do_eq(data/2);
//        fwrite((void *)&data, sizeof(int16_t), 1, bitOutFile);
//
//        counter++;
//        if ((counter % 256) == 0) {
//            printf("Tick: %d\r\n", counter);
//        }
//    }
//
//    fclose(bitInFile);
//    fclose(bitOutFile);
//}

void codec_test(void)
{
//    lc3_test();
    aac_test();
//    eq_test();
}
