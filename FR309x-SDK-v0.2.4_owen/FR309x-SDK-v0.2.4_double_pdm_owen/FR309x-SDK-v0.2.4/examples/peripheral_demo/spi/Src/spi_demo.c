/*
  ******************************************************************************
  * @file    spi_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   SPI module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "spi_demo.h"

GPIO_InitTypeDef   GPIO_Handle;
SPI_HandleTypeDef  SPI0_Handle;

SPI_HandleTypeDef  SPIS0_Handle;
SPI_HandleTypeDef  SPIS1_Handle;

#define TEST_LENGTH     64

uint8_t TxBufferSPI[TEST_LENGTH];
uint8_t RxBufferSPI[TEST_LENGTH];

/************************************************************************************
 * @fn      spim_demo
 *
 * @brief   spim demo
 */
void spim_demo(void)
{
	uint32_t i;
	uint32_t lu16_FlashID;

    for (i = 0; i < TEST_LENGTH; i++)
	{
	    TxBufferSPI[i] = i;
	}
    
    /* init SPIMX8_1 and GPIO CLOCK */  	
	__SYSTEM_SPI_MASTER1_X8_CLK_SELECT_SPLL();
	__SYSTEM_SPI_MASTER1_X8_CLK_ENABLE();  
    printf("spimx8 clock:%d\r\n", system_get_peripheral_clock(PER_CLK_SPIMX8_1));    
#if 0
	/* SPI IO Init */
	/* PC8 --- CLK */
	/* PC9 --- CS  */
	/* PC10 --- IO0 */
	/* PC11 --- IO1 */
	/* PC12 --- IO2 */
	/* PC13 --- IO3 */
    GPIO_Handle.Pin       = GPIO_PIN_8 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    gpio_init(GPIOC, &GPIO_Handle);
	/* PC9 --- CS: software control */
    __SYSTEM_GPIOC_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_9;
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    gpio_init(GPIOC, &GPIO_Handle);
#else
#if BOARD // SDDZ hardware and FR hardware
/* SPI IO Init */
	/* PB14 --- CLK */
	/* PB15 --- CS  */
	/* PC0 --- IO0 */
	/* PC1 --- IO1 */
	/* PC2 --- IO2 */
	/* PC3 --- IO3 */
	__SYSTEM_GPIOC_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_8;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    gpio_init(GPIOC, &GPIO_Handle);
	
	__SYSTEM_GPIOC_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    gpio_init(GPIOC, &GPIO_Handle);
	/* PB15 --- CS: software control */
    __SYSTEM_GPIOC_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_9;
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    gpio_init(GPIOC, &GPIO_Handle);
#else
/* SPI IO Init */
	/* PB14 --- CLK */
	/* PB15 --- CS  */
	/* PC0 --- IO0 */
	/* PC1 --- IO1 */
	/* PC2 --- IO2 */
	/* PC3 --- IO3 */
	__SYSTEM_GPIOB_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_14;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    gpio_init(GPIOB, &GPIO_Handle);
	
	__SYSTEM_GPIOC_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    gpio_init(GPIOC, &GPIO_Handle);
	/* PB15 --- CS: software control */
    __SYSTEM_GPIOB_CLK_ENABLE();
    GPIO_Handle.Pin       = GPIO_PIN_15;
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    gpio_init(GPIOB, &GPIO_Handle);
#endif

#endif

    SPI0_Handle.SPIx                       = SPIMX8_1;
    SPI0_Handle.Init.Work_Mode             = SPI_WORK_MODE_3;
    SPI0_Handle.Init.Frame_Size            = SPI_FRAME_SIZE_8BIT;
    SPI0_Handle.Init.BaudRate_Prescaler    = 2;
    SPI0_Handle.Init.TxFIFOEmpty_Threshold = 20;
    SPI0_Handle.Init.RxFIFOFull_Threshold  = 2;
    spi_master_init(&SPI0_Handle);
    __SPI_RX_SAMPLE_DLY(SPI0_Handle.SPIx, 2);
	__SPI_CS_Release();
	
	lu16_FlashID = IC_W25Qxx_Read_ID();
	printf("Flash_ID: %04X \r\n", lu16_FlashID);

	/* Erase Sector: 0x000000 ~ 0x000FFF */
//	IC_W25Qxx_EraseSector(0x000FFF);

//IC_W25Qxx_EraseChip();
//	
//    for (i = 0; i < TEST_LENGTH; i++)
//	{
//	    RxBufferSPI[i] = 0;
//	}
//	/* write read X1 mode */
//	IC_W25Qxx_PageProgram(TxBufferSPI, 0x000000, TEST_LENGTH);
//	IC_W25Qxx_Read_Data(RxBufferSPI, 0x000000, TEST_LENGTH);
//	
//    printf("write read X1 mode.\r\n");
//	for (i = 0; i < TEST_LENGTH; i++)
//	{
//		if (RxBufferSPI[i] != TxBufferSPI[i])
//		{
//            printf("1E: %02x R: %02X\r\n", TxBufferSPI[i], RxBufferSPI[i]);
//		}
//	}



	IC_W25Qxx_QuadConfig(true);
	
    // for (i = 0; i < TEST_LENGTH; i++)
	// {
	//     RxBufferSPI[i] = 0;
	// }
	// /* write read X4 mode */
    // IC_W25Qxx_EraseSector(0x000100);
	// IC_W25Qxx_PageProgram_Quad(TxBufferSPI, 0x000100, TEST_LENGTH);
	// IC_W25Qxx_Read_Quad_Output(RxBufferSPI, 0x000100, TEST_LENGTH);

    // printf("write read X4 mode.\r\n");
	// for (i = 0; i < TEST_LENGTH; i++)
	// {
	// 	if (RxBufferSPI[i] != TxBufferSPI[i])
	// 	{
    //         printf("4E: %02x R: %02X\r\n", TxBufferSPI[i], RxBufferSPI[i]);
	// 	}
	// }
    // IC_W25Qxx_EraseSector(0x000100);
//    for (i = 0; i < TEST_LENGTH; i++)
//	{
//	    RxBufferSPI[i] = 0;
//	}
//	/* write x4 read X2 mode */
//	IC_W25Qxx_PageProgram_Quad(TxBufferSPI, 0x000200, TEST_LENGTH);
//	IC_W25Qxx_Read_Dual_Output(RxBufferSPI, 0x000200, TEST_LENGTH);
//    
//    printf("write x4 read X2 mode.\r\n");
//	for (i = 0; i < TEST_LENGTH; i++)
//	{
//		if (RxBufferSPI[i] != TxBufferSPI[i])
//		{
//            printf("E: %02x R: %02X\r\n", TxBufferSPI[i], RxBufferSPI[i]);
//		}
//	}
//	
//    printf("SPI falsh demo end");
	
	//while(1);
}

