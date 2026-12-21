
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "must_all_include.h"

#ifndef WINNT
void run_led_toggle(void)
{
    static uint32_t led_state = 0;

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
}

// 置FPGA复位状态
void Set_Fpga_F_CFG_PROG_B_Low_Reset(void)
{
    // F_CFG_PROG_B_A =0  F_CFG_PROG_B_B =1
    GPIO_pinWriteLow((uint32_t)AddrTranslateP_getLocalAddr(F_CFG_PROG_B_A_BASE_ADDR), F_CFG_PROG_B_A_PIN);
    GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(F_CFG_PROG_B_B_BASE_ADDR), F_CFG_PROG_B_B_PIN);
}

// 清除FPGA复位状态
void Clear_Fpga_F_CFG_PROG_B_High_Reset(void)
{
    // F_CFG_PROG_B_A =1  F_CFG_PROG_B_B =0
    GPIO_pinWriteHigh((uint32_t)AddrTranslateP_getLocalAddr(F_CFG_PROG_B_A_BASE_ADDR), F_CFG_PROG_B_A_PIN);
    GPIO_pinWriteLow((uint32_t)AddrTranslateP_getLocalAddr(F_CFG_PROG_B_B_BASE_ADDR), F_CFG_PROG_B_B_PIN);
}

// Core 800MHz
// 按11个指令为1us来计时
void delay_us(uint32_t xus)
{

    volatile uint32_t cycles;
    volatile uint32_t loop_i;

    cycles = SYSTEM_CORE_CLOCK / 1000000 * xus;  // Add few cycles penalty

    cycles = cycles / 15;
    for (loop_i = 0; loop_i < cycles; loop_i++)
    {

        __asm volatile("nop");
    }
}

void delay_ms(uint32_t xms)
{
    uint32_t loop_i;

    for (loop_i = 0; loop_i < 1000; loop_i++)
    {
        delay_us(1000);
    }
}

#endif