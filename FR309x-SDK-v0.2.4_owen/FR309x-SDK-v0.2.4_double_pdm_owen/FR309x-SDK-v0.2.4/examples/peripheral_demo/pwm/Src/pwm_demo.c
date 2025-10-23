/*
  ******************************************************************************
  * @file    pwm_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   PWM module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "pwm_demo.h"

uint8_t Pin_value;
GPIO_InitTypeDef GPIO_Handle;

/************************************************************************************
 * @fn      pwm_demo
 *
 * @brief   test pwm function
 *
 * @param   Pwm_Demo : select test model
 */
void pwm_demo(enum_PWM_Demo_t Pwm_Demo)
{
    GPIO_InitTypeDef GPIO_Handle;
    struct_PWM_Config_t PWM_Config;
    struct_Capture_Config_t Capture_Config;
    struct_PWM_Complementary_Config_t Complementary_Config;
    
    /* init UART/DMA CLOCK */      
    __SYSTEM_PWM0_CLK_ENABLE();  
    printf("pwm clock:%d\r\n", system_get_peripheral_clock(PER_CLK_PWM));
    
    /* init GPIO Alternate Function */
    GPIO_Handle.Pin       = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_4;

    gpio_init(GPIOA, &GPIO_Handle);
    
    switch(Pwm_Demo)
    {
        case PWM_MODE:
        {
            //--------------------------//
            //         PWM Mode         //
            //--------------------------//
            PWM_Config.Prescale = 1;
            PWM_Config.Period   = 50;
            PWM_Config.Posedge  = 0;
            PWM_Config.Negedge  = 25;
            pwm_config(PWM0,PWM_CHANNEL_0|PWM_CHANNEL_1|PWM_CHANNEL_2, PWM_Config);

            pwm_output_enable(PWM0,PWM_CHANNEL_0|PWM_CHANNEL_1|PWM_CHANNEL_2);
            printf("pwm model\r\n");
        
        }break;
        
        case PWM_CPMPLEMENTARY:
        {
            //--------------------------//
            //    Complementary Mode    //
            //--------------------------//
            Complementary_Config.Prescale = 24;
            Complementary_Config.Period   = 10;
            Complementary_Config.DutyCycle = 5;
            Complementary_Config.MianDeadTime = 1;
            Complementary_Config.CompDeadTime = 1;
            pwm_complementary_config(PWM0,PWM_CHANNEL_0, PWM_CHANNEL_1, Complementary_Config);
            
            pwm_output_enable(PWM0,PWM_CHANNEL_0|PWM_CHANNEL_1);
            printf("pwm Complementary model\r\n");
        }break;

        case CAPTURE_MODE:
        {
            //--------------------------//
            //       Capture Mode       //
            //--------------------------//
            Capture_Config.CapturePrescale = CAPTURE_DIV_1;
            Capture_Config.CaptureMode = MODE_LOOP;
            pwm_capture_config(PWM0,PWM_CHANNEL_5, Capture_Config);
            
            pwm_capture_enable(PWM0,PWM_CHANNEL_5);
            printf("capture model\r\n");
            while (1) 
            {
                if (pwm_capture_status(PWM0,PWM_CHANNEL_5)) 
                {
                    printf("0x%08X \r\n", pwm_capture_value(PWM0,PWM_CHANNEL_5));
                    pwm_capture_status_clear(PWM0,PWM_CHANNEL_5);
                }
            }
        }         
        default:
            break;
    }  
    while(1);
}
