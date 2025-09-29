/*
  ******************************************************************************
  * @file    main.c
  * @author  FreqChip Firmware Team
  * @brief   main source File.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "fr30xx.h"

#define AUDIO_BUFFER_SIZE       1024

#define AUDIO_SOURCE        0
#define AUDIO_SINK          1
#if (AUDIO_SOURCE + AUDIO_SINK) != 1
#error "UNSUPPORTED CONFIGURATION"
#endif

#define SAMPLE_RATE_96000       96000
#define SAMPLE_RATE_48000       48000
#define SAMPLE_RATE_44100       44100
#define SAMPLE_RATE_16000       16000
#define SAMPLE_RATE_8000        8000

#define SAMPLE_RATE             SAMPLE_RATE_16000

I2S_HandleTypeDef  hi2s;
I2S_HandleTypeDef  hi2s1;

static uint32_t mic_in_buffer[AUDIO_BUFFER_SIZE];
static uint32_t i2s_in_buffer[AUDIO_BUFFER_SIZE];

static uint32_t mic_in_write_pos = 0;
static uint32_t mic_in_read_pos = AUDIO_BUFFER_SIZE >> 1;
static uint32_t i2s_in_write_pos = 0;
static uint32_t i2s_in_read_pos = AUDIO_BUFFER_SIZE >> 1;

/* hardware handlers */
static UART_HandleTypeDef Uart3_handle;

int fputc(int c, FILE *fp)
{
    uart_transmit(&Uart3_handle, (void *)&c, 1);

    return c;
}

static void i2s_rx_callback(I2S_HandleTypeDef *i2s_handle)
{
    static uint32_t i2s_rx_sample_counter = 0;

    for (uint32_t i=0; i<I2S_FIFO_HALF_DEPTH; i++) {
        i2s_in_buffer[i2s_in_write_pos++] = i2s_handle->I2Sx->DATA_L;
    }
    if (i2s_in_write_pos >= AUDIO_BUFFER_SIZE) {
        i2s_in_write_pos = 0;
    }

    i2s_rx_sample_counter += I2S_FIFO_HALF_DEPTH;
    if (i2s_rx_sample_counter >= SAMPLE_RATE) {
        i2s_rx_sample_counter -= SAMPLE_RATE;
        printf("1");
    }
}

static void i2s_tx_callback(I2S_HandleTypeDef *i2s_handle)
{
    static uint32_t i2s_tx_sample_counter = 0;

    for (uint32_t i=0; i<I2S_FIFO_HALF_DEPTH; i++) {
        i2s_handle->I2Sx->DATA_L = mic_in_buffer[mic_in_read_pos++];
    }
    if (mic_in_read_pos >= AUDIO_BUFFER_SIZE) {
        mic_in_read_pos = 0;
    }
    
    i2s_tx_sample_counter += I2S_FIFO_HALF_DEPTH;
    if (i2s_tx_sample_counter >= SAMPLE_RATE) {
        i2s_tx_sample_counter -= SAMPLE_RATE;
        printf("2");
    }
}

static void __asrc_init(void)
{
#if AUDIO_SINK == 1
    __SYSTEM_CODEC_CLK_ENABLE();
    
    CODEC->Reset.s.Rst_ASRC0 = 1;
    CODEC->ASRC[0].SysCfg.MUTE = 1;
    CODEC->ASRC[0].SysCfg.BYPASS = 0;
    
    /* from APB I2S0 RX */
    __CODEC_ASRC0_SOURCE_SELECT(6);
    
    /*
     * 48K series: AUPLL 196,608,000 Hz
     * 44.1K series: AUPLL 180,633,600 Hz
     */
    __CODEC_SET_AUPLL_DIV_SAMPLE(8);
    
    /* set sample clock source to AUPLL2 */
    CODEC->ASRC[0].OutputSR.CLK_SRC = 1;
#if SAMPLE_RATE == SAMPLE_RATE_96000
    CODEC->ASRC[0].OutputSR.DIV = 255;
#elif SAMPLE_RATE == SAMPLE_RATE_48000
    CODEC->ASRC[0].OutputSR.DIV = 511;
#elif SAMPLE_RATE == SAMPLE_RATE_16000
    CODEC->ASRC[0].OutputSR.DIV = 1535;
#elif SAMPLE_RATE == SAMPLE_RATE_8000
    CODEC->ASRC[0].OutputSR.DIV = 3071;
#elif SAMPLE_RATE == SAMPLE_RATE_44100
    CODEC->ASRC[0].OutputSR.DIV = 511;
#else
#error "unsupported configure"
#endif

    /* set working clock source to AUPLL1 */
    __CODEC_SET_AUPLL_DIV_ASRC(4);
    CODEC->ASRC[0].ClkCfg.CLK_SRC = 1;

    __CODEC_ASRC0_CLK_ENABLE();
    CODEC->Reset.s.Rst_ASRC0 = 1;
    for(volatile uint32_t i=0; i<20; i++);
    CODEC->Reset.s.Rst_ASRC0 = 0;
    __CODEC_ASRC0_INPUT_SAMPLE_CLK_ENABLE();
    __CODEC_ASRC0_OUTPUT_SAMPLE_CLK_ENABLE();
    __CODEC_ASRC0_OUT_LVD_CLK_ENABLE();
    __CODEC_ASRC0_ENABLE();
    CODEC->ASRC[0].SysCfg.MUTE = 0;
#endif
}

