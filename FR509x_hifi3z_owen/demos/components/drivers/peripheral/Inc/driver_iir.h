/*
  ******************************************************************************
  * @file    driver_iir.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2022
  * @brief   Header file of IIR module.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __DRIVER_IIR_H__
#define __DRIVER_IIR_H__

#include "fr509x.h"

/** @addtogroup IIR_Registers_Section
  * @{
  */
/* ################################ Register Section Start ################################ */

/*IIR FILTER COEF00 REG  0x00*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_A12          : 24;//the first stage feedback coef a12
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF00_t;

/*IIR FILTER COEF01 REG  0x04*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_A13          : 24;//the first stage feedback coef a13
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF01_t;

/*IIR FILTER COEF02 REG  0x08*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_B11          : 24;//the first stage before feedback coef b11
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF02_t;

/*IIR FILTER COEF03 REG  0x0c*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_B12          : 24;//the first stage before feedback coef b12
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF03_t;

/*IIR FILTER COEF04 REG  0x10*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_B13          : 24;//the first stage before feedback coef b13
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF04_t;

/*IIR FILTER COEF02 REG  0x14*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_A22          : 24;//the first stage feedback coef a22
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF05_t;

/*IIR FILTER COEF06 REG  0x18*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_A23          : 24;//the first stage feedback coef a23
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF06_t;

/*IIR FILTER COEF07 REG  0x1c*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_B21          : 24;//the first stage before feedback coef b21
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF07_t;

/*IIR FILTER COEF08 REG  0x20*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_B22          : 24;//the first stage before feedback coef b22
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF08_t;

/*IIR FILTER COEF09 REG  0x24*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF_B23          : 24;//the first stage before feedback coef b23
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF09_t;

/*IIR FILTER COEF0A - IIR FILTER COEF13(0x28-0x4c) ignored*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t COEF             : 24;
        uint32_t RSV               : 8;
    } Bits;
} REG_IIR_COEF_OTHER_t;
/*IIR CTRL 0x50*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t N_DIV             : 7;//internal clk slow's div according to system clk,the value should be lager than 2*(order_sel + 1)*5
        uint32_t RSV1              : 1;
        uint32_t ORDER_SEL         : 2;//the number of filter order,0->2order,1->4order,2->6order;3->8order
        uint32_t RSV2              : 6;
        uint32_t NODE_SEL          : 2;//output node select,0->1st stage,1->2nd stage,2->3rd stage,3->4th stage
        uint32_t RSV3              : 6;
        uint32_t NBYTE_SEL         : 2;//apd hub valueable bytes select,0->the latest bytes is value,1->low 2 bytes...,2->low 3 bytes..,3->all bytes...
        uint32_t ESV4              : 6; 
    } Bits;
} REG_IIR_CTRL_t;


/*IIR THR FIFO 0x54*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t THR_TX_FIFO       : 6;//tx fifo half full threshold
        uint32_t RSV1              : 10;
        uint32_t THR_RX_FIFO       : 6;//rx fifo half full threshold
        uint32_t RSV2              : 10;
    } Bits;
} REG_IIR_THR_FIFO_t;

/*IIR DMA CFG 0x58*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t DMACR             : 2;//DMACR[0]=0->tx fifo request isr clear;DMACR[1]=0->rx fifo request isr clear
        uint32_t RSV1              : 6;
        uint32_t THR_TX_BURST      : 5;//tx request dma burst threshold
        uint32_t RSV2              : 3;
        uint32_t THR_RX_BURST      : 5;//rx request dma burst threshold
        uint32_t RSV3              : 11;
    } Bits;
} REG_IIR_DMA_CFG_t;

/*IIR INTCR 0x5C*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t INTCR             : 1;//write 0 clear iirflt_intr
        uint32_t RSV1              : 7;
        uint32_t INTCR_FLAG        : 1;
        uint32_t RSV2              : 23;       
    } Bits;
} REG_IIR_INTCR_t;

/*IIR SOFTRST 0x60*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t NRST_SOFT         : 1;//write 0 soft reset
        uint32_t RSV               : 31;
    } Bits;
} REG_IIR_SOFTRST_t;

/*IIR STATUS 0x78*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t TX_FIFO_FULL             : 1;//tx fifo full
        uint32_t TX_FIFO_EMPTY            : 1;//tx fifo empty
        uint32_t TX_FIFO_AL_EMPTY         : 1;//tx fifo half empty
        uint32_t RX_FIFO_FULL             : 1;//rx fifo full
        uint32_t RX_FIFO_EMPTY            : 1;//rx fifo empty
        uint32_t RX_FIFO_AL_EMPTY         : 1;//rx fifo half empty
        uint32_t RSV                      : 26;
    } Bits;
} REG_IIR_STATUS_t;

typedef struct 
{
    volatile REG_IIR_COEF00_t     IIR_COEF00;                /* Offset 0x00 */
    volatile REG_IIR_COEF01_t     IIR_COEF01;                /* Offset 0x04 */
    volatile REG_IIR_COEF02_t     IIR_COEF02;                /* Offset 0x08 */
    volatile REG_IIR_COEF03_t     IIR_COEF03;                /* Offset 0x0C */
    volatile REG_IIR_COEF04_t     IIR_COEF04;                /* Offset 0x10*/
    volatile REG_IIR_COEF05_t     IIR_COEF05;                /* Offset 0x14 */
    volatile REG_IIR_COEF06_t     IIR_COEF06;                /* Offser 0x18*/
    volatile REG_IIR_COEF07_t     IIR_COEF07;                /* Offser 0x1c*/
    volatile REG_IIR_COEF08_t     IIR_COEF08;                /* Offser 0x20*/
    volatile REG_IIR_COEF09_t     IIR_COEF09;                /* Offser 0x24*/
    volatile REG_IIR_COEF_OTHER_t IIR_COEF_OTHER[10];        /* Offser 0x28-0x4c*/
    volatile REG_IIR_CTRL_t       IIR_CTRL;                  /* Offset 0x50*/
    volatile REG_IIR_THR_FIFO_t   IIR_THR_FIFO;              /* Offset 0x54*/
    volatile REG_IIR_DMA_CFG_t    IIR_DMA_CFG;               /* Offset 0x58*/
    volatile REG_IIR_INTCR_t      IIR_INTCR;                 /* Offset 0x5C*/
    volatile REG_IIR_SOFTRST_t    IIR_SOFTRST;               /* Offset 0x60*/
    volatile uint32_t             RSV2[5];                   /* Offset 0x64-0x74*/
    volatile REG_IIR_STATUS_t     IIR_STATUS;                /* Offset 0x78*/
}struct_IIR_t;

