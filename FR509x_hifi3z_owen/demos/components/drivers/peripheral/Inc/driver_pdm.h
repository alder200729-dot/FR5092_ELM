/*
  ******************************************************************************
  * @file    driver_pdm.h
  * @author  FreqChip Firmware Team
  * @version V1.0.0
  * @date    2021
  * @brief   Header file of PWM HAL module.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 FreqChip.
  * All rights reserved.
  ******************************************************************************
*/
#ifndef __DRIVER_PDM_H__
#define __DRIVER_PDM_H__

#include "fr509x.h"

/** @addtogroup PDM_Registers_Section
  * @{
  */
/* ################################ Register Section Start ################################ */

/* PDM config register */
typedef struct 
{
    uint32_t EN             : 1;
    uint32_t CLK_EN         : 1;
    uint32_t RST            : 1;
    uint32_t DAT_INV        : 1;
    uint32_t CLK_INV        : 1;
    uint32_t USB_MODE       : 1;
    uint32_t SAMPLE_RATE    : 4;
    uint32_t OSR_MODE       : 2;
    uint32_t MONO           : 1;
    uint32_t CH_SEL         : 1;
    uint32_t LR_SWAP        : 1;
    uint32_t HPF_EN         : 1;
    uint32_t rsv_0          : 16;
}REG_PDMConfig_t;

/* PDM FIFO Reset Register */
typedef union{
    struct {
        uint32_t PUSH_RST       : 1;
        uint32_t POP_RST        : 1;
        uint32_t RST            : 1;
        uint32_t rsv            : 29;
    } s;
    uint32_t rst;
}REG_PDMFFReset_t;

/* PDM interrupt Register */
typedef struct{
    uint32_t FF_FULL        : 1;
    uint32_t FF_AFULL       : 1;
    uint32_t FF_EMPTY       : 1;
    uint32_t rsv            : 29;
}REG_PDMFFInt_t;

/* PDM interrupt Register */
typedef struct{
    uint32_t TRIG_LVL       : 6;
    uint32_t EN             : 1;
    uint32_t rsv            : 25;
}REG_PDMDMA_t;


/* -----------------------------------------------*/
/*                   PDM Register                 */
/* -----------------------------------------------*/
typedef struct 
{
    volatile REG_PDMConfig_t     Config;               /* Offset 0x00 */
    volatile uint32_t            FF_AFLL_LVL;          /* Offset 0x04 */
    volatile REG_PDMFFReset_t    FF_RST;               /* Offset 0x08 */
    volatile REG_PDMFFInt_t      INT_EN;               /* Offset 0x0C */
    volatile REG_PDMFFInt_t      INT_STA;              /* Offset 0x10 */
    volatile REG_PDMFFInt_t      INT_RAW_STA;          /* Offset 0x14 */
    volatile uint32_t            VOL_L;                /* Offset 0x18 */
    volatile uint32_t            VOL_R;                /* Offset 0x1C */
    volatile uint32_t            rsv1;                 /* Offset 0x20 */
    volatile uint32_t            DATA;                 /* Offset 0x24 */
    volatile REG_PDMDMA_t        DMA_CFG;              /* Offset 0x28 */
}struct_PDM_t;

#define PDM0       ((struct_PDM_t *)PDM0_BASE)
#define PDM1       ((struct_PDM_t *)PDM1_BASE)
#define PDM2       ((struct_PDM_t *)PDM2_BASE)

/* ################################ Register Section END ################################## */
/**
  * @}
  */


/** @addtogroup PDM_Initialization_Config_Section
  * @{
  */
/* ################################ Initialization Config Section Start ################################ */

/* PDM Clock Source Selection */
typedef enum  
{
    PDM_CLK_SRC_24M,        
    PDM_CLK_SRC_AUDIO_PLL,  
    PDM_CLK_SRC_SYS_PLL,    
}enum_PDM_CLK_SRC_t;