static void __i2s_init(void)
{
#if AUDIO_SINK == 1
    __SYSTEM_I2S0_CLK_ENABLE();
    __SYSTEM_I2S_CLK_SELECT_AUPLL();
    __SYSTEM_I2S_CLK_DIV(6);

    hi2s.I2Sx = I2S0;
    hi2s.Init.Mode = I2S_MODE_SLAVE;
    hi2s.Init.Standard = I2S_STANDARD_PHILIPS;
    hi2s.Init.DataFormat = I2S_DATA_FORMAT_16BIT;
    hi2s.Init.BCLKDIV = 12;
    hi2s.Init.ChannelLength = 50;
    hi2s.Init.AudioFreq = I2S_AUDIOFREQ_48000;
    i2s_init(&hi2s);
    hi2s.RxIntCallback = i2s_rx_callback;
    i2s_receive_IT(&hi2s);
    NVIC_EnableIRQ(I2S0_IRQn);
#endif

#if AUDIO_SOURCE == 1
    __SYSTEM_I2S2_CLK_ENABLE();
    __SYSTEM_I2S_CLK_SELECT_AUPLL();
    __SYSTEM_I2S_CLK_DIV(16);

    hi2s1.I2Sx = I2S2;
    hi2s1.Init.Mode = I2S_MODE_MASTER;
    hi2s1.Init.Standard = I2S_STANDARD_PHILIPS;
    hi2s1.Init.DataFormat = I2S_DATA_FORMAT_16BIT;
#if SAMPLE_RATE == SAMPLE_RATE_96000
    hi2s1.Init.BCLKDIV = 2;
    hi2s1.Init.ChannelLength = 32;
    hi2s1.Init.AudioFreq = I2S_AUDIOFREQ_96000;
#elif SAMPLE_RATE == SAMPLE_RATE_48000
    hi2s1.Init.BCLKDIV = 4;
    hi2s1.Init.ChannelLength = 32;
    hi2s1.Init.AudioFreq = I2S_AUDIOFREQ_48000;
#elif SAMPLE_RATE == SAMPLE_RATE_16000
    hi2s1.Init.BCLKDIV = 12;
    hi2s1.Init.ChannelLength = 32;
    hi2s1.Init.AudioFreq = I2S_AUDIOFREQ_16000;
#elif SAMPLE_RATE == SAMPLE_RATE_8000
    hi2s1.Init.BCLKDIV = 24;
    hi2s1.Init.ChannelLength = 32;
    hi2s1.Init.AudioFreq = I2S_AUDIOFREQ_8000;
#elif SAMPLE_RATE == SAMPLE_RATE_44100
    hi2s1.Init.BCLKDIV = 4;
    hi2s1.Init.ChannelLength = 32;
    hi2s1.Init.AudioFreq = I2S_AUDIOFREQ_44100;
#else
#error "unsupported configure"
#endif
    i2s_init(&hi2s1);
    hi2s1.TxIntCallback = i2s_tx_callback;
    i2s_transmit_IT(&hi2s1);
    NVIC_EnableIRQ(I2S2_IRQn);
#endif
}

