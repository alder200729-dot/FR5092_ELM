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

uint8_t WBuffer[16] = {'0','0','0','0','0','0','0','0','0','0','0','0','0','0','0','1'};
uint8_t RBuffer[16];

 /************************************************************************************
 * @fn      flash_demo
 *
 * @brief   flash demo
 *
 */
void flash_demo(void)
{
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
    flash_set_baudrate(QSPI0, QSPI_BAUDRATE_DIV_8);
    flash_erase(QSPI0, 0x100000, 16);

    flash_write(QSPI0, 0x100000, 16, WBuffer);
    flash_read(QSPI0, 0x100000, 16,  RBuffer);

    for(int i = 0; i < 256; i++)
    {
        if (RBuffer[i] != WBuffer[i])
            printf("SINGLE mode err \r\n");
        RBuffer[i] = 0;
    }
    printf("SINGLE mode END\r\n");
    
}
