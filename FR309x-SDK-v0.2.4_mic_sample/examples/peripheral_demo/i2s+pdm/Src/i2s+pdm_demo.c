/*
  ******************************************************************************
  * @file    i2s+pdm_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   I2S+PDM module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "i2s+pdm_demo.h"

GPIO_InitTypeDef GPIO_Handle;
PDM_HandleTypeDef hpdm;
I2S_HandleTypeDef hi2s;

uint16_t Pdm_Rxbuf[246];
uint32_t I2s_Txbuf[246];
const static char *hex2char0 = "0123456789abcdef";

static void pdm_callback(PDM_HandleTypeDef *hpdm)
{ 
    pdm_read_data(hpdm, hpdm->p_RxData);
#if 0    
    for (int i = 0; i < 48; i++)
    {
        I2s_Txbuf[i] = ((Pdm_Rxbuf[i] << 16) | Pdm_Rxbuf[i]);
    }
    
    i2s_send_data(&hi2s,I2s_Txbuf,48);
#endif	
}

 /************************************************************************************
 * @fn      i2s_pdm_demo
 *
 * @brief   i2s+pdm demo
 *
 */
void i2s_pdm_demo(void)
{
    /* init PDM0 and I2S0 CLOCK */  
    __SYSTEM_I2S_CLK_SELECT_AUPLL();
    __SYSTEM_PDM0_CLK_ENABLE();
    __SYSTEM_I2S0_CLK_ENABLE();
    
    printf("i2s clock:%d\r\n", system_get_peripheral_clock( PER_CLK_I2Sx)); 
    printf("pdm0 clock:%d\r\n", system_get_peripheral_clock( PER_CLK_PDM0)); 
    

    /* init PDM io */      
    GPIO_Handle.Alternate = GPIO_FUNCTION_A;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pin       = GPIO_PIN_6;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOA,&GPIO_Handle);	
	
    /* init PDM io */      
    GPIO_Handle.Alternate = GPIO_FUNCTION_A;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pin       = GPIO_PIN_3;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOB,&GPIO_Handle);	
	
	
    /* init I2S io */ 
    GPIO_Handle.Alternate = GPIO_FUNCTION_B;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pin       = GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15;
    GPIO_Handle.Pull      = 0;
    gpio_init(GPIOA,&GPIO_Handle);  

    /* init PDM */
    hpdm.PDMx = PDM0;
    hpdm.Init.SampleRate         = PDM_SAMPLE_RATE_16000;
    hpdm.Init.OverSampleMode     = PDM_OSM_2;
    hpdm.Init.ChannelMode        = PDM_MONO_LEFT;//PDM_STEREO;//PDM_MONO_LEFT;
    hpdm.Init.Volume             = PDM_VOL_10;
    hpdm.Init.FIFO_FullThreshold = 48;
    hpdm.RxCallback              = pdm_callback;
    pdm_init(&hpdm); 
    
    /* init I2S */
    hi2s.I2Sx = I2S0;
    hi2s.Init.Mode          = I2S_MODE_MASTER;
    hi2s.Init.Standard      = I2S_STANDARD_PHILIPS;
    hi2s.Init.DataFormat    = I2S_DATA_FORMAT_16BIT;
    hi2s.Init.BCLKDIV       = 125;   
    hi2s.Init.ChannelLength = 16;
    i2s_init(&hi2s);
 
    /* PDM Rx Start */
    NVIC_EnableIRQ(PDM0_IRQn);    
    pdm_start_IT(&hpdm, Pdm_Rxbuf);
    while(1);
}

void pdm0_irq(void)
{   
    pdm_IRQHandler(&hpdm); 
}
