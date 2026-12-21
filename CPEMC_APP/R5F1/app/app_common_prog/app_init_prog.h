#ifndef __APP_INIT_PROG_H_
#define __APP_INIT_PROG_H_                  1
#ifndef	WINNT
#include "platform_comm_geth.h"
#endif
// #################################################################################
//			各插件数量和通道定义区
// #################################################################################
// LED插件的定义
//#include "all_DIO_include.h"
#define MAX_MMI_LED_NUMBER                  56  // 最大面板灯个数

// 主控CPU的定义
#define MAX_MAIN_CTRL_CPU_NUMBER            1    // 主控CPU的个数
#define MAX_ALARM_ITEM_NUMBER               200  // 告警条数


// 装置版本信息
#define MAX_EQU_VER_CRC_NUMBER              6  // 装置版本和CCD的CRC

// 网口
#define MAX_ETH_NETPORT_NUMBER              16				// 最大以太网个数
//FT3串口个数
#define	MAX_FT3_PORT_NUMBER					16				//FT3最大串口个数


// Goose参数定义
#define PII_MAX_GOOSE_PUB_NUM               8    // 支持不同配置的GOOSE发送帧数目
#define PII_MAX_GOOSE_SUB_NUM               26   // 支持不同配置的GOOSE接收帧数目
#define PII_MAX_GOOSE_PUBDATA               256  // 每帧GOOSE可发送的数据个数
#define PII_MAX_GOOSE_SUBDATA               256  // 每帧GOOSE可配置为解析的数据个数（!=输入个数）
#define GOOSESUB_MAX_DO_NUMBER              4    // 同1个GooseSub数据集对应的开出个数

#define IEC_61850_VISIBLE_STRING_MAX_LENGTH 129  // 字符串长度
#define IEC_61850_GOID_MAX_LENGTH           65   // GOID的最大长度

typedef struct
{
    uint32 interrupt_time;
    uint32 samp_ratio;
} INIT_PARAM_TEMPLATE_STRUCT;  // 平台暴露给应用层的可配置参数结构体

// ########################################################################
void             app_init_main_prog(void);
void             app_init_net_param(void);
void             app_device_port_cfg(void);
void             init_macro_define_Net_storm_prog(void);

extern core_runtime_state_t g_core_runtime_state;

#endif