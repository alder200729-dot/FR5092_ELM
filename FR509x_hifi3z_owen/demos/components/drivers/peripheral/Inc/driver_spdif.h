/*
  ******************************************************************************
  * @file    driver_spdif.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   Header file of SPDIF module.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __DRIVER_SPDIF_H__
#define __DRIVER_SPDIF_H__

#include "fr509x.h"

/*SPDIF CTRL REG  0x00*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t TSAMPLERATE          : 8;    
        uint32_t SFR_ENABLE           : 1;     
        uint32_t SPDIF_ENABLE         : 1;     
        uint32_t FIFO_ENABLE          : 1;   
        uint32_t CLK_ENABLE           : 1;     
        uint32_t TR_MODE              : 1;     
        uint32_t PARITY_CHECK         : 1;     
        uint32_t PARITYGEN            : 1;     
        uint32_t VALIDITY_CHECK       : 1;     
        uint32_t CHANNEL_MODE         : 1;    
        uint32_t DUPLICATE            : 1;
        uint32_t SETPREAMBB           : 1;     
        uint32_t RSV1                 : 2;    
        uint32_t PARITY_MASK          : 1;
        uint32_t UNDERR_MASK          : 1;     
        uint32_t OVERR_MASK           : 1;    
        uint32_t EMPTY_MASK           : 1;
        uint32_t ALEMPTY_MASK         : 1;
        uint32_t FULL_MASK            : 1;     
        uint32_t ALFULL_MASK          : 1;    
        uint32_t SYNCERR_MASK         : 1;
        uint32_t LOCK_MASK            : 1;
        uint32_t BEGIN_MASK           : 1;     
        uint32_t INTREQ_MASK          : 1;    
    } Bits;
} REG_SPDIF_CTRL_t;

/*SPDIF INT REG  0x04*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t RSAMPLERATE                     : 8;
        uint32_t PREAMBLEDEL                     : 4;             
        uint32_t RSV1                            : 9;
        uint32_t PARITYO                         : 1;
        uint32_t TDATA_UNDERR                    : 1;             
        uint32_t RDATA_OVERR                     : 1;
        uint32_t FIFO_EMPTY                      : 1;
        uint32_t FIFO_ALEMPTY                    : 1;             
        uint32_t FIFO_FULL                       : 1;
        uint32_t FIFO_ALFULL                     : 1;
        uint32_t SYNC_ERR                        : 1;             
        uint32_t LOCK                            : 1;
        uint32_t BLOCK_BEGIN                     : 1;      
        uint32_t RSV2                            : 1;       
    } Bits;
} REG_SPDIF_INT_t;

/*SPDIF FIFO CTRL REG  0x08*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t ALEMPTY_THRESHOLD               : 7;
        uint32_t RSV1                            : 1;           
        uint32_t ALFULL_THRESHOLD                : 7;
        uint32_t RSV2                            : 1;       
        uint32_t PARITY_INT_TYPE                 : 1;
        uint32_t UNDERR_INT_TYPE                 : 1;
        uint32_t OVERR_INT_TYPE                  : 1;
        uint32_t FF_EMPTY_INT_TYPE               : 1;
        uint32_t FF_ALEMPTY_INT_TYPE             : 1;
        uint32_t FF_FULL_INT_TYPE                : 1;
        uint32_t FF_ALFULL_INT_TYPE              : 1;
        uint32_t SYNCERR_INT_TYPE                : 1;
        uint32_t LOCK_INT_TYPE                   : 1;
        uint32_t BLOCK_BEGIN_INT_TYPE            : 1;
        uint32_t RSV3                            : 6;       
    } Bits;
} REG_SPDIF_FIFO_CTRL_t;

/*SPDIF FIFO STATUS REG  0x0C*/
typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t FIFO_LEVEL                : 8;
        uint32_t RSV1                      : 13;
        uint32_t PARITY_FLAG               : 1;
        uint32_t UNDERR_FLAG               : 1;
        uint32_t OVERR_FLAG                : 1;
        uint32_t EMPTY_FLAG                : 1;
        uint32_t ALEMPTY_FLAG              : 1;
        uint32_t FULL_FLAG                 : 1;
        uint32_t ALFULL_FLAG               : 1;
        uint32_t SYNCERR_FLAG              : 1;      
        uint32_t LOCK_FLAG                 : 1;
        uint32_t BEGIN_FLAG                : 1;
        uint32_t RIGHT_LEFT                : 1;
    } Bits;
} REG_SPDIF_FIFOSTS_t;

typedef struct 
{
    REG_SPDIF_CTRL_t           SPDIF_CTRL;                 /* Offset 0x00 */
    REG_SPDIF_INT_t            SPDIF_INT ;                 /* Offset 0x04 */
    REG_SPDIF_FIFO_CTRL_t      SPDIF_FIFO_CTRL;            /* Offset 0x08 */
    REG_SPDIF_FIFOSTS_t        SPDIF_FIFO_STS;             /* Offset 0x0C */
    uint32_t                   SPDIF_FIFO_DATA;            /* Offset 0x10 */    
}struct_SPDIF_t;

