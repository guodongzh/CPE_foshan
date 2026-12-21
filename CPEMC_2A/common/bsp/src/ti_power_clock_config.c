/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       ti_power_clock_config.c
 *@author     wenjunf
 *@date       2025.08.19
 *@brief      外设接口时钟初始化
 *@par        History
 *Date        Version   Author     Description
 *2025.08.19  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include <kernel/dpl/DebugP.h>
#include <drivers/soc.h>

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
#define SOC_MODULES_END (0xFFFFFFFFu)

typedef struct
{

    uint32_t moduleId;
    uint32_t clkId;
    uint32_t clkRate;

} SOC_ModuleClockFrequency;

uint32_t gSocModules[] = {
#ifdef CORE_R5F0
    TISCI_DEV_SERDES_10G0,
    TISCI_DEV_PCIE0,
    TISCI_DEV_I2C0,
    TISCI_DEV_I2C1,
    TISCI_DEV_FSS0,
    TISCI_DEV_FSS0_FSAS_0,
    TISCI_DEV_FSS0_OSPI_0,

    TISCI_DEV_EMIF_DATA_0_VD,
    TISCI_DEV_DDR16SS0,
    TISCI_DEV_ADC0_ADC_CLK,
#endif
#ifdef CORE_R5F1
    TISCI_DEV_MCU_MCSPI1,
#endif
    SOC_MODULES_END,
};

SOC_ModuleClockFrequency gSocModulesClockFrequency[] = {
#ifdef CORE_R5F0
    {TISCI_DEV_FSS0_OSPI_0, TISCI_DEV_FSS0_OSPI_0_OSPI_RCLK_CLK, 133333333},
#endif
    {SOC_MODULES_END, SOC_MODULES_END, SOC_MODULES_END},
};

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
void Module_clockEnable(void)
{
    int32_t  status;
    uint32_t i = 0;

    while (gSocModules[i] != SOC_MODULES_END)
    {
        status = SOC_moduleClockEnable(gSocModules[i], 1);
        DebugP_assertNoLog(status == SystemP_SUCCESS);
        i++;
    }
}

void Module_clockDisable(void)
{
    int32_t  status;
    uint32_t i = 0;

    while (gSocModules[i] != SOC_MODULES_END)
    {
        status = SOC_moduleClockEnable(gSocModules[i], 0);
        DebugP_assertNoLog(status == SystemP_SUCCESS);
        i++;
    }
}

void Module_clockSetFrequency(void)
{
    int32_t  status;
    uint32_t i = 0;

    while (gSocModulesClockFrequency[i].moduleId != SOC_MODULES_END)
    {
        status = SOC_moduleSetClockFrequency(gSocModulesClockFrequency[i].moduleId,
                                             gSocModulesClockFrequency[i].clkId,
                                             gSocModulesClockFrequency[i].clkRate);
        DebugP_assertNoLog(status == SystemP_SUCCESS);
        i++;
    }
}

void PowerClock_init(void)
{
    Module_clockEnable();
    Module_clockSetFrequency();
}

void PowerClock_deinit(void)
{
    Module_clockDisable();
}