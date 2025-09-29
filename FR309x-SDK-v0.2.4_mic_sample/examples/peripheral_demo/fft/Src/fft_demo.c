/*
  ******************************************************************************
  * @file    fft_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   FFT module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "fft_demo.h"
#include "data_export_512fft.h"

uint32_t FFT_Buffer[1024];
uint32_t IFFT_Buffer[1024];

FFT_HandleTypeDef hfft;

 /************************************************************************************
 * @fn      fft_demo
 *
 * @brief   fft demo
 *
 * @param   fft_Demo: demo select. 

 */
void fft_demo(enum_fft_Demo_t fft_Demo)
{
    switch(fft_Demo)
    {
        case FFT_CAL:
        { 
            /* init FFT CLOCK */
            __SYSTEM_FFT_CLK_ENABLE();
            
            /*
                FFT init:
                FFT_Cal_Mode : FFT calculate mode.
                FFT_Samples  : number of Sample.
                Calculate the total = fu32_BlockCNT * FFT_Samples.
            */
            /* FFT 512 Samples calculation, Calculate the total = 512 * 2 */
            hfft.FFT_Init.FFT_Cal_Mode = FFT_CAL_MODE;
            hfft.FFT_Init.FFT_Samples  = FFT_512;
            fft_init(&hfft); 
            
            printf("FFT 512 samples calculation Start\r\n");
            fft_start(&hfft, (uint32_t *)data_export_512fft, (uint32_t *)FFT_Buffer, 2); 
            
            for(int i = 0; i < 1024; i++)
            {
                printf("results :%08X\r\n", FFT_Buffer[i]);
            }

            /* Inverse FFT 512 Samples calculation, Calculate the total = 512 * 1 */ 
            hfft.FFT_Init.FFT_Cal_Mode = IFFT_CAL_MODE;
            hfft.FFT_Init.FFT_Samples  = FFT_512;            
            fft_init(&hfft);

            printf("Inverse FFT 512 samples calculation Start\r\n");    
            fft_start(&hfft, (uint32_t *)data_export_512fft, (uint32_t *)IFFT_Buffer, 1);    

            for(int i = 0; i < 512; i++)
            {
                printf("results :%08X\r\n", IFFT_Buffer[i]);
            } 

            while(1);
        }break;
        
        case FFT_CAL_IT:
        {
            /* init FFT CLOCK */
            __SYSTEM_FFT_CLK_ENABLE();

            /* FFT 512 Samples calculation Interrupt mode, Calculate the total = 128 * 8 */
            hfft.FFT_Init.FFT_Cal_Mode = FFT_CAL_MODE;
            hfft.FFT_Init.FFT_Samples  = FFT_128;
            fft_init(&hfft);
            
            printf("Inverse FFT 128 samples calculation IT Start\r\n");             
            fft_start_IT(&hfft, (uint32_t *)data_export_512fft, (uint32_t *)FFT_Buffer, 8);  
            NVIC_EnableIRQ(FFT_IRQn); 
            while(hfft.FFT_Busy); 
            
            for(int i = 0; i < 1024; i++)
            {
                printf("results :%08X\r\n", FFT_Buffer[i]);
            }            
            
            /* Inverse FFT 512 Samples calculation Interrupt mode, Calculate the total = 256 * 2 */ 
            hfft.FFT_Init.FFT_Cal_Mode = IFFT_CAL_MODE;
            hfft.FFT_Init.FFT_Samples  = FFT_256;            
            fft_init(&hfft); 

            printf("Inverse FFT 256 samples calculation IT Start\r\n");             
            fft_start_IT(&hfft, (uint32_t *)data_export_512fft, (uint32_t *)IFFT_Buffer, 2);
            while(hfft.FFT_Busy); 

            for(int i = 0; i < 512; i++)
            {
                printf("results :%08X\r\n", IFFT_Buffer[i]);
            }             

            while(1); 
        }break;
        
        default:
            break;        
    }
}

void fft_irq(void)
{
    printf("fft_irq\r\n");
    
    fft_IRQHandler(&hfft);
}
