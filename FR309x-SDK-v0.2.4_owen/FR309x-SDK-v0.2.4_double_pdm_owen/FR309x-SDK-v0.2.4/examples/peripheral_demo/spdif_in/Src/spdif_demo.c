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

uint32_t spdif_buffer[100];
    
/************************************************************************************
 * @fn      spdif_demo
 *
 * @brief   spdif demo
 */
void spdif_demo(void)
{
    GPIO_InitTypeDef SpdifIO;
    
    /* SPDIF io IN */
    /* A7: SPDIF_IN */
    SpdifIO.Pin  = GPIO_PIN_7;
    SpdifIO.Mode = GPIO_MODE_AF_PP;
    SpdifIO.Pull = GPIO_PULLDOWN;
    SpdifIO.Alternate = GPIO_FUNCTION_C;
    gpio_init(GPIOA, &SpdifIO);
    
    /* init SPDIF */
    __SYSTEM_SPDIF_CLK_SELECT_AUPLL();
    __SYSTEM_SPDIF_CLK_ENABLE();
    
    hspdif.Init.WorkMode = SPDIF_RX_MODE;
    hspdif.Init.MonoEn = SPDIF_FUNC_ENABLE;
    hspdif.Init.DataWidth = SPDIF_DATA_WIDTH_24BIT;
    hspdif.Init.TxSampleRate = SPDIF_SAMPLE_RATE_48000;
    hspdif.Init.Rx_ALFull_Threshold = 48;
    spdif_init(&hspdif);
    
    /* init codec */
    /* audio power enable */
    pmu_auldo_power_ctrl(true);
    
    __SYSTEM_CODEC_CLK_ENABLE();

    hcodec.Init.Codec_Output_sel         = OUTPUT_SELECT_DAC;
    hcodec.Init.Codec_Output_Routing_sel = OUTPUT_ROUTING_DACFFLR_DACFF01_GPF1_DRC;
    hcodec.Init.ADC_DataFormat    = CODEC_FIFO_FORMAT_24BIT;
    hcodec.Init.DAC_LR_DataFormat = CODEC_FIFO_FORMAT_24BIT;
    hcodec.Init.DAC_01_DataFormat = CODEC_FIFO_FORMAT_24BIT;
    
    hcodec.OutputConfig.DAC_ClockSource        = CODEC_CLOCK_SOURCE_24M_MODE;
    hcodec.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
    hcodec.OutputConfig.DAC_SampleRate         = CODEC_SAMPLE_RATE_48000;

    codec_init(&hcodec);
    
    codec_mute_output(1);
    
    while(1)
    {
        if (__SPDIF_GET_RAW_STS() & SPDIF_INT_ALFULL)
        {
            spdif_read_data(&hspdif, spdif_buffer, 48);

            codec_write_dac_fifo_left(spdif_buffer, 48);
        }
    }
}

void spdif_irq(void)
{
    SPDIF_IRQHandler(&hspdif);
}
