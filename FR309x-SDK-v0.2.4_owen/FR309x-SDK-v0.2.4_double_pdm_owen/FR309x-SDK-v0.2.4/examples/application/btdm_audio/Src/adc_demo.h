/*
  ******************************************************************************
  * @file    adc_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of adc demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __ADC_DEMO_H__
#define __ADC_DEMO_H__

#include "fr30xx.h"

/* ADC demo select */
typedef enum
{
    ADC_SOFTWARE_TRIGGER_MODE,
    ADC_HARDWARE_TRIGGER_LOOP_MODE,
    ADC_HARDWARE_TRIGGER_IT_MODE,
    ADC_HARDWARE_TRIGGER_1_4_VBAT_LOOP_MODE,    
}enum_ADC_Demo_t;

/* Exported functions --------------------------------------------------------*/

/* adc_demo */
void adc_demo(enum_ADC_Demo_t fe_demo);
void adc_timer_start(void);
void adc_event_init(void);
int adc_get_current_battery(void);
#endif
