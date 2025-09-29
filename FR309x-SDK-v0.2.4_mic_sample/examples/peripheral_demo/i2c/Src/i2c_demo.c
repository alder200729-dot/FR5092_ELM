/*
  ******************************************************************************
  * @file    i2c_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   I2C module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "i2c_demo.h"

GPIO_InitTypeDef   GPIO_Handle;
I2C_HandleTypeDef  I2C0_Handle;

uint8_t TxBufferI2C[256];
uint8_t RxBufferI2C[256];

/************************************************************************************
 * @fn      i2c_demo
 *
 * @brief   i2c demo

 */
void i2c_demo(void)
{
	uint32_t i;

    /* init i2c CLOCK */ 	
	__SYSTEM_I2C0_CLK_ENABLE();
    printf("i2c clock:%d\r\n", system_get_peripheral_clock(PER_CLK_UARTx));
	
	/* I2C IO Init */
    GPIO_Handle.Pin       = GPIO_PIN_0 | GPIO_PIN_1;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_3;
    gpio_init(GPIOA, &GPIO_Handle);

	/* I2C Init */
    I2C0_Handle.I2Cx = I2C0;
    I2C0_Handle.Init.I2C_Mode = I2C_MODE_MASTER_7BIT;
    I2C0_Handle.Init.SCL_HCNT = 500;
    I2C0_Handle.Init.SCL_LCNT = 500;
    i2c_init(&I2C0_Handle);
	
	for(i = 0; i < 256; i++)
	{
		TxBufferI2C[i] = i;
	}
	
    /* write EEPROM  */
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*0, &TxBufferI2C[32*0], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*1, &TxBufferI2C[32*1], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*2, &TxBufferI2C[32*2], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*3, &TxBufferI2C[32*3], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*4, &TxBufferI2C[32*4], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*5, &TxBufferI2C[32*5], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*6, &TxBufferI2C[32*6], 32);
    i2c_memory_write(&I2C0_Handle, 0xA0, 32*7, &TxBufferI2C[32*7], 32);
    
	/* read EEPROM */
    i2c_memory_read(&I2C0_Handle, 0xA0, 0, RxBufferI2C, 256);
    
    for (i = 0; i < 256; i++)
    {
		if (RxBufferI2C[i] != TxBufferI2C[i])
		{
            printf("I2C write EEPROM Error \r\n");
		}
    }
	
    printf("I2C EEPROM Demo end \r\n");
	
	while(1);
}
