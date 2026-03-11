#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "fr30xx.h"
#include "app_config.h"
#include "spp_api.h"
#include "task.h"
#include "app_task.h"
#include "queue.h"
#include "app_spp_ctl.h"
#include "user_bt.h"

static QueueHandle_t spp_queue = NULL;
static TaskHandle_t spp_task = NULL;
// static SppDev *spp_dev = NULL;

#define SPP_DEV user_bt_env.dev[user_bt_env.last_active_index].spp_dev
// 发送任务：固定间隔30ms发送
void spp_send_task(void *pvParameters)
{
    SppSendItem item;
    
    while (1) {
        // 等待数据
        if (xQueueReceive(spp_queue, &item, portMAX_DELAY) == pdTRUE) {
            // 发送数据（原始数据，不加任何东西）
            // printf("SPP Send Data (len=%u): ", item.length);
            // for (size_t i = 0; i < item.length; i++)
            // {
            //     printf("%02X ", item.data[i]);  // 使用 %02X 以十六进制格式打印，更常用
            // }
            // printf("\r\n");
            uint8_t status = spp_send(SPP_DEV, item.data, item.length);
            printf("SPP Send Error: %u\r\n", status);
            
            // 固定等待30ms
            vTaskDelay(SPP_SEND_INTERVAL_MS);

            // 释放内存
            vPortFree(item.data);
        }
    }
}

// 主发送函数：无论音频还是数据都统一处理
BtStatus app_spp_send(SppDev *dev, uint8_t *data, uint16_t datalen)
{
    SppSendItem item;
    
    printf("app_spp_send: entry, len=%u\r\n", datalen);
    // 复制数据（必须复制，因为原数据可能被释放）
    uint8_t *data_copy = pvPortMalloc(datalen);
    if (!data_copy) return 1;
    memcpy(data_copy, data, datalen);
    item.data = data_copy;
    item.length = datalen;
    
    // 放入队列（最多等待100ms）
    if (xQueueSend(spp_queue, &item, 0) != pdPASS) {
        vPortFree(data_copy);
        return 0;
    }
    
    printf("app_spp_send: step 3, memcpy done\r\n");
    return 2;
}

// 清理函数
void spp_send_deinit(void)
{
    if (spp_task) vTaskDelete(spp_task);
    if (spp_queue) vQueueDelete(spp_queue);
    spp_task = NULL;
    spp_queue = NULL;
    // spp_dev = NULL;
}


void spp_send_init(SppDev *dev)
{
    // spp_dev = dev;
    spp_queue = xQueueCreate(30, sizeof(SppSendItem));
    xTaskCreate(spp_send_task, "SPP_Send", MONITOR_TASK_STACK_SIZE, NULL, APP_TASK_PRIORITY, &spp_task);
    printf("The SPP initialization is completed, and the sending interval is set =%dms\r\n", SPP_SEND_INTERVAL_MS);
}