/* PDM Sample Rate */
typedef enum  
{
    PDM_SAMPLE_RATE_8000      = 0x00,
    PDM_SAMPLE_RATE_12000     = 0x01,
    PDM_SAMPLE_RATE_16000     = 0x02,
    PDM_SAMPLE_RATE_24000     = 0x03,
    PDM_SAMPLE_RATE_32000     = 0x04,
    PDM_SAMPLE_RATE_48000     = 0x05,
    PDM_SAMPLE_RATE_96000     = 0x06,
    PDM_SAMPLE_RATE_192000    = 0x07,
    PDM_SAMPLE_RATE_8012      = 0x08,
    PDM_SAMPLE_RATE_11025     = 0x09,
    PDM_SAMPLE_RATE_22050     = 0x0A,
    PDM_SAMPLE_RATE_44100     = 0x0B,
    PDM_SAMPLE_RATE_88200     = 0x0C,
    PDM_SAMPLE_RATE_176400    = 0x0D,
    PDM_SAMPLE_RATE_44_1K_SET = 0x08,
}enum_PDM_SampleRate_t;

/* PDM Clock Mode Selection */
typedef enum{
    PDM_CLOCK_MODE_NORMAL,      /* clock from AUPLL2 */
    PDM_CLOCK_MODE_USB,         /* clock is 24MHz */
}enum_PDM_ClockMode_t;

/* PDM Over Sample Mode */
typedef enum{
    PDM_OSM_0,
    PDM_OSM_1,
    PDM_OSM_2,
}enum_PDM_OverSampleMode_t;

/* PDM Mono Stereo Selection */
typedef enum{
    PDM_STEREO,
    PDM_MONO,
}enum_PDM_MonoStereoSel_t;

/* PDM Channel Selection in Mono mode */
typedef enum{
    PDM_CH_SEL_LEFT,
    PDM_CH_SEL_RIGHT,
}enum_PDM_ChannelSel_t;

/* PDM Volume */
typedef enum{
    PDM_VOL_0,
    PDM_VOL_1,
    PDM_VOL_2,
    PDM_VOL_3,
    PDM_VOL_4,
    PDM_VOL_5,
    PDM_VOL_6,
    PDM_VOL_7,
    PDM_VOL_8,
    PDM_VOL_9,
    PDM_VOL_10,
    PDM_VOL_11,
    PDM_VOL_12,
    PDM_VOL_13,
    PDM_VOL_14,
    PDM_VOL_15,
    PDM_VOL_MAX
}enum_PDM_Volume_t;

/*
 * @brief PDM Init Structure definition
 */
typedef struct
{
    uint8_t PDM_Clock_Src;          /* This parameter can be a value of @ref enum_PDM_CLK_SRC_t */

    uint8_t SampleRate;             /* This parameter can be a value of @ref enum_PDM_SampleRate_t */

    uint8_t ClockMode;              /* This parameter can be a value of @ref enum_PDM_ClockMode_t */
    
    uint8_t OverSamplekMode;        /* This parameter can be a value of @ref enum_PDM_OverSampleMode_t */
    
    uint8_t MonoOrStereo;           /* This parameter can be a value of @ref enum_PDM_MonoStereoSel_t */
    
    uint8_t ChannelSel;             /* This parameter can be a value of @ref enum_PDM_ChannelSel_t */

    int8_t Volume;                  /* This parameter can be a value with dB as unit */

    uint8_t FIFO_Almost_F_Level;    /* This parameter can be a  5 bit value */
}struct_PDMInit_t;

/*
 * @brief  PDM handle Structure definition
 */
typedef struct __PDM_HandleTypeDef
{
    struct_PDM_t            *PDMx;               /*!< PDM registers base address           */

    struct_PDMInit_t         Init;               /*!< PDM communication parameters         */
    
    void (*RxCallback)(struct __PDM_HandleTypeDef *hpdm);
    
    uint16_t                *p_RxData;
    
    bool                     b_RxBusy;
}PDM_HandleTypeDef;