/************************************************************************************
 * @fn      spis_demo
 *
 * @brief   spis demo
 */
void spis_demo(void)
{
    uint32_t i;
    
    for (i = 0; i < 256; i++)
	{
	    TxBufferSPI[i] = i;
	} 

    /* init SPIS0 and SPIS1 CLOCK */
	__SYSTEM_SPI_SLAVE0_CLK_ENABLE(); 
	__SYSTEM_SPI_SLAVE1_CLK_ENABLE();     
    printf("spis clock:%d\r\n", system_get_peripheral_clock(PER_CLK_SPIS));

	/* SPIS0 IO Init */
	/* PA4 --- CLK */
	/* PA5 --- CS  */
	/* PA6 --- MOSI */
	/* PA7 --- MISO */
    GPIO_Handle.Pin       = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_2;
    gpio_init(GPIOA, &GPIO_Handle);
    
	/* SPI1 IO Init */
	/* PD4 --- CLK */
	/* PD5 --- CS  */
	/* PD6 --- IO0 */
	/* PD7 --- IO1 */
	/* PD8 --- IO2 */
	/* PD9 --- IO3 */
    GPIO_Handle.Pin       = GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_5;
    gpio_init(GPIOD, &GPIO_Handle);

    /* SPIS0 Init */
    SPIS0_Handle.SPIx                       = SPIS0;
    SPIS0_Handle.Init.Work_Mode             = SPI_WORK_MODE_3;
    SPIS0_Handle.Init.Frame_Size            = SPI_FRAME_SIZE_8BIT;
    SPIS0_Handle.Init.BaudRate_Prescaler    = 100;
    SPIS0_Handle.Init.TxFIFOEmpty_Threshold = 20;
    SPIS0_Handle.Init.RxFIFOFull_Threshold  = 0;
    spi_slave_init(&SPIS0_Handle);
    
    /* SPIS1 Init */
    SPIS1_Handle.SPIx                       = SPIS1;
    SPIS1_Handle.Init.Work_Mode             = SPI_WORK_MODE_3;
    SPIS1_Handle.Init.Frame_Size            = SPI_FRAME_SIZE_8BIT;
    SPIS1_Handle.Init.BaudRate_Prescaler    = 100;
    SPIS1_Handle.Init.TxFIFOEmpty_Threshold = 20;
    SPIS1_Handle.Init.RxFIFOFull_Threshold  = 0;
    spi_slave_init(&SPIS1_Handle);
    
	/* 
        SPIS0 Supported only Standard mode.
        SPIS1 Supported Dual, Quad mode.
    */  

    /* SPIS0 write read x1 mode */
    spi_slave_transmit(&SPIS0_Handle,TxBufferSPI,256);
    spi_slave_receive(&SPIS0_Handle,RxBufferSPI,256); 

    /* SPIS1 write read x2 mode */
    SPIS1_Handle.MultWireParam.Wire_X2X4X8 = Wire_X2;
    spi_slave_transmit(&SPIS1_Handle,TxBufferSPI,256);
    spi_slave_receive(&SPIS1_Handle,RxBufferSPI,256); 
    
    /* SPIS1 write read x4 mode */
    SPIS1_Handle.MultWireParam.Wire_X2X4X8 = Wire_X4;
    spi_slave_transmit(&SPIS1_Handle,TxBufferSPI,256);
    spi_slave_receive(&SPIS1_Handle,RxBufferSPI,256);    

    /* SPIS0 write read x1 IT mode */
    spi_slave_transmit_IT(&SPIS0_Handle,TxBufferSPI,256); 
    while(SPIS0_Handle.b_TxBusy);
    spi_slave_receive_IT(&SPIS0_Handle,RxBufferSPI,256);     
    while(SPIS0_Handle.b_RxBusy);    
    
    /* SPIS1 write read x2 IT mode */
    SPIS1_Handle.MultWireParam.Wire_X2X4X8 = Wire_X2;
    spi_slave_transmit_IT(&SPIS1_Handle,TxBufferSPI,256); 
    while(SPIS1_Handle.b_TxBusy);
    spi_slave_receive_IT(&SPIS1_Handle,RxBufferSPI,256);     
    while(SPIS1_Handle.b_RxBusy); 

    /* SPIS1 write read x4 IT mode */
    SPIS1_Handle.MultWireParam.Wire_X2X4X8 = Wire_X4;
    spi_slave_transmit_IT(&SPIS1_Handle,TxBufferSPI,256); 
    while(SPIS1_Handle.b_TxBusy);
    spi_slave_receive_IT(&SPIS1_Handle,RxBufferSPI,256);     
    while(SPIS1_Handle.b_RxBusy);  
}