static void __codec_init(void)
{
    CODEC_HandleTypeDef codec_handle;
    CODEC_HandleTypeDef *CODEC_h = &codec_handle;
    
    ool_write(0xc3, 0x27);

    __SYSTEM_CODEC_CLK_ENABLE();
    /* general configuration */
    CODEC->CodecAna0 = 0x00004080;
    CODEC->CodecAna1 = 0x47628100;
    CODEC->CodecAna2 = 0x000d1FCF;
    CODEC->CodecAna3 = 0x04000000;
    CODEC_h->Init.ADC_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    CODEC_h->Init.DAC_LR_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    CODEC_h->Init.DAC_01_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    
    __CODEC_SET_AUPLL_DIV_SAMPLE(8);
    
    /* input configuration */
    CODEC_h->Init.Codec_Input_sel = INPUT_SELECT_ADC;
    CODEC_h->Init.Codec_Input_Routing_sel = INPUT_ROUTING_GPF0_ALC_ADCFF;
    CODEC_h->InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
#if SAMPLE_RATE == SAMPLE_RATE_96000
    CODEC_h->InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_96000;
#elif SAMPLE_RATE == SAMPLE_RATE_48000
    CODEC_h->InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_48000;
#elif SAMPLE_RATE == SAMPLE_RATE_16000
    CODEC_h->InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_16000;
#elif SAMPLE_RATE == SAMPLE_RATE_8000
    CODEC_h->InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_8000;
#elif SAMPLE_RATE == SAMPLE_RATE_44100
    CODEC_h->InputConfig.ADC_SampleRate = CODEC_SAMPLE_RATE_44100;
#else
#error "unsupported configure"
#endif
    CODEC_h->InputConfig.ADC_ClockSource = CODEC_CLOCK_SOURCE_AUPLL;

    /* output configuration */
    CODEC_h->Init.Codec_Output_sel = OUTPUT_SELECT_DAC;
    CODEC_h->Init.Codec_Output_Routing_sel = OUTPUT_ROUTING_DACFFLR_GPF1_DRC;
    CODEC_h->OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
#if SAMPLE_RATE == SAMPLE_RATE_96000
    CODEC_h->OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_96000;
#elif SAMPLE_RATE == SAMPLE_RATE_48000
    CODEC_h->OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_48000;
#elif SAMPLE_RATE == SAMPLE_RATE_16000
    CODEC_h->OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_16000;
#elif SAMPLE_RATE == SAMPLE_RATE_8000
    CODEC_h->OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_8000;
#elif SAMPLE_RATE == SAMPLE_RATE_44100
    CODEC_h->OutputConfig.DAC_SampleRate = CODEC_SAMPLE_RATE_44100;
#else
#error "unsupported configure"
#endif
    CODEC_h->OutputConfig.DAC_ClockSource = CODEC_CLOCK_SOURCE_AUPLL;

    codec_init(CODEC_h);
#if AUDIO_SOURCE == 1
    __CODEC_ADCFF_L_FULL_THRESHOLD(CODEC_FIFO_HALF_DEPTH);
    __CODEC_ADCFF_R_FULL_THRESHOLD(CODEC_FIFO_HALF_DEPTH);
    codec_int_enable(CODEC_INT_ADCFF_L_FULL | CODEC_INT_ADCFF_L_AFULL);
    codec_Set_ADC_Volume(0x8000);
#endif
#if AUDIO_SINK == 1
    codec_int_enable(CODEC_INT_DACFF_L_EMPTY | CODEC_INT_DACFF_L_AEMPTY);
    codec_Set_DAC_Volume(0x8000);
#endif

    codec_mute_output(1);
    
    NVIC_EnableIRQ(CODEC_IRQn);
}

__RAM_CODE static void aupll_init(void)
{
#if SAMPLE_RATE == SAMPLE_RATE_44100
    /* set PLL to 180,633,600 Hz */
    System_ClkConfig_t sys_clk_cfg;

    sys_clk_cfg.AUPLL_CFG.PLL_N = 7;
    sys_clk_cfg.AUPLL_CFG.PLL_M = 34497;
    sys_clk_cfg.AUPLL_CFG.PowerEn = 1;
    System_AUPLL_config(&sys_clk_cfg.AUPLL_CFG, 1000);
#elif SAMPLE_RATE == SAMPLE_RATE_96000    \
        || SAMPLE_RATE == SAMPLE_RATE_48000    \
        || SAMPLE_RATE == SAMPLE_RATE_16000 \
        || SAMPLE_RATE == SAMPLE_RATE_8000
    /* set PLL to 196,608,000 Hz */
    System_ClkConfig_t sys_clk_cfg;

    sys_clk_cfg.AUPLL_CFG.PLL_N = 8;
    sys_clk_cfg.AUPLL_CFG.PLL_M = 12582;
    sys_clk_cfg.AUPLL_CFG.PowerEn = 1;
    System_AUPLL_config(&sys_clk_cfg.AUPLL_CFG, 1000);
#else
#error "unsupported configure"
#endif
}

