#ifndef _APP_EVENT_LED_H_
#define _APP_EVENT_LED_H_

typedef enum {
    LED_STATE_OFF,
    LED_STATE_ON,
    LED_BLINK_ON,
    LED_BLINK_OFF,
    LED_RECORD_ON,
    LED_RECORD_OFF,
    LED_CHARGE_ON
} LED_State_t;

typedef enum {
    LED_CONFIG_OFF = 0,
    LED_CONFIG_ON,
    LED_RECORDER_ON,
    LED_RECORDER_OFF,
    LED_RECO_BLINK_ON,
    LED_RECO_BLINK_OFF,
    LED_CHARGE_ONN,   
} LED_Preset_t;

typedef struct {
    LED_State_t state;           // 当前状态：关、常亮、闪烁
    uint32_t red_on_time;        // 亮灯时间（毫秒）
    uint32_t red_off_time;       // 灭灯时间（毫秒）
    uint32_t blue_on_time;        // 亮灯时间（毫秒）
    uint32_t blue_off_time;       // 灭灯时间（毫秒）
    uint32_t timer_counter;  // 内部计时器
    uint16_t pin;            // GPIO引脚
} LED_Effect_t;

void app_event_led_init(void);
void LED_Set_Parameters(LED_Preset_t preset);
void led_timer_stop(void);
void led_timer_start(void);
#endif  // _APP_EVENT_CTL_H
