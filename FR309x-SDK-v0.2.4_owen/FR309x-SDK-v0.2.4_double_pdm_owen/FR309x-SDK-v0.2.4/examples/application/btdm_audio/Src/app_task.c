#include "FreeRTOS.h"
#include "task.h"

#include "app_at.h"
#include "app_task.h"
#include "app_bt.h"
#include "app_ble.h"
#include "app_audio.h"
#include "app_rpmsg.h"
#include "app_config.h"

#if BLE_AGREEMENT
#include "app_event_ctl.h"
#endif

#if KEY_CONTROL_PMU
#include "device_button.h"
#include "device_pmu_io.h"
#endif

static struct co_list event_list;

extern TaskHandle_t app_task_handle;
#if LED_CONTROL
TaskHandle_t app_task_handle_led;
#endif

#if ADC_BATTERY_CONVERSION
TaskHandle_t app_task_handle_battery;
#endif
void hci_controller_read(void);
void hci_host_read(void);

static void app_gpio_wakeup_demo_init(void)
{
    printf("pmu_io0 wakeup init\r\n");  
    
    /*PMU_IO0 Wakeup Init */
    pmu_gpio_int_init(PMU_PIN_0, PMU_GPIO_PULL_UP, 0);
    pmu_enable_isr(PMU_GPIO_PMU_INT_MSK_BIT);   
    
    /* gpio_PD Wakeup Init */ 
    printf("gpio_PD wakeup init\r\n");     
    SYSTEM->PortD_PullSelect = 0x0000ffff;
    SYSTEM->PortD_PullEN = 0x0000ffff;
    SYSTEM->PortD_InputCutoffDisable = 0x0000ffff;
   
    pmu_enable_isr(PMU_GPIO_GROUPH_INT_MSK_BIT | PMU_GPIO_GROUPL_INT_MSK_BIT);
    
    NVIC_EnableIRQ(PMU_IRQn);   
}

static void app_task_event_handler(void)
{
    struct app_task_event *event = NULL;

    taskENTER_CRITICAL();
    event = (struct app_task_event *)co_list_pop_front(&event_list);
    taskEXIT_CRITICAL();
    
    if(event) {
        switch(event->event_type) {
            case APP_TASK_EVENT_AT_CMD:
                app_at_cmd_recv_handler(event->param, event->param_len);
                break;
            case APP_TASK_EVENT_RPMSG_INITED:
                app_btdm_init();
                break;
            case APP_TASK_EVENT_HOST_INITED:
                app_btdm_start();
                break;
            case APP_TASK_EVENT_AUDIO:
                app_audio_event_handler(event);
                break;
#if BLE_AGREEMENT
            case APP_TASK_SPP_SEND:
                spp_communication_task();
                break;
#endif
#if KEY_CONTROL_PMU
            case APP_TASK_EVENT_BTN_TOGGLE:
                {
                    button_toggle_handler(*(uint32_t *)event->param);
                    printf("APP_TASK_EVENT_BTN_TOGGLE\r\n");
                }
                break;
            case APP_TASK_EVENT_BTN_OUTPUT:
                {
                    button_event_handler(event->param);
                    printf("APP_TASK_EVENT_BTN_OUTPUT\r\n");
                }
                break;  
#endif
#if BLE_AGREEMENT
            case APP_TASK_BT_PAIRING:
                {
                    bt_pairing();
                }
                break;
#endif
                break;
            default:
                break;
        }
        
        vPortFree((void *)event);
    }
}

#if LED_CONTROL
static void app_task_event_handler_led(void)
{
    struct app_task_event *event = NULL;

    taskENTER_CRITICAL();
    event = (struct app_task_event *)co_list_pop_front(&event_list);
    taskEXIT_CRITICAL();
    
    if(event) {
        switch(event->event_type) {
            case APP_TASK_EVENT_LED:
                {
                    app_event_task_led_callback();
                }
                break;  
#if ADC_BATTERY_CONVERSION
            case APP_TASK_EVENT_BATTERY:
                {
                    app_event_task_battery_callback();
                }
#endif
            default:
                break;
        }
        
        vPortFree((void *)event);
    }
}

