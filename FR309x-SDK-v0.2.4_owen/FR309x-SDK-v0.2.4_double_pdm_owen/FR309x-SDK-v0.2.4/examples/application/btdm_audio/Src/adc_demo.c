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
#include <string.h>
#include "FreeRTOS.h"
#include "adc_demo.h"
#include "app_task.h"
#include "driver_adc.h"
#include "timers.h"
#include "app_ble.h"


uint16_t CH_Data[10];

 /************************************************************************************
 * @fn      adc_demo
 *
 * @brief   adc demo
 */

#define ADC_MAX_VALUE 4095
#define VOLTAGE_DIVIDER_RATIO 4
#define BATTERY_MAX_VOLTAGE 4.2
#define BATTERY_MIN_VOLTAGE 3.0
xTimerHandle adc_state_timer;
float current_battery = 0.0;
#define read_analog_status()    ool_read(PMU_REG_ANA_STATUS)

float get_battery_percentage(float battery_voltage) {
    // 限制电压在最大最小电压范围内
    if (battery_voltage >= BATTERY_MAX_VOLTAGE) {
        return 100.0;
    } else if (battery_voltage <= BATTERY_MIN_VOLTAGE) {
        return 0.0;
    } else {
        // 计算电池电量百分比
        return (battery_voltage - BATTERY_MIN_VOLTAGE) / (BATTERY_MAX_VOLTAGE - BATTERY_MIN_VOLTAGE) * 100;
    }
}

float get_battery_voltage(uint32_t adc_value) {
    printf("adc_value = %d\r\n",adc_value);
    return ((float)adc_value / ADC_MAX_VALUE * 1.2 * VOLTAGE_DIVIDER_RATIO) * 4;
}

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
            ADC_Config.HardTriggerConfig.ADC_Convert_Mode = ADC_SINGLE_MODE;
            
            adc_init(ADC_Config);

            /*
                1/4VBAT maping Channel0
                An internal 1.2V reference source is recommended
            */            
            adc_set_channel_maping(0, ADC_CHANNEL_MAP_VBAT);
            
            adc_convert_start();
            
            // while(1)
            // {
            //     vTaskDelay(5000);
            //     if (adc_get_channel_valid_status(0))
            //     {
            //         printf("VBAT11 = %d\r\n",adc_get_channel_data(0));
            //         printf("VBAT22 = %f \r\n", get_battery_voltage(adc_get_channel_data(0)));
            //         printf("1/4 VBAT = %f \r\n", get_battery_percentage(get_battery_voltage(adc_get_channel_data(0))));
            //     }
            // }
            // if (adc_get_channel_valid_status(0))
            // {
            //     printf("111111 VBAT = %d\r\n",adc_get_channel_data(0));
            //     printf("222222 VBAT = %f \r\n", get_battery_voltage(adc_get_channel_data(0)));
            //     printf("1/4 VBAT = %f \r\n", get_battery_percentage(get_battery_voltage(adc_get_channel_data(0))));
            // }
            // printf("33333 VBAT = %d\r\n",adc_get_channel_data(0));
            // printf("444444 VBAT = %f \r\n", get_battery_voltage(adc_get_channel_data(0)));

            printf("valid_status = %d \r\n",  adc_get_channel_valid_status(0));
            if (read_analog_status() & PMU_BATFULL_STATUS_BIT)
            {
               current_battery = 100;
            //    if(user_bt_get_state(0) == 0 && app_event_get_record_state() && PMU_Battery_get_charge_state())
            //    {
            //       sleed_start_countdown();
            //    }

            }
            else
            {
                current_battery = get_battery_percentage(get_battery_voltage(adc_get_channel_data(0)));
            }
            printf("VBAT = %f \r\n", current_battery);
        }break;        
    }
}

int adc_get_current_battery(void)
{
    return (int)current_battery;
}

#if ADC_BATTERY_CONVERSION
void app_event_task_battery(void)
{
    struct app_task_event *event;

    event = app_task_event_alloc(APP_TASK_EVENT_BATTERY, 0, false);
    if ( event )
    {
        app_task_event_post_battery( event, false );
    }
}

void app_event_task_battery_callback(void)
{
    adc_demo(ADC_HARDWARE_TRIGGER_1_4_VBAT_LOOP_MODE);
}
#endif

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

void adc_state_update_handler( TimerHandle_t xTimer )
{
    // adc_demo(ADC_HARDWARE_TRIGGER_1_4_VBAT_LOOP_MODE);
#if ADC_BATTERY_CONVERSION
    app_event_task_battery();
#endif
    app_ble_update_battery();
}


void adc_timer_start(void)
{
    // adc_convert_stop();
    xTimerChangePeriod(adc_state_timer, 180000,0);
    xTimerStart(adc_state_timer,0);
}

void adc_timer_stop(void)
{
    xTimerStop(adc_state_timer,0);
}


void adc_event_init(void)
{
     adc_state_timer = xTimerCreate("adc_state_timer", 180000, pdTRUE, NULL, adc_state_update_handler);
}
