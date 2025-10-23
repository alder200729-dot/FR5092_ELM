/*
  ******************************************************************************
  * @file    sdcard_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   SD card module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "sdcard_demo.h"

SD_HandleTypeDef SDIOH1_handle;

uint8_t gu8_TXBuffer[512*10];
uint8_t gu8_RXBuffer[512*10];

 /************************************************************************************
 * @fn      sdcard_demo
 *
 * @brief   sdcard_demo
 */
void sdcard_demo(void)
{
    int ERR;

    __SYSTEM_SDIOH1_CLK_SELECT_SPLL();
    __SYSTEM_SDIOH1_CLK_ENABLE();

    printf("\r\n");
    printf("SDIOH1 Clock Source:%d\r\n", system_get_peripheral_clock(PER_CLK_SDIOH1));
    
    SDIOH1_handle.SDx = SDIO1;
    SDIOH1_handle.Init.ClockDiv  = 4;
    SDIOH1_handle.Init.SpeedMode = SPEED_DS;
    ERR = SDCard_Init(&SDIOH1_handle);
    
    NVIC_EnableIRQ(SDIOH1_IRQn);
    
    if (ERR)
    {
        printf("SDCard Init error, ERR code:%d \r\n", ERR);
        while(1);
    }
    else
    {
        printf("\r\n\r\n");
        printf("SD Card Product Name : %.5s \r\n", SDIOH1_handle.CIDInfo->ProductName);
        printf("SD Card Product SN: %04X%04X \r\n", SDIOH1_handle.CIDInfo->ProductSN_A,SDIOH1_handle.CIDInfo->ProductSN_B);
        
        if (SDIOH1_handle.CardInfo.CardType == CARD_TYPE_SDHC_SDXC)
            printf("SD Card Type: CARD_TYPE_SDHC_SDXC \r\n");
        else if (SDIOH1_handle.CardInfo.CardType == CARD_TYPE_SDSC)
            printf("SD Card Type: CARD_TYPE_SDSC \r\n");
        
        printf("SD Card Memory Capacity: %d Byte\r\n", SDIOH1_handle.CardInfo.MemoryCapacity);
    }
    

    for(int i = 0; i < 512*10; i++)
    {
        gu8_TXBuffer[i] = i;
    }
    ERR = SDCard_WriteBolcks_SDMA_IT(&SDIOH1_handle, (uint32_t *)gu8_TXBuffer, 100, 5);
    while(SDIOH1_handle.CardStatus);

    ERR = SDCard_ReadBolcks_SDMA_IT(&SDIOH1_handle, (uint32_t *)gu8_RXBuffer, 100, 5);
    while(SDIOH1_handle.CardStatus);
    for(int i = 0; i < 512*5; i++)
    {
        printf("%02X", gu8_RXBuffer[i]);
        gu8_RXBuffer[i] = 0;
    }

    /* enable BUS_WIDTH_4BIT */ 
    ERR = SDCard_BusWidth_Select(&SDIOH1_handle, SDIO_BUS_WIDTH_4BIT);
    
    ERR = SDCard_ReadBolcks_SDMA_IT(&SDIOH1_handle, (uint32_t *)gu8_RXBuffer, 100, 5);
    while(SDIOH1_handle.CardStatus);
    
    for(int i = 0; i < 512*5; i++)
        printf("%02X", gu8_RXBuffer[i]);

}

void sdioh1_irq(void)
{
    SDCard_IRQHandler(&SDIOH1_handle);
}
