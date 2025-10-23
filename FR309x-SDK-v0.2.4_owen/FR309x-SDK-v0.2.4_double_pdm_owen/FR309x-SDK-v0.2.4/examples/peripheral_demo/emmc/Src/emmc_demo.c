/*
  ******************************************************************************
  * @file    emmc_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   emmc module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "emmc_demo.h"

MMC_HandleTypeDef eMMC_handle;

uint8_t gu8_TXBuffer[512*500];
uint8_t gu8_RXBuffer[512*500];

void emmc_io_init(void)
{
    GPIO_InitTypeDef GPIO_Handle;
    
    /* SDIO0 IO init */
    /* B12: SDIO_DAT4 */
    /* B13: SDIO_DAT5 */
    /* B14: SDIO_DAT6 */
    /* B15: SDIO_DAT7 */
    GPIO_Handle.Pin = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_Handle.Mode = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_6;
    gpio_init(GPIOB, &GPIO_Handle);
    /* C0: SDIO_DAT0 */
    /* C1: SDIO_DAT1 */
    /* C2: SDIO_DAT2 */
    /* C3: SDIO_DAT3 */
    /* C4: SDIO_CLK  */
    /* C5: SDIO_CMD  */
    GPIO_Handle.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    GPIO_Handle.Mode = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_6;
    gpio_init(GPIOC, &GPIO_Handle);
    
    gpio_drive_current_config(GPIOB, GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_DRIVE_24mA);
    gpio_drive_current_config(GPIOC, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5, GPIO_DRIVE_24mA);
}