void app_task_event_post_led(struct app_task_event *event, bool high)
{
    uint32_t old_basepri;
    
    if(xPortIsInsideInterrupt()) {
        BaseType_t pxHigherPriorityTaskWoken = pdFALSE;
        old_basepri = taskENTER_CRITICAL_FROM_ISR();
        if(high) {
            co_list_push_front(&event_list, &event->hdr);
        }
        else {
            co_list_push_back(&event_list, &event->hdr);
        }
        taskEXIT_CRITICAL_FROM_ISR(old_basepri);
        vTaskNotifyGiveFromISR(app_task_handle_led, &pxHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
    }
    else {
        taskENTER_CRITICAL();
        if(high) {
            co_list_push_front(&event_list, &event->hdr);
        }
        else {
            co_list_push_back(&event_list, &event->hdr);
        }
        taskEXIT_CRITICAL();
        xTaskNotifyGive(app_task_handle_led);
    }
}
#endif

#if ADC_BATTERY_CONVERSION
static void app_task_event_handler_battery(void)
{
    struct app_task_event *event = NULL;

    taskENTER_CRITICAL();
    event = (struct app_task_event *)co_list_pop_front(&event_list);
    taskEXIT_CRITICAL();
    
    if(event) {
        switch(event->event_type) {  
            case APP_TASK_EVENT_BATTERY:
                {
                    app_event_task_battery_callback();
                }
            case APP_TASK_INTERRUPT_RCO:
                {
                    app_event_interrupt_recorder();
                }
            default:
                break;
        }
        
        vPortFree((void *)event);
    }
}

void app_task_event_post_battery(struct app_task_event *event, bool high)
{
    uint32_t old_basepri;
    
    if(xPortIsInsideInterrupt()) {
        BaseType_t pxHigherPriorityTaskWoken = pdFALSE;
        old_basepri = taskENTER_CRITICAL_FROM_ISR();
        if(high) {
            co_list_push_front(&event_list, &event->hdr);
        }
        else {
            co_list_push_back(&event_list, &event->hdr);
        }
        taskEXIT_CRITICAL_FROM_ISR(old_basepri);
        vTaskNotifyGiveFromISR(app_task_handle_battery, &pxHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
    }
    else {
        taskENTER_CRITICAL();
        if(high) {
            co_list_push_front(&event_list, &event->hdr);
        }
        else {
            co_list_push_back(&event_list, &event->hdr);
        }
        taskEXIT_CRITICAL();
        xTaskNotifyGive(app_task_handle_battery);
    }
}
#endif

void app_task_event_post(struct app_task_event *event, bool high)
{
    uint32_t old_basepri;
    
    if(xPortIsInsideInterrupt()) {
        BaseType_t pxHigherPriorityTaskWoken = pdFALSE;
        old_basepri = taskENTER_CRITICAL_FROM_ISR();
        if(high) {
            co_list_push_front(&event_list, &event->hdr);
        }
        else {
            co_list_push_back(&event_list, &event->hdr);
        }
        taskEXIT_CRITICAL_FROM_ISR(old_basepri);
        vTaskNotifyGiveFromISR(app_task_handle, &pxHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
    }
    else {
        taskENTER_CRITICAL();
        if(high) {
            co_list_push_front(&event_list, &event->hdr);
        }
        else {
            co_list_push_back(&event_list, &event->hdr);
        }
        taskEXIT_CRITICAL();
        xTaskNotifyGive(app_task_handle);
    }
}

struct app_task_event *app_task_event_alloc(uint8_t event_type, uint32_t param_len, bool block)
{
    struct app_task_event *event = NULL;
    
    while(event == NULL) {
        event = pvPortMalloc(sizeof(struct app_task_event) + param_len);
        if (event == NULL) {
            if (block) {
                vTaskDelay(10);
            }
            else {
                return NULL;
            }
        }
    }
    
    event->event_type = event_type;
    event->param_len = param_len;
    
    return event;
}

static void app_task(void *arg)
{
    co_list_init(&event_list);

    app_rpmsg_init();
    
#if KEY_CONTROL_PMU
    button_init(BUTTON_PIN_NUM);
    device_pmu_io_init();
#endif
    /*
     //wake up demo init
     app_gpio_wakeup_demo_init();
    */

    while(1) {
        ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
        app_task_event_handler();
    }
}

#if LED_CONTROL
static void app_task_led(void *arg)
{
    while(1) {
        ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
        app_task_event_handler_led();
    }
}
#endif

#if ADC_BATTERY_CONVERSION
static void app_task_battery (void *arg)
{
    while(1) {
        ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
        app_task_event_handler_battery();
    }
}
#endif

void app_task_init(void)
{
    xTaskCreate(app_task, "app", APP_TASK_STACK_SIZE, NULL, APP_TASK_PRIORITY, &app_task_handle);
#if LED_CONTROL
    xTaskCreate(app_task_led, "app_led", APP_TASK_STACK_SIZE, NULL, APP_TASK_PRIORITY, &app_task_handle_led);
#endif
#if ADC_BATTERY_CONVERSION
    xTaskCreate(app_task_battery, "app_task_battery", APP_TASK_STACK_SIZE, NULL, APP_TASK_PRIORITY, &app_task_handle_battery);
#endif
}
