/*
  ******************************************************************************
  * @file    parallel_interface_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of parallel interface module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __PARALLEL_INTERFACE_DEMO_H__
#define __PARALLEL_INTERFACE_DEMO_H__

#include "fr30xx.h"

/* PARALLEL INTERFACE demo select */
typedef enum
{
	PARALLEL_INTERACTION,
	PARALLEL_INTERACTION_DMA,
}enum_PARALLEL_Demo_t;

/* Exported functions --------------------------------------------------------*/

/* parallel_demo */
void parallel_demo(enum_PARALLEL_Demo_t fe_Demo);

#endif