/*
  ******************************************************************************
  * @file    flash_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   FLASH module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "flash_demo.h"

uint8_t WBuffer[256];
uint8_t RBuffer[256];

 /************************************************************************************
 * @fn      flash_demo
 *
 * @brief   flash demo
 *
 */
void flash_demo(void)
{
    for(int i = 0; i < 256; i++)
        WBuffer[i] = i;
    
    /* init QSPI0 CLOCK */ 
    flash_set_baudrate(QSPI0, QSPI_BAUDRATE_DIV_16);
    __SYSTEM_QSPI0_CLK_SELECT_SPLL();
    printf("Qspi0 clock:%d\r\n", system_get_peripheral_clock(PER_CLK_QSPI0));

    /* Enable flash cache */ 
    system_cache_enable(true); 

    /*
        Flash_rd_type_t : Multi-line read selection.
        Flash_wr_type_t : Multi-line write selection.
        Baudrate_div    : Flash baudrate set, baudrate = PER_CLK_QSPI0 / baudrate_div. 
    */
    
    printf("SINGLE mode Read and Writer\r\n");
    /* FLASH SINGLE Read and Writer baudrate: 48M */     
    flash_init_controller(QSPI0, FLASH_RD_TYPE_SINGLE, FLASH_WR_TYPE_SINGLE);
    flash_set_capture_delay(QSPI0, 1);    // READ_CAPTURE_DELAY is required when QSPI clock config >= 48M
    flash_set_baudrate(QSPI0, QSPI_BAUDRATE_DIV_4);
    flash_erase(QSPI0, 0x100000, 256);

    flash_write(QSPI0, 0x100000, 256, WBuffer);
    flash_read(QSPI0, 0x100000, 256,  RBuffer);

    for(int i = 0; i < 256; i++)
    {
        if (RBuffer[i] != WBuffer[i])
            printf("SINGLE mode err \r\n");
        RBuffer[i] = 0;
    }
    printf("SINGLE mode END\r\n");
    
    
    
    printf("DUAL mode Read and Writer\r\n");
    /* FLASH DUAL Read and SINGLE Writer baudrate: 48M */     
    flash_init_controller(QSPI0, FLASH_RD_TYPE_DUAL, FLASH_WR_TYPE_SINGLE);
    flash_set_capture_delay(QSPI0, 1);    // READ_CAPTURE_DELAY is required when QSPI clock config >= 48M
    flash_set_baudrate(QSPI0, QSPI_BAUDRATE_DIV_4);    
    flash_erase(QSPI0, 0x100000, 256);
    
    flash_write(QSPI0, 0x100000, 256, WBuffer);
    flash_read(QSPI0, 0x100000, 256,  RBuffer);
    
    for(int i = 0; i < 256; i++)
    {
        if (RBuffer[i] != WBuffer[i])
            printf("DUAL mode err \r\n");
        RBuffer[i] = 0;
    }
    printf("DUAL mode END\r\n");  
    
    
    
    printf("QUAD mode Read and Writer\r\n");  

#if defined FR3068E
    /* Fr3068E QSPI0 IO2 IO3 config */ 
    __SYSTEM_FR3068E_QSPI0_IO2_IO3_CONFIG();
#elif defined FR3092E
    /* Fr3092E QSPI0 IO2 IO3 config */ 
    __SYSTEM_FR3092E_QSPI0_IO2_IO3_CONFIG();
#endif

    /* Flash enable QE */
    flash_enable_quad(QSPI0);

    /* FLASH QUAD Read and Writer baudrate: 48M */ 
    flash_init_controller(QSPI0, FLASH_RD_TYPE_QUAD, FLASH_WR_TYPE_SINGLE);
    flash_set_capture_delay(QSPI0, 1);    // READ_CAPTURE_DELAY is required when QSPI clock config >= 48M
    flash_set_baudrate(QSPI0, QSPI_BAUDRATE_DIV_4);
    flash_erase(QSPI0, 0x100000, 0x1000);
    
    flash_write(QSPI0, 0x100000, 256, WBuffer);
    flash_read(QSPI0, 0x100000, 256,  RBuffer);
    
    for(int i = 0; i < 256; i++)
    {
        if (RBuffer[i] != WBuffer[i])
            printf("QUAD mode err \r\n");
        RBuffer[i] = 0;
    }    
    printf("QUAD mode END\r\n");
}
