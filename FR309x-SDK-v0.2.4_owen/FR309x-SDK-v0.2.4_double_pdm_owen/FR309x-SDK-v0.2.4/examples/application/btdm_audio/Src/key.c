/**
  ******************************************************************************
  * @file    xxx.c
  * @author  xxx
  * @version xxx
  * @date    xxx
  * @brief   xxx
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "config.h"
#include "key.h"
#include "app_task.h"
#include "driver_gpio.h"
#include "fr30xx.h"
#include "app_audio.h"
#include "audio_common.h"
#include "user_bt.h"
#include "app_event_ctl.h"

/**
 * @brief xxx
 */
#define SHORT_PRESSEDTIME 5
#define LONG_PRESSEDTIME 200

/**
  * @brief key_init
  * @note  PWR_KEY-PB14 
  *        MODE_KEY-PB15 
  * @retval xxx
  */
          
void KEY_Init(void)
{
#if 0
    printf("KEY_Init\r\n");
    // EXTI interrupt
    GPIO_InitTypeDef GPIO_Handle;

        /* init GPIO CLOCK */  
    __SYSTEM_GPIOB_CLK_ENABLE();
    __SYSTEM_GPIO_CLK_SELECT_COREH();
    
    printf("gpio clock:%d\r\n", system_get_peripheral_clock( PER_CLK_GPIOx));

    GPIO_Handle.Pin  = GPIO_PIN_14|GPIO_PIN_15;
    GPIO_Handle.Mode = GPIO_MODE_EXTI_IT_FALLING;
    GPIO_Handle.Pull = GPIO_PULLUP;
    gpio_init(GPIOB, &GPIO_Handle);

    exti_interrupt_enable(GPIOB,EXTI_LINE_14);
    exti_interrupt_enable(GPIOB,EXTI_LINE_15);
    
    exti_clear_LineStatus(GPIOB,EXTI_LINE_14);
    exti_clear_LineStatus(GPIOB,EXTI_LINE_15);
    
    NVIC_EnableIRQ(GPIOB_IRQn);
#else
    GPIO_InitTypeDef GPIO_Handle;
    GPIO_Handle.Pin  = GPIO_PIN_14|GPIO_PIN_15;
    GPIO_Handle.Mode = GPIO_MODE_INPUT;
    GPIO_Handle.Pull = GPIO_PULLUP;            
    gpio_init(GPIOB, &GPIO_Handle); 
#endif
}

/**
  * @brief  PWRKEY_Scan
  * @param  xxx
  * @arg	xxx
  * @retval xxx
  */
 #if 0
 void gpiob_irq(void)
{
    static uint8_t pow_off   = 1;
    static uint8_t mode_test = 1;
    if(exti_get_LineStatus(GPIOB,EXTI_LINE_14))
    {
    exti_clear_LineStatus(GPIOB,EXTI_LINE_14);
            //button_toggle_detected(GPIO_PIN_14);
        if(mode_test== 1)
        {
            mode_test = 0;
            app_audio_sco_start(AUDIO_TYPE_MSBC, NULL, NULL);
            nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_write;
            nor_flash_addr.nor_flash_RecordWrite = nor_flash_addr.nor_flash_write;	
        }
        else if(mode_test == 0)
        {
            mode_test = 1;
            app_audio_sco_stop();
            char PREPARE[16]="PREPARE:pcm:524";
            spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                    ,&PREPARE, sizeof(PREPARE));
        }
            
        printf("this is portb exti line 0 \r\n");   
    }
    
    if(exti_get_LineStatus(GPIOB,EXTI_LINE_15))
    {
        exti_clear_LineStatus(GPIOB,EXTI_LINE_15);

        if(mode_test== 1)
        {
            mode_test = 0;
            app_audio_sco_start(AUDIO_TYPE_MSBC, NULL, NULL);
            nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_write;
            nor_flash_addr.nor_flash_RecordWrite = nor_flash_addr.nor_flash_write;	
        }
        else if(mode_test == 0)
        {
            mode_test = 1;
            app_audio_sco_stop();
            char PREPARE[16]="PREPARE:pcm:524";
            spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                    ,&PREPARE, sizeof(PREPARE));
        }
        //btdm_host_send_vendor_cmd(0x36, 0, NULL);
        printf("this is portb exti line 1 \r\n");   
    }  
}
 #else
uint8_t POWKEY_Scan(void)
{

    volatile static uint8_t  key_state = KEY_RELEASE;
	volatile static uint32_t pressing_timeout = 0;

    printf("111111111 %d\r\n",gpio_read_pin(GPIOB, GPIO_PIN_14));
    if(gpio_read_pin(GPIOB, GPIO_PIN_14) == KEY_VALUE_PRESS)
    {
        vTaskDelay(10);
        if(key_state == KEY_RELEASE)
        {
            if(pressing_timeout ++ >= SHORT_PRESSEDTIME)
            {
                pressing_timeout = 0;
                key_state = KEY_SHORT_PRESSING;
                printf("2222222222222\n");
            }
        }
        else if(key_state == KEY_SHORT_PRESSING)
        {
            if(pressing_timeout ++ >= LONG_PRESSEDTIME)
            {
                pressing_timeout = 0;
                printf("Mode Long press\r\n");
                key_state = KEY_LONG2S_PRES;
            }
        }
        else if(key_state == KEY_LONG2S_PRES)
		{
                            printf("3333333333333333\n");
            pressing_timeout = 0;
            //printf("Mode long long press idle\r\n");
            key_state = KEY_IDLE;
            return key_state;
		}
    }
    else if(gpio_read_pin(GPIOB, GPIO_PIN_14) == KEY_VALUE_RELEASE)
    {
        pressing_timeout = 0;
        if(key_state == KEY_SHORT_PRESSING)
        {
            printf("Mode Short press\r\n");
            key_state = KEY_SHORT_PRES;
            return key_state;
        }
        key_state = KEY_RELEASE;
    }
    return key_state;
}

