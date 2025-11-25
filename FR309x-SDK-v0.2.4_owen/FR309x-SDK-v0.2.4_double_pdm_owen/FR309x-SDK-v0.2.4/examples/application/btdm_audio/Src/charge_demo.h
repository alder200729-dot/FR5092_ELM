/*
  ******************************************************************************
  * @file    charge_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of charge_demo module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __CHARGE_DEMO_H__
#define __CHARGE_DEMO_H__

#include "fr30xx.h"

/* Exported functions --------------------------------------------------------*/

/* charge_demo */
void charge_demo(void);
uint8_t PMU_Battery_get_charge_state(void);
#endif
