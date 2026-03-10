#ifndef _APP_TASK_H
#define _APP_TASK_H

#include <stdint.h>
#include <stdbool.h>

#include "app_config.h"
#include "co_list.h"

#define APP_TASK_EVENT_AT_CMD           0x00
#define APP_TASK_EVENT_RPMSG_INITED     0x01
#define APP_TASK_EVENT_HOST_INITED      0x02
#define APP_TASK_EVENT_LVGL_INITED      0x03
#define APP_TASK_EVENT_DELAY_CONNECT    0x04
#define APP_TASK_EVENT_AUDIO            0x05
#if BLE_AGREEMENT
#define APP_TASK_SPP_SEND               0x06
#endif
#ifdef KEY_CONTROL_PMU
#define APP_TASK_EVENT_BTN_OUTPUT       0x07
#define APP_TASK_EVENT_BTN_TOGGLE       0x08
#endif
#if LED_CONTROL
#define APP_TASK_EVENT_LED              0x09
#endif
#if ADC_BATTERY_CONVERSION
#define APP_TASK_EVENT_BATTERY          0x0A
#endif
#if BLE_AGREEMENT
#define APP_TASK_BT_PAIRING             0x0B
#endif
#define APP_TASK_INTERRUPT_RCO          0x0C
struct app_task_event {
    struct co_list_hdr hdr;
    
    uint8_t event_type;

    uint16_t param_len;
    uint8_t param[];
};

void app_task_event_post(struct app_task_event *event, bool high);

struct app_task_event *app_task_event_alloc(uint8_t event_type, uint32_t param_len, bool block);

void app_task_init(void);

#endif  // _APP_TASK_H
