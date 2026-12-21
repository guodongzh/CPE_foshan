/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       main.c
 *@author     wenjunf
 *@date       2024.07.08
 *@brief      可扩展测控主机-AM6442-管理核R0应用
 *@par        History
 *Date        Version   Author     Description
 *2026.07.09  1.0       wenjunf    初始版本
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "main.h"
#include "pru_retention_test.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void nortos_main(void);
static void loop_forever(void);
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
    pcie_rc_init_main();
    pcie_addr_init();
    HW_Interrupt_Init();
    app_main();  // 调用应用层循环处理程序
}

int main(void)
{
    int32_t status = SystemP_SUCCESS;
    // 初始化看门狗监视模块数据区清零
    wdg_monitor_module_init();
    /* init SOC specific modules */
    System_init();
    UART_Init();  // uart1 init
    Drivers_open();
    /* 尽早开启故障留存区，缩短Core0~Core3启动早期尚不能保存异常的时间窗口。 */
    FaultRetention_init();
    status = Board_driversOpen();  // flash and eeprom init
    DebugP_assert(status == SystemP_SUCCESS);

    memset(enet_rx_shm_que, 0u, sizeof(enet_rx_shm_que));
    CacheP_wb(enet_rx_shm_que, sizeof(enet_rx_shm_que), CacheP_TYPE_ALLD);

    memset(&g_shm_irigb_info, 0u, sizeof(g_shm_irigb_info));
    CacheP_wb(&g_shm_irigb_info, sizeof(g_shm_irigb_info), CacheP_TYPE_ALLD);

    memset(&ipc_shm_info, 0u, sizeof(ipc_shm_info));
    CacheP_wb(&ipc_shm_info, sizeof(ipc_shm_info), CacheP_TYPE_ALLD);

    memset(&udp_recv_que, 0, sizeof(udp_recv_que));
    
    fpga_monitor_info_init();
    nortos_main();
}