int main(void)
{
    GPIO_InitTypeDef gpio_config;
    
    system_delay_us(1000000);
    pmu_init();

    system_cache_enable(true);

    for(int i = 0; i < AUDIO_BUFFER_SIZE; i++)
    {
        mic_in_buffer[i] = 0;
        i2s_in_buffer[i] = 0;
    }
    
    /* I2S0 */
    SYSTEM->PortB_L_FuncMux &= ~(0x0000FFFF);
    SYSTEM->PortB_L_FuncMux |=  (0x0000BBBB);
    
    /* I2S1 */
    SYSTEM->PortC_L_FuncMux &= ~(0x0000FFFF);
    SYSTEM->PortC_L_FuncMux |=  (0x0000BBBB);
    
    /* I2S2 */
//    SYSTEM->PortD_L_FuncMux &= ~(0x0000FFFF);
//    SYSTEM->PortD_L_FuncMux |=  (0x0000BBBB);
    SYSTEM->PortC_H_FuncMux &= ~(0xFFFF0000);
    SYSTEM->PortC_H_FuncMux |=  (0xBBBB0000);
    
    /* configure PB4 and PB5 to UART3 function */
    gpio_config.Pin = GPIO_PIN_4 | GPIO_PIN_5;
    gpio_config.Mode = GPIO_MODE_AF_PP;
    gpio_config.Pull = GPIO_PULLUP;
    gpio_config.Alternate = GPIO_FUNCTION_1;
    gpio_init(GPIOB, &gpio_config);

    /* UART3: used for Log and AT command */
    __SYSTEM_UART3_CLK_ENABLE();
    Uart3_handle.UARTx = UART3;
    Uart3_handle.Init.BaudRate   = 921600;
    Uart3_handle.Init.DataLength = UART_DATA_LENGTH_8BIT;
    Uart3_handle.Init.StopBits   = UART_STOPBITS_1;
    Uart3_handle.Init.Parity     = UART_PARITY_NONE;
    Uart3_handle.Init.FIFO_Mode  = UART_FIFO_ENABLE;
    Uart3_handle.TxCpltCallback  = NULL;
    Uart3_handle.RxCpltCallback  = NULL;
    uart_init(&Uart3_handle);

    aupll_init();

    __i2s_init();
    __codec_init();
    __asrc_init();
    
    __enable_irq();
    while(1);
}

void i2s0_irq(void)
{
    i2s_IRQHandler(&hi2s);
}

void i2s1_irq(void)
{
    i2s_IRQHandler(&hi2s);
}

void i2s2_irq(void)
{
    i2s_IRQHandler(&hi2s1);
}

void codec_irq(void)
{
    uint32_t status;
    static uint32_t adc_in_sample_count = 0, dac_out_sample_count = 0;
    
    status = __CODEC_GET_INT_STATUS();
    
    if (status & (CODEC_INT_ADCFF_L_AFULL | CODEC_INT_ADCFF_L_FULL)) {
        for (uint32_t i=0; i<CODEC_FIFO_HALF_DEPTH; i++) {
            uint16_t data;
            data = CODEC->ADCDataL;
            uint32_t data_u32;
            data_u32 = data | (data << 16);
            mic_in_buffer[mic_in_write_pos++] = data_u32;
        }
        if (mic_in_write_pos >= AUDIO_BUFFER_SIZE) {
            mic_in_write_pos = 0;
        }
        
        adc_in_sample_count += CODEC_FIFO_HALF_DEPTH;
        if (adc_in_sample_count >= SAMPLE_RATE) {
            adc_in_sample_count -= SAMPLE_RATE;
            printf("3");
        }
    }
    
    if (status & (CODEC_INT_DACFF_L_AEMPTY | CODEC_INT_DACFF_L_EMPTY)) {
        for (uint32_t i=0; i<CODEC_FIFO_HALF_DEPTH; i++) {
            CODEC->DACLRDataL = i2s_in_buffer[i2s_in_read_pos++];
        }
        if (i2s_in_read_pos >= AUDIO_BUFFER_SIZE) {
            i2s_in_read_pos = 0;
        }
        
        dac_out_sample_count += CODEC_FIFO_HALF_DEPTH;
        if (dac_out_sample_count >= SAMPLE_RATE) {
            dac_out_sample_count -= SAMPLE_RATE;
            printf("4");
        }
    }
}
