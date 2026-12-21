/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ti_pinmux_config.c
 *@author     wenjunf
 *@date       2025.08.19
 *@brief      外设接口GPIO初始化
 *@par        History
 *Date        Version   Author     Description
 *2025.08.19  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include <drivers/pinmux.h>
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
static Pinmux_PerCfg_t gPinMuxMainDomainCfg[] = {
#ifdef CORE_R5F0
    /* I2C0 pin config */
    /* I2C0_SCL -> I2C0_SCL (A18) */
    {PIN_I2C0_SCL, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* I2C0_SDA -> I2C0_SDA (B18) */
    {PIN_I2C0_SDA, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* I2C1 pin config */
    /* I2C1_SCL -> I2C1_SCL (C18) */
    {PIN_I2C1_SCL, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* I2C1_SDA -> I2C1_SDA (B19) */
    {PIN_I2C1_SDA, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* OSPI0 pin config */
    /* OSPI0_CLK -> OSPI0_CLK (N20) */
    {PIN_OSPI0_CLK, (PIN_MODE(0) | PIN_PULL_DISABLE)},
    /* OSPI0_CSn0 -> OSPI0_CSn0 (L19) */
    {PIN_OSPI0_CSN0, (PIN_MODE(0) | PIN_PULL_DISABLE)},
    /* OSPI0_CSn1 -> OSPI0_CSn1 (L18) */
    {PIN_OSPI0_CSN1, (PIN_MODE(0) | PIN_PULL_DISABLE)},
    /* OSPI0_CSn2 -> OSPI0_CSn2 (K17) */
    {PIN_OSPI0_CSN2, (PIN_MODE(0) | PIN_PULL_DISABLE)},
    /* OSPI0_D0 -> OSPI0_D0 (M19) */
    {PIN_OSPI0_D0, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* OSPI0_D1 -> OSPI0_D1 (M18) */
    {PIN_OSPI0_D1, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* OSPI0_D2 -> OSPI0_D2 (M20) */
    {PIN_OSPI0_D2, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* OSPI0_D3 -> OSPI0_D3 (M21) */
    {PIN_OSPI0_D3, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* ADC0 pin config */
    /* ADC0_AIN0 -> ADC0_AIN0 (G20) */
    {PIN_ADC0_AIN0, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN1 -> ADC0_AIN1 (F20) */
    {PIN_ADC0_AIN1, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN2 -> ADC0_AIN2 (E21) */
    {PIN_ADC0_AIN2, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN3 -> ADC0_AIN3 (D20) */
    {PIN_ADC0_AIN3, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN4 -> ADC0_AIN4 (G21) */
    {PIN_ADC0_AIN4, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN5 -> ADC0_AIN5 (F21) */
    {PIN_ADC0_AIN5, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN6 -> ADC0_AIN6 (F19) */
    {PIN_ADC0_AIN6, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* ADC0_AIN7 -> ADC0_AIN7 (E20) */
    {PIN_ADC0_AIN7, (PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* F_CFG_PROG_B_B */
    /* GPIO0_85 -> PRG1_MDIO0_MDIO (AA6) */
    {PIN_PRG1_MDIO0_MDIO, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* F_CFG_PROG_B_A */
    /* GPIO1_10 -> PRG0_PRU0_GPO10 (AA5) */
    {PIN_PRG0_PRU0_GPO10, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* M_FPGA_FLASH_SEL_A */
    /* GPIO0_49 -> PRG1_PRU0_GPO4 (Y8) */
    {PIN_PRG1_PRU0_GPO4, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* M_FPGA_FLASH_SEL_B */
    /* GPIO0_51 -> PRG1_PRU0_GPO6 (AA7) */
    {PIN_PRG1_PRU0_GPO6, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* AT24C256_WP */
    /* GPIO1_42 -> SPI0_CS0 (D12) */
    {PIN_SPI0_CS0, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* PWR_FAILA and PWR_ALMA */
    /* GPIO1_46 -> SPI0_D1 (A14) */
    {PIN_SPI0_D1, ( PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )},
    /* GPIO1_47 -> SPI1_CS0 (B14) */
    {PIN_SPI1_CS0, ( PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )},
    /* GPIO0_54 -> PRG1_PRU0_GPO9 (U15) */
    {PIN_PRG1_PRU0_GPO9, ( PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )},
    /* GPIO0_55 -> PRG1_PRU0_GPO10 (U14) */
    {PIN_PRG1_PRU0_GPO10, ( PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )},

    

    /* M_GPIO_LED0 */
    /* GPIO1_12 -> PRG0_PRU0_GPO12 (AA3) */
    {PIN_PRG0_PRU0_GPO12, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},

    /* M_GPIO_LED4 */
    /* GPIO1_11 -> PRG0_PRU0_GPO11 (Y3) */
    {PIN_PRG0_PRU0_GPO11, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
#endif
#if CORE_R5F1
    /* M_GPIO_LED1 */
    /* GPIO1_0 -> PRG0_PRU0_GPO0 (Y1) */
    {PIN_PRG0_PRU0_GPO0, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    // 电源告警(在位/5V掉电)
    /* GPIO1_50 -> SPI1_D0 (B15) */
    {PIN_SPI1_D0, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* GPIO1_51 -> SPI1_D1 (A15) */
    {PIN_SPI1_D1, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* GPIO0_52 -> PRG1_PRU0_GPO7 (U13) */
    {PIN_PRG1_PRU0_GPO7, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
    /* GPIO0_53 -> PRG1_PRU0_GPO8 (W13) */
    {PIN_PRG1_PRU0_GPO8, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
#endif
#ifdef CORE_R5F2
    /* M_GPIO_LED2 */
    /* GPIO1_19 -> PRG0_PRU0_GPO19 (W1) */
    {PIN_PRG0_PRU0_GPO19, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
#endif
#ifdef CORE_R5F3
    // M_GPIO_LED3
    /* GPIO1_4 -> PRG0_PRU0_GPO4 (AA2) */
    {PIN_PRG0_PRU0_GPO4, (PIN_MODE(7) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE)},
#endif
    {PINMUX_END, PINMUX_END},
};

static Pinmux_PerCfg_t gPinMuxMcuDomainCfg[] = {
#if CORE_R5F1
    /* MCU_SPI1 pin config */
    /* MCU_SPI1_CLK -> MCU_SPI1_CLK (D7) */
    {
        PIN_MCU_SPI1_CLK,
        ( PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )
    },
    /* MCU_SPI1 pin config */
    /* MCU_SPI1_D0 -> MCU_SPI1_D0 (C7) */
    {
        PIN_MCU_SPI1_D0,
        ( PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )
    },
    /* MCU_SPI1 pin config */
    /* MCU_SPI1_D1 -> MCU_SPI1_D1 (C8) */
    {
        PIN_MCU_SPI1_D1,
        ( PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )
    },

    /* MCU_SPI1_CS0 pin config */
    /* MCU_SPI1_CS0 -> MCU_SPI1_CS0 (A7) */
    {
        PIN_MCU_SPI1_CS0,
        ( PIN_MODE(0) | PIN_INPUT_ENABLE | PIN_PULL_DISABLE )
    },
#endif
    {PINMUX_END, PINMUX_END},
};
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/*
 * Pinmux
 */
void Pinmux_init(void)
{
    Pinmux_config(gPinMuxMainDomainCfg, PINMUX_DOMAIN_ID_MAIN);
    Pinmux_config(gPinMuxMcuDomainCfg, PINMUX_DOMAIN_ID_MCU);
}