#ifndef _MUST_ALL_INCLUDE_H_
#define _MUST_ALL_INCLUDE_H_ 1

// #######################################################################################
//				宏定义说明
//智能终端：WATCHDOG_FUNC,GOOSESUB_FUNC_RUN,GOOSEPUB_FUNC_RUN,MMI_SLOT_FUNC_RUN
//合并单元：
// (1)只有AD采样：WATCHDOG_FUNC ，GETH_SV_PUB_FUNC_RUN，ETH_MONITOR_SV_PUB_FUNC_RUN, AD_SAMP_FUNC_RUN，MMI_SLOT_FUNC_RUN，GOOSEPUB_FUNC_RUN
//（2）只有FT3订阅：WATCHDOG_FUNC ，GETH_SV_PUB_FUNC_RUN，ETH_MONITOR_SV_PUB_FUNC_RUN，FT3_SUB_FUNC_RUN, MMI_SLOT_FUNC_RUN，GOOSEPUB_FUNC_RUN
// (3) 有AD、FT3订阅：WATCHDOG_FUNC ，GETH_SV_PUB_FUNC_RUN，ETH_MONITOR_SV_PUB_FUNC_RUN，AD_SAMP_FUNC_RUN，FT3_SUB_FUNC_RUN， MMI_SLOT_FUNC_RUN，GOOSEPUB_FUNC_RUN
//AURORA接口装置：AURORA_RTDS_FUNC_RUN
// #########################################################################################

#ifdef  CPU_PLATFORM_TI6442
    #define		WATCHDOG_FUNC						// Watchdog功能
 //   #define 	KAIPU_TEST_MODE						// 开普送检模式
    #define		GETH_SV_PUB_FUNC_RUN					// FPGA千兆以太网SV发布功能
    #define		ETH_MONITOR_SV_PUB_FUNC_RUN			// 百兆以太网SV监视发布功能
    #define		AD_SAMP_FUNC_RUN					// AD采集功能
    #define		FT3_SUB_FUNC_RUN					// FT3订阅功能
    //#define		FT3_PUB_FUNC_RUN					// FT3发布功能
    #define		MMI_SLOT_FUNC_RUN					//  MMI插件功能
    //#define		AURORA_RTDS_FUNC_RUN				 // Aurora RTDS功能
//     #define             PSCODE_FUNC_RUN				// PSCODE可视化功能
//    #define STABILITY_TEST_FUNC_RUN				// 稳定测试功能
#endif

#define			GOOSESUB_FUNC_RUN					// GooseSub功能
#define			GOOSEPUB_FUNC_RUN					// GoosePub功能

#ifdef CPU_PLATFORM_TI829
    #define			RELAY_MMS_FUNC_RUN				//13 控保或MMS功能
#endif


#ifdef WINNT
typedef char           int8_t;
typedef unsigned char  uint8_t;
typedef short          int16_t;
typedef unsigned short uint16_t;
typedef int            int32_t;
typedef unsigned int   uint32_t;
typedef char bool;
#endif


typedef char sint8;
typedef char int8;

typedef unsigned char      uint8;
typedef short              int16;
typedef short              sint16;
typedef unsigned short     uint16;
typedef int                int32;
typedef int                sint32;
typedef unsigned int       uint32;
typedef long long          int64;
typedef unsigned long long uint64;
typedef float              float32;
typedef double             float64;


#ifdef CPU_PLATFORM_TI6442
typedef unsigned char bystrm;  // compact byte stream 压缩的byte流
#endif
typedef unsigned int _hwclk;  // hardware clock tag  硬时钟标志

#define SWITCH_ON      0xaa
#define SWITCH_OFF     0x55
#define	DO_RESET_SWITCH_ON	0x11		//开出重启置位
#define	MCTRL_POWERUP_SWITCH_OFF	0x11		//主控上电清开出
//#define	TRUE			1
#define true           1
//#define	FALSE			0
#define false          0


#define RESULT_SUCCESS 0x01
#define RESULT_FAIL    0x00

// #ifndef	WINNT
// #define	NULL					0
// #endif

#include <stdint.h>
//#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#ifndef WINNT
#include "main.h"
#include "ipc_common.h"
#include "enet_queue_manage_core0.h"
#include "enet_queue_manage_othercore.h"
#include "enet_queue_common.h"
#include "file_system.h"
#include "report_interface.h"
#ifdef CPU_PLATFORM_TI6442
#include "can_ipc.h"
#include "board/multiCoreFlash/multiCoreFlash.h"
#include "ti_dpl_config.h"
#include "analog_data_samp.h"
#include "TimerP.h"
#include "ClockP.h"
#include "setting_interface.h"
#include "irig_b_interface.h"
#include "wdg_monitor.h"
#include "fpga_monitor_info.h"
#include "pmu.h"
#include "tcpip.h"
#include "platform_comm_geth.h"

#ifdef PSCODE_FUNC_RUN
#include "pscode_main.h"
#include "pscode_func_run.h"
#include "ipc_scada_rpmsg.h"
#endif

#if  ((defined FT3_SUB_FUNC_RUN) || (defined PSCODE_FUNC_RUN))
#include	"platform_comm_ft3.h"
#endif

#if (defined	FT3_SUB_FUNC_RUN)||(defined AD_SAMP_FUNC_RUN)
#include	"platform_comm_mu_cfg.h"
#endif

#endif

