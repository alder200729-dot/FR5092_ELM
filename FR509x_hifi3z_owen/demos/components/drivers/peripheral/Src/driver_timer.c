/*
  ******************************************************************************
  * @file    driver_timer.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   Timer module driver.
  *          This file provides firmware functions to manage the Timer peripheral
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "driver_timer.h"

/************************************************************************************
 * @fn      timer_init
 *
 * @brief   timer initialize.
 *
 * @param   TIMERx: Timer handle.
 *          fu32_LoadCount: Timer Load Count.
 */
void timer_init(struct_Timer_t *TIMERx, uint32_t fu32_LoadCount)
{
    TIMERx->LoadCount = fu32_LoadCount;

    TIMERx->Control.MODE = 1;
}

void timer_reload(struct_Timer_t *TIMERx, uint32_t fu32_LoadCount)
{

}

/************************************************************************************
 * @fn      timer_int_enable
 *
 * @brief   timer interrupt enable.
 *
 * @param   TIMERx: Timer handle.
 */
void timer_int_enable(struct_Timer_t *TIMERx)
{
    TIMERx->Control.INT_MASK = 0;
}

/************************************************************************************
 * @fn      timer_int_disable
 *
 * @brief   timer interrupt disable.
 *
 * @param   TIMERx: Timer handle.
 */
void timer_int_disable(struct_Timer_t *TIMERx)
{
    TIMERx->Control.INT_MASK = 1;
}

/************************************************************************************
 * @fn      timer_int_clear
 *
 * @brief   timer interrupt status clear.
 *
 * @param   TIMERx: Timer handle.
 */
void timer_int_clear(struct_Timer_t *TIMERx)
{
    uint32_t lu32_TempValue;
    
    lu32_TempValue = TIMERx->IntClear;
}

/************************************************************************************
 * @fn      timer_int_status
 *
 * @brief   get timer interrupt status.
 *
 * @param   TIMERx: Timer handle.
 */
bool timer_int_status(struct_Timer_t *TIMERx)
{
    return TIMERx->IntStatus;
}

/************************************************************************************
 * @fn      timer_start
 *
 * @brief   Timer start count.
 *
 * @param   TIMERx: Timer handle.
 */
void timer_start(struct_Timer_t *TIMERx)
{
    TIMERx->Control.ENABLE = 1;
}

/************************************************************************************
 * @fn      timer_stop
 *
 * @brief   Timer stop count.
 *
 * @param   TIMERx: Timer handle.
 */
void timer_stop(struct_Timer_t *TIMERx)
{
    TIMERx->Control.ENABLE = 0;
}

/************************************************************************************
 * @fn      timer_get_CurrentCount
 *
 * @brief   get Timer current count.
 *
 * @param   TIMERx: Timer handle.
 */
uint32_t timer_get_CurrentCount(struct_Timer_t *TIMERx)
{
    return TIMERx->CurrentValue;
}

/*****************TIMER Example*****************/
#if 0
unsigned xtbsp_timer_clock_freq_hz(void)
{
    return 24000000;
}

/************************************************************************************
 * @fn      timer0_handler
 *
 * @brief   timer0 interrupt handler
 */
__RAM_CODE void timer0_irq(void * arg)
{
    static uint32_t lu32_Count = 0;
    uint32_t time_cnt = 0;

    timer_int_clear(Timer0);

//    printf("timer0 count:%d \r\n", lu32_Count++);
    lu32_Count++;
    if(lu32_Count > 99)
    {
    	lu32_Count = 0;
		time_cnt = timer_get_CurrentCount(Timer0);
    }
}

void dev_timer0_init(void)
{
	uint32_t time_set_cnt = 0;
	/* Register interrupt handler for DSP_TIMER on HiFi3z */
	xt_set_interrupt_handler(DSP_TIMER0_IRQn, timer0_irq, NULL);
	xt_ints_on(1<<DSP_TIMER0_IRQn);

	time_set_cnt = xtbsp_timer_clock_freq_hz()*10/1000;
	timer_init(Timer0,time_set_cnt); // 10ms

	timer_int_enable(Timer0);
	timer_start(Timer0);
}
#endif
