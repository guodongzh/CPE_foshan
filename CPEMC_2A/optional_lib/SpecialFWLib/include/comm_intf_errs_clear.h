/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       comm_intf_errs_clear.h
 *@author     wenjunf
 *@date       2026.01.15
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.01.15  1.0       wenjunf    example
 ******************************************************************************/
#ifndef _COMM_INTF_ERRS_CLEAR_H
#define _COMM_INTF_ERRS_CLEAR_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "pcie_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct
{
    uint8_t ad_cler_en;
    uint8_t ft3_clr_en;
    uint8_t geth_clr_en;
    uint8_t sw_clr_en;
} comm_intf_errs_clr_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
void clear_comm_intf_errs(comm_intf_errs_clr_t *clr_cfg);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _COMM_INTF_ERRS_CLEAR_H */