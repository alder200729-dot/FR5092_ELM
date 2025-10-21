/*
 * Copyright 2019-2021 NXP
 * All rights reserved.
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "fr509x.h"

#include "rpmsg_platform.h"
#include "rpmsg_env.h"
#include <xtensa/config/core.h>
#include <xtensa\xtruntime.h>
#include <xtensa/tie/xt_interrupt.h>

#include "xtensa_api.h"

/* The IPC instance used for CM33 and DSP core communication */
static IPC_HandleTypeDef ipc_dsp;

static int32_t isr_counter     = 0;
static int32_t disable_counter = 0;
static void *platform_lock;

int32_t platform_init_interrupt(uint32_t vector_id, void *isr_data)
{
    /* Register ISR to environment layer */
    env_register_isr(vector_id, isr_data);

    env_lock_mutex(platform_lock);

    RL_ASSERT(0 <= isr_counter);

    if (isr_counter < 2)
    {
        xt_ints_on((1<<DSP_IPC_IRQn));
    }

    isr_counter++;

    env_unlock_mutex(platform_lock);

    return 0;
}

int32_t platform_deinit_interrupt(uint32_t vector_id)
{
    /* Prepare the MU Hardware */
    env_lock_mutex(platform_lock);

    RL_ASSERT(0 < isr_counter);
    isr_counter--;

    if (isr_counter < 2)
    {
        xt_ints_off((1<<DSP_IPC_IRQn));
    }

    /* Unregister ISR from environment layer */
    env_unregister_isr(vector_id);

    env_unlock_mutex(platform_lock);

    return 0;
}

void platform_notify(uint32_t vector_id)
{
    env_lock_mutex(platform_lock);
    if (vector_id == 0) {
        ipc_msg_send(&ipc_dsp, IPC_CH_0, 0x11111111);
    }
    else if (vector_id == 1) {
        ipc_msg_send(&ipc_dsp, IPC_CH_1, 0x22222222);
    }
    else {
        while(1);
    }
    env_unlock_mutex(platform_lock);
}

/**
 * platform_time_delay
 *
 * @param num_msec Delay time in ms.
 *
 * This is not an accurate delay, it ensures at least num_msec passed when return.
 */
void platform_time_delay(uint32_t num_msec)
{
    uint32_t loop;

//    /* Recalculate the CPU frequency */
//    SystemCoreClockUpdate();
//
//    /* Calculate the CPU loops to delay, each loop has approx. 6 cycles */
//    loop = SystemCoreClock / 6U / 1000U * num_msec;
//
//    while (loop > 0U)
//    {
//        asm("nop");
//        loop--;
//    }
}

/**
 * platform_in_isr
 *
 * Return whether CPU is processing IRQ
 *
 * @return True for IRQ, false otherwise.
 *
 */
int32_t platform_in_isr(void)
{
    return xPortInIsrContext();
}

/**
 * platform_interrupt_enable
 *
 * Enable peripheral-related interrupt
 *
 * @param vector_id Virtual vector ID that needs to be converted to IRQ number
 *
 * @return vector_id Return value is never checked.
 *
 */
int32_t platform_interrupt_enable(uint32_t vector_id)
{
    RL_ASSERT(0 < disable_counter);

    xt_ints_on((1<<DSP_IPC_IRQn));

    disable_counter--;
    return ((int32_t)vector_id);
}

/**
 * platform_interrupt_disable
 *
 * Disable peripheral-related interrupt.
 *
 * @param vector_id Virtual vector ID that needs to be converted to IRQ number
 *
 * @return vector_id Return value is never checked.
 *
 */
int32_t platform_interrupt_disable(uint32_t vector_id)
{
    RL_ASSERT(0 <= disable_counter);

    xt_ints_off((1<<DSP_IPC_IRQn));

    disable_counter++;
    return ((int32_t)vector_id);
}

/**
 * platform_map_mem_region
 *
 * Dummy implementation
 *
 */
void platform_map_mem_region(uint32_t vrt_addr, uint32_t phy_addr, uint32_t size, uint32_t flags)
{
}

/**
 * platform_cache_all_flush_invalidate
 *
 * Dummy implementation
 *
 */
void platform_cache_all_flush_invalidate(void)
{
}

/**
 * platform_cache_disable
 *
 * Dummy implementation
 *
 */
void platform_cache_disable(void)
{
}

/**
 * platform_vatopa
 *
 * Dummy implementation
 *
 */
uint32_t platform_vatopa(void *addr)
{
    return ((uint32_t)(char *)addr);
}

/**
 * platform_patova
 *
 * Dummy implementation
 *
 */
void *platform_patova(uint32_t addr)
{
    return ((void *)(char *)addr);
}

static void ipc_dsp_rx(IPC_HandleTypeDef *hipc, uint8_t ch, uint32_t msg)
{
//    printf("ipc_dsp_rx: %d, 0x%08x\r\n", ch, msg);

    if (ch == IPC_CH_0) {
        env_isr(0);
    }
    else if (ch == IPC_CH_1) {
        env_isr(1);
    }
}

static void ipc_dsp_tx(IPC_HandleTypeDef *hipc, uint8_t ch)
{
//    printf("ipc_dsp_tx: %d\r\n", ch);
}

void ipc_dsp_irq(void *arg)
{
    ipc_IRQHandler(&ipc_dsp);
}

/**
 * platform_init
 *
 * platform/environment init
 */
int32_t platform_init(void)
{
    ipc_dsp.IPCx = IPC_DSP;
    ipc_dsp.RxEnableChannels = IPC_CH_0 | IPC_CH_1;
    ipc_dsp.TxEnableChannels = IPC_CH_0 | IPC_CH_1;
    ipc_dsp.RxCallback = ipc_dsp_rx;
    ipc_dsp.TxCallback = ipc_dsp_tx;
    ipc_init(&ipc_dsp);

    /* Create lock used in multi-instanced RPMsg */
    if (0 != env_create_mutex(&platform_lock, 1))
    {
        return -1;
    }

    /* Register interrupt handler for DSP_IPC on HiFi3z */
    xt_set_interrupt_handler(DSP_IPC_IRQn, ipc_dsp_irq, NULL);

    return 0;
}

/**
 * platform_deinit
 *
 * platform/environment deinit process
 */
int32_t platform_deinit(void)
{
    xt_set_interrupt_handler(DSP_IPC_IRQn, ((void *)0), NULL);

    /* Delete lock used in multi-instanced RPMsg */
    env_delete_mutex(platform_lock);
    platform_lock = ((void *)0);
    return 0;
}

/**
 * platform_reinit
 *
 * platform/environment reinit
 */
int32_t platform_reinit(void)
{
    ipc_init(&ipc_dsp);

    return 0;
}
