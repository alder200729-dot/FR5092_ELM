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
#include "app_task.h"
extern xTimerFlag;
#if BLE_AGREEMENT
extern recorder_flag;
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
    pmu_charge_enable(PMU_CHG_CUR_204mA, PMU_CHG_END_VOL_4_1);
    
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

#if BLE_AGREEMENT
void app_event_task_bt(void)
{
    struct app_task_event *event;

    event = app_task_event_alloc(APP_TASK_BT_PAIRING, 0, false);
    if ( event )
    {
        app_task_event_post( event, false );
    }
}
#endif

void PMU_Charge_Monitor_IRQHandler(void)
{
    if (read_analog_status() & PMU_CHG_ACOK_STATUS_BIT)
    {
        printf("charge in...\r\n");
        
        /* The charger is connected. Check out action */
        pmu_charge_monitor_en(PMU_CHARGING_OUT);
        
        /* Check that the battery is full */
        pmu_battery_full_monitor_en(PMU_BATTERY_FULL);

        if(xTimerFlag)// Check the shutdown status of the equipment
        {
#if BLE_AGREEMENT
            recorder_flag = true;// recorder flag reset
            app_event_task_bt();
#endif
#if BLE_COMM_PROTOCOL
            app_ble_start_advertising(0);
#endif
#if LED_CONTROL
            led_timer_start();
#endif
#if ADC_BATTERY_CONVERSION
            adc_timer_start();
#endif
            pmu_set_pin_value(PMU_PIN_5, 0); 
            printf("power on\r\n");
            
        }

#if GHARGE_CONTROL
        charge_detection = true;

        if(system_prevent_sleep_get() == 0)
        {
            system_prevent_sleep_set(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
            printf("sleep Wakeup \r\n");
        }
#if LED_CONTROL
        // if(!app_event_get_record_state())
        // {
        //     LED_Set_Parameters(LED_RECORDER_ON);
        // }
        // else
        // {
        //     LED_Set_Parameters(LED_CHARGE_ONN);
        // }
        LED_Set_Parameters(LED_CHARGE_ONN);
        led_timer_start();
#endif
#if DEVICE_SLEEP
        standby_stop_countdown();
        sleed_stop_countdown();
#endif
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

        if(system_prevent_sleep_get() != 0 && app_event_get_record_state())
        {
            if(user_bt_get_state(0) == 0)
            {
                sleed_start_countdown();
                printf("spp disconnect start Sleep %d\r\n",user_bt_get_state(0));
            }
            standby_start_countdown();
            printf("start standby and sleep countdown\r\n");
        }

#if LED_CONTROL
        // if(!app_event_get_record_state())
        // {
        //     LED_Set_Parameters(LED_RECORDER_ON);
        // }
        // else
        // {
        //     LED_Set_Parameters(LED_RECORDER_OFF);
        // }
        led_timer_stop();
        LED_Set_Parameters(LED_STATE_OFF);
        app_event_task_led();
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
