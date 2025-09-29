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

#define read_analog_status()    ool_read(PMU_REG_ANA_STATUS)

/************************************************************************************
 * @fn      charge_demo
 *
 * @brief   charge demo
 */
void charge_demo(void)
{
    uint32_t timeout_count = 1000;
    
    /* enable charge function, and set charge current & voltage. */
    pmu_charge_enable(PMU_CHG_CUR_103mA, PMU_CHG_END_VOL_4_1);
    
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
    
    while(1);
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
    }
    else
    {
        printf("charge out...\r\n");
        
        /* The charger not connected. Check in action */
        pmu_charge_monitor_en(PMU_CHARGING_IN);
    }
}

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