/**
 * @brief  MODEKEY_Scan
 * @param  xxx
 * @arg	xxx
 * @retval xxx
 */
uint8_t MODEKEY_Scan(void)
{

    volatile static uint8_t  key_state = KEY_RELEASE;
	volatile static uint32_t pressing_timeout = 0;

    printf("222222222222222222222 %d\r\n",gpio_read_pin(GPIOB, GPIO_PIN_15));
    if(gpio_read_pin(GPIOB, GPIO_PIN_15) == KEY_VALUE_PRESS)
    {    
        vTaskDelay(10);
        if(key_state == KEY_RELEASE)
        {
            if(pressing_timeout ++ >= SHORT_PRESSEDTIME)
            {
                pressing_timeout = 0;
                key_state = KEY_SHORT_PRESSING;
                printf("2222222222222\n");
            }
        }
        else if(key_state == KEY_SHORT_PRESSING)
        {
            if(pressing_timeout ++ >= LONG_PRESSEDTIME)
            {
                pressing_timeout = 0;
                printf("Mode Long press\r\n");
                key_state = KEY_LONG2S_PRES;
            }
        }
        else if(key_state == KEY_LONG2S_PRES)
		{
                            printf("3333333333333333\n");
            pressing_timeout = 0;
            //printf("Mode long long press idle\r\n");
            key_state = KEY_IDLE;
            return key_state;
		}
    }
    else if(gpio_read_pin(GPIOB, GPIO_PIN_15) == KEY_VALUE_RELEASE)
    {
        pressing_timeout = 0;
        if(key_state == KEY_SHORT_PRESSING)
        {
            printf("Mode Short press\r\n");
            key_state = KEY_SHORT_PRES;
            return key_state;
        }
        key_state = KEY_RELEASE;
    }
    return key_state;
}

/**
 * @brief 处理按键状态返回值
 * @param key_state 从POWKEY_Scan()获取的状态值
 * @return 无返回值，根据状态执行对应操作
 */

 /* 示例操作函数 */
void execute_short_press_action(void)
{
    // 实现短按功能，如开关机、确认等
    printf("AAAAAAAAAAAA\n");
}

void execute_long_press_action(void)
{
    // 实现长按功能，如复位、进入配置模式等
    printf("SSSSSSSSSSSSSSS\n");
}

void reset_key_parameters(void)
{
    // 重置按键相关参数
    printf("DDDDDDDDDDDDD\n");
}

void handle_powkey_action(uint8_t key_state)
{
    printf("key_stateaaaaaaaaaaa %d \r\n",key_state);
    switch(key_state) {
        case KEY_SHORT_PRES:
            // 短按操作处理
            execute_short_press_action();
            break;
            
        case KEY_LONG2S_PRES:
            // 长按操作处理
            execute_long_press_action();
            break;
            
        case KEY_IDLE:
            // 空闲状态处理
            reset_key_parameters();
            break;
            
        case KEY_RELEASE:
        case KEY_SHORT_PRESSING:
        default:
            // 其他状态不处理或特殊处理
            break;
    }
}


void handle_modekey_action(uint8_t key_state)
{
    switch(key_state) {
        case KEY_SHORT_PRES:
            // 短按操作处理
            execute_short_press_action();
            break;
            
        case KEY_LONG2S_PRES:
            // 长按操作处理
            execute_long_press_action();
            break;
            
        case KEY_IDLE:
            // 空闲状态处理
            reset_key_parameters();
            break;
            
        case KEY_RELEASE:
        case KEY_SHORT_PRESSING:
        default:
            // 其他状态不处理或特殊处理
            break;
    }
}


void app_event_task_key(void)
{
    struct app_task_event *event;

    event = app_task_event_alloc(APP_TASK_EVENT_KEY, 0, true);
    if ( event )
    {
        app_task_event_post( event, false );
    }
}

void KEY_Processing_Task(void)
{

    static DualKeyStateMachine keys = {
    .pow_state = KEY_RELEASE,
    .pow_press_time = 0,
    .mode_state = KEY_RELEASE,
    .mode_press_time = 0
    };
    
   // while(1) {
        // 处理电源键
        EN_KEY_STATE pow_state = POWKEY_Scan();
        if(pow_state != keys.pow_state) {
            keys.pow_state = pow_state;
            handle_powkey_action(pow_state);
        }

        // 处理模式键
        EN_KEY_STATE mode_state = MODEKEY_Scan();
        printf("mode_state %d  keys.mode_state %d\r\n",mode_state,keys.mode_state);
        if(mode_state != keys.mode_state) {
            keys.mode_state = mode_state;
            handle_modekey_action(mode_state);
        }
    //}
}
#endif
/******************* (C) COPYRIGHT 2011SDelectronics *****END OF FILE****/
