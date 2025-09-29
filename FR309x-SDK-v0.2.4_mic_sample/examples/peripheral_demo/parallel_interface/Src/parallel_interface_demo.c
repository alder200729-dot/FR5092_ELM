/*
  ******************************************************************************
  * @file    parallel_interface_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2023
  * @brief   parallel interface module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "parallel_interface_demo.h"

GPIO_InitTypeDef GPIO_Handle;
PARALLEL_HandTypeDef hparallel;
DMA_HandleTypeDef dma_handle;

uint32_t WBuffer[320];
 /************************************************************************************
 * @fn      parallel_demo
 *
 * @brief   parallel demo
 *
 * @param   fe_Demo: demo select. 

 */
void parallel_demo(enum_PARALLEL_Demo_t fe_Demo)
{
    /* init parallel CLOCK */  
    __SYSTEM_PARALLEL_CLK_ENABLE();
    __SYSTEM_PARALLEL_CLK_SELECT_COREH();
    __SYSTEM_DMA0_CLK_ENABLE();
    
    printf("parallel clock:%d\r\n", system_get_peripheral_clock( PER_CLK_PARALLEL));
    
    memset(WBuffer,0xE007E007,sizeof(WBuffer));

    switch(fe_Demo)
    {
        case PARALLEL_INTERACTION:
        {
            printf("PARALLEL demo: Interaction Start \r\n");
            /* PARALLEL io init */ 
            GPIO_Handle.Alternate = GPIO_FUNCTION_8;
            GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
            GPIO_Handle.Pin       = 0xFFF;
            GPIO_Handle.Pull      = GPIO_PULLUP;
            gpio_init(GPIOD, &GPIO_Handle);

            /* PARALLEL Init */ 
            hparallel.PARALLELx = PARALLEL0;
            hparallel.Init.DataBusSelect = DATA_BUS_8_BIT;
            hparallel.Init.ParallelMode  = MODE_8080;
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_0 = 0;
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_1 = 1;
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_2 = 2; 
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_3 = 3; 
            hparallel.PARALLELx->CRM.WRITE_CLK_CFG = 1;
            hparallel.PARALLELx->CRM.READ_CLK_CFG  = 1;    
            hparallel.Init.ReadClock  = RDCLK_DIV_4;
            hparallel.Init.WriteClock = RDCLK_DIV_4;
            parallel_init(&hparallel);         

            __PARALLEL_CS_SET(hparallel.PARALLELx);
            /* writer cmd */
            Parallel_write_cmd(&hparallel,0xE8);
            /* writer param */
            Parallel_write_param(&hparallel,0x05);  
            /* writer data */            
            Parallel_write_data(&hparallel,(uint32_t *)WBuffer,sizeof(WBuffer));
            
            while(1);
        }
        
        case PARALLEL_INTERACTION_DMA:
        {
            printf("PARALLEL demo: Interaction with DMA Start \r\n");
            
            /* PARALLEL io init */ 
            GPIO_Handle.Alternate = GPIO_FUNCTION_8;
            GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
            GPIO_Handle.Pin       = 0xFFF;
            GPIO_Handle.Pull      = GPIO_PULLUP;
            gpio_init(GPIOD, &GPIO_Handle);

            /* PARALLEL Init */ 
            hparallel.PARALLELx = PARALLEL0;
            hparallel.Init.DataBusSelect = DATA_BUS_8_BIT;
            hparallel.Init.ParallelMode  = MODE_8080;
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_0 = 0;
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_1 = 1;
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_2 = 2; 
            hparallel.PARALLELx->DATA_CFG.DATA_TRANS_SEQ_3 = 3; 
            hparallel.PARALLELx->CRM.WRITE_CLK_CFG = 1;
            hparallel.PARALLELx->CRM.READ_CLK_CFG  = 1;    
            hparallel.Init.ReadClock  = RDCLK_DIV_4;
            hparallel.Init.WriteClock = RDCLK_DIV_4;
            parallel_init(&hparallel);    

            /* DMA Init */
            system_dmac_request_id_config(PARALLEL_INTERFACE,DMA0_REQUEST_ID_2);    
            dma_handle.DMAx                       = DMA0;
            dma_handle.Channel                    = DMA_Channel0;
            dma_handle.Init.Data_Flow             = DMA_M2P_DMAC;
            dma_handle.Init.Request_ID            = DMA0_REQUEST_ID_2;
            dma_handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
            dma_handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_2;
            dma_handle.Init.Source_Inc            = DMA_ADDR_INC_INC;
            dma_handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;
            dma_handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_32;
            dma_handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_32;
            dma_handle.Init.Source_Burst_Len      = DMA_BURST_LEN_16;
            dma_handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_16;
            dma_init(&dma_handle);   

            /* writer cmd */
            Parallel_write_cmd(&hparallel,0xE8);
            /* writer param */
            Parallel_write_param(&hparallel,0x05); 
            /* writer data */             
            __PARALLEL_SET_WR_LEN(hparallel.PARALLELx,sizeof(WBuffer) * 4);
            dma_start(&dma_handle, (uint32_t)&WBuffer[0],(uint32_t)&hparallel.PARALLELx->TX_FIFO, sizeof(WBuffer));   
            while(!dma_get_tfr_Status(&dma_handle));
            dma_clear_tfr_Status(&dma_handle);  
            
            while(1);
        }   
    }  
}