/* ################################ Initialization Config Section END ################################## */
/**
  * @}
  */

/* Exported macro ------------------------------------------------------------*/

#define PDM_FIFO_DEPTH      64
#define PDM_FIFO_H_FULL     (PDM_FIFO_DEPTH / 2)

/* PDM enable/disable */
#define __PDM_ENABLE(__PDMx__)                           (__PDMx__->Config.EN = 1)
#define __PDM_DISABLE(__PDMx__)                          (__PDMx__->Config.EN = 0)

#define __PDM_CLK_ENABLE(__PDMx__)                       (__PDMx__->Config.CLK_EN = 1)
#define __PDM_CLK_DISABLE(__PDMx__)                      (__PDMx__->Config.CLK_EN = 0)

/* PDM FIFO interrupt enable/disable */
#define __PDM_FIFO_FULL_INT_ENABLE(__PDMx__)             (__PDMx__->INT_EN.FF_FULL = 1)
#define __PDM_FIFO_EMPTY_INT_ENABLE(__PDMx__)            (__PDMx__->INT_EN.FF_EMPTY = 1)
#define __PDM_FIFO_ALMOST_FULL_INT_ENABLE(__PDMx__)      (__PDMx__->INT_EN.FF_AFULL = 1)

#define __PDM_FIFO_FULL_INT_DISABLE(__PDMx__)            (__PDMx__->INT_EN.FF_FULL = 0)
#define __PDM_FIFO_EMPTY_INT_DISABLE(__PDMx__)           (__PDMx__->INT_EN.FF_EMPTY = 0)
#define __PDM_FIFO_ALMOST_FULL_INT_DISABLE(__PDMx__)     (__PDMx__->INT_EN.FF_AFULL = 0)

/* PDM FIFO status */
#define __PDM_IS_FIFO_FULL(__PDMx__)                     (__PDMx__->INT_STA.FF_FULL)
#define __PDM_IS_FIFO_EMPTY(__PDMx__)                    (__PDMx__->INT_STA.FF_EMPTY)
#define __PDM_IS_FIFO_ALMOST_FULL(__PDMx__)              (__PDMx__->INT_STA.FF_AFULL)

///* __PDM_RxFIFO_CLEAR */
//#define __PDM_RxFIFO_CLEAR(__PDMx__)                   do{__PDMx__->FIFOClear.Read_FIFO_CLR = 1; \
                                                          __PDMx__->FIFOClear.Read_FIFO_CLR = 0;}while(0)

///* PDM DMA enable/disable */
//#define __PDM_DMA_ENABLE(__PDMx__)                       (__PDMx__->DMA_CFG.DMA_EN = 1)
//#define __PDM_DMA_DISABLE(__PDMx__)                      (__PDMx__->DMA_CFG.DMA_EN = 0)

///* PDM DMA level */
//#define __PDM_DMA_LEVEL(__PDMx__, __LEVEL__)             (__PDMx__->DMA_CFG.DMA_Rx_Level = __LEVEL__)

/* Exported functions --------------------------------------------------------*/

void pdm_IRQHandler(PDM_HandleTypeDef *hpdm);

/* pdm_init */
void pdm_init(PDM_HandleTypeDef *hpdm);
/* pdm_deinit */
void pdm_deinit(PDM_HandleTypeDef *hpdm);

/* pdm_start_IT  */
/* pdm_start_DMA */
void pdm_start_IT(PDM_HandleTypeDef *hpdm, uint16_t *fp_Data);
void pdm_start_DMA(PDM_HandleTypeDef *hpdm);

void pdm_vol_set(PDM_HandleTypeDef *hpdm, int8_t vol);
void pdm_read_data(PDM_HandleTypeDef *hpdm, void *pcm);

#endif