#define SPDIF      ((struct_SPDIF_t *)SPDIF_BASE)

typedef volatile union
{
    volatile uint32_t Word;
    struct
    {
        uint32_t CH_MODE                   : 1;
        uint32_t ALEMPTY_THRD              : 8;
        uint32_t ALFULL_THRD               : 8;
        uint32_t RSV                       : 15;
    } Bits;
} REG_SPDIF_Init_t;

typedef struct __SPDIF_HandleTypeDef
{
    REG_SPDIF_Init_t Init;
    
    uint16_t TxSampleRate;
    
    uint32_t *fp_Data_In;
    
    uint32_t *fp_Data_Out;
    
    uint32_t DataInSize;
    
    uint32_t InIndex;
    
    uint32_t OutIndex;
    
    uint8_t TxOngoing;
    uint8_t TxFinish;
    uint8_t RxOngoing;
    
    void (*TxCallback)(struct __SPDIF_HandleTypeDef *hspdif);  /*!< Callback */
    void (*RxCallback)(struct __SPDIF_HandleTypeDef *hspdif);  /*!< Callback */
}SPDIF_HandleTypeDef;

enum receive_mode{
    ALL_REC = 0,
    BGN_REC = 1,
};

#define __FIFO_IS_EMPTY()                         (SPDIF->SPDIF_FIFO_STS.Bits.EMPTY_FLAG == 1)
#define __FIFO_IS_ALEMPTY()                       (SPDIF->SPDIF_FIFO_STS.Bits.ALEMPTY_FLAG == 1)
#define __FIFO_IS_FULL()                          (SPDIF->SPDIF_FIFO_STS.Bits.FULL_FLAG == 1)
#define __FIFO_IS_ALFULL()                        (SPDIF->SPDIF_FIFO_STS.Bits.ALFULL_FLAG == 1)
#define __RX_SYNC_IS_ERRO()                       (SPDIF->SPDIF_FIFO_STS.Bits.SYNCERR_FLAG == 1)
#define __RX_IS_IN_LOCK()                         (SPDIF->SPDIF_FIFO_STS.Bits.LOCK_FLAG == 1)
#define __RX_START_A_NEW_BLOCK()                  (SPDIF->SPDIF_FIFO_STS.Bits.BEGIN_FLAG == 1)
#define __LEFT_CHANNEL_FRAME_HAS_BEEN_RECEIVED()  (SPDIF->SPDIF_FIFO_STS.Bits.RIGHT_LEFT == 1)

#define __EMPTY_ISR_IS_SET()                      (SPDIF->SPDIF_INT.Bits.FIFO_EMPTY == 1)
#define __BLOCK_BEGIN_ISR_IS_SET()                (SPDIF->SPDIF_INT.Bits.BLOCK_BEGIN == 1)
#define __UNDERR_ISR_IS_SET()                     (SPDIF->SPDIF_INT.Bits.TDATA_UNDERR == 1)
#define __LOCK_ISR_IS_SET()                       (SPDIF->SPDIF_INT.Bits.LOCK == 1)
#define __SYNCERR_ISR_IS_SET()                    (SPDIF->SPDIF_INT.Bits.SYNC_ERR == 1)
#define __ALFULL_ISR_IS_SET()                     (SPDIF->SPDIF_INT.Bits.FIFO_ALFULL == 1)

#define __RX_ISR_DISABLE()                     do{ SPDIF->SPDIF_CTRL.Bits.SYNCERR_MASK = 0;\
                                                                                        SPDIF->SPDIF_CTRL.Bits.ALFULL_MASK = 0;}while(0)

#define __RX_ISR_ENABLE()                     do{ SPDIF->SPDIF_CTRL.Bits.SYNCERR_MASK = 1;\
                                                                                        SPDIF->SPDIF_CTRL.Bits.ALFULL_MASK = 1;}while(0)

#define __TX_ISR_DISABLE()                     do{ SPDIF->SPDIF_CTRL.Bits.EMPTY_MASK = 0;}while(0)

#define __TX_ISR_ENABLE()                      do{ SPDIF->SPDIF_CTRL.Bits.EMPTY_MASK = 1;}while(0)                                                             

void spdif_IRQHandler(SPDIF_HandleTypeDef *hspdif);

void spdif_init(SPDIF_HandleTypeDef *hspdif);
void spdif_msg_send(SPDIF_HandleTypeDef *hspdif, uint32_t *fp_Data, uint32_t fu32_Size);
void spdif_msg_send_IT(SPDIF_HandleTypeDef *hspdif, uint32_t *fp_Data, uint32_t fu32_Size);
void spdif_msg_receive(SPDIF_HandleTypeDef *hspdif, uint32_t *fp_Data);
void spdif_msg_receive_IT(SPDIF_HandleTypeDef *hspdif, uint32_t *fp_Data);
void SPDIF_IRQHandler(SPDIF_HandleTypeDef *hspdif);

#endif