#ifdef CPU_PLATFORM_TI829
#include "undefined_prog.h"
#include "i2c_pca9555.h"
#include "csl_arm_r5_pmu.h"
//#include "can_const_define.h"
#include "undefined_prog.h"
#endif
#else
#include "../../../../../TI_6442_vc_prj/vc_unify_platform_Core1_prj/win_main_prog/prog_all_include.h"
#endif

#include "../../app_version.h"

#ifdef CPU_PLATFORM_TI6442
#include "all_DIO_include.h"
#endif

#include "func_DIO_sub_prog.h"

#include "app_register.h"
#include "app_main.h"
#include "app_init_prog.h"
#include "../hard_drv_prog/app_hard_drv.h"
#include "clock.h"
#include "../ccd_cfg_file_prog/pii_config_share_cfg.h"
#include "handle_int_prog.h"
#include "check_ccd_sAddr_prog.h"

#include "equ_func_define.h"
#include "check_alm_report.h"
#include "prog_err_ID_define.h"



#include "can_const_define.h"



#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
#include "../app_DIO_prog/must_DIO_prog.h"
#include "../app_DIO_prog/app_queue_prog.h"
#endif



#ifdef MMI_SLOT_FUNC_RUN
#include "Led_process.h"
#endif

#include "../ccd_cfg_file_prog/expat.h"
#include "../ccd_cfg_file_prog/pii_config_ccd.h"
#include "../ccd_cfg_file_prog/expat_external.h"
#include "../ccd_cfg_file_prog/flash_file.h"
#include "../ccd_cfg_file_prog/pii_config_ccd_const.h"
#include "../ccd_cfg_file_prog/pii_config_G1_cfg.h"
#include "cfg_text_parse.h"
#include "../ccd_cfg_file_prog/app_ccd_cfg_main.h"

#if	((defined GETH_SV_PUB_FUNC_RUN) || (defined FT3_SUB_FUNC_RUN) || (defined AD_SAMP_FUNC_RUN))	
#include "../app_mu_prog/app_mu_lib_prog.h"
#include "../app_mu_prog/app_mu_to_fpga_cfg.h"
#endif


#include "../app_tools_prog/st_monitor_sub.h"

#include "Equ_Run_Inf_Prog.h"
#include "self_check.h"

#include "../app_relay_mms_prog/mms_RT_data_lib.h"

#ifdef RELAY_MMS_FUNC_RUN
#include "../app_relay_mms_prog/app_relay_mms_net_receive.h"
#include "../app_relay_mms_prog/app_relay_mms_net_send.h"
#endif

#include "../Equ_ver_manage_prog/equ_ver_common_manage.h"

#include "../app_mu_prog/app_FT3_src_prog/FT3_Geth_rec_alm_prog.h"


#include "../app_st_prog/pii_asn1.h"
#include "../app_st_prog/pii_asn1_qd.h"
#include "../app_st_prog/st_logic.h"
#include "../app_st_prog/pii_config_GoosePub_init.h"
#include "../app_st_prog/pii_config_GooseSub_init.h"
#include "../app_st_prog/GooseSub_prog.h"
#include "../app_st_prog/GooseSub_prog_qd.h"
#include "../app_st_prog/GoosePub_prog.h"
#include "../app_st_prog/time_manage_goose.h"				//对时管理


#include "setting_manage_prog.h"
#include "report_manage_prog.h"

#include "../app_tools_prog/st_net_receive.h"
#include "../app_tools_prog/st_net_send.h"
#include "../app_net_storm_filter/app_net_storm_filter_cfg.h"
#include "net_storm_filter_cfg.h"

#ifdef	KAIPU_TEST_MODE
#include	"../app_tools_prog/memory_Falsify_prog.h"
#endif




#ifdef	GETH_SV_PUB_FUNC_RUN
#include "../app_mu_prog/app_SV_prog/pii_config_SVPub_init.h"
#include "../app_mu_prog/app_SV_prog/app_SVPub_send.h"

#endif



#ifdef	AD_SAMP_FUNC_RUN
#include "../app_mu_prog/app_AD_src_prog/scale_adjust_common_prog.h"
#include "../app_mu_prog/app_AD_src_prog/AD_samp_prog.h"
#include "../app_mu_prog/app_AD_src_prog/AC_scale_adjust.h"
#include "../app_mu_prog/app_AD_src_prog/DC_scale_adjust.h"
#ifdef	WINNT
#include "../../../../../TI_6442_vc_prj/vc_unify_platform_Core1_prj/win_lib_prog/simulate_samp_prog/simulate_AD_samp.h"
#endif
#endif

#if	((defined GETH_SV_PUB_FUNC_RUN) || (defined FT3_SUB_FUNC_RUN) || (defined AD_SAMP_FUNC_RUN))	
#include "../app_mu_prog/app_FT3_src_prog/Geth_rec_report_prog.h"
#include "../app_mu_prog/app_FT3_src_prog/FT3Sub_rec_report_prog.h"
#include "../app_mu_prog/app_FT3_src_prog/FT3_Geth_cal_phasor_prog.h"
#include "../app_mu_prog/app_SV_prog/pii_config_MuSub_G1_cfg.h"
#endif

#ifdef AURORA_RTDS_FUNC_RUN
#include "platform_comm_aurora.h"
#include    "../app_tools_prog/Aurora_trans_prog.h"
#endif

#endif
