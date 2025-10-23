/*
  ******************************************************************************
  * @file    timer_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Timer module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "timer_demo.h"

/************************************************************************************
 * @fn      timer_demo
 *
 * @brief   timer demo
 */
void timer_demo(void)
{
    /* init timer CLOCK */ 
    __SYSTEM_TIMER0_CLK_ENABLE();
    __SYSTEM_TIMER1_CLK_ENABLE();
    __SYSTEM_TIMER2_CLK_ENABLE();
    __SYSTEM_TIMER3_CLK_ENABLE();
    printf("timer01 clock:%d\r\n", system_get_peripheral_clock(PER_CLK_TIMER01));
    printf("timer23 clock:%d\r\n", system_get_peripheral_clock(PER_CLK_TIMER23));    

    NVIC_ClearPendingIRQ(TIMER0_IRQn);
    NVIC_EnableIRQ(TIMER0_IRQn);

    NVIC_ClearPendingIRQ(TIMER1_IRQn);
    NVIC_EnableIRQ(TIMER1_IRQn);
    
    NVIC_ClearPendingIRQ(TIMER2_IRQn);
    NVIC_EnableIRQ(TIMER2_IRQn);
    
    NVIC_ClearPendingIRQ(TIMER3_IRQn);
    NVIC_EnableIRQ(TIMER3_IRQn);
    
    /* timer0 0.25s */
    timer_init(Timer0, 24000/2*500);
    /* timer1 0.5s */
    timer_init(Timer1, 24000/2*1000);
    /* timer2 2/3s */
    timer_init(Timer2, 24000/3*2000);
    /* timer3 1s */
    timer_init(Timer3, 24000/3*3000); 

    timer_int_enable(Timer0);
    timer_int_enable(Timer1);
    timer_int_enable(Timer2);
    timer_int_enable(Timer3);
    
    timer_start(Timer0);
    timer_start(Timer1);
    timer_start(Timer2);
    timer_start(Timer3);
    
    while(1);
}

/************************************************************************************
 * @fn      timer0_handler
 *
 * @brief   timer0 interrupt handler
 */
void timer0_irq(void)
{
    static uint32_t lu32_Count = 0;
    
    timer_int_clear(Timer0);
    
    printf("timer0 count:%d \r\n", lu32_Count++);
}

/************************************************************************************
 * @fn      timer1_handler
 *
 * @brief   timer1 interrupt handler
 */
void timer1_irq(void)
{
    static uint32_t lu32_Count = 0;
    
    timer_int_clear(Timer1);
    
    printf("timer1 count:%d \r\n", lu32_Count++);
}

/************************************************************************************
 * @fn      timer2_handler
 *
 * @brief   timer2 interrupt handler
 */
void timer2_irq(void)
{
    static uint32_t lu32_Count = 0;
    
    timer_int_clear(Timer2);
    
    printf("timer2 count:%d \r\n", lu32_Count++);
}

/************************************************************************************
 * @fn      timer3_handler
 *
 * @brief   timer3 interrupt handler
 */
void timer3_irq(void)
{
    static uint32_t lu32_Count = 0;
    
    timer_int_clear(Timer3);
    
    printf("timer3 count:%d \r\n", lu32_Count++);
}
