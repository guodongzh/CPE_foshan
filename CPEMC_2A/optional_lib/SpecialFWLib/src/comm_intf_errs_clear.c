/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       comm_intf_errs_clear.c
 *@author     wenjunf
 *@date       2026.01.15
 *@brief      通信接口错误清除
 *@par        History
 *Date        Version   Author     Description
 *2026.01.15  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "comm_intf_errs_clear.h"


/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/********算法库调用接口*********/
void clear_comm_intf_errs(comm_intf_errs_clr_t *clr_cfg)
{
    if (clr_cfg->ad_cler_en)
    {
        memset(&g_pcie_fbk_ptr.ad_diag_info, 0, sizeof(g_pcie_fbk_ptr.ad_diag_info));
    }
    if (clr_cfg->ft3_clr_en)
    {
        memset(&g_pcie_fbk_ptr.ft3_diag_info, 0, sizeof(g_pcie_fbk_ptr.ft3_diag_info));
    }
    if (clr_cfg->geth_clr_en)
    {
        memset(&g_pcie_fbk_ptr.geth_diag_info, 0, sizeof(g_pcie_fbk_ptr.geth_diag_info));
    }
    if (clr_cfg->sw_clr_en)
    {
        memset(&g_pcie_fbk_ptr.sw_diag_info, 0, sizeof(g_pcie_fbk_ptr.sw_diag_info));   
    }
}