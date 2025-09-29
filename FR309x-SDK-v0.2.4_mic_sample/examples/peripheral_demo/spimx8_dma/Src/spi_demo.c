/*
  ******************************************************************************
  * @file    spi_demo.c
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2024
  * @brief   SPI module Demo.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#include "spi_demo.h"

GPIO_InitTypeDef   GPIO_Handle;
SPI_HandleTypeDef  SPI0_Handle;
DMA_HandleTypeDef  DMA_Chan0_Handle;

uint8_t TxBufferSPI[256];
uint8_t RxBufferSPI[256];

/************************************************************************************
 * @fn      spi_to_dma_demo
 *
 * @brief   spi_to_dma_demo
 */
void spi_to_dma_demo(enum_Demo_t fe_Demo)
{ 
	uint32_t i;

    for (i = 0; i < 256; i++)
	{
	    TxBufferSPI[i] = i;
	}
    
    /* init SPIMX8_1 GPIO dma CLOCK */  	
	__SYSTEM_SPI_MASTER1_X8_CLK_SELECT_SPLL();
    __SYSTEM_GPIOC_CLK_ENABLE();
	__SYSTEM_SPI_MASTER1_X8_CLK_ENABLE();
    __SYSTEM_DMA0_CLK_ENABLE();    
    __SYSTEM_DMA1_CLK_ENABLE();      
    printf("spimx8 clock:%d\r\n", system_get_peripheral_clock(PER_CLK_SPIMX8_1));    

	/* SPI IO Init */
	/* PC8 --- CLK */
	/* PC9 --- CS  */
	/* PC10 --- IO0 */
	/* PC11 --- IO1 */
	/* PC12 --- IO2 */
	/* PC13 --- IO3 */
    GPIO_Handle.Pin       = GPIO_PIN_8 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
    GPIO_Handle.Mode      = GPIO_MODE_AF_PP;
    GPIO_Handle.Pull      = GPIO_PULLUP;
    GPIO_Handle.Alternate = GPIO_FUNCTION_7;
    gpio_init(GPIOC, &GPIO_Handle);
    
	/* PC9 --- CS: software control */
    GPIO_Handle.Pin       = GPIO_PIN_9;
    GPIO_Handle.Mode      = GPIO_MODE_OUTPUT_PP;
    gpio_init(GPIOC, &GPIO_Handle);
    
    __SPI_CS_Release();   
    
    /* init spi */ 
    SPI0_Handle.SPIx                       = SPIMX8_1;
    SPI0_Handle.Init.Work_Mode             = SPI_WORK_MODE_3;
    SPI0_Handle.Init.Frame_Size            = SPI_FRAME_SIZE_8BIT;
    SPI0_Handle.Init.BaudRate_Prescaler    = 100;
    SPI0_Handle.Init.TxFIFOEmpty_Threshold = 20;
    SPI0_Handle.Init.RxFIFOFull_Threshold  = 1;
    spi_master_init(&SPI0_Handle);  

    switch(fe_Demo)
    {
        
        case DMA_M2P_SPI:
        {
            printf("spi to dma demo: DMA_M2P_SPI test \r\n");   
            
            /* init DMA */
            system_dmac_request_id_config(SPIMX8_1_TX,DMA0_REQUEST_ID_6);
            DMA_Chan0_Handle.DMAx                       = DMA0;            
            DMA_Chan0_Handle.Channel                    = DMA_Channel0;
            DMA_Chan0_Handle.Init.Data_Flow             = DMA_M2P_DMAC;
            DMA_Chan0_Handle.Init.Request_ID            = 6;
            DMA_Chan0_Handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
            DMA_Chan0_Handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_2; 
            DMA_Chan0_Handle.Init.Source_Inc            = DMA_ADDR_INC_INC;          /* source address increase */
            DMA_Chan0_Handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;    /* Desination address no change */
            DMA_Chan0_Handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_8;      /* source     data transfer width 8bit */
            DMA_Chan0_Handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_8;      /* Desination data transfer width 8bit */
            DMA_Chan0_Handle.Init.Source_Burst_Len      = DMA_BURST_LEN_1;
            DMA_Chan0_Handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_1;  
            dma_init(&DMA_Chan0_Handle);
            
            /* spi x4 configuration */
            __SPI_CS_Select();            
            SPI0_Handle.MultWireParam.Address           = 0x123456;
            SPI0_Handle.MultWireParam.AddressLength     = ADDR_24BIT;
            SPI0_Handle.MultWireParam.Instruct          = 0x32;
            SPI0_Handle.MultWireParam.InstructLength    = INST_8BIT;
            SPI0_Handle.MultWireParam.Wire_X2X4X8       = Wire_X4;             
            spi_master_transmit_X2X4X8_DMA(&SPI0_Handle);
            
            /* start dma */          
            dma_start(&DMA_Chan0_Handle, (uint32_t)TxBufferSPI, (uint32_t)&SPI0_Handle.SPIx->DR, 256);
            while(!dma_get_tfr_Status(&DMA_Chan0_Handle));
            dma_clear_tfr_Status(&DMA_Chan0_Handle); 

            printf("spi to dma demo end\r\n");  
        }break;
        
        case DMA_P2M_SPI:
        {
            printf("spi to dma demo: DMA_P2M_SPI test \r\n");
            
            /* init DMA */
            system_dmac_request_id_config(SPIMX8_1_RX,DMA0_REQUEST_ID_2);
            DMA_Chan0_Handle.DMAx                       = DMA0;            
            DMA_Chan0_Handle.Channel                    = DMA_Channel0;
            DMA_Chan0_Handle.Init.Data_Flow             = DMA_P2M_DMAC;
            DMA_Chan0_Handle.Init.Request_ID            = 2;
            DMA_Chan0_Handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_3;
            DMA_Chan0_Handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_2; 
            DMA_Chan0_Handle.Init.Source_Inc            = DMA_ADDR_INC_NO_CHANGE;    /* source address increase */
            DMA_Chan0_Handle.Init.Desination_Inc        = DMA_ADDR_INC_INC;          /* Desination address no change */
            DMA_Chan0_Handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_8;      /* source     data transfer width 8bit */
            DMA_Chan0_Handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_8;      /* Desination data transfer width 8bit */
            DMA_Chan0_Handle.Init.Source_Burst_Len      = DMA_BURST_LEN_1;
            DMA_Chan0_Handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_1;
            dma_init(&DMA_Chan0_Handle);
            
            /* spi x4 configuration */
            __SPI_CS_Select();               
            SPI0_Handle.MultWireParam.Address           = 0x123456;
            SPI0_Handle.MultWireParam.AddressLength     = ADDR_24BIT;
            SPI0_Handle.MultWireParam.Instruct          = 0x32;
            SPI0_Handle.MultWireParam.InstructLength    = INST_8BIT; 
            SPI0_Handle.MultWireParam.ReceiveWaitCycles = 0;  
            SPI0_Handle.MultWireParam.Wire_X2X4X8       = Wire_X4;             
            spi_master_receive_X2X4X8_DMA(&SPI0_Handle,256);
            
            /* start dma */                     
            dma_start(&DMA_Chan0_Handle, (uint32_t)&SPI0_Handle.SPIx->DR, (uint32_t)RxBufferSPI, 256);
            while(!dma_get_tfr_Status(&DMA_Chan0_Handle));
            dma_clear_tfr_Status(&DMA_Chan0_Handle);  
            
            printf("spi to dma demo end\r\n");              
        }break;
        
        case DMA_M2P_SPI_IT:
        {
            printf("spi to dma demo: DMA_M2P_SPI_IT test \r\n");   
            
            /* init DMA */
            system_dmac_request_id_config(SPIMX8_1_TX,DMA0_REQUEST_ID_2);
            DMA_Chan0_Handle.DMAx                       = DMA0;            
            DMA_Chan0_Handle.Channel                    = DMA_Channel0;
            DMA_Chan0_Handle.Init.Data_Flow             = DMA_M2P_DMAC;
            DMA_Chan0_Handle.Init.Request_ID            = 2;
            DMA_Chan0_Handle.Init.Source_Master_Sel     = DMA_AHB_MASTER_2;
            DMA_Chan0_Handle.Init.Desination_Master_Sel = DMA_AHB_MASTER_3; 
            DMA_Chan0_Handle.Init.Source_Inc            = DMA_ADDR_INC_INC;          /* source address increase */
            DMA_Chan0_Handle.Init.Desination_Inc        = DMA_ADDR_INC_NO_CHANGE;    /* Desination address no change */
            DMA_Chan0_Handle.Init.Source_Width          = DMA_TRANSFER_WIDTH_8;      /* source     data transfer width 8bit */
            DMA_Chan0_Handle.Init.Desination_Width      = DMA_TRANSFER_WIDTH_8;      /* Desination data transfer width 8bit */
            DMA_Chan0_Handle.Init.Source_Burst_Len      = DMA_BURST_LEN_1;
            DMA_Chan0_Handle.Init.Desination_Burst_Len  = DMA_BURST_LEN_1;  
            dma_init(&DMA_Chan0_Handle);
            
            NVIC_ClearPendingIRQ(DMA0_IRQn);
            NVIC_EnableIRQ(DMA0_IRQn);  
            
            /* spi x4 configuration */
            __SPI_CS_Select();             
            SPI0_Handle.MultWireParam.Address           = 0x123456;
            SPI0_Handle.MultWireParam.AddressLength     = ADDR_24BIT;
            SPI0_Handle.MultWireParam.Instruct          = 0x32;
            SPI0_Handle.MultWireParam.InstructLength    = INST_8BIT; 
            SPI0_Handle.MultWireParam.Wire_X2X4X8       = Wire_X4;             
            spi_master_transmit_X2X4X8_DMA(&SPI0_Handle);
            
            /* start dma */              
            dma_start_IT(&DMA_Chan0_Handle, (uint32_t)TxBufferSPI, (uint32_t)&SPI0_Handle.SPIx->DR, 256);         
        }break;
        
        default :break;   
    }
    
	while(1);
}

/************************************************************************************
 * @fn      dma0_irq
 *
 * @brief   dma interrupt handler
 */
void dma0_irq(void)
{
    if (dma_get_tfr_Status(&DMA_Chan0_Handle))
    {
        dma_clear_tfr_Status(&DMA_Chan0_Handle);

        printf("this is dma interrupt handler \r\n");
        printf("spi demo: memory to peripheral use dma test END \r\n");
    }
}
