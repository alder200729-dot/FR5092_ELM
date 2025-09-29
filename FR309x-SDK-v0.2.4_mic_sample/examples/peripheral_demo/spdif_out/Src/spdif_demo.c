/*
  ******************************************************************************
  * @file    spdif_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2024
  * @brief   SPDIF module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "spdif_demo.h"

SPDIF_HandleTypeDef hspdif;
CODEC_HandleTypeDef hcodec;

int16_t pcm_sin[]={0,13015,23780,30433,31824,27712,18809,6653,-6653,-18809, -27712,-31824,-30433,-23780,-13015,-1};

uint32_t ADCBuffer[480];
    
/************************************************************************************
 * @fn      spdif_demo
 *
 * @brief   spdif demo
 */
void spdif_demo(void)
{
    GPIO_InitTypeDef SpdifIO;
    
    /* SPDIF io OUT */
    /* A6: SPDIF_OUT */
    SpdifIO.Pin  = GPIO_PIN_6;
    SpdifIO.Mode = GPIO_MODE_AF_PP;
    SpdifIO.Pull = GPIO_PULLDOWN;
    SpdifIO.Alternate = GPIO_FUNCTION_C;
    gpio_init(GPIOA, &SpdifIO);

    // sample_rate 192K. 
    // 4 = round(clock/(128*192000)) - 1
    // clock = 122.88MHz

    // sample_rate 48K. 
    // 4 = round(clock/(128*48000)) - 1
    // clock = 30.72MHz

    // sample_rate 44.1K. 
    // 4 = round(clock/(128*44100)) - 1
    // clock = 28.224MHz

    // sample_rate 16K. 
    // 4 = round(clock/(128*16000)) - 1
    // clock = 10.24MHz
    
    /* init SPDIF */
    __SYSTEM_SPDIF_CLK_SELECT_AUPLL();
    __SYSTEM_SPDIF_CLK_DIV(3);
    __SYSTEM_SPDIF_CLK_ENABLE();
    
    hspdif.Init.WorkMode = SPDIF_TX_MODE;
    hspdif.Init.MonoEn = SPDIF_FUNC_ENABLE;
    hspdif.Init.DataWidth = SPDIF_DATA_WIDTH_24BIT;
    hspdif.Init.TxSampleRate = SPDIF_SAMPLE_RATE_48000;
    hspdif.Init.Tx_ALEmpty_Threshold = 48;
    spdif_init(&hspdif);
    
    /* init codec */
    /* audio power enable */
    pmu_auldo_power_ctrl(true);
    
    __SYSTEM_CODEC_CLK_ENABLE();

    hcodec.Init.Codec_Input_sel          = INPUT_SELECT_ADC;
    hcodec.Init.Codec_Input_Routing_sel  = INPUT_ROUTING_ASRC0_GPF0_ALC_ADCFF;
    hcodec.Init.ADC_DataFormat           = CODEC_FIFO_FORMAT_24BIT;
    
    hcodec.InputConfig.ADC_ClockSource        = CODEC_CLOCK_SOURCE_24M_MODE;
    hcodec.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
    hcodec.InputConfig.ADC_SampleRate         = CODEC_SAMPLE_RATE_48000;

    codec_init(&hcodec);
    
    codec_Set_ADC_Volume(0x2000*8);
    
    __CODEC_ADCFF_L_FULL_THRESHOLD(48);
    __CODEC_ADCFF_R_FULL_THRESHOLD(48);
    
    codec_mute_output(0);
    
    while(1)
    {
        if (__CODEC_GET_INT_STATUS() & CODEC_INT_ADCFF_L_AFULL)
        {
            codec_read_adc_fifo_left(ADCBuffer, 48);
            spdif_send_data(&hspdif, ADCBuffer, 48);
        }
    }
}

void spdif_irq(void)
{
    SPDIF_IRQHandler(&hspdif);
}
