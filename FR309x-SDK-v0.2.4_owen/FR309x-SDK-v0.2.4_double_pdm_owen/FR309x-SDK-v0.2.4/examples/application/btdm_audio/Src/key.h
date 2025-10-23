/**
  ******************************************************************************
  * @file    xxx.h
  * @author  xxx
  * @version xxx
  * @date    xxx
  * @brief   xxx
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef KEY_H
#define KEY_H
#include "app_config.h"
#include "fr30xx.h"
/* Includes ------------------------------------------------------------------*/


/**
 * @brief xxx
 */
//typedef u8 (*KeyType)(void);

/** 
  * @brief  xxx
  */
#define KEY_VALUE_PRESS   0x00
#define KEY_VALUE_RELEASE 0x01


/* 状态枚举定义 */
typedef enum {
    KEY_RELEASE,          // 按键释放状态
    KEY_SHORT_PRESSING,   // 短按检测中
    KEY_SHORT_PRES,       // 短按确认
    KEY_LONG2S_PRES,      // 长按确认(2秒)
    KEY_IDLE              // 长按后空闲状态
} EN_KEY_STATE;

// 双按键状态跟踪结构体
typedef struct {
    EN_KEY_STATE pow_state;          // 电源键当前状态
    uint16_t pow_press_time;  // 电源键持续按压时间(ms)
    EN_KEY_STATE mode_state;         // 模式键当前状态
    uint16_t mode_press_time; // 模式键持续按压时间(ms) 
} DualKeyStateMachine;

/** @defgroup Functions
  * @{
  */
void KEY_Init(void);

/**
  * @}
  */
#endif

/******************* (C) COPYRIGHT 2011 SDelectronics *****END OF FILE****/
