/*
  ******************************************************************************
  * @file    tring_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   TRING module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "tring_demo.h"

uint8_t buffer[256];

 /************************************************************************************
 * @fn      tring_demo
 *
 * @brief   tring demo
 *
 */
void tring_demo(void)
{
    /* init TRING CLOCK */
    __SYSTEM_TRNG_CLK_ENABLE();
    
    /* init TRING */   
    trng_init();
    
    printf("tring read rand num start\r\n");
    while(1)
    {
        printf("\r\n");
        trng_read_rand_num(buffer, 24);
        for(int i = 0; i < 24; i++)
            printf("%02X:", buffer[i]);        
    }
}

