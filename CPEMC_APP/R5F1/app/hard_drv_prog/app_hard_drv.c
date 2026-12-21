#include "../app_common_prog/must_all_include.h"


#ifndef WINNT

void run_led_toggle(void)
{
    static uint32_t led_state = 0;

#ifdef CPU_PLATFORM_TI6442
    if (led_state == 0)
    {
        GPIO_pinWriteLow((uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR), SELF_CORE_LED_PIN);
        led_state = 1;
    }
    else
    {
        GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(SELF_CORE_LED_BASE_ADDR), SELF_CORE_LED_PIN);
        led_state = 0;
    }
#endif

#ifdef CPU_PLATFORM_TI829
#if defined(BUILD_MCU2_0)
    pca9555_ctrl_led(PIN_NUM_0, led_state);
#elif defined(BUILD_MCU2_1)
    pca9555_ctrl_led(PIN_NUM_2, led_state);
#endif
    if (led_state == 0)
    {
        led_state = 1;
    }
    else
    {
        led_state = 0;
    }
#endif
}

uint32 Get_cpu_PmuReadCntr(void)
{
#ifdef CPU_PLATFORM_TI6442
    return CSL_armR5PmuReadCntr(CSL_ARM_R5_PMU_CYCLE_COUNTER_NUM);  // PMU时钟为800MHz
#endif

#ifdef CPU_PLATFORM_TI829
    return CSL_armR5PmuReadCntr(CSL_ARM_R5_PMU_CYCLE_COUNTER_NUM);
#endif
	return 0;
}
#endif