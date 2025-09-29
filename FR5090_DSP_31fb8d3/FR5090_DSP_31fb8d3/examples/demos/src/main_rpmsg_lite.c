/* Standard includes. */
#include <stdio.h>
#include <stdlib.h>

/* FreeRTOS kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

#include "rpmsg.h"
#include "rpmsg_lite.h"
#include "rpmsg_queue.h"
#include "rpmsg_ns.h"

#include "audio_rpmsg.h"
#include "dsp_rpmsg.h"
#include "freetype_rpmsg.h"
#include "lvgl_rpmsg.h"

#define APP_TASK_STACK_SIZE             (3072)

static struct rpmsg_lite_instance *master_rpmsg;
static TaskHandle_t rpmsg_task_handle;

static void rpmsg_recv(struct rpmsg_lite_instance *rpmsg, struct rpmsg_msg_t *msg)
{
   printf("rpmsg_recv: msg_type = %d.   func_id = %d\r\n", msg->msg_type,RPSMG_SYNC_FUNC_TYPE(msg->p.sync_func.func_id));

   #if 1
    switch (msg->msg_type) {
        case RPMSG_MSG_TYPE_SYNC_INVOKE:
            switch (RPSMG_SYNC_FUNC_TYPE(msg->p.sync_func.func_id)) {
                case RPMSG_SYNC_FUNC_TYPE_DSP:
                    dsp_rpmsg_handler(rpmsg, msg);
                    printf("11\r\n");
                    break;
                case RPMSG_SYNC_FUNC_TYPE_AUDIO:
                    if (RPSMG_SYNC_FUNC_SUB_TYPE(msg->p.sync_func.func_id) == 0x0011) {
                        printf("22\r\n");
                        struct rpmsg_sync_msg_voice_recognize_launch_t *param = msg->p.sync_func.param;
                        /* param->nearend hold 160 samples captured from MIC */
                        rpmsg_send_sync_ret(rpmsg, 0, 0);
                    }
                    else {
                        printf("33\r\n");
                        audio_rpmsg_handler(rpmsg, msg);
                    }
                    break;
//                case RPMSG_SYNC_FUNC_TYPE_FREETYPE:
//                    freetype_rpmsg_handler(rpmsg, msg);
//                    break;
//                case RPMSG_SYNC_FUNC_TYPE_LVGL:
//                    lvgl_rpmsg_handler(rpmsg, msg);
//                    break;
                default:
                    printf("444444444444444");
                    rpmsg_send_sync_ret(rpmsg, 0xffffffff, 0);
                    break;
            }
            break;
        case RPMSG_MSG_TYPE_ASYNC_MSG:
            break;
        default:
            break;
    }
            #endif
}

static void rpmsg_task(void *arg)
{
    struct rpmsg_msg_t *msg;
    uint32_t msg_len;
    uint32_t src_addr;

//    vTaskDelay(1000/portTICK_PERIOD_MS);

    master_rpmsg = rpmsg_master_init(rpmsg_recv);

    while (1) {
        src_addr = rpmsg_recv_msg(master_rpmsg, &msg, &msg_len);
        rpmsg_recv(master_rpmsg, msg);
        rpmsg_lite_release_rx_buffer(master_rpmsg, msg);
    }
}

void rpmsg_test(void)
{
    xTaskCreate(rpmsg_task, "RPMSG_TASK", APP_TASK_STACK_SIZE, NULL, tskIDLE_PRIORITY + 2U, &rpmsg_task_handle);
}

void main_rpmsg_lite(void)
{
    rpmsg_test();

    vTaskStartScheduler();
}

