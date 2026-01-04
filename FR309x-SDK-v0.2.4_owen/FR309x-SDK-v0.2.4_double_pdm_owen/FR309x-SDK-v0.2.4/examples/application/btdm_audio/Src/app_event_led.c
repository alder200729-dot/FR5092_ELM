#include <string.h>
#include "FreeRTOS.h"
#include "driver_gpio.h"
#include "app_event_led.h"
#include "app_task.h"
#include "timers.h"
#include "adc_demo.h"

volatile BaseType_t xTimerFlag = pdFALSE;
#if LED_CONTROL
void LED_Effect_Update(LED_Effect_t* led);
xTimerHandle led_state_timer;
bool charger_detected = false;
static TaskHandle_t led_task_handle;

LED_Effect_t led = {
    .state = LED_RECORD_ON,
    .red_on_time   = 0,
    .red_off_time  = 0,
    .blue_on_time  = 0,
    .blue_off_time = 0,
    .timer_counter = 0,
    .pin = GPIO_PIN_12 | GPIO_PIN_13,
};

//GPIO_PIN_12 for blue
//GPIO_PIN_13 for red
static const LED_Effect_t g_led_configs[] = {
    {LED_STATE_OFF,   0,0,0,0,0, GPIO_PIN_13},
    {LED_STATE_ON,    5,5,5,0,0, GPIO_PIN_13},
    {LED_RECORD_ON,   0,0,2,8,0, GPIO_PIN_13},
    {LED_RECORD_OFF,  2,8,0,0,0, GPIO_PIN_13},
    {LED_BLINK_ON,    5,5,5,0,0, GPIO_PIN_12},
    {LED_BLINK_OFF,   5,5,0,0,0, GPIO_PIN_12},
    {LED_CHARGE_ON,   5,5,0,0,0, GPIO_PIN_12},
};

void LED_Set_Parameters(LED_Preset_t preset) {
    led = g_led_configs[preset];
}

void LED_Effect_Update(LED_Effect_t* led) {
    printf("LED State: %d LED red_on_time: %d charge_state %d\r\n", led->state,led->red_on_time,PMU_Battery_get_charge_state());
    printf("current battery %d\r\n",adc_get_current_battery());
    switch(led->state) 
    {
        // case LED_STATE_OFF:
        // { 
        //     pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
        //     pmu_set_pin_value(PMU_PIN_4, 0);    // 打开蓝灯
        //     vTaskDelay(100);
        //     pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
        //     pmu_set_pin_value(PMU_PIN_4, 1);    // 关闭蓝灯
        //     vTaskDelay(100);
        //     pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
        //     pmu_set_pin_value(PMU_PIN_4, 0);    // 打开蓝灯
        //     vTaskDelay(100);
        //     pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
        //     pmu_set_pin_value(PMU_PIN_4, 1);    // 关闭蓝灯
        //     vTaskDelay(100);
        //     pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
        //     pmu_set_pin_value(PMU_PIN_4, 0);    // 打开蓝灯
        //     vTaskDelay(100);
        //     pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
        //     pmu_set_pin_value(PMU_PIN_4, 1);    // 关闭蓝灯
        //     break;
        // }
        case LED_RECORD_ON:
        {
            for (size_t i = 0; i < 5; i++)
            {
                pmu_set_pin_value(PMU_PIN_5, 0);  // 打开红灯
                pmu_set_pin_value(PMU_PIN_4, 0);  // 打开蓝灯
                vTaskDelay(500);
                pmu_set_pin_value(PMU_PIN_5, 1);  // 关闭红灯
                pmu_set_pin_value(PMU_PIN_4, 1);  // 关闭蓝灯
                vTaskDelay(500);
            }
            vTaskDelete(NULL);
            break;
        }
        // case LED_RECORD_OFF:
        // {
        //     led->timer_counter++;
        //     pmu_set_pin_value(PMU_PIN_4, 1);  // 关闭蓝灯
        //     if(led->timer_counter % 2 != 0)
        //     {
        //         if(adc_get_current_battery() <= 20)
        //         {
        //             pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
        //             vTaskDelay(100);
        //             pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
        //             vTaskDelay(400);
        //             pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
        //             vTaskDelay(100);
        //             pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
        //             vTaskDelay(400);
        //         }
        //         else
        //         {
        //             pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
        //             vTaskDelay(100);
        //             pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
        //             vTaskDelay(900);
        //         }

        //     }
        //     break;
        // }
        case LED_CHARGE_ON:
        {
            if(adc_get_current_battery() < 100)
            {
                pmu_set_pin_value(PMU_PIN_4, 1);    // 关闭蓝灯
                pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
                vTaskDelay(100);
                pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
                vTaskDelay(200);
                pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
                vTaskDelay(100);
                pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
                vTaskDelay(200);
                pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
                vTaskDelay(100);
                pmu_set_pin_value(PMU_PIN_5, 1);    // 关闭红灯
                vTaskDelay(300);
            }
            else
            {
                pmu_set_pin_value(PMU_PIN_4, 1);    // 关闭蓝灯
                pmu_set_pin_value(PMU_PIN_5, 0);    // 打开红灯
            }
            break;
        }
        default:
            break;
}
}

void app_event_task_led(void)
{
    struct app_task_event *event;

    event = app_task_event_alloc(APP_TASK_EVENT_LED, 0, false);
    if ( event )
    {
        app_task_event_post_led( event, false );
    }
}

void app_event_task_led_callback(void)
{
        LED_Effect_Update(&led);
}

static void led_state_update_handler( TimerHandle_t xTimer )
{
    LED_Effect_Update(&led);
}

void led_timer_start(void)
{
    xTimerChangePeriod(led_state_timer, 5000,0);
    xTimerStart(led_state_timer,0);
    // xTimerFlag = pdFALSE;
}

void led_timer_stop(void)
{
    xTimerStop(led_state_timer,0);
    // xTimerFlag = pdTRUE;
}

void task_led(void *arg)
{
    while (1)
    {
        LED_Effect_Update(&led);
    }
    

}

void app_event_led_init(void) 
{
    led_state_timer = xTimerCreate("led_state_timer", 4000, pdTRUE, NULL, led_state_update_handler);
    xTaskCreate(task_led, "task_led", MONITOR_TASK_STACK_SIZE, NULL, MONITOR_TASK_PRIORITY, &led_task_handle);
}
#endif