/*
  ******************************************************************************
  * @file    gpio_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of gpio module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __GPIO_DEMO_H__
#define __GPIO_DEMO_H__

#include "fr30xx.h"

/* GPIO demo select */
typedef enum
{
	GPIO_EXTI_INT,
	GPIO_EXTI_SET_FILTER,
    GOIO_OUTPUT,
    GPIO_INPUT,
}enum_GPIO_Demo_t;

/* Exported functions --------------------------------------------------------*/

/* gpio_demo */
void gpio_demo(enum_GPIO_Demo_t fe_Demo);

#endif