void sdioh0_init(void)
{
    int ERR;
    
    __SYSTEM_SDIOH0_CLK_ENABLE();
    __SYSTEM_SDIOH0_CLK_SELECT_AUPLL();
    __SYSTEM_SDIOH0_DAT_SWAP_DISABLE();
    
    printf("\r\n");
    printf("SDIOH0 Clock Source:%d\r\n", system_get_peripheral_clock(PER_CLK_SDIOH0));
    
    eMMC_handle.SDx = SDIO0;
    eMMC_handle.Init.ClockDiv = 10;
    ERR = eMMC_Init(&eMMC_handle);
    
    if (ERR)
    {
        printf("eMMC Init error, ERR code:%d \r\n", ERR);
        while(1);
    }
    else
    {
        printf("\r\n\r\n");
        printf("eMMC Attribute overview: \r\n"); 
        printf("eMMC Product Name : %.6s \r\n", eMMC_handle.CIDInfo->ProductName);

        if (eMMC_handle.CardInfo.CardType & eMMC_DUAL_VOLTAGE_CARD)
            printf("eMMC Type: eMMC_DUAL_VOLTAGE_CARD \r\n");
        else 
            printf("eMMC Type: eMMC_SINGLE_VOLTAGE_CARD \r\n");

        if (eMMC_handle.ExCSDInfo.DEVICE_TYPE & MMC_DEVICE_TPYE_HIGH_SPEED_SINGLE_26MHz)
            printf("High-Speed eMMC @ 26MHz - at rated device voltage(s) \r\n");
        if (eMMC_handle.ExCSDInfo.DEVICE_TYPE & MMC_DEVICE_TPYE_HIGH_SPEED_SINGLE_52MHz)
            printf("High-Speed eMMC @ 52MHz - at rated device voltage(s) \r\n");
        if (eMMC_handle.ExCSDInfo.DEVICE_TYPE & MMC_DEVICE_TPYE_HIGH_SPEED_DUAL_1_8V_3V)
            printf("High-Speed Dual Data Rate eMMC @ 52MHz - 1.8V or 3V I/O \r\n");
        if (eMMC_handle.ExCSDInfo.DEVICE_TYPE & MMC_DEVICE_TPYE_HIGH_SPEED_DUAL_1_2V)
            printf("High-Speed Dual Data Rate eMMC @ 52MHz - 1.2V I/O \r\n");
        if (eMMC_handle.ExCSDInfo.DEVICE_TYPE & MMC_DEVICE_TPYE_HS200_1_8V)
            printf("HS200 Single Data Rate eMMC @ 200 MHz - 1.8V I/O \r\n");
        if (eMMC_handle.ExCSDInfo.DEVICE_TYPE & MMC_DEVICE_TPYE_HS200_1_2V)
            printf("HS200 Single Data Rate eMMC @ 200 MHz - 1.2V I/O \r\n");
        
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x00)
            printf("Revision 1.0 (for MMC V4.0) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x01)
            printf("Revision 1.1 (for MMC V4.1) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x02)
            printf("Revision 1.2 (for MMC V4.2) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x03)
            printf("Revision 1.3 (for MMC V4.3) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x04)
            printf("Revision 1.4  \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x05)
            printf("Revision 1.5 (for MMC V4.41) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x06)
            printf("Revision 1.6 (for MMC V4.5, V4.51) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x07)
            printf("Revision 1.7 (for MMC V5.0) \r\n");
        if (eMMC_handle.ExCSDInfo.EXT_CSD_REV == 0x08)
            printf("Revision 1.8 (for MMC V5.1) \r\n");
        
        printf("SD Card Memory Capacity: %d KByte\r\n", eMMC_handle.CardInfo.MemoryCapacity);
    }
}

 /************************************************************************************
 * @fn      emmc_demo
 *
 * @brief   emmc_demo
 */
void emmc_demo(void)
{
    int ERR = 0;
    
    emmc_io_init();
    
    sdioh0_init();
    
    ERR = eMMC_BusWidth_Select(&eMMC_handle, MMC_BUS_WIDTH_8BIT);
    ERR = eMMC_Switch_HS200_Mode(&eMMC_handle);

    /* ClockDiv Updata : 120/2 = 60MHz */
    eMMC_ClockDiv_Updata(&eMMC_handle, 2);
    
    system_delay_us(1000);
    
    ERR = eMMC_Execute_Tuning_Sequence(&eMMC_handle);
    if (ERR)
       printf("Execute_Tuning ERR %08X\r\n", ERR);

    for(int i = 0; i < 512*500; i++)
    {
        gu8_TXBuffer[i] = i;
    }

    printf("Write 500 Bolcks, start from black0 \r\n");
    ERR = eMMC_WriteBolcks_SDMA(&eMMC_handle, (uint32_t *)gu8_TXBuffer, 0, 500);
    printf("Write 500 Bolcks end \r\n");
    if (ERR)
       printf("Write ERR %08X\r\n", ERR); 

    printf("Read 500 Bolcks, start from black0 \r\n");
    ERR = eMMC_ReadBolcks_SDMA(&eMMC_handle, (uint32_t *)gu8_RXBuffer, 0, 500);
    printf("Read 500 Bolcks end \r\n");
    if (ERR)
       printf("Read ERR %08X\r\n", ERR); 
    
    for(int i = 0; i < 512*500; i++)
    {
        if (gu8_RXBuffer[i] != gu8_TXBuffer[i])
            printf("Data %d err: %02X", i, gu8_RXBuffer[i]);
    }
    
    memset(gu8_RXBuffer, 0, 512*500);
    
    printf("------------------------------------- \r\n");
    printf("          use interrupt mode          \r\n");
    printf("------------------------------------- \r\n");
    
    NVIC_EnableIRQ(SDIOH0_IRQn);
    
    for (int i = 0; i < 1000; i++)
    {
        printf("Write Bolcks: %d \r\n", i);
        ERR = eMMC_WriteBolcks_SDMA_IT(&eMMC_handle, (uint32_t *)gu8_TXBuffer, 1000+i*500, 500);
        while(eMMC_handle.eMMCStatus);
        
        if (ERR)
            printf("Write ERR %08X\r\n", ERR); 
    }
    for (int i = 0; i < 1000; i++)
    {
        printf("Read Bolcks: %d \r\n", i);
        ERR = eMMC_ReadBolcks_SDMA_IT(&eMMC_handle, (uint32_t *)gu8_RXBuffer, 1000+i*500, 500);
        while(eMMC_handle.eMMCStatus);

        if (ERR)
            printf("Read ERR %08X\r\n", ERR); 
        
        for(int i = 0; i < 512*500; i++)
        {
            if (gu8_RXBuffer[i] != gu8_TXBuffer[i])
                printf("Data %d err: %02X", i, gu8_RXBuffer[i]);
        }
    }

    while(1)
    {
    }
}

void sdioh0_irq(void)
{
    eMMC_IRQHandler(&eMMC_handle);
}
