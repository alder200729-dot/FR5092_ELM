/*
  ******************************************************************************
  * @file    iwdt_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   IWDT module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "iwdt_demo.h"
#include "app_task.h"
/************************************************************************************
 * @fn      iwdt_demo
 *
 * @brief   iwdt demo
 */
void iwdt_demo(enum_IWDT_Demo_t fe_Demo)
{
    iwdt_Init_t iwdt_handle;
    
    switch (fe_Demo)
    {
        case IWDT_WITHOUT_INTERRUPT:
        {
            /*
                brief description:
                First, The watchdog count decrement to 0. 
                And then the Timeout decrement to 0.
                If iwdt_Refresh() is not called, the system will reset.
            */
            iwdt_handle.iwdt_int_Enable = WDT_INT_DISABLE;
            iwdt_handle.iwdt_Timeout    = 0xFFF;
            iwdt_handle.iwdt_Count      = 32000 * 10;     // 32K, timeout 3s
            iwdt_init(iwdt_handle);
            
            iwdt_Enable();
        }break;
        
        case IWDT_WITH_INTERRUPT:
        {
            /*
                brief description:
                First, The watchdog count decrement to 0 trigger PMU_WDT interrupt. 
                And then the Timeout decrement to 0.
                If iwdt_Refresh() is not called, the system will reset.
            */
            iwdt_handle.iwdt_int_Enable = WDT_INT_ENABLE;
            iwdt_handle.iwdt_Timeout    = 0xFFF;
            iwdt_handle.iwdt_Count      = system_get_LPRCCLK() * 10;     // 32K, timeout 10s
            iwdt_init(iwdt_handle);
            
            iwdt_Enable();
            
            NVIC_EnableIRQ(PMU_IRQn);
        }break;
        
        default: break;
    }

    while(1)
    {
        // printf("this is runing\r\n");
        iwdt_Refresh();
        vTaskDelay(5000);
    }
}

void PMU_IWDT_IRQhandler(void)
{
    iwdt_Refresh();

    // printf("this is PMU_IWDT_IRQhandler\r\n");
}

void prvWatchdogTask(void *pvParameters) {
    iwdt_demo(IWDT_WITHOUT_INTERRUPT);
}

void iwdt_demo_int(void)
{
    xTaskCreate(prvWatchdogTask, "WatchdogTask", MONITOR_TASK_STACK_SIZE, NULL, MONITOR_TASK_PRIORITY, NULL);
}
