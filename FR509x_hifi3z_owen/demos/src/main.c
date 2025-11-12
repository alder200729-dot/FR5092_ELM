/* Standard includes. */
#include <stdio.h>
#include <stdlib.h>

#include <xtensa/xtruntime.h>
#include <xtensa/hal.h>

/* FreeRTOS kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

#include "heap.h"

#include "fr509x.h"

#include "NatureDSP_Signal_math.h"

#undef configTOTAL_HEAP_SIZE
#ifdef FR509C
#define configTOTAL_HEAP_SIZE   (56*1024-256)
#else
#define configTOTAL_HEAP_SIZE   (100*1024+1024*128)
#endif

static bool is_mem_poll_inited = false;
static uint32_t ucHeap[ (configTOTAL_HEAP_SIZE >> 2)];

/* hardware handlers */
static UART_HandleTypeDef Uart0_handle;
DMA_HandleTypeDef dma_psram_handle;

void vApplicationMallocFailedHook( void );
void vApplicationStackOverflowHook( TaskHandle_t pxTask, char *pcTaskName );
void vApplicationTickHook( void );

void main_rpmsg_lite(void);
void coremark_main(int argc, char *argv[]);
void main_dsp(void);

void main_tensorflow(void);

int main_ns(void);

#ifndef SIMULATION
void outbyte (int c)
{
//    uart_transmit(&Uart0_handle, (void *)&c, 1);
//    *(volatile int *)0x500F8888 = c;
    *(volatile uint32_t *)0x50018000 = c;
    while((*(volatile uint32_t *)0x5001807c & (1<<2)) == 0);
}

int fputc(int ch, FILE *f)
{
    outbyte(ch);
    return ch;
}
#endif

unsigned xtbsp_clock_freq_hz(void)
{
    return 192000000;
}

void co_delay_us(uint32_t count)
{
    uint32_t begin_count,tmp_count = 0;
    uint32_t clk = xtbsp_clock_freq_hz();
    uint32_t delay_us = count*(clk/1000000);

    begin_count = xthal_get_ccount();
    while(tmp_count < delay_us)
    {
    	tmp_count = (uint32_t)(xthal_get_ccount()-begin_count);
    }
}


__RAM_CODE int main( void )
{
    xthal_set_icacheattr(0x22224222);
    xthal_set_dcacheattr(0x22224222);
    xthal_set_cache_prefetch(XTHAL_PREFETCH_DISABLE);
    co_printf("main111");
    main_rpmsg_lite();
//    codec_test();
//    main_dsp();
//    coremark_main(0, NULL);
//    main_webrtc();
//    main_tensorflow();
//    main_ns();

    return 0;
}
/*-----------------------------------------------------------*/

void vApplicationMallocFailedHook( void )
{
	/* vApplicationMallocFailedHook() will only be called if
	 * configUSE_MALLOC_FAILED_HOOK is set to 1 in FreeRTOSConfig.h. It is a hook
	 * function that will get called if a call to pvPortMalloc() fails.
	 * pvPortMalloc() is called internally by the kernel whenever a task, queue,
	 * timer or semaphore is created.  It is also called by various parts of the
	 * demo application.  If heap_1.c, heap_2.c or heap_4.c is being used, then
	 * the size of the	heap available to pvPortMalloc() is defined by
	 * configTOTAL_HEAP_SIZE in FreeRTOSConfig.h, and the xPortGetFreeHeapSize()
	 * API function can be used to query the size of free heap space that remains
	 * (although it does not provide information on how the remaining heap might be
	 * fragmented). See http://www.freertos.org/a00111.html for more information.
	 */
	vAssertCalled( __LINE__, __FILE__ );
}
/*-----------------------------------------------------------*/

void vApplicationStackOverflowHook( TaskHandle_t pxTask, char *pcTaskName )
{
	( void ) pcTaskName;
	( void ) pxTask;

	/* Run time stack overflow checking is performed if
	 * configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.  This hook
	 * function is called if a stack overflow is detected. */
	vAssertCalled( __LINE__, __FILE__ );
}
/*-----------------------------------------------------------*/

__WEAK void vApplicationTickHook( void )
{
}
/*-----------------------------------------------------------*/

void vAssertCalled( unsigned long ulLine, const char * const pcFileName )
{
static BaseType_t xPrinted = pdFALSE;
volatile uint32_t ulSetToNonZeroInDebuggerToContinue = 0;

	/* Called if an assertion passed to configASSERT() fails.  See
	 * http://www.freertos.org/a00110.html#configASSERT for more information. */

	/* Parameters are not used. */
	( void ) ulLine;
	( void ) pcFileName;

	taskENTER_CRITICAL();
	{
		/* You can step out of this function to debug the assertion by using
		 * the debugger to set ulSetToNonZeroInDebuggerToContinue to a non-zero
		 * value. */
		while( ulSetToNonZeroInDebuggerToContinue == 0 )
		{
			__asm volatile( "NOP" );
			__asm volatile( "NOP" );
		}
	}
	taskEXIT_CRITICAL();
}
/*-----------------------------------------------------------*/

