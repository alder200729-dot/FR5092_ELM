
/*********************
 *      INCLUDES
 *********************/
#include "driver_gpio.h"
#include "fr30xx.h"

#include "device_pmu_io.h"
#include "device_button.h"
/*********************
 *      DEFINES
 *********************/



#define BUTTON_DEBUG(fmt,arg...)   printf("[BUTTON]"fmt,##arg)


/**********************
 *      TYPEDEFS
 **********************/




/**********************
 *  STATIC PROTOTYPES
 **********************/


/**********************
 *  STATIC VARIABLES
 **********************/



/**********************
 *  VARIABLES
 **********************/
 
/**********************
 *      MACROS
 **********************/



/**********************
 *   EXTERN FUNCTIONS
 **********************/



/**********************
 *   FUNCTIONS
 **********************/

void device_pmu_io_init(void)
{
    pmu_gpio_int_init(BUTTON_PIN_NUM, PMU_GPIO_PULL_UP, 1);
    pmu_gpio_int_init(SOS_KEY_PIN_NUM, PMU_GPIO_PULL_UP, 1);
#ifndef LED_CONTROL
    pmu_gpio_int_init(KEY1_PIN_NUM, PMU_GPIO_PULL_UP, 1);
#endif
#if LED_CONTROL
    pmu_set_pin_dir(PMU_PIN_4, PMU_GPIO_MODE_OUTPUT);
    pmu_set_pin_dir(PMU_PIN_5, PMU_GPIO_MODE_OUTPUT);
#endif
    pmu_gpio_int_init(ENCONDED_A_PIN_NUM, PMU_GPIO_PULL_UP, 1);
    pmu_gpio_int_init(ENCONDED_B_PIN_NUM, PMU_GPIO_PULL_UP, 1);

    pmu_enable_isr(PMU_GPIO_PMU_INT_MSK_BIT);
    NVIC_SetPriority(PMU_IRQn, 4);
    NVIC_EnableIRQ(PMU_IRQn);

}
