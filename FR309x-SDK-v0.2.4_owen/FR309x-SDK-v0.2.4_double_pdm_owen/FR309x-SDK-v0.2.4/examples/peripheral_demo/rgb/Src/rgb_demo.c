/*
  ******************************************************************************
  * @file    RGB_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   RGB interface module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "rgb_demo.h"
#include "gImage_1.h"
#include "gImage_2.h"
#include "gImage_3.h"

GPIO_InitTypeDef GPIO_Handle;
PARALLEL_HandTypeDef hparallel;
SPI_HandleTypeDef    spi_handle;
DMA_HandleTypeDef dma_handle;
DMA_HandleTypeDef dma1_handle;
struct_RGB_TypeDef_t rgb_handle;

unsigned char coply[460800];
uint32_t fps_count = 0;
uint32_t delay_coun = 0;

void rgb_lcd_enable_set(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_3,GPIO_PIN_SET); 
}

void rgb_lcd_enable_release(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_3,GPIO_PIN_CLEAR); 
}

void rgb_lcd_vsync_set(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_0,GPIO_PIN_SET);
}

void rgb_lcd_vsync__release(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_0,GPIO_PIN_CLEAR);
}

void rgb_lcd_hsync_set(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET);
}

void rgb_lcd_hsync__release(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_1,GPIO_PIN_CLEAR);
}

void rgb_lcd_reset_set(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_2,GPIO_PIN_SET);
}

void rgb_lcd_reset_release(void)
{
    gpio_write_pin(GPIOA,GPIO_PIN_2,GPIO_PIN_CLEAR);
}

void rgb_spi_cs_release(void)
{
    gpio_write_pin(GPIOD,GPIO_PIN_1,GPIO_PIN_SET);
}

void rgb_spi_cs_set(void)
{
    gpio_write_pin(GPIOD,GPIO_PIN_1,GPIO_PIN_CLEAR);
}

 /************************************************************************************
 * @fn      rgb_demo
 *
 * @brief   parallel demo
 *

 */
void rgb_demo(void)
{
    /* init parallel CLOCK */  
    __SYSTEM_PARALLEL_CLK_ENABLE();
    __SYSTEM_PARALLEL_CLK_SELECT_SPLL();
    __SYSTEM_GPIOA_CLK_ENABLE();
    __SYSTEM_GPIOD_CLK_ENABLE();   
    __SYSTEM_DMA0_CLK_ENABLE();
    __SYSTEM_DMA1_CLK_ENABLE();
    __SYSTEM_TIMER0_CLK_ENABLE();
    __SYSTEM_SPI_MASTER1_X8_CLK_ENABLE();    
    printf("parallel clock:%d\r\n", system_get_peripheral_clock( PER_CLK_PARALLEL));
    
    /* RGB io init */ 
    /*
        D0~D15 PA12~PB11
        DCLK   PA9
    */
    GPIO_Handle.Alternate = GPIO_FUNCTION_8;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pin       = 0xFFF;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOB, &GPIO_Handle);  
    
    GPIO_Handle.Alternate = GPIO_FUNCTION_8;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pin       = 0xFF00;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOA, &GPIO_Handle);
    
    /* 
       PA0: VSYNC
       PA1: HSYNC
       PA2: RESET
       PA3: DE
    */    
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    GPIO_Handle.Pin       = 0xF;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOA, &GPIO_Handle); 
    
    /* SPI io init */  
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pin       = 0xD;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOD, &GPIO_Handle);  

    /* PD1: SPI CS */ 
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    GPIO_Handle.Pin       = 0x02;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    gpio_init(GPIOD, &GPIO_Handle); 
    
    rgb_spi_cs_release();
    system_delay_us(1000 * 20);

    /* SPI init */     
    spi_handle.SPIx                       = SPIMX8_1;
    spi_handle.Init.Work_Mode             = SPI_WORK_MODE_3;
    spi_handle.Init.Frame_Size            = SPI_FRAME_SIZE_9BIT;
    spi_handle.Init.BaudRate_Prescaler    = 100;
    spi_handle.Init.TxFIFOEmpty_Threshold = 0;
    spi_handle.Init.RxFIFOFull_Threshold  = 0;
    spi_master_init(&spi_handle);

    /* PARALLEL Init */ 
    hparallel.PARALLELx = PARALLEL0;
    hparallel.Init.DataBusSelect = DATA_BUS_16_BIT;
    hparallel.Init.ParallelMode  = MODE_8080;
    hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_0 = 1;
    hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_1 = 0;
    hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_2 = 3; 
    hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_3 = 2;  
    hparallel.Init.ReadClock  = WDCLK_DIV_4;
    hparallel.Init.WriteClock = WDCLK_DIV_1;
    parallel_init(&hparallel); 
    hparallel.PARALLELx->CRM.WR_L_LEN = 2;
    hparallel.PARALLELx->CRM.WR_H_LEN = 1;   
    __PARALLEL_CS_SET(hparallel.PARALLELx);

    /* DMA Init */
    system_dmac_request_id_config(PARALLEL_INTERFACE,DMA0_REQUEST_ID_2);    
    dma_handle.DMAx                       = DMA0;
    dma_handle.Channel                    = DMA_Channel0;
    dma_handle.Init.Data_Flow             = DMA_M2P_DMAC;
    dma_handle.Init.Request_ID            = DMA0_REQUEST_ID_2;
    dma_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
    dma_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_1;
    dma_handle.Init.Source_Inc            = DMA_ADDR_INC_INC;
    dma_handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;
    dma_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_32;
    dma_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_32;
    dma_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_16;
    dma_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_16;
    dma_init(&dma_handle);
    
    dma1_handle.DMAx                       = DMA1;
    dma1_handle.Channel                    = DMA_Channel1;
    dma1_handle.Init.Data_Flow             = DMA_M2M_DMAC;
    dma1_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_4;
    dma1_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_2;
    dma1_handle.Init.Source_Inc            = DMA_ADDR_INC_INC;
    dma1_handle.Init.Desination_Inc        = DMA_ADDR_INC_INC;
    dma1_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_32;
    dma1_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_32;
    dma1_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_32;
    dma1_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_32;
    dma_init(&dma1_handle);

    /* rgb init */
    rgb_init();
    
    NVIC_ClearPendingIRQ(TIMER0_IRQn);
    NVIC_EnableIRQ(TIMER0_IRQn);  
    NVIC_ClearPendingIRQ(DMA0_IRQn);
    NVIC_EnableIRQ(DMA0_IRQn); 
    
    /* rgb start */    
    rgb_display_start(Timer0, &rgb_handle, 25, coply);  
    
    while(1)
    { 
        if(fps_count >= 100)
        {
            fps_count = 0; 
            if(delay_coun == 0)
            {
                dma_start(&dma1_handle, (uint32_t)&gImage_1[0],(uint32_t)&coply[0], 115200); 
                delay_coun++;                  
            }
            else if(delay_coun == 1)
            {
                dma_start(&dma1_handle, (uint32_t)&gImage_2[0],(uint32_t)&coply[0], 115200);                  
                delay_coun++;    
            }
            else
            {
                dma_start(&dma1_handle, (uint32_t)&gImage_3[0],(uint32_t)&coply[0], 115200);               
                delay_coun = 0;                
            }          
        }   
    }
}

void timer0_irq(void)
{
    fps_count++;
    rgb_timer_IRQHandler(Timer0,&rgb_handle);
}

void dma0_irq(void)
{
    rgb_dma_IRQHandler(&rgb_handle); 
}
