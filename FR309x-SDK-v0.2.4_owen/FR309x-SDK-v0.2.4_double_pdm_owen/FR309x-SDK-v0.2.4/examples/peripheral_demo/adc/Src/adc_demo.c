/*
  ******************************************************************************
  * @file    adc_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   ADC module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "adc_demo.h"

uint16_t CH_Data[10];

 /************************************************************************************
 * @fn      adc_demo
 *
 * @brief   adc demo
 */
void adc_demo(enum_ADC_Demo_t fe_demo)
{
    adc_InitConfig_t ADC_Config;

    __SYSTEM_ADC_CLK_ENABLE();
    
    pmu_adc_power_ctrl(true);
    pmu_adc_vbe_power_ctrl(true);

    switch(fe_demo)
    {
        case ADC_SOFTWARE_TRIGGER_MODE:
        {
            ADC_Config.ADC_Reference   = ADC_REF_IOLDO;
            ADC_Config.ADC_TriggerMode = ADC_SOFTWARE_TRIGGER;

            /*
                Conversion source : PMU_IO4~PMU_IO7 1/4VBAT VBE
                maping source     : Channel0~Channel7
                PMU_IO4 maping Channel0
                PMU_IO5 maping Channel1
                PMU_IO6 maping Channel2
                PMU_IO7 maping Channel3
                1/4VBAT maping Channel4
                    VBE maping Channel5
            */
            adc_set_channel_maping(0, ADC_CHANNEL_MAP_PMU_P4);
            adc_set_channel_maping(1, ADC_CHANNEL_MAP_PMU_P5);
            adc_set_channel_maping(2, ADC_CHANNEL_MAP_PMU_P6);
            adc_set_channel_maping(3, ADC_CHANNEL_MAP_PMU_P7);
            adc_set_channel_maping(4, ADC_CHANNEL_MAP_VBAT);
            adc_set_channel_maping(5, ADC_CHANNEL_MAP_VBE);
            
            adc_init(ADC_Config);
            
            while(1)
            {
                for(int i = 0; i < 6; i++)
                {
                    adc_soft_trigger_convert(i);
                    while(!adc_get_channel_valid_status(i));

                    CH_Data[i] = adc_get_channel_data(i);
                    
                    printf("Channel:%d, DATA:%d\r\n", i, CH_Data[i]);
                }
            }
        }break;

        case ADC_HARDWARE_TRIGGER_LOOP_MODE:
        {
            ADC_Config.ADC_Reference   = ADC_REF_IOLDO;
            ADC_Config.ADC_TriggerMode = ADC_HARDWARE_TRIGGER;
            ADC_Config.HardTriggerConfig.ADC_Channel_Max  = 6;
            ADC_Config.HardTriggerConfig.ADC_Convert_Mode = ADC_LOOP_MODE;
            
            adc_init(ADC_Config);

            /*
                Conversion source : PMU_IO4~PMU_IO7 1/4VBAT VBE
                maping source     : Channel0~Channel7
                PMU_IO4 maping Channel0
                PMU_IO5 maping Channel1
                PMU_IO6 maping Channel2
                PMU_IO7 maping Channel3
                1/4VBAT maping Channel4
                    VBE maping Channel5
            */            
            adc_set_channel_maping(0, ADC_CHANNEL_MAP_PMU_P4);
            adc_set_channel_maping(1, ADC_CHANNEL_MAP_PMU_P5);
            adc_set_channel_maping(2, ADC_CHANNEL_MAP_PMU_P6);
            adc_set_channel_maping(3, ADC_CHANNEL_MAP_PMU_P7);
            adc_set_channel_maping(4, ADC_CHANNEL_MAP_VBAT);
            adc_set_channel_maping(5, ADC_CHANNEL_MAP_VBE);
            
            adc_convert_start();
            
            while(1)
            {
                for (int i = 0; i < 6; i++)
                {
                    if (adc_get_channel_valid_status(i))
                    {
                        CH_Data[i] = adc_get_channel_data(i);
                        printf("Channel:%d, DATA:%d\r\n", i, CH_Data[i]);
                    }
                }
            }
        }break;

        case ADC_HARDWARE_TRIGGER_IT_MODE:
        {
            ADC_Config.ADC_Reference   = ADC_REF_IOLDO;
            ADC_Config.ADC_TriggerMode = ADC_HARDWARE_TRIGGER;
            ADC_Config.HardTriggerConfig.ADC_Channel_Max  = 6;
            ADC_Config.HardTriggerConfig.ADC_Convert_Mode = ADC_LOOP_MODE;

            adc_init(ADC_Config);

            /*
                Conversion source : PMU_IO4~PMU_IO7 1/4VBAT VBE
                maping source     : Channel0~Channel7
                PMU_IO4 maping Channel0
                PMU_IO5 maping Channel1
                PMU_IO6 maping Channel2
                PMU_IO7 maping Channel3
                1/4VBAT maping Channel4
                    VBE maping Channel5
            */ 
            adc_set_channel_maping(0, ADC_CHANNEL_MAP_PMU_P4);
            adc_set_channel_maping(1, ADC_CHANNEL_MAP_PMU_P5);
            adc_set_channel_maping(2, ADC_CHANNEL_MAP_PMU_P6);
            adc_set_channel_maping(3, ADC_CHANNEL_MAP_PMU_P7);
            adc_set_channel_maping(4, ADC_CHANNEL_MAP_VBAT);
            adc_set_channel_maping(5, ADC_CHANNEL_MAP_VBE);

            adc_convert_start_IT();
            
            NVIC_EnableIRQ(ADC_IRQn);

            while(1);
        }break;
        
        case ADC_HARDWARE_TRIGGER_1_4_VBAT_LOOP_MODE:
        {
            ADC_Config.ADC_Reference   = ADC_REF_1P2V;
            ADC_Config.ADC_TriggerMode = ADC_HARDWARE_TRIGGER;
            ADC_Config.HardTriggerConfig.ADC_Channel_Max  = 1;
            ADC_Config.HardTriggerConfig.ADC_Convert_Mode = ADC_LOOP_MODE;
            
            adc_init(ADC_Config);

            /*
                1/4VBAT maping Channel0
                An internal 1.2V reference source is recommended
            */            
            adc_set_channel_maping(0, ADC_CHANNEL_MAP_VBAT);
            
            adc_convert_start();
            
            while(1)
            {
                if (adc_get_channel_valid_status(0))
                {
                    printf("1/4 VBAT = %d \r\n", adc_get_channel_data(0));
                }
            }
        }break;        
    }
}

void adc_irq(void)
{
    for (int i = 0; i < 6; i++)
    {
        if (adc_get_channel_valid_status(i))
        {
            printf("int channel: %d, DATA:%d\r\n", i, adc_get_channel_data(i));
        }
    }
}
