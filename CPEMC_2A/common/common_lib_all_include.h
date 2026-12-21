/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       common_lib_all_include.h
 *@author     wenjunf
 *@date       2025.06.06
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.08.27  1.0       wenjunf    Header files related to the common lib layer.
 ******************************************************************************/
#ifndef _COMMON_LIB_ALL_INCLUDE_H
#define _COMMON_LIB_ALL_INCLUDE_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "common_lib_base_types.h"
#include "uart_init.h"
#include "ti_drivers_open_close.h"
#include "ti_board_open_close.h"
#include "ti_dpl_config.h"
#include "pcie_init_rc.h"
#include "pcie_fpga.h"
#include "spi_fpga.h"
#include "gpio_intr.h"
#include "ipc_common.h"
#include "can_ipc.h"
#include "enet_queue_manage_core0.h"
#include "inet_queue_common.h"
#include "net_all_include.h"
#include "file_system.h"
#include "analog_data_samp.h"
#include "led.h"
#include "report_interface.h"
#include "setting_interface.h"
#include "irig_b_interface.h"
#include "fpga_monitor_info.h"
#include "ecc_aggregators.h"
#include "setpoint_manager.h"
#include "ipc_data_drv.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _COMMON_LIB_ALL_INCLUDE_H */
