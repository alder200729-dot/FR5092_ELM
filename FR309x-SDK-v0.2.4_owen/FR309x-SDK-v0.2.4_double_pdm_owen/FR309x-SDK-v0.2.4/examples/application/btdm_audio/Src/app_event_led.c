#include <string.h>
#include "FreeRTOS.h"
#include "driver_gpio.h"
#include "app_event_led.h"
#include "app_task.h"
#include "timers.h"


void LED_Effect_Update(LED_Effect_t* led);
xTimerHandle led_state_timer;
volatile BaseType_t xTimerFlag = pdFALSE;
bool charger_detected = false;

LED_Effect_t led = {
    .state = LED_STATE_ON,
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
    {LED_RECORD_ON,   5,5,5,0,0, GPIO_PIN_13},
    {LED_RECORD_OFF,  5,5,5,0,0, GPIO_PIN_13},
    {LED_BLINK_ON,    5,5,5,0,0, GPIO_PIN_12},
    {LED_BLINK_OFF,   5,5,0,0,0, GPIO_PIN_12},
};

void LED_Set_Parameters(LED_Preset_t preset) {
    led = g_led_configs[preset];
}

void LED_Effect_Update(LED_Effect_t* led) {
    printf("LED State: %d LED red_on_time: %d charge_state %d\r\n", led->state,led->red_on_time,PMU_Battery_get_charge_state());
    switch(led->state) 
    {
        case LED_STATE_OFF:
            gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
            gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
            break;
        case LED_STATE_ON:
            gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_CLEAR);
            gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
            break;
        case LED_RECORD_ON:
            if(led->red_on_time)
            {
                gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_CLEAR);
                gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_CLEAR);
            }
            break;
        case LED_RECORD_OFF:
            if(led->red_on_time)
            {
                gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
            }
            break;
        case LED_BLINK_ON:

                led->timer_counter++;
                gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_CLEAR);
                if (gpio_read_pin(GPIOD, GPIO_PIN_13) == GPIO_PIN_SET) 
                {
                    if (led->timer_counter <= led->red_off_time) {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
                    }
                    else
                    {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_CLEAR);
                        led->timer_counter = 0;
                    }
                }
                else 
                {
                    if (led->timer_counter <= led->red_on_time) {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_CLEAR);
                    }
                    else
                    {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
                        led->timer_counter = 0;
                    }
                }
            break;
        case LED_BLINK_OFF:

                led->timer_counter++;
                gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
                if (gpio_read_pin(GPIOD, GPIO_PIN_13) == GPIO_PIN_SET) 
                {
                    if (led->timer_counter <= led->red_off_time) {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
                    }
                    else
                    {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_CLEAR);
                        led->timer_counter = 0;
                    }
                }
                else 
                {
                    if (led->timer_counter <= led->red_on_time) {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_CLEAR);
                    }
                    else
                    {
                        gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
                        led->timer_counter = 0;
                    }
                }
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
    LED_Set_Parameters(LED_STATE_OFF);
    vTaskDelay(300);
    led_timer_stop();
    vTaskDelay(300);
    system_prevent_sleep_clear(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
}

static void led_state_update_handler( TimerHandle_t xTimer )
{
    LED_Effect_Update(&led);
}

void led_timer_start(void)
{
    xTimerStart(led_state_timer,0);
    xTimerFlag = pdFALSE;
}

void led_timer_stop(void)
{
    xTimerStop(led_state_timer,0);
    xTimerFlag = pdTRUE;
}

void app_event_led_init(void) 
{
    __SYSTEM_GPIOD_CLK_ENABLE();
    __SYSTEM_GPIO_CLK_SELECT_COREH();
    /* configure PD12 PD13 to LED function */
    GPIO_InitTypeDef gpio_config;
    gpio_config.Pin = GPIO_PIN_12 | GPIO_PIN_13;
    gpio_config.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_config.Pull = GPIO_PULLUP;
    gpio_config.Alternate = GPIO_FUNCTION_8;
    gpio_init(GPIOD, &gpio_config);

    gpio_write_pin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
    gpio_write_pin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);

    led_state_timer = xTimerCreate("led_state_timer", 100, pdTRUE, NULL, led_state_update_handler);
    
}