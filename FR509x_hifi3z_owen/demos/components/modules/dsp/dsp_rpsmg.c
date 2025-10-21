#include <xtensa/xtruntime.h>
#include <xtensa/xtruntime-core-state.h>

#include "dsp_rpmsg.h"
#include "FreeRTOS.h"
#include "task.h"
#include "heap.h"

XtosCoreState core_state;

void dsp_rpmsg_handler(struct rpmsg_lite_instance *rpmsg, struct rpmsg_msg_t *msg)
{
    if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_MEM_ALLOC) {
        uint32_t *size = msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)pvPortMalloc(*size));
    }
    else if(msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_MEM_FREE) {
        void **ptr = msg->p.sync_func.param;
        vPortFree(*ptr);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_MEM_READ) {
        uint32_t *p_address = msg->p.sync_func.param;
        rpmsg_send_sync_ret(rpmsg, 0, *(volatile uint32_t *)*p_address);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_MEM_WRITE) {
        struct rpmsg_sync_msg_mem_write_t *mem_write = msg->p.sync_func.param;
        *(volatile uint32_t *)mem_write->address = mem_write->value;
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_CACHE_ATTR) {
        struct rpmsg_sync_msg_cache_attr_t *cache_attr = msg->p.sync_func.param;
        xthal_icache_all_invalidate();
        xthal_dcache_all_invalidate();
        xthal_icache_set_ways(cache_attr->icache_ways);
        xthal_dcache_set_ways(cache_attr->dcache_ways);
        xthal_set_icacheattr(cache_attr->icache_attr);
        xthal_set_dcacheattr(cache_attr->dcache_attr);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_MEM_USAGE) {
        struct rpmsg_sync_msg_mem_usage_t *mem_usage = msg->p.sync_func.param;
        *(mem_usage->curr_free) = heap_get_mem_available(HEAP_TYPE_DRAM_BLOCK);
        *(mem_usage->min_free) = heap_get_min_mem_available_single(HEAP_TYPE_DRAM_BLOCK);
//        *(mem_usage->curr_free) = xPortGetFreeHeapSize();
//        *(mem_usage->min_free) = xPortGetMinimumEverFreeHeapSize();
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
//    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_TASK_INFO) {
//    	struct rpmsg_sync_msg_task_info_t *task_info = msg->p.sync_func.param;
//    	vTaskList((char *)task_info->info);
//    	rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
//    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_CPU_USAGE) {
//    	struct rpmsg_sync_msg_cpu_usage_t *cpu_usage = msg->p.sync_func.param;
//    	vTaskGetRunTimeStats((char *)cpu_usage->usage);
//    	rpmsg_send_sync_ret(rpmsg, 0, 0);
//    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_DEEP_SLEEP) {
        int32_t ret_value;
        struct rpmsg_sync_msg_deep_sleep_t deep_sleep_check;
        deep_sleep_check.check_address = &core_state.signature;
        deep_sleep_check.saved_flag = CORE_STATE_SIGNATURE;
        rpmsg_send_sync_ret(rpmsg, 0, (uint32_t)&deep_sleep_check);
        ret_value = xtos_core_save(0, &core_state, NULL);
        if (ret_value == 0) {
            // reset core_state.signature to make sure program has return from xtos_core_save
            core_state.signature = CORE_STATE_SIGNATURE ^ 0xffffffff;
            while (1) {
                XT_WAITI(0);
            }
        }
        else {
            rpmsg_master_recover(rpmsg);
        }
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_SRAM_HEAP_INIT) {
        struct rpmsg_sync_msg_sram_heap_init_t *sram_heap = msg->p.sync_func.param;
        heap_mem_init(HEAP_TYPE_SRAM_BLOCK, sram_heap->base_addr, sram_heap->length);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
    else if (msg->p.sync_func.func_id == RPMSG_SYNC_FUNC_MEM_USAGE_V2) {
        struct rpmsg_sync_msg_mem_usage_v2_t *mem_usage = msg->p.sync_func.param;
        *(mem_usage->curr_free) = heap_get_mem_available(mem_usage->type);
        *(mem_usage->min_free) = heap_get_min_mem_available_single(mem_usage->type);
        rpmsg_send_sync_ret(rpmsg, 0, 0);
    }
}
