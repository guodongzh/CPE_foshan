/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pscode_func_run.c
 *@author     wenjunf
 *@date       2026.07.12
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.07.12  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "pscode_func_run.h"
#include "pscode_main.h"
#include "spi_fpga.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
extern spi_init_param_t spi_init_param_private;
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
void               handleSmartPlcOperations_1(void);
void               handleSmartPlcOperations_2(void);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
// TODO PSCODE可视化应用逻辑
void pscode_hard_int_function(void)
{
#ifdef CORE_R5F1
    ft3_build_tx_car(&g_train_tx[2], spi_init_param_private.tx_fast2_irq_num, &g_pcie_cmd_ptr); // 子板FT3下行组帧
#endif
#ifdef CORE_R5F3
    // 后续改为G1.cfg配置文件来配置接口与核心的绑定，这里先默认千兆接口运行在R5F3核心，测试时先放在R5F1
    // R5F1的GETH/SW接收由统一入口解析；GETH发送侧只绑定列车，具体发送由PSCODE算法块完成。
    platform_comm_geth_bind_tx_train(&g_train_tx[1], spi_init_param_private.tx_fast1_irq_num); // GETH发送列车绑定
#endif
#ifdef CORE_R5F2
    /* 百兆冗余通信专供R5F2可视化算法块，使用未被其他接口占用的快速3号下行列车。 */
    platform_comm_feth_bind_tx_train(&g_train_tx[3], spi_init_param_private.tx_fast3_irq_num);
#endif

    handleSmartPlcOperations_1();  // 可视化算法硬中断阶段

#ifdef CORE_R5F1
    ft3_calc_checksum(&g_pcie_cmd_ptr);
    train_tx_update_header(&g_train_tx[0]); // 刷新方波接口发送索引车
    train_tx_update_header(&g_train_tx[2]); // 刷新FT3接口发送索引车
#endif
#ifdef CORE_R5F3
    train_tx_update_header(&g_train_tx[1]); // 刷新千兆接口发送索引车
#endif
#ifdef CORE_R5F2
    train_tx_update_header(&g_train_tx[3]); // 刷新PSCODE百兆冗余通信发送索引车
#endif
}

void pscode_1ms_int_function(void)
{
    handleSmartPlcOperations_2();
}

void handleSmartPlcOperations_1(void)
{
    fb_UpdateSysTick();

    if (wPscSysFlags_l & PSCSTAT_RUNNING)
    {
        PscSetVariable();
        uint32_t time2 = TimerP_getCount(gClockCtrl.timerBaseAddr);
        // 可视化算法块硬中断执行序列
        Application_I1_FI();
        PscForce();
        Application_I1_N();
        PscForce();
        Application_I1_FE();
        uint32_t time3 = TimerP_getCount(gClockCtrl.timerBaseAddr);
        if (time2 < time3)
        {
            ISR_TimeValues[1] = GetUsecTime(time3 - time2);
        }
        PscGetWaveData();
    }
}

void handleSmartPlcOperations_2(void)
{
    if (wPscSysFlags_l & PSCSTAT_RUNNING)
    {
        PscSetVariable();
        Application_I2_FI();
        PscForce();
        Application_I2_N();
        PscForce();
        Application_I2_FE();
    }
}
