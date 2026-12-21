/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_monitor_private.h
 *@brief      Private include hub for the common monitor scheduler.
 ******************************************************************************/
#ifndef __TOOLS_MONITOR_PRIVATE_H_
#define __TOOLS_MONITOR_PRIVATE_H_ 1

#include "tools_monitor/include/tools_monitor_public.h"
#include "tools_monitor/include/tools_monitor_comm.h"
#include "tools_monitor/include/tools_monitor_config.h"
#include "can_const_define.h"
#include "func_DIO_sub_prog.h"

/*
 * Phase note:
 *   tools_monitor_run_inf and all_comm_state_monitor_inf are now supplied by the
 *   application as embedded-base full objects. Common only keeps the registered
 *   base pointers declared in tools_monitor_public.h, so no private mirror type
 *   remains here.
 */

#endif
