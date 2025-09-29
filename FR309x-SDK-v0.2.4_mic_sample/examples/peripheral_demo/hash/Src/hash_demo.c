/*
  ******************************************************************************
  * @file    hash_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   HASH module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "hash_demo.h"

uint8_t Text[] = {0x11, 0x22, 0x33, 0x44, 0x55, 
                  0x66, 0x77, 0x88, 0x99, 0xAA,
                  0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

uint8_t TextHash256[] = {0x40,0xcd,0xab,0x38,0x64,0x06,0xa4,0x41,
                         0xd5,0x93,0x17,0x1b,0x34,0x3e,0x73,0x5a,
                         0xa2,0x27,0x48,0x33,0x88,0x4e,0xbc,0x3e,
                         0x0f,0xd8,0x05,0x4e,0xf7,0x6d,0x1c,0x5b};
    
 /************************************************************************************
 * @fn      hash_demo
 *
 * @brief   hash demo
 */
void hash_demo(void)
{
    uint8_t Hsah_result[32];

    __SYSTEM_SEC_CLK_ENABLE();
    __SYSTEM_SHA_CLK_ENABLE();

    sha_init(SHA_256);
    sha_update(Text, sizeof(Text));
    sha_final(Hsah_result);
    
    printf("\r\nHASH256 result: ");
    for (int i = 0; i < 32; i++)
    {
        printf("%02X ", Hsah_result[i]);
    }
}
