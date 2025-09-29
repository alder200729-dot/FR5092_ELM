/*
  ******************************************************************************
  * @file    uart_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   UART module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "uart_demo.h"

uint8_t Checkbuf[256];

GPIO_InitTypeDef    GPIO_Handle;
UART_HandleTypeDef  Uart1_handle;
DMA_HandleTypeDef   DMA_Chan2;
DMA_HandleTypeDef   DMA_Chan3;

 /************************************************************************************
 * @fn      uart_demo
 *
 * @brief   uart demo
 *
 * @param   fe_Demo: demo select. 

 */
 void uart_demo(enum_uart_Demo_t uart_Demo)
{  
    /* init UART/DMA CLOCK */  
    __SYSTEM_UART1_CLK_ENABLE();
    __SYSTEM_DMA0_CLK_ENABLE();
    __SYSTEM_DMA1_CLK_ENABLE();
    printf("uart clock:%d\r\n", system_get_peripheral_clock(PER_CLK_UARTx));

    /* init GPIO Alternate Function */
    GPIO_Handle.Pin       = GPIO_PIN_4|GPIO_PIN_5;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_1;
    gpio_init(GPIOA, &GPIO_Handle);

    /* init uart1 */   
    Uart1_handle.UARTx = UART1;
    Uart1_handle.Init.BaudRate   = 115200;
    Uart1_handle.Init.DataLength = UART_DATA_LENGTH_8BIT;
    Uart1_handle.Init.StopBits   = UART_STOPBITS_1;
    Uart1_handle.Init.Parity     = UART_PARITY_NONE;
    Uart1_handle.Init.FIFO_Mode  = UART_FIFO_ENABLE;
    Uart1_handle.Init.AUTO_FLOW  = UART_AUTO_FLOW_DISABLE;    
    uart_init(&Uart1_handle);
    
    switch(uart_Demo)
    {
        /* uart transmit and receive*/
        case UART_TRANSMIT_RECEIVE:
        {
            printf("Uart1 transmit and receive start\r\n");
            
            while(1)
            {
                uart_receive(&Uart1_handle, Checkbuf, 1);            
                uart_transmit(&Uart1_handle, Checkbuf, 1);                
            }
        }
        
        /* uart transmit and receive use interrupt*/        
        case UART_TRANSMIT_RECEIVE_IT:
        {
            printf("Uart1 transmit_IT and receive_IT start\r\n");
            
            NVIC_EnableIRQ(UART1_IRQn);
            NVIC_SetPriority(UART1_IRQn, 0);
            
            uart_receive_IT(&Uart1_handle, Checkbuf, 256);
            while(Uart1_handle.b_RxBusy);
            
            uart_transmit_IT(&Uart1_handle, Checkbuf, 256);
            while(Uart1_handle.b_TxBusy);
            
            printf("Uart1 transmit_IT and receive_IT end\r\n");
            
            while(1);        
        }
        
        /* uart transmit and receive use dma*/ 
        case UART_TRANSMIT_RECEIVE_DMA:
        {
            printf("Uart1 transmit_dma and receive_dma start\r\n");

            system_dmac_request_id_config(UART1_RX,DMA0_REQUEST_ID_3);
            system_dmac_request_id_config(UART1_TX,DMA0_REQUEST_ID_2);
            
            DMA_Chan2.DMAx                       = DMA0;
            DMA_Chan2.Channel                    = DMA_Channel2;
            DMA_Chan2.Init.Data_Flow             = DMA_M2P_DMAC;
            DMA_Chan2.Init.Request_ID            = 2;
            DMA_Chan2.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
            DMA_Chan2.Init.Desination_Master_Sel = DMA_AHB_MASTER_2;
            DMA_Chan2.Init.Source_Inc            = DMA_ADDR_INC_INC;
            DMA_Chan2.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;
            DMA_Chan2.Init.Source_Width          = DMA_TRANSFER_WIDTH_8;
            DMA_Chan2.Init.Desination_Width      = DMA_TRANSFER_WIDTH_8;
            DMA_Chan2.Init.Desination_Burst_Len  = DMA_BURST_LEN_1;
            DMA_Chan2.Init.Source_Burst_Len      = DMA_BURST_LEN_1;            
            dma_init(&DMA_Chan2);
            
            DMA_Chan3.DMAx                       = DMA0;
            DMA_Chan3.Channel                    = DMA_Channel3;
            DMA_Chan3.Init.Data_Flow             = DMA_P2M_DMAC;
            DMA_Chan3.Init.Request_ID            = 3;
            DMA_Chan3.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
            DMA_Chan3.Init.Desination_Master_Sel = DMA_AHB_MASTER_2;            
            DMA_Chan3.Init.Source_Inc            = DMA_ADDR_INC_NO_CHANGE;
            DMA_Chan3.Init.Desination_Inc        = DMA_ADDR_INC_INC;
            DMA_Chan3.Init.Source_Width          = DMA_TRANSFER_WIDTH_8;
            DMA_Chan3.Init.Desination_Width      = DMA_TRANSFER_WIDTH_8;
            DMA_Chan2.Init.Desination_Burst_Len  = DMA_BURST_LEN_1;
            DMA_Chan2.Init.Source_Burst_Len      = DMA_BURST_LEN_1; 
            dma_init(&DMA_Chan3);

            dma_start(&DMA_Chan3, (uint32_t)&Uart1_handle.UARTx->DATA_DLL.DATA, (uint32_t)Checkbuf, 256);
            while(!dma_get_tfr_Status(&DMA_Chan3));
            dma_clear_tfr_Status(&DMA_Chan3);
            
            dma_start(&DMA_Chan2, (uint32_t)Checkbuf, (uint32_t)&Uart1_handle.UARTx->DATA_DLL.DATA, 256);     
            while(!dma_get_tfr_Status(&DMA_Chan2));
            dma_clear_tfr_Status(&DMA_Chan2);
    
            printf("Uart1 transmit_dma and receive_dma end\r\n");
            
            while(1);   
        }  
    }
}

void uart1_irq(void)
{
    uart_IRQHandler(&Uart1_handle);
}
