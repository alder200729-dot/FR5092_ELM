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

uint8_t WBuffer[16] = {0};
uint8_t RBuffer[16];
uint8_t patch[2] = {'1','4'};
uint8_t minor = '1';
uint8_t major = '2';
uint8_t device_codes[7] = " ";

extern uint8_t adv_scan_rsp_data[];

 /************************************************************************************
 * @fn      flash_demo
 *
 * @brief   flash demo
 *
 */
void flash_demo(void)
{
    memcpy(&WBuffer[0],&major, 1);
    WBuffer[1] = '.';
    memcpy(&WBuffer[2],&minor, 1);
    WBuffer[3] = '.';
    memcpy(&WBuffer[4],&patch, 2);

    memcpy(&device_codes[1],&adv_scan_rsp_data[15], 6);
    memcpy(&WBuffer[6],&device_codes, 7);
    
    printf("WBuffer:\r\n");
    for(int i = 0; i < 16; i++)
    {
        printf("%c",WBuffer[i]);
    }
    printf("\r\n");

    printf("RBuffer:\r\n");
    for(int i = 0; i < 16; i++)
    {
        printf("%c",RBuffer[i]);
    }
    printf("\r\n");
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

    for(int i = 0; i < 16; i++)
    {
        if (RBuffer[i] != WBuffer[i])
            printf("SINGLE mode err \r\n");
        RBuffer[i] = 0;
    }

    // printf("WBuffer %8x%2x%8x%2x%8x\r\n", WBuffer[0],WBuffer[4],WBuffer[5],WBuffer[9],WBuffer[10]);
    // printf("WBuffer %d\r\n",WBuffer);
    // printf("RBuffer %8x%2x%8x%2x%8x\r\n",  RBuffer[0],RBuffer[4],RBuffer[5],RBuffer[9],RBuffer[10]);
    printf("SINGLE mode END\r\n");
    
}
