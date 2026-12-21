#ifndef  __TIME_ALL_INCLUDE_H_
#define	 __TIME_ALL_INCLUDE_H_		1
/*
 * Source:
 *   CPEMC_2A/common/common_lib_base_types.h
 *   CPEMC_APP/R5F0/app/must_all_include.h
 *   CPEMC_APP/R5F1/app/app_common_prog/must_all_include.h
 *
 * Time_Sync_lib_prog originally carried a private copy of the project base
 * typedefs and, in WINNT builds, pulled in an old application aggregate header.
 * Use the common-library base header instead so the optional library can be
 * built without any core/application include dependency.
 */
#include "common_lib_base_types.h"

#ifndef WINNT
#define NULL                   ((void*)0)

#endif


#ifdef WINNT
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#include	"../../../../TI_6442_vc_prj/TI_6442_Core0_vc_prj/win_core0_prog/TI6442_Core0_win_prog/prog_all_include.h"

#else
#include "irig_b_interface.h"
#include "drivers/pmu/r5f/csl_arm_r5_pmu.h"
#include "analog_data_samp.h"
#endif


#include "time_handle_main_prog.h"
#include "./decoder_irigb/irigb_codeelement.h"
#include "./decoder_irigb/irigb_decoder.h"

#include "./sync_time_logic/sync_logic_prog.h"

#include "./sntp_client/sntp_client.h"

#include	"./time_manage/time_manage_prog.h"

#endif
