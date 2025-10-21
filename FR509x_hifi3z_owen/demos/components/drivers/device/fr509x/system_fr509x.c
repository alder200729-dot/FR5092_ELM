/*
  ******************************************************************************
  * @file    system_fr508xh_core0.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   Device Peripheral Access Layer System Source File.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  * 
  ******************************************************************************
*/
#include "fr509x.h"

static uint32_t System_CORE_HSCLK = 192000000;
static uint32_t System_SPLLCLK;
static uint32_t System_AUPLLCLK;

uint32_t SystemCoreClock = 192000000;
static uint32_t SystemDSPClock;

static uint32_t System_LPRCCLK = 57000;

/*********************************************************************
 * @fn      System_get_CoreClock/
 *          System_get_DSPClock/
 *          System_get_CORE_HSCLK/
 *          System_get_SPLLCLK/
 *          System_get_AUPLLCLK/
 *
 * @brief   get system clock.unit HZ.
 */
__RAM_CODE uint32_t system_get_CoreClock(void)
{
    return SystemCoreClock;
}
uint32_t system_get_DSPClock(void)
{
    return SystemDSPClock;
}
uint32_t system_get_CORE_HSCLK(void)
{
    return System_CORE_HSCLK;
}
uint32_t system_get_SPLLCLK(void)
{
    return System_SPLLCLK;
}
uint32_t system_get_AUPLLCLK(void)
{
    return System_AUPLLCLK;
}
uint32_t system_get_LPRCCLK(void)
{
    return System_LPRCCLK;
}
void system_set_LPRCCLK(uint32_t clk)
{
    System_LPRCCLK = clk;
}

/*********************************************************************
 * @fn      system_get_peripheral_clock
 *
 * @brief   get peripheral clock. unit HZ
 *
 * @param   fe_peripheral : peripheral select.
 *
 * @return  peripheral clock unit HZ.
 */
uint32_t system_get_peripheral_clock(per_clock_index_t peripheral)
{
    uint32_t PerClock;

    switch (peripheral)
    {
        case PER_CLK_UARTx:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.UART_CLK_SEL)
                PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV1.UART_CLK_DIV + 1);
            else
                PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV1.UART_CLK_DIV + 1);
        }break;
        
        case PER_CLK_GPIOx:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.GPIO_CLK_SEL)
                PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV1.GPIO_CLK_DIV + 1);
            else
                PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV1.GPIO_CLK_DIV + 1);
        }break;
        
        case PER_CLK_I2Cx:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.I2C_CLK_SEL)
                PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV1.I2C_CLK_DIV + 1);
            else
                PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV1.I2C_CLK_DIV + 1);
        }break;
        
        case PER_CLK_WDT:{
            PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV2.WDT_CLK_DIV + 1);
        }break;

        case PER_CLK_TIMER01:{
            PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV2.TIMER01_CLK_DIV + 1);
        }break;

        case PER_CLK_TIMER23:{
            PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV2.TIMER23_CLK_DIV + 1);
        }break;
        
        case PER_CLK_SPIS:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.SSIS_CLK_SEL)
               PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV0.SSIS_CLK_DIV + 1);
            else
               PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV0.SSIS_CLK_DIV + 1);
        }break;
        
        case PER_CLK_SPIMX8_0:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.SSIS_CLK_SEL)
               PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV0.MSPI0_CLK_DIV + 1);
            else
               PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV0.MSPI0_CLK_DIV + 1);
        }break;
                
        case PER_CLK_SPIMX8_1:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.SSIS_CLK_SEL)
               PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV0.MSPI1_CLK_DIV + 1);
            else
               PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV0.MSPI1_CLK_DIV + 1);
        }break;
        
        case PER_CLK_PWM:
        {
            /* clock from SPLL */
            if (SYSTEM->ClockSEL0.SSIS_CLK_SEL)
               PerClock = (system_get_SPLLCLK()/2) / (SYSTEM->BlockClockDIV2.PWM_CLK_DIV + 1);
            else
               PerClock = system_get_CORE_HSCLK() / (SYSTEM->BlockClockDIV2.PWM_CLK_DIV + 1);
        }break;

        default: PerClock = 0;break;
    }
    return PerClock;
}

