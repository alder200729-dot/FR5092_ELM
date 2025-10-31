
#include <stdio.h>
#include <stdint.h>

#include "fr30xx.h"
#include "host.h"
#include "fr_digital_io_button.h"
#include "button_digital_io_app.h"

#include "app_config.h"

#define GPIO_ALL_HIGH           0xffffffff

#if BLE_AGREEMENT
static uint32_t gpio_level_high[GPIO_PORTABCD_NUM] = {0xffffffff,0xffffffff};
static uint32_t button_gpio_sel[GPIO_PORTABCD_NUM] = {0x00000000,0x00000000};


__RAM_CODE void hw_gpio_exti_init(void)
{
    GPIO_InitTypeDef gpio_config;

    __SYSTEM_GPIOB_CLK_ENABLE();

    gpio_config.Pin = GPIO_PIN_14;
    gpio_config.Mode = (gpio_level_high[GPIO_PORTAB] & GPIO_PIN_14) ? GPIO_MODE_EXTI_IT_LOW_LEVEL : GPIO_MODE_EXTI_IT_HIGH_LEVEL;
    gpio_config.Pull = GPIO_PULLUP;
    gpio_config.Alternate = GPIO_FUNCTION_0;
    gpio_init(GPIOB, &gpio_config);

    gpio_config.Pin = GPIO_PIN_15;
    gpio_config.Mode = (gpio_level_high[GPIO_PORTAB] & GPIO_PIN_15) ? GPIO_MODE_EXTI_IT_LOW_LEVEL : GPIO_MODE_EXTI_IT_HIGH_LEVEL;
    gpio_config.Pull = GPIO_PULLUP;
    gpio_config.Alternate = GPIO_FUNCTION_0;
    gpio_init(GPIOB, &gpio_config);

    exti_set_Filter(GPIOB, EXTI_LINE_14 | EXTI_LINE_15, 12, 2000);

    exti_interrupt_enable(GPIOB, EXTI_LINE_14 | EXTI_LINE_15);
    NVIC_EnableIRQ(GPIOB_IRQn);
}

__RAM_CODE void gpiob_irq(void)
{
    if (exti_get_LineStatus(GPIOB, EXTI_LINE_14)) {
        gpio_level_high[GPIO_PORTAB] = (gpio_level_high[GPIO_PORTAB] & (GPIO_PIN_14 << 16)) ^ GPIO_ALL_HIGH;

        if (gpio_level_high[GPIO_PORTAB] & (GPIO_PIN_14 << 16)) {
            GPIOB->EXTI_TYPE = (GPIOB->EXTI_TYPE & ~(0x3 << (14 * 2))) | ((GPIO_MODE_EXTI_IT_LOW_LEVEL & 0x3) << (14 * 2));
            fputc('H', NULL);
        }
        else {
            GPIOB->EXTI_TYPE = (GPIOB->EXTI_TYPE & ~(0x3 << (14 * 2))) | ((GPIO_MODE_EXTI_IT_HIGH_LEVEL & 0x3) << (14 * 2));
            fputc('L', NULL);
        }

        exti_clear_LineStatus(GPIOB, EXTI_LINE_14);
    }
    else if (exti_get_LineStatus(GPIOB, EXTI_LINE_15)) {
        gpio_level_high[GPIO_PORTAB] = (gpio_level_high[GPIO_PORTAB] & (GPIO_PIN_15 << 16)) ^ GPIO_ALL_HIGH;

        if (gpio_level_high[GPIO_PORTAB] & (GPIO_PIN_15 << 16)) {
            GPIOB->EXTI_TYPE = (GPIOB->EXTI_TYPE & ~(0x3 << (15 * 2))) | ((GPIO_MODE_EXTI_IT_LOW_LEVEL & 0x3) << (15 * 2));
            fputc('H', NULL);
        }
        else {
            GPIOB->EXTI_TYPE = (GPIOB->EXTI_TYPE & ~(0x3 << (15 * 2))) | ((GPIO_MODE_EXTI_IT_HIGH_LEVEL & 0x3) << (15 * 2));
            fputc('L', NULL);
        }

        exti_clear_LineStatus(GPIOB, EXTI_LINE_15);
    }
    button_toggle_detected(GPIO_PORTAB,gpio_level_high[GPIO_PORTAB]);
}

__RAM_CODE bool user_deep_sleep_check(void)
{
    if ((GPIOB->GPIO_IN_DATA & GPIO_PIN_14) != ((gpio_level_high[GPIO_PORTAB]>>16) & GPIO_PIN_14)) {
      return false;
    }
    if ((GPIOB->GPIO_IN_DATA & GPIO_PIN_15) != ((gpio_level_high[GPIO_PORTAB]>>16) & GPIO_PIN_15)) {
      return false;
    }
    return host_before_sleep_check();
}

#if 0
__RAM_CODE void user_entry_before_sleep(void)
{
    while(!(Uart3_handle.UARTx->USR.TFE));
    system_delay_us(100);

    #if defined(CHIP_SEL_FR3068E)
    ool_write16(PMU_REG_PIN_PULL_EN, 0x3fff);
    #else
    ool_write16(PMU_REG_PIN_PULL_EN, 0x3ffd);
    #endif
    ool_write16(PMU_REG_PIN_PULL_SEL, 0x3fff);

    // set wakeup gpio
    SYSTEM->PortA_InputCutoffDisable |= 0x00000020;

    gpio_status_latch_enable();
}
#endif

__RAM_CODE bool user_entry_before_sleep_check(void)
{
    bool ret = true;
    
    if ((GPIOB->GPIO_IN_DATA & GPIO_PIN_14) != ((gpio_level_high[GPIO_PORTAB]>>16) & GPIO_PIN_14)) {
        ret = false;
    }
    if ((GPIOB->GPIO_IN_DATA & GPIO_PIN_15) != ((gpio_level_high[GPIO_PORTAB]>>16) & GPIO_PIN_15)) {
        ret = false;
    }

    return ret;
}

void button_digital_io_init(void)
{
    uint32_t enable_button[2] = {0xc0000000,0x00000000};
    hw_gpio_exti_init();
    button_init(enable_button);
    pmu_enable_isr(PMU_GPIO_GROUPH_INT_MSK_BIT|PMU_GPIO_GROUPL_INT_MSK_BIT);
    NVIC_SetPriority(PMU_IRQn, 4);
    NVIC_EnableIRQ(PMU_IRQn);
}

#endif

