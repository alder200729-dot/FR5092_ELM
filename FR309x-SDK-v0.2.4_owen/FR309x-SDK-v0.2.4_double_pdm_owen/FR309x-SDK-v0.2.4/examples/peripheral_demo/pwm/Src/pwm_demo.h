/*
  ******************************************************************************
  * @file    pwm_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of PWM module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __PWM_DEMO_H__
#define __PWM_DEMO_H__

#include "fr30xx.h"

/* PWM demo select */
typedef enum
{
	PWM_MODE,
    PWM_CPMPLEMENTARY,
    CAPTURE_MODE,
}enum_PWM_Demo_t;

/* Exported functions --------------------------------------------------------*/

/* pwm_demo */
void pwm_demo(enum_PWM_Demo_t Pwm_Demo);

#endif