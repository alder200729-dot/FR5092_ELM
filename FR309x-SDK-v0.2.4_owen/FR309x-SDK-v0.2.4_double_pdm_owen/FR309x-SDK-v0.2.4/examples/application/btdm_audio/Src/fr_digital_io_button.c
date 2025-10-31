#include <stdint.h>
#include <stddef.h>

#include "driver_gpio.h"
#include "fr30xx.h"
#include "app_task.h"
//#include "fr_device_pmu_io.h"
#include "fr_digital_io_button.h"

/* FreeRTOS kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

#include "user_bt.h"
#include "audio_common.h"
#include "app_event_ctl.h"
#include "app_ble.h"
#include "ota.h"

#include "app_audio.h"

#if BLE_AGREEMENT

#define BUTTON_IDX_MAX              1

#define BUTTON_SHORT_DURING             0x08        // x10ms
#define BUTTON_LONG_DURING              0x14        // x100ms
#define BUTTON_LONG_LONG_DURING         0x28        // x100ms
#define BUTTON_MULTI_INTERVAL           0x14        // x10ms
#define BUTTON_LONG_PRESSING_INTERVAL   0x1e        // x10ms

uint8_t current_state = BUTTON_WORKING_STATE_IDLE;
uint16_t button_task_id;
xTimerHandle button_anti_shake_timer;
xTimerHandle button_pressing_timer;
xTimerHandle button_state_timer;

/* which io is enabled for button function */
uint32_t button_io_mask[GPIO_PORTABCD_NUM] = {0};
GPIO_PORT_SEL curr_button_gpio_port_sel = GPIO_PORTAB;
uint32_t curr_button_before_anti_shake[GPIO_PORTABCD_NUM] = {0};
uint32_t current_pressed_button[GPIO_PORTABCD_NUM] = {0};
uint32_t last_saved_button[GPIO_PORTABCD_NUM] = {0};
uint32_t button_to_be_send[GPIO_PORTABCD_NUM] = {0};     //for multi click
uint8_t pressed_cnt = 0;           //for multi click

__RAM_CODE void button_toggle_detected(GPIO_PORT_SEL gpio_sel,uint32_t curr_button)
{
    if(button_io_mask[gpio_sel] != 0) {
        curr_button_gpio_port_sel = gpio_sel;
        curr_button_before_anti_shake[gpio_sel] = curr_button & button_io_mask[gpio_sel];
        if(xPortIsInsideInterrupt()) 
            xTimerStartFromISR( button_anti_shake_timer, NULL );
        else
            xTimerStart(button_anti_shake_timer, 0);
    }
}

void button_int_isr(GPIO_PORT_SEL gpio_sel,uint32_t changed_button)
{
    uint32_t curr_button;
    struct button_toggle_param_t button_param;

    curr_button_gpio_port_sel = gpio_sel;
    curr_button = current_pressed_button[gpio_sel] ^ changed_button;
    button_param.curr_button = curr_button;
    button_param.gpio_port_sel = gpio_sel;
    
	struct app_task_event *event;
	event = app_task_event_alloc(APP_TASK_EVENT_BTN_TOGGLE, sizeof(struct button_toggle_param_t), false);
	if(event)
	{
		memcpy(event->param, (void *)&button_param, sizeof(struct button_toggle_param_t));
		event->param_len = sizeof(struct button_toggle_param_t);
		app_task_event_post(event, false);
	}

}

void button_send_event(uint8_t event,uint8_t gpio_port_sel, uint32_t button, uint8_t cnt)
{
    struct button_msg_t msg;

    msg.button_index = button;
    msg.gpio_port_sel = gpio_port_sel;
    msg.button_type = event;
    msg.button_cnt = cnt;

	struct app_task_event *toggle_event;
	toggle_event = app_task_event_alloc(APP_TASK_EVENT_BTN_OUTPUT, sizeof(msg), false);
	if(toggle_event) 
	{
		memcpy(toggle_event->param, (void *)&msg, sizeof(msg));
		toggle_event->param_len = sizeof(msg);
		app_task_event_post(toggle_event, false);
	}

    pressed_cnt = 0;
}

