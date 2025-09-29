/*
  ******************************************************************************
  * @file    rgb_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   Header file of rgb interface module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __RGB_DEMO_H__
#define __RGB_DEMO_H__

#include "fr30xx.h"
#include "rgb565.h"

/* Exported functions --------------------------------------------------------*/

/* rgb_demo */
void rgb_demo(void);

/* signal drive*/
void rgb_lcd_enable_set(void); 
void rgb_lcd_enable_release(void);
void rgb_lcd_vsync_set(void);
void rgb_lcd_vsync__release(void);
void rgb_lcd_hsync_set(void); 
void rgb_lcd_hsync__release(void);
void rgb_lcd_reset_set(void); 
void rgb_lcd_reset_release(void);
void rgb_spi_cs_release(void); 
void rgb_spi_cs_set(void);
#endif