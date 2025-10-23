/*
  ******************************************************************************
  * @file    codec_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   codec module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "codec_demo.h"

CODEC_HandleTypeDef CODEC_handle;

uint16_t ADCBuffer[48];

 /************************************************************************************
 * @fn      codec_demo
 *
 * @brief   codec demo
 */
void codec_demo(void)
{
    /* audio power enable */
    pmu_auldo_power_ctrl(true);
    
    __SYSTEM_CODEC_CLK_ENABLE();
    
    __CODEC_SET_AUPLL_DIV_SAMPLE(8);
    
    CODEC_handle.Init.Codec_Input_sel          = INPUT_SELECT_ADC;
    CODEC_handle.Init.Codec_Input_Routing_sel  = INPUT_ROUTING_ASRC0_GPF0_ALC_ADCFF;
    CODEC_handle.Init.Codec_Output_sel         = OUTPUT_SELECT_DAC;
    CODEC_handle.Init.Codec_Output_Routing_sel = OUTPUT_ROUTING_DACFFLR_ASRC1_GPF1_DRC;
    CODEC_handle.Init.ADC_DataFormat    = CODEC_FIFO_FORMAT_16BIT;
    CODEC_handle.Init.DAC_LR_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    CODEC_handle.Init.DAC_01_DataFormat = CODEC_FIFO_FORMAT_16BIT;
    
    CODEC_handle.InputConfig.ADC_ClockSource        = CODEC_CLOCK_SOURCE_AUPLL;
    CODEC_handle.InputConfig.ADC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
    CODEC_handle.InputConfig.ADC_SampleRate         = CODEC_SAMPLE_RATE_44100;

    CODEC_handle.OutputConfig.DAC_ClockSource        = CODEC_CLOCK_SOURCE_AUPLL;
    CODEC_handle.OutputConfig.DAC_Oversampling_Level = CODEC_OVERSAMPLING_HIGH;
    CODEC_handle.OutputConfig.DAC_SampleRate         = CODEC_SAMPLE_RATE_44100;

    codec_init(&CODEC_handle);

    __CODEC_ADCFF_L_FULL_THRESHOLD(44);
    __CODEC_ADCFF_R_FULL_THRESHOLD(44);

    codec_mute_output(1);
    
    while(1)
    {
        if (__CODEC_GET_INT_STATUS() & CODEC_INT_ADCFF_L_AFULL)
        {
            codec_read_adc_fifo_left(ADCBuffer, 44);
            codec_write_dac_fifo_left(ADCBuffer, 44);
        } 
    }
}
