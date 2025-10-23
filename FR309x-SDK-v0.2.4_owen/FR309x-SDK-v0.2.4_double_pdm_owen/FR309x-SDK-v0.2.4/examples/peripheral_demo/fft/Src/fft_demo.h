/*
  ******************************************************************************
  * @file    fft_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of fft module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __FFT_DEMO_H__
#define __FFT_DEMO_H__

#include "fr30xx.h"

/* Exported functions --------------------------------------------------------*/
typedef enum
{
    FFT_CAL,
    FFT_CAL_IT,    
}enum_fft_Demo_t;

/* fft_demo */
void fft_demo(enum_fft_Demo_t fft_Demo);

#endif