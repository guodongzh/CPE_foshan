/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       pii_config_share_cfg.h
 *@author     jinyangh
 *@date       2026.07.01
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.07.01  1.0       jinyangh    example
 ******************************************************************************/
#ifndef _PII_CONFIG_SHARE_CFG_H
#define _PII_CONFIG_SHARE_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "cfg_text_parse.h"
#ifndef	WINNT
	#include "file_system.h"
#endif
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define SHARE_TEXT_SIZE            4096
#define SHARE_TEXT_WORK_SIZE       32U * 1024U
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
/* 共享配置文件 Sbl_Cfg 段 */
typedef struct
{
    char    Plat_Type[64];
    char    Dev_Type[64];
    char    Hw_Ver[64];
    char    Cfg_Ver[64];
    uint8_t Cpu_Boot_Num;         // 启动的核心个数
    uint8_t R0_Boot;              // R0是否启动，1：启动，0：不启动
    uint8_t R1_Boot;              // R1是否启动，1：启动，0：不启动
    uint8_t R2_Boot;              // R2是否启动，1：启动，0：不启动
    uint8_t R3_Boot;              // R3是否启动，1：启动，0：不启动
    uint8_t A53_Boot;             // A53是否启动，1：启动，0：不启动
    uint8_t M4_Boot;              // M4是否启动，1：启动，0：不启动
    uint8_t Start_Mode;           // 启动模式，0：正常启动，1：debug启动
} SHARE_SBL_CFG_STRUCT;

/* 共享配置文件 R1_App_Cfg 段 */
typedef struct
{
    uint32_t AD_Samp_Ratio;               // AD采样率
    uint32_t R0_Samp_Ratio_Ratio;         // R0中断的采样率相对于AD采样率的倍率
    uint32_t R1_Samp_Ratio_Ratio;         // R1中断的采样率相对于AD采样率的倍率
    uint32_t R2_Samp_Ratio_Ratio;         // R2中断的采样率相对于AD采样率的倍率
    uint32_t R3_Samp_Ratio_Ratio;         // R3中断的采样率相对于AD采样率的倍率
    uint32_t R0_Swi_Time_Interval;        // R0软中断相对于硬中断时间的倍数(若无特殊需求则填1，在软中断中计时调用1ms的逻辑)
    uint32_t R1_Swi_Time_Interval;        // R1软中断相对于硬中断时间的倍数
    uint32_t R2_Swi_Time_Interval;        // R2软中断相对于硬中断时间的倍数
    uint32_t R3_Swi_Time_Interval;        // R3软中断相对于硬中断时间的倍数
    uint8_t  Tx_ExpTrain_IntID;           // 发送列车绑定的核心（0~4）：R0~A53
    uint8_t  Tx_Fast1Train_IntID;
    uint8_t  Tx_Fast2Train_IntID;
    uint8_t  Tx_Fast3Train_IntID;
    uint8_t  Tx_Fast4Train_IntID;
    uint8_t  Tx_Fast5Train_IntID;
    uint8_t  Tx_Fast6Train_IntID;
    uint8_t  Tx_Fast7Train_IntID;
    uint8_t  Tx_Fast8Train_IntID;
    uint8_t  Tx_SlowTrain_IntID;
    uint8_t  Rx_ExpTrain_IntID;     // 接收列车绑定的核心（取第一个值）
    uint8_t  Rx_FSTrain_IntID;
    uint8_t  Rx_FBTrain_IntID;
    uint8_t  Rx_SlowTrain_IntID;
    uint16_t Train_Move_Time;       // 所有发送列车的数据搬移时间
    uint32_t System_Freq_Hz;        // 系统工频，只允许50Hz或60Hz
    uint32_t Eth_SV_Samp_Div_Ratio; // 百兆SV报文发送分频系数
} SHARE_R1_APP_CFG_STRUCT;

/* A核Linux握手配置。等待时间单位为秒，合法范围10~40秒。 */
typedef struct
{
    uint32_t rpmsg_wait_timeout_sec; // RPMessage握手最长等待时间
    uint8_t  rpmsg_wait_timeout_valid; // 1：配置合法，0：使用默认值并记录配置错误
} SHARE_SCADA_RPMSG_CFG_STRUCT;

/* 启动阶段根据ShareCfg.cfg计算出的采样运行参数。 */
typedef struct
{
    uint32_t valid;                 // 1：配置合法，0：使用安全默认值且禁止关键业务
    uint32_t ad_samp_ratio;         // AD采样率
    uint32_t r1_samp_ratio_ratio;   // R1相对AD采样率的分频系数
    uint32_t system_freq_hz;        // 系统工频
    uint32_t r1_intr_freq_hz;       // R1硬中断频率
    uint32_t hard_int_period_us;    // R1硬中断周期（整数微秒）
    uint32_t feth_points_per_cycle; // 百兆SV每周波采样点数
    uint32_t feth_div_ratio;        // 百兆SV报文发送分频系数
    uint32_t fpga_points_per_cycle; // FPGA AD每周波采样点数
} SHARE_SAMP_RUNTIME_CFG_STRUCT;

/* 共享配置文件结构体 */
typedef struct
{
    SHARE_SBL_CFG_STRUCT        Sbl_Cfg;
    SHARE_R1_APP_CFG_STRUCT     R1_App_Cfg;
    SHARE_SCADA_RPMSG_CFG_STRUCT Scada_RPMessage_Cfg;
} SHARE_CFG_STRUCT;

/* 共享配置文件错误状态监视信息。 */
typedef struct _cfg_prase_Monitor_Inf_Struct
{
    uint32_t cfg_err_number;
    uint32_t cfg_err_location;
} cfg_prase_Monitor_Inf_Struct;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
extern SHARE_CFG_STRUCT Share_Cfg;
extern SHARE_SAMP_RUNTIME_CFG_STRUCT g_share_samp_runtime_cfg;
extern char share_cfg_error_detail[128];
extern uint8_t share_cfg_file_valid;
extern char share_comm_equ_extern_func_error_field[32];
extern char share_comm_equ_extern_func_error_detail[96];

/* 共享配置解析函数 */
int32_t share_cfg_read_main(void);
int8_t  read_share_sbl_cfg(void);
int8_t  read_share_r1_app_cfg(void);
int8_t  read_share_comm_equ_extern_func_def(void);
int8_t  read_share_scada_rpmsg_cfg(void);
void    read_share_r1_app_cfg_default(void);
void    share_cfg_runtime_init(void);
uint16  cmp_sharecfg_equ_func_lib_string(uint8 *p_int8);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _PII_CONFIG_SHARE_CFG_H */