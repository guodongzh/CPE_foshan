/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       main.c
 *@author     wenjunf
 *@date       2024.07.08
 *@brief      可扩展测控主机-AM6442-应用核R1应用
 *@par        History
 *Date        Version   Author     Description
 *2026.07.09  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "main.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void nortos_main(void);
static void loop_forever(void);
extern void app_init(void);
extern void app_main(void);
extern void report_sfp_cfg_fault(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
static void loop_forever(void)
{
    volatile uint32_t loop = 1;
    while (loop)
        ;
}

static void nortos_main(void)
{
    app_init();  // 调用应用层初始化处理程序
    pcie_addr_init();
    spi_send_all_cfg(&app_port_cfg_table);
    report_sfp_cfg_fault();  // 光口/网口配置下发FPGA失败时上报告警
    HW_Interrupt_Init();
    app_main();  // 调用应用层循环处理程序
}

int main(void)
{
    int32_t status = SystemP_SUCCESS;
    /* init SOC specific modules */
    System_init();
    UART_Init();
    Drivers_open();
    status = Board_driversOpen();
    DebugP_assert(status == SystemP_SUCCESS);

    memset(ib_space, 0u, sizeof(ib_space));
    CacheP_wb(ib_space, sizeof(ib_space), CacheP_TYPE_ALLD);

    memset(can_rx_shm, 0u, sizeof(can_rx_shm));
    CacheP_wb(can_rx_shm, sizeof(can_rx_shm), CacheP_TYPE_ALLD);

    memset(can_reg_rx_shm, 0u, sizeof(can_reg_rx_shm));
    CacheP_wb(can_reg_rx_shm, sizeof(can_reg_rx_shm), CacheP_TYPE_ALLD);

    memset(r0_tx_r1_canque, 0u, sizeof(r0_tx_r1_canque));
    CacheP_wb(r0_tx_r1_canque, sizeof(r0_tx_r1_canque), CacheP_TYPE_ALLD);

    memset(r2_tx_r1_canque, 0u, sizeof(r2_tx_r1_canque));
    CacheP_wb(r2_tx_r1_canque, sizeof(r2_tx_r1_canque), CacheP_TYPE_ALLD);

    memset(r3_tx_r1_canque, 0u, sizeof(r3_tx_r1_canque));
    CacheP_wb(r3_tx_r1_canque, sizeof(r3_tx_r1_canque), CacheP_TYPE_ALLD);
    fpga_monitor_info_init();
    nortos_main();
}