static void button_idle(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_SINGLE_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

static void button_just_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        xTimerStop(button_state_timer,0);
        button_send_event(BUTTON_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_PRESSED;
        xTimerChangePeriod(button_state_timer, (BUTTON_LONG_DURING*10-BUTTON_SHORT_DURING)*10,0);
        xTimerStart(button_state_timer,0);
    }
}

static void button_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        if(0/*__jump_table.button_disable_multi_click*/ & last_saved_button[curr_button_gpio_port_sel])
        {
            current_state = BUTTON_WORKING_STATE_IDLE;
            button_send_event(BUTTON_SHORT_PRESSED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], 0);
        }
        else
        {
            //TBD锟斤拷锟角凤拷锟斤拷锟斤拷锟斤拷锟斤拷锟�
            current_state = BUTTON_WORKING_STATE_WAIT_MULTI;
            button_to_be_send[curr_button_gpio_port_sel] = last_saved_button[curr_button_gpio_port_sel];
            pressed_cnt++;
            xTimerChangePeriod(button_state_timer,BUTTON_MULTI_INTERVAL*10,0);
            xTimerStart(button_state_timer,0);
        }
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_LONG_PRESSED;
        xTimerChangePeriod(button_state_timer, ((BUTTON_LONG_LONG_DURING-BUTTON_LONG_DURING)*10)*10,0);
        xTimerStart(button_state_timer,0);
        xTimerChangePeriod(button_pressing_timer, BUTTON_LONG_PRESSING_INTERVAL*10,0);
        xTimerStart(button_pressing_timer,0);
        button_send_event(BUTTON_LONG_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

static void button_wait_multi(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_SINGLE_PRESSED)
    {
        if(current_pressed_button[curr_button_gpio_port_sel] != button_to_be_send[curr_button_gpio_port_sel])
        {
            if(pressed_cnt > 1)
            {
                button_send_event(BUTTON_MULTI_PRESSED, curr_button_gpio_port_sel, button_to_be_send[curr_button_gpio_port_sel], pressed_cnt);
            }
            else
            {
                button_send_event(BUTTON_SHORT_PRESSED, curr_button_gpio_port_sel, button_to_be_send[curr_button_gpio_port_sel], pressed_cnt);
            }
            button_send_event(BUTTON_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
        }
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_SHORT_PRESSED, curr_button_gpio_port_sel, button_to_be_send[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        if(pressed_cnt > 1)
        {
            button_send_event(BUTTON_MULTI_PRESSED, curr_button_gpio_port_sel, button_to_be_send[curr_button_gpio_port_sel], pressed_cnt);
        }
        else
        {
            button_send_event(BUTTON_SHORT_PRESSED, curr_button_gpio_port_sel, button_to_be_send[curr_button_gpio_port_sel], pressed_cnt);
        }
    }
}

static void button_long_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        xTimerStop(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_LONG_LONG_PRESSED;
        button_send_event(BUTTON_LONG_LONG_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

static void button_long_long_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        xTimerStop(button_pressing_timer,0);
        current_state = BUTTON_WORKING_STATE_IDLE;
        button_send_event(BUTTON_LONG_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_LONG_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

static void button_comb_just_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        xTimerStop(button_state_timer,0);
        button_send_event(BUTTON_COMB_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_SINGLE_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_COMB_PRESSED;
        xTimerChangePeriod(button_state_timer, (BUTTON_LONG_DURING*10-BUTTON_SHORT_DURING)*10,0);
        xTimerStart(button_state_timer,0);
    }
}

static void button_comb_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        xTimerStop(button_state_timer,0);
        button_send_event(BUTTON_COMB_SHORT_PRESSED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_SINGLE_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_SHORT_PRESSED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        button_send_event(BUTTON_COMB_SHORT_PRESSED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_COMB_LONG_PRESSED;
        xTimerChangePeriod(button_state_timer, ((BUTTON_LONG_LONG_DURING-BUTTON_LONG_DURING)*10)*10,0);
        xTimerStart(button_state_timer,0);

        xTimerChangePeriod(button_pressing_timer, BUTTON_LONG_PRESSING_INTERVAL*10,0);
        xTimerStart(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

static void button_comb_long_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        xTimerStop(button_state_timer,0);

        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_SINGLE_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_TIME_OUT)
    {
        current_state = BUTTON_WORKING_STATE_COMB_LONG_LONG_PRESSED;
        button_send_event(BUTTON_COMB_LONG_LONG_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

static void button_comb_long_long_pressed(uint8_t event)
{
    if(event == BUTTON_WORKING_EVENT_RELEASED)
    {
        current_state = BUTTON_WORKING_STATE_IDLE;
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_SINGLE_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
    else if(event == BUTTON_WORKING_EVENT_COMB_PRESSED)
    {
        current_state = BUTTON_WORKING_STATE_COMB_JUST_PRESSED;
        xTimerChangePeriod(button_state_timer, BUTTON_SHORT_DURING*10,0);
        xTimerStart(button_state_timer,0);
        xTimerStop(button_pressing_timer,0);
        button_send_event(BUTTON_COMB_LONG_LONG_RELEASED, curr_button_gpio_port_sel, last_saved_button[curr_button_gpio_port_sel], pressed_cnt);
        button_send_event(BUTTON_COMB_PRESSED, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);
    }
}

void (*const button_statemachines[BUTTON_WORKING_STATE_MAX])(uint8_t) =
{
    button_idle,
    button_just_pressed,
    button_pressed,
    button_wait_multi,
    button_long_pressed,
    button_long_long_pressed,
    button_comb_just_pressed,
    button_comb_pressed,
    button_comb_long_pressed,
    button_comb_long_long_pressed,
};

//one or more button is released or pressed
int button_toggle_handler(struct button_toggle_param_t curr_button_param)
{
    enum button_working_event_t event;
    uint8_t gpio_port_sel = curr_button_param.gpio_port_sel;

    current_pressed_button[gpio_port_sel] = curr_button_param.curr_button;

    if(last_saved_button[gpio_port_sel] != current_pressed_button[gpio_port_sel])
    {
        if(current_pressed_button[gpio_port_sel] == 0)
        {
            event = BUTTON_WORKING_EVENT_RELEASED;
        }
        else
        {
            if((current_pressed_button[gpio_port_sel] & (current_pressed_button[gpio_port_sel]-1)) == 0)
            {
                event = BUTTON_WORKING_EVENT_SINGLE_PRESSED;
            }
            else
            {
                event = BUTTON_WORKING_EVENT_COMB_PRESSED;
            }
        }

        button_statemachines[current_state](event);

        last_saved_button[gpio_port_sel] = current_pressed_button[gpio_port_sel];
    }

    return 0;
}

static void button_timeout_handler( TimerHandle_t xTimer)
{
    button_statemachines[current_state](BUTTON_WORKING_EVENT_TIME_OUT);
}

static void button_pressing_timeout_handler( TimerHandle_t xTimer )
{
    enum button_type_t event;
    if((current_pressed_button[curr_button_gpio_port_sel] & (current_pressed_button[curr_button_gpio_port_sel] - 1)) == 0)
    {
        event = BUTTON_LONG_PRESSING;
    }
    else
    {
        event = BUTTON_COMB_LONG_PRESSING;
    }

    button_send_event(event, curr_button_gpio_port_sel, current_pressed_button[curr_button_gpio_port_sel], pressed_cnt);

    xTimerChangePeriod(button_pressing_timer, BUTTON_LONG_PRESSING_INTERVAL*10,0);
    xTimerStart(button_pressing_timer,0);
}

static void button_anti_shake_timeout_handler( TimerHandle_t xTimer )
{
    uint32_t curr_button;
    struct button_toggle_param_t button_param;

    if(curr_button_gpio_port_sel == GPIO_PORTAB)
    {
        curr_button = GPIOA->GPIO_IN_DATA | (GPIOB->GPIO_IN_DATA << 16);
    }
    else if(curr_button_gpio_port_sel == GPIO_PORTCD)
    {
        curr_button = GPIOC->GPIO_IN_DATA | (GPIOD->GPIO_IN_DATA << 16);
    }
    curr_button &= button_io_mask[curr_button_gpio_port_sel];

    if(curr_button == curr_button_before_anti_shake[curr_button_gpio_port_sel])
    {
        curr_button ^= button_io_mask[curr_button_gpio_port_sel];
        button_param.curr_button = curr_button;
        button_param.gpio_port_sel = curr_button_gpio_port_sel;

		struct app_task_event *event;
		event = app_task_event_alloc(APP_TASK_EVENT_BTN_TOGGLE, sizeof(struct button_toggle_param_t), false);
		if(event) 
		{
			memcpy(event->param, (void *)&button_param, sizeof(struct button_toggle_param_t));
			event->param_len = sizeof(struct button_toggle_param_t);
			app_task_event_post(event, false);
		}
    }
}

 bool sys_sleep = true;
void button_event_handler(void * param)
{
	struct button_msg_t *button_msg;
    static bool mode_switch = true;

	const char *button_type_str[] = {
										"BUTTON_PRESSED",
										"BUTTON_RELEASED",
										"BUTTON_SHORT_PRESSED",
										"BUTTON_MULTI_PRESSED",
										"BUTTON_LONG_PRESSED",
										"BUTTON_LONG_PRESSING",
										"BUTTON_LONG_RELEASED",
										"BUTTON_LONG_LONG_PRESSED",
										"BUTTON_LONG_LONG_RELEASED",
										"BUTTON_COMB_PRESSED",
										"BUTTON_COMB_RELEASED",
										"BUTTON_COMB_SHORT_PRESSED",
										"BUTTON_COMB_LONG_PRESSED",
										"BUTTON_COMB_LONG_PRESSING",
										"BUTTON_COMB_LONG_RELEASED",
										"BUTTON_COMB_LONG_LONG_PRESSED",
										"BUTTON_COMB_LONG_LONG_RELEASED",
									};

	button_msg = (struct button_msg_t *)param;
	
	printf("KEY 0x%08x, TYPE %s. %d %d\r\n", button_msg->button_index, button_type_str[button_msg->button_type],button_msg->button_type,button_msg->gpio_port_sel);
             
    switch (button_msg->button_type)
    {
        case BUTTON_SHORT_PRESSED:
            {
                if(button_msg->button_index == BUTTON_PIN_NUM)
                {
                }
                else if (button_msg->button_index == BUTTON_POWOFF)
                {

                }
                else if (button_msg->button_index == BUTTON_MODE)
                {
                    if(mode_switch)
                    {

#if 1
                        if(app_audio_getrecoder_state())
                        {
                            printf("Record NAK\r\n");
                        }
                        else
                        {
                            mode_switch = false;
                            recoder_start(AUDIO_TYPE_OPUS_V2,NULL,NULL);
                            nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_write;
                            nor_flash_addr.nor_flash_RecordWrite = nor_flash_addr.nor_flash_write;
                        }
#else
                        printf("Start record\r\n");
                        mode_switch = false;
                        app_audio_sco_start(AUDIO_TYPE_MSBC, NULL, NULL);
                        nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_write;
                        nor_flash_addr.nor_flash_RecordWrite = nor_flash_addr.nor_flash_write;
#endif
                    }
                    else
                    {
#if 1

                        if(app_audio_getrecoder_state())
                        {

                            printf("Start send data to SPP\r\n");
                            mode_switch = true;
                            recoder_stop();

                            uint32_t header_size = get_digit_length(app_event_dataRound(app_event_flashaddr_difference()));
                            char header[header_size];
                            snprintf(header, sizeof(header), "PREPARE:bFR:%d", app_event_dataRound(app_event_flashaddr_difference()));

                            spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                                    ,&header, sizeof(header));
                        }
                        else
                        {
                            printf("STOP Record NAK\r\n");
                        }

#else
                        printf("Start send data to SPP\r\n");
                        mode_switch = true;
                        app_audio_sco_stop();
                        char PREPARE[16]="PREPARE:pcm:524";
                        spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                                ,&PREPARE, sizeof(PREPARE));
#endif
            }
                }
                
                
            }
            break;
        
        case BUTTON_MULTI_PRESSED:
            {
                if(button_msg->button_index == BUTTON_PIN_NUM)
                {
                }
                // else if (button_msg->button_index == BUTTON_POWOFF)
                // {
                //     btdm_host_send_vendor_cmd(0x36, 0, NULL);
                //     printf("BUTTON_MULTI_PRESSED  BUTTON_POWOFF\r\n");
                // }
                else if (button_msg->button_index == BUTTON_POWOFF)
                {
                    nor_flash_addr.nor_flash_read = nor_flash_addr.nor_flash_RecordWrite;

                    uint32_t header_size = get_digit_length(app_event_dataRound(app_event_flashaddr_difference()));
                    char header[header_size];
                    snprintf(header, sizeof(header), "PREPARE:bFR:%d", app_event_dataRound(app_event_flashaddr_difference()));

                    spp_send(user_bt_env.dev[user_bt_env.last_active_index].spp_dev
                            ,&header, sizeof(header));
                    printf("BUTTON_MULTI_PRESSED  BUTTON_MODE\r\n");
                }
                
                
            }
            break;

        case BUTTON_LONG_RELEASED:
        case BUTTON_LONG_LONG_RELEASED:
            {
                if(button_msg->button_index == BUTTON_PIN_NUM)
                {

                }
                else if (button_msg->button_index == BUTTON_POWOFF)
                {
                    if(sys_sleep)
                    {
                        sys_sleep = false;
                        //system_prevent_sleep_clear(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
                        //app_ble_stop_advertising(0);
                        //app_ble_stop_advertising(0);
                        //spp_disconnect(user_bt_env.dev[user_bt_env.last_active_index].spp_dev);
                        //bt_poweroff();
                        //bt_exit_pairing();
                        chip_reset();
                        
                    }
                    else
                    {
                        sys_sleep = true;
                        system_prevent_sleep_set(SYSTEM_PREVENT_SLEEP_TYPE_DISABLE);
                    }

                    printf("33333333333333333333333333333333333\r\n");
                }
                else if (button_msg->button_index == BUTTON_MODE)
                {
                    printf("4444444444444444444444444\r\n");
                }
            }
            break;

        default:
            break;
    }
    
    
}

void button_init(uint32_t * enable_io)
{
    button_io_mask[0] = enable_io[0];
    button_io_mask[1] = enable_io[1];
    printf("button:%08x %08x\r\n",button_io_mask[0],button_io_mask[1]);

    button_anti_shake_timer = xTimerCreate("button_anti_shake_timer", 10, pdFALSE, NULL, button_anti_shake_timeout_handler);
    button_pressing_timer = xTimerCreate("button_pressing_timer", BUTTON_LONG_PRESSING_INTERVAL * 10, pdFALSE, NULL, button_pressing_timeout_handler);
    button_state_timer = xTimerCreate("button_state_timer",  10 , pdFALSE, NULL, button_timeout_handler);
}
#endif
