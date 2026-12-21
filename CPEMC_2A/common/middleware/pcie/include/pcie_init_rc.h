/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pcie_init_rc.h
 *@author     wenjunf
 *@date       2025.03.14
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.03.14  1.0       wenjunf    example
 ******************************************************************************/
#ifdef CORE_R5F0
#ifndef _PCIE_INIT_RC_H
#define _PCIE_INIT_RC_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "platform.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
/* PCIe Instance Macros */
#define CONFIG_PCIE0 (0U)
#define CONFIG_PCIE_NUM_INSTANCES (1U)

#define PCIE_OB_LO_XDMA_RC        0x50000000  // fpga dma bar    -->0x00000000
#define PCIE_OB_LO_XDMA_BYPASS_RC 0x60000000  // fpga dma bypass -->0x00000000

/* Data area offset absolute including PCIe base */
#define PCIE_AXI_LITE_MEM_BASE    (CSL_PCIE0_DAT0_BASE + 0x01000000U)
#define PCIE_AXI_LITE_MASK        0x0000FFFFFU

/* Inbound limit */
/* uint8_t ib_space[1024 * 1024 * 32]; Documented only */
#define PCIE_INBOUND_LIMIT_MASK         0x00FFFFFFU
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
/* PCIe Driver handles */
extern Pcie_Handle gPcieHandle[CONFIG_PCIE_NUM_INSTANCES];

void pcie_rc_init_main (void );
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _PCIE_INIT_RC_H */
#endif /* ifdef CORE_R5F0 */
