/*
  ******************************************************************************
  * @file    free_count_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   FREE_COUNT module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "free_count_demo.h"

GPIO_InitTypeDef   GPIO_Handle;

 /************************************************************************************
 * @fn      free_count_demo
 *
 * @brief   free count demo
 *
 */
void free_count_demo(void)
{
    __SYSTEM_GPIOA_CLK_ENABLE(); 
    
    /* PartA0 IO Init */
    GPIO_Handle.Pin       = GPIO_PIN_0;
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOA, &GPIO_Handle);    
    /*
        system_delay_us:
        Clock source : CORE_HSCLK_SEL_HES(24MHZ).
        fu32_delay   : delay unit us.
        Calculate the total = fu32_BlockCNT * FFT_Samples.
    */    
    while(1)
    {
        //pin Output high Level 
        gpio_write_pin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
        //delay 1000us 
        system_delay_us(1000);
        
        //pin Output low Level 
        gpio_write_pin(GPIOA, GPIO_PIN_0, GPIO_PIN_CLEAR); 
        system_delay_us(1000);          
    }  
}

