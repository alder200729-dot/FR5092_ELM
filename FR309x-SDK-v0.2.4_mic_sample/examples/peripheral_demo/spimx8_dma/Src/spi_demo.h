/*
  ******************************************************************************
  * @file    spi_demo.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2024
  * @brief   Header file of SPI module demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __SPI_DEMO_H__
#define __SPI_DEMO_H__

#include "fr30xx.h"

#define __SPI_CS_Release()                                                  gpio_write_pin(GPIOC, GPIO_PIN_9, GPIO_PIN_SET)
                                                                           
#define __SPI_CS_Select()                                                   gpio_write_pin(GPIOC, GPIO_PIN_9, GPIO_PIN_CLEAR)

/* SPI to DMA demo select */
typedef enum
{
	DMA_M2P_SPI,             /* SPI memory to peripheral use DMA */ 
	DMA_P2M_SPI,             /* SPI peripheral to memory use DMA */     
	DMA_M2P_SPI_IT,          /* SPI memory to peripheral use DMA with DMA interrupt*/
}enum_Demo_t;

/* Exported functions --------------------------------------------------------*/

/* spi_to_dma_demo */
void spi_to_dma_demo(enum_Demo_t fe_Demo);

#endif
