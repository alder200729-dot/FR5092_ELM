/*
  ******************************************************************************
  * @file    charge_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   charge module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "charge_demo.h"

#if GHARGE_CONTROL
#include "app_event_led.h"
#endif

#define read_analog_status()    ool_read(PMU_REG_ANA_STATUS)

/************************************************************************************
 * @fn      charge_demo
 *
 * @brief   charge demo
 */

#if GHARGE_CONTROL
bool charge_detection = false;
#endif

void charge_demo(void)
{
    uint32_t timeout_count = 1000;
    
    /* enable charge function, and set charge current & voltage. */
    pmu_charge_enable(PMU_CHG_CUR_204mA, PMU_CHG_END_VOL_4_3);
    
    while(timeout_count)
    {
        /* Check that the charger is connected */
        if (read_analog_status() & PMU_CHG_ACOK_STATUS_BIT)
        {   /* filter */
            system_delay_us(100);
            if (read_analog_status() & PMU_CHG_ACOK_STATUS_BIT)
            {   /* The charger is connected. Check out action */
                pmu_charge_monitor_en(PMU_CHARGING_OUT);

                /* Check that the battery is full */
                pmu_battery_full_monitor_en(PMU_BATTERY_FULL);
                
                break;
            }
        }
        else
        {   /* filter */
            system_delay_us(100);
            if ((read_analog_status() & PMU_CHG_ACOK_STATUS_BIT) == 0)
            {   /* The charger not connected. Check in action */
                pmu_charge_monitor_en(PMU_CHARGING_IN);
                
                break;
            }
        }
        
        timeout_count--;
        if (timeout_count == 0)
            printf("ACOK status timeout");
    }

    NVIC_EnableIRQ(PMU_IRQn);
    
    // while(1);
}

void PMU_Charge_Monitor_IRQHandler(void)
{
    if (read_analog_status() & PMU_CHG_ACOK_STATUS_BIT)
    {
        printf("charge in...\r\n");
        
        /* The charger is connected. Check out action */
        pmu_charge_monitor_en(PMU_CHARGING_OUT);
        
        /* Check that the battery is full */
        pmu_battery_full_monitor_en(PMU_BATTERY_FULL);

#if GHARGE_CONTROL
        charge_detection = true;

        if(system_prevent_sleep_get() == 0)
        {
            system_prevent_sleep_set(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
            printf("sleep Wakeup \r\n");
        }
#if LED_CONTROL
        if(app_audio_getrecoder_state())
        {
            LED_Set_Parameters(LED_RECORDER_ON);
        }
        else
        {
            LED_Set_Parameters(LED_CHARGE_ONN);
        }
#endif
        standby_stop_countdown();
        sleed_stop_countdown();
        //led_timer_start();
#endif
    }
    else
    {
        printf("charge out...\r\n");
        
        /* The charger not connected. Check in action */
        pmu_charge_monitor_en(PMU_CHARGING_IN);

#if GHARGE_CONTROL
        charge_detection = false;

        if(system_prevent_sleep_get() != 0)
        {
            if(user_bt_get_state(0) == 0)
            {
                sleed_start_countdown();
                printf("spp at connect cancel Sleep %d\r\n",user_bt_get_state(0));
            }
            standby_start_countdown();
            printf("start standby and sleep countdown\r\n");
        }

#if LED_CONTROL
        if(app_audio_getrecoder_state())
        {
            LED_Set_Parameters(LED_RECORDER_ON);
        }
        else
        {
            LED_Set_Parameters(LED_RECORDER_OFF);
        }
#endif
#endif
    }
}

#if GHARGE_CONTROL
uint8_t PMU_Battery_get_charge_state(void)
{
    return charge_detection;
}
#endif

void PMU_Battery_Full_IRQHandler(void)
{
    if (read_analog_status() & PMU_BATFULL_STATUS_BIT)
    {
        printf("full...\r\n");
        
        /* The battery is full. Check that the battery not full */
        pmu_battery_full_monitor_en(PMU_BATTERY_NOT_FULL);
    }
    else
    {
        printf("not full\r\n");

        /* The battery not full. Check that the battery is full */
        pmu_battery_full_monitor_en(PMU_BATTERY_FULL);
    }
}