void vPortSuppressTicksAndSleep( TickType_t xExpectedIdleTime )
{
   XT_WAITI(0);
}

void *malloc(size_t size)
{
    return pvPortMalloc(size);
}

void free(void *ptr)
{
    vPortFree(ptr);
}

void * pvPortMalloc( size_t xWantedSize )
{
    void *ptr;

    if (is_mem_poll_inited == false) {
        is_mem_poll_inited = true;
        heap_mem_init(HEAP_TYPE_DRAM_BLOCK, (void *)ucHeap, configTOTAL_HEAP_SIZE);
    }

    ptr = heap_mem_alloc(HEAP_TYPE_DRAM_BLOCK, xWantedSize);
    if (ptr == NULL) {
        ptr = heap_mem_alloc(HEAP_TYPE_SRAM_BLOCK, xWantedSize);
    }

    if (ptr == NULL) {
        while(1);
    }

    return ptr;
}

void vPortFree( void * pv )
{
    heap_mem_free(pv);
}

#include "mobvoi_shiding_pipeline.h"
#define FRAME_SIZE          160
static int16_t *ns_in[2];
static int16_t *ns_out;
static int16_t libm_switch_flag;
unsigned int mem_needed;
void *mob_memory;
void *ns_init(uint32_t sample_rate, uint8_t ns_level, uint32_t *samples_per_frame,uint8_t *libm_state)
{
    co_printf("ns_init");
    mem_needed = mobvoi_dsp_get_memory_needed();
    mob_memory = pvPortMalloc(mem_needed);
    mobvoi_set_memory_base(mob_memory, mem_needed);
    float frame_dur = 16.0;

    for (size_t i = 0; i < 5; i++)
    {
        co_printf("libm_state: %d ", libm_state[i]);
    }

    libm_switch_flag = libm_state[0];
    
    co_printf("BEFORE AVAILABLE MEM: %d.\r\n", heap_get_mem_available(HEAP_TYPE_DRAM_BLOCK));

    co_printf("BEFORE AVAILABLE MEM: %d.\r\n", heap_get_mem_available(HEAP_TYPE_DRAM_BLOCK));
    void *handle = mobvoi_shiding_init(sample_rate, FRAME_SIZE/frame_dur,1,2,2);//1 2 2
    co_printf("AFTER AVAILABLE MEM: %d.\r\n", heap_get_mem_available(HEAP_TYPE_DRAM_BLOCK));
    *samples_per_frame = FRAME_SIZE;
    ns_in[0] = pvPortMalloc(FRAME_SIZE*sizeof(int16_t));
    ns_in[1] = pvPortMalloc(FRAME_SIZE*sizeof(int16_t));
    ns_out = pvPortMalloc(FRAME_SIZE*sizeof(int16_t)*2);
    return handle;
}

void ns_destroy(void *handle)
{
    vPortFree(ns_in[0]);
    vPortFree(ns_in[1]);
    vPortFree(ns_out);
    mobvoi_shiding_cleanup(handle);
    vPortFree(mob_memory);
}

void mix_channels(const int16_t *micL, const int16_t *micR, int16_t *out, size_t bytes) 
{
    if (bytes % 2 != 0) return;
    
    
    // Process in a loop based on the sample size
    for (size_t i = 0; i < bytes; i++) 
    {
        // Mixing: Convert to 32-bit to prevent overflow and calculate the average value
        int32_t mixed = (int32_t)micL[i] + (int32_t)micR[i];
        mixed /= 2;  // Equivalent to (sampleL + sampleR) / 2
        
        // Convert the result back to 16 bits and write it into the output buffer
        out[i] = (int16_t)(mixed);
    }
}

void ns_execute(void *handle, const int16_t *in, int16_t **out)
{
    for (int i=0; i<FRAME_SIZE; i++) {
        ns_in[0][i] = in[2*i];
        ns_in[1][i] = in[2*i+1];
    }

    if(libm_switch_flag)
    {
        mobvoi_shiding_process(handle, ns_in, ns_out);
    }
    else
    {
        mix_channels(ns_in[0],ns_in[1],ns_out,FRAME_SIZE);
    }

    if (*out) {
        int16_t *tmp = *out;
        for (int i=0; i<FRAME_SIZE; i++) {
            *tmp++ = ns_out[i];
            *tmp++ = ns_out[i];
        }
    }
    else {
        for (int i=(FRAME_SIZE-1); i>0; i--) {
            ns_out[2*i] = ns_out[i];
            ns_out[2*i+1] = ns_out[i];
        }
        *out = ns_out;
    }
}
