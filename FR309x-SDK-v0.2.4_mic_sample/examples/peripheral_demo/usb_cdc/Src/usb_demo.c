/*
  ******************************************************************************
  * @file    usb_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   USB module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "usb_demo.h"

 /************************************************************************************
 * @fn      usb_demo
 *
 * @brief   usb demo
 */
void usb_demo(void)
{
    GPIO_InitTypeDef USB_PAD;
    
    __SYSTEM_USB_CLK_SELECT_SPLL();
    __SYSTEM_USB_CLK_DIV(2);
    __SYSTEM_USB_CLK_ENABLE();

    USB_PAD.Pin  = GPIO_PIN_14 | GPIO_PIN_15;
    USB_PAD.Mode = GPIO_MODE_AF_PP;
    USB_PAD.Pull = GPIO_PULLDOWN;
    USB_PAD.Alternate = GPIO_FUNCTION_9;
    gpio_init(GPIOD, &USB_PAD);
    
    usb_device_init();
    usb_cdc_init();
    
    NVIC_ClearPendingIRQ(USBOTG_IRQn);
    NVIC_SetPriority(USBOTG_IRQn, 0);
    NVIC_EnableIRQ(USBOTG_IRQn);

    while(1)
    {
        usb_cdc_serialReceive();
    }
}
