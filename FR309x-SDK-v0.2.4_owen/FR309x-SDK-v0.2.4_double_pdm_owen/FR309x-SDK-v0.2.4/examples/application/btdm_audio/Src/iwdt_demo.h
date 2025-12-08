/*
  ******************************************************************************
  * @file    iwdt_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of IWDT demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __IWDT_DEMO_H__
#define __IWDT_DEMO_H__

#include "fr30xx.h"

/* IWDT demo select */
typedef enum
{
    IWDT_WITHOUT_INTERRUPT,
    IWDT_WITH_INTERRUPT,
}enum_IWDT_Demo_t;

/* Exported functions --------------------------------------------------------*/

/* iwdt_demo */
void iwdt_demo(enum_IWDT_Demo_t fe_Demo);

#endif