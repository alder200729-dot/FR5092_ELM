/*
  ******************************************************************************
  * @file    gpio_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   GPIO module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "gpio_demo.h"

uint8_t Pin_value;
GPIO_InitTypeDef GPIO_Handle;

 /************************************************************************************
 * @fn      gpio_demo
 *
 * @brief   gpio demo
 *
 * @param   fe_Demo: demo select. 

 */
void gpio_demo(enum_GPIO_Demo_t fe_Demo)
{
    /* init GPIO CLOCK */  
    //__SYSTEM_GPIOB_CLK_ENABLE();
    //__SYSTEM_GPIO_CLK_SELECT_COREH();
    
    printf("gpio clock:%d\r\n", system_get_peripheral_clock( PER_CLK_GPIOx));

    switch(fe_Demo)
    {
        case GOIO_OUTPUT:
        {
			GPIO_Handle.Pin  = GPIO_PIN_0|GPIO_PIN_1;
			GPIO_Handle.Mode = GPIO_MODE_OUTPUT_PP;
			GPIO_Handle.Pull = GPIO_PULLUP;
			gpio_init(GPIOB, &GPIO_Handle);

            while(1)
            {
                //pin Output high Level 
                gpio_write_pin(GPIOB, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_SET);
                system_delay_us(1000);
                
                //pin Output low Level 
                gpio_write_pin(GPIOB, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_CLEAR); 
                system_delay_us(1000);               
            } 
        }
        
        case GPIO_INPUT:
        {
			GPIO_Handle.Pin  = GPIO_PIN_0|GPIO_PIN_1;
			GPIO_Handle.Mode = GPIO_MODE_INPUT;
			GPIO_Handle.Pull = GPIO_PULLUP;            
			gpio_init(GPIOB, &GPIO_Handle); 

            while(1)
            {
                Pin_value = gpio_read_pin(GPIOB, GPIO_PIN_0);
                printf("portb0 pin value is %d\r\n",Pin_value);
                system_delay_us(10000);                
                
                Pin_value = gpio_read_pin(GPIOB, GPIO_PIN_1);
                printf("portb1 pin value is %d\r\n",Pin_value);
                system_delay_us(10000);               
            }            
            
        }
        
        case GPIO_EXTI_INT:
        {
			// EXTI interrupt
			GPIO_Handle.Pin  = GPIO_PIN_14|GPIO_PIN_15;
			GPIO_Handle.Mode = GPIO_MODE_EXTI_IT_FALLING;
			GPIO_Handle.Pull = GPIO_PULLUP;
			gpio_init(GPIOB, &GPIO_Handle);

			exti_interrupt_enable(GPIOB,EXTI_LINE_0);
			exti_interrupt_enable(GPIOB,EXTI_LINE_1);
			
			exti_clear_LineStatus(GPIOB,EXTI_LINE_0);
			exti_clear_LineStatus(GPIOB,EXTI_LINE_1);
			
			NVIC_EnableIRQ(GPIOB_IRQn);

			//while (1);            
        }
        
        case GPIO_EXTI_SET_FILTER:
        {
			// EXTI interrupt
			GPIO_Handle.Pin  = GPIO_PIN_0;
			GPIO_Handle.Mode = GPIO_MODE_EXTI_IT_HIGH_LEVEL;
			GPIO_Handle.Pull = GPIO_PULLDOWN;
			gpio_init(GPIOB, &GPIO_Handle);
            
			GPIO_Handle.Pin  = GPIO_PIN_1;
            GPIO_Handle.Pull = GPIO_PULLUP;
            GPIO_Handle.Mode = GPIO_MODE_EXTI_IT_LOW_LEVEL;
			gpio_init(GPIOB, &GPIO_Handle);           

            //Set Filter
            exti_set_Filter(GPIOB,EXTI_LINE_0,0,0xF);
            exti_set_Filter(GPIOB,EXTI_LINE_1,0,0xF);
            
			exti_interrupt_enable(GPIOB,EXTI_LINE_0);
			exti_interrupt_enable(GPIOB,EXTI_LINE_1);
            
            exti_clear_LineStatus(GPIOB,EXTI_LINE_0);
			exti_clear_LineStatus(GPIOB,EXTI_LINE_1);
            
			NVIC_EnableIRQ(GPIOB_IRQn);
            
 			while (1);           
        }
        
    }  
}

void gpiob_irq(void)
{
    if(exti_get_LineStatus(GPIOB,EXTI_LINE_0))
    {
        exti_clear_LineStatus(GPIOB,EXTI_LINE_0);
		
        printf("this is portb exti line 0 \r\n");   
    }
    
    if(exti_get_LineStatus(GPIOB,EXTI_LINE_1))
    {
        exti_clear_LineStatus(GPIOB,EXTI_LINE_1);
		
        printf("this is portb exti line 1 \r\n");   
    }  
}
