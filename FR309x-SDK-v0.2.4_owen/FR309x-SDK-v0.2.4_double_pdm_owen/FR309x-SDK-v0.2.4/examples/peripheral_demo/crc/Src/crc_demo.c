/*
  ******************************************************************************
  * @file    crc_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   CRC module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "crc_demo.h"

char Text[] = {"Fr30xx CRC test"};

 /************************************************************************************
 * @fn      crc_demo
 *
 * @brief   crc demo
 */
void crc_demo(void)
{
    uint8_t  CRC8_result;
    uint16_t CRC16_result;
    uint32_t CRC32_result;

    __SYSTEM_CRC_CLK_ENABLE(); 

    // CRC8
    printf("CRC8 tset start\r\n");
    crc_init(CRC8);
    CRC8_result = crc_Calculate((uint8_t *)Text, sizeof(Text)); 
    
    printf("CRC8 result: %#02x\r\n", CRC8_result);
    if(CRC8_result != 0x0D)
    {
        printf("CRC8 err\r\n");
    }
    printf("CRC8 tset END\r\n\r\n");

    
    // CRC16_CCITT_FALSE
    printf("CRC16_CCITT_FALSE tset start\r\n");
    crc_init(CRC16_CCITT_FALSE);
    CRC16_result = crc_Calculate((uint8_t *)Text, sizeof(Text)); 
    
    printf("CRC16 result: %#04x\r\n", CRC16_result);
    if(CRC16_result != 0xF272)
    {
        printf("CRC16_CCITT_FALSE err\r\n");
    }
    printf("CRC16_CCITT_FALSE tset END\r\n\r\n");


    // CRC16_XMODEM
    printf("CRC16_XMODEM tset start\r\n");
    crc_init(CRC16_XMODEM);
    CRC16_result = crc_Calculate((uint8_t *)Text, sizeof(Text)); 
    
    printf("CRC16 result: %#04x\r\n", CRC16_result);
    if(CRC16_result != 0x9878)
    {
        printf("CRC16_XMODEM err\r\n");
    }
    printf("CRC16_XMODEM tset END\r\n\r\n");
    
    
    // CRC32_MPEG2
    printf("CRC32_MPEG2 tset start\r\n");
    crc_init(CRC32_MPEG2);
    CRC32_result = crc_Calculate((uint8_t *)Text, sizeof(Text)); 
    
    printf("CRC32 result: %#08x\r\n", CRC32_result);
    if(CRC32_result != 0xCA464A01)
    {
        printf("CRC32_MPEG2 err\r\n");
    }
    printf("CRC32_MPEG2 tset END\r\n\r\n");
}