#define IIR_FILTER                     ((struct_IIR_t *)IIR_BASE)
#define IIR_ACESSRAM                   (IIR_BASE + 0x80)

typedef struct
{
    uint32_t coef00;
    uint32_t coef01;
    uint32_t coef02;
    uint32_t coef03;
    uint32_t coef04;
    uint32_t coef05;
    uint32_t coef06;
    uint32_t coef07;
    uint32_t coef08;
    uint32_t coef09;
    uint32_t coef0a;
    uint32_t coef0b;
    uint32_t coef0c;
    uint32_t coef0d;
    uint32_t coef0e;
    uint32_t coef0f;
    uint32_t coef10;
    uint32_t coef11;
    uint32_t coef12;
    uint32_t coef13;
    
}struct_IIR_coef_t;

typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t n_div              :7;
        uint32_t order_sel          :2;
        uint32_t node_sel           :2;
        uint32_t nbyte_sel          :2;
        uint32_t thr_txfifo_thd     :6;
        uint32_t thr_rxfifo_thd     :6;
        uint32_t isr_en             :1;
        uint32_t rsv                :6;
    }Bits;
}struct_IIR_config_t;

typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t thr_txburst_dma          :5;
        uint32_t thr_rxburst_dma          :5;
        uint32_t tx_dma_en                :1;
        uint32_t rx_dma_en                :1;
        uint32_t rsv                      :20;
    }Bits;
}struct_IIR_DMA_config_t;

typedef enum{
    IIR_BYTE_1   = 0,
    IIR_BYTE_2   = 1,
    IIR_BYTE_3   = 2,
    IIR_BYTE_ALL = 3,
}enum_nbytes_sel_t;

typedef enum{
    THE_FIRST_STAGE_OUTPUT     = 0,
    THE_SENCOND_STAGE_OUTPUT   = 1,
    THE_THIRD_STAGE_OUTPUT     = 2,
    THE_FOURTH_STAGE_OUTPUT    = 3,
}enum_node_sel_t;

typedef enum{
    ORDER_2     = 0,
    ORDER_4     = 1,
    ORDER_6     = 2,
    ORDER_8     = 3,
}enum_order_sel_t;

typedef struct __IIR_HandleTypeDef
{
    struct_IIR_coef_t   IIRCoef;
    
    struct_IIR_config_t IIRConfig;
    
    struct_IIR_DMA_config_t IIRDmaConfig;
    
    enum_nbytes_sel_t   NbytesSel;
    
    enum_node_sel_t     NodeSel;
    
    enum_order_sel_t    OrderSel;

}IIR_HandleTypeDef;


#define __IIR_TX_FIFO_IS_FULL()          (IIR_FILTER->IIR_STATUS.Bits.TX_FIFO_FULL & 0x01)

#define __IIR_TX_FIFO_IS_EMPTY()         (IIR_FILTER->IIR_STATUS.Bits.TX_FIFO_EMPTY & 0x01)

#define __IIR_TX_FIFO_IS_ALEMPTY()       (IIR_FILTER->IIR_STATUS.Bits.TX_FIFO_AL_EMPTY & 0x01)

#define __IIR_RX_FIFO_IS_FULL()          (IIR_FILTER->IIR_STATUS.Bits.RX_FIFO_FULL & 0x01)

#define __IIR_RX_FIFO_IS_EMPTY()         (IIR_FILTER->IIR_STATUS.Bits.RX_FIFO_EMPTY & 0x01)

#define __IIR_RX_FIFO_IS_ALEMPTY()       (IIR_FILTER->IIR_STATUS.Bits.RX_FIFO_AL_EMPTY & 0x01)

#define __IIR_SOFTRST_SET()              (IIR_FILTER->IIR_SOFTRST.Bits.NRST_SOFT = 0)

#define __IIR_SOFTRST_CLEAR()            (IIR_FILTER->IIR_SOFTRST.Bits.NRST_SOFT = 1)

/* iir coef initialize */
void iir_init(IIR_HandleTypeDef *hiir);
/* iir handle function in iir isr */
void iir_IRQHandler(IIR_HandleTypeDef *hiir);
/* iir filter start */
void iir_filter_start(IIR_HandleTypeDef *hiir, uint32_t *fp_Data_In, uint32_t fu32_Size, uint32_t *fp_Data_Out);


#endif
