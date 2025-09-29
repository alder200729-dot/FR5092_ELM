/* Standard includes. */
#include <stdio.h>
#include <stdlib.h>

#include <xtensa/xtruntime.h>
#include <xtensa/hal.h>

/* FreeRTOS kernel includes. */
#include "FreeRTOS.h"
#include "task.h"

#include "fr509x.h"

#include "NatureDSP_Signal_math.h"

/* hardware handlers */
static UART_HandleTypeDef Uart0_handle;
DMA_HandleTypeDef dma_psram_handle;

void vApplicationMallocFailedHook( void );
void vApplicationStackOverflowHook( TaskHandle_t pxTask, char *pcTaskName );
void vApplicationTickHook( void );

void main_rpmsg_lite(void);
void coremark_main(int argc, char *argv[]);
void main_dsp(void);

void outbyte (int c)
{
//    uart_transmit(&Uart0_handle, (void *)&c, 1);
//    *(volatile int *)0x500F8888 = c;
    *(volatile uint32_t *)0x50018000 = c;
    while((*(volatile uint32_t *)0x5001807c & (1<<2)) == 0);
}

//int fputc(int ch, FILE *f)
//{
//    outbyte(ch);
//    return ch;
//}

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

    printf("=rpmsg prj=\r\n");
    main_rpmsg_lite();
//    codec_test();
//    main_dsp();
//    coremark_main(0, NULL);
//    main_webrtc();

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
