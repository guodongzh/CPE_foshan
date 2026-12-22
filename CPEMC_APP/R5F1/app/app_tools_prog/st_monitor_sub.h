#ifndef __ST_MONITOR_SUB_H_
#define __ST_MONITOR_SUB_H_                          1

#include "tools_monitor/include/tools_monitor_public.h"

// 与工具通讯生存时间
#define MAX_MONITOR_TOOLS_LIFE_TIME_500MS            50
#define MAX_MONITOR_HEART_LIFE_TIME_60S              60

// Goose、SV通讯类型
#define ST_2_TOOLS_COMM_TYPE_GOOSE_SV_NORMAL         0x01  // 标准Goose、SV报文
#define ST_2_TOOLS_COMM_TYPE_GOOSE_SV_COMMON         0x10  // 公共Goose、SV报文
#define ST_2_TOOLS_COMM_TYPE_GOOSE_SV_QD             0x20  // 启动Goose、SV报文

#define MAX_ST_2_TOOLS_COMM_SEND_NUMBER              4  // 最多一次发送帧数

// 配置文件出错信息类型
#define FILE_CCD_ERROR_FLAG                          1  // CCD文件的Goose部分出错
#define FILE_CFG_ERROR_FLAG                          2  // CFG文件的Goose部分出错
#define ST_SETTING_ERROR_FLAG                        3  // 定值智能终端部分出错
#define OTHER_ERROR_FLAG                             4  // 其它出错

// 调整刻度系数下行命令
#define DC_KEDU_DOWN_ASK_CFG                         0x01  // 直流刻度调整调取通道配置
#define DC_KEDU_DOWN_ASK_0_5V_VALUE1                 0x10  // 直流刻度调整调取0~5V施加值1命令
#define DC_KEDU_DOWN_ASK_0_5V_CODE1                  0x11  // 直流刻度调整调取0~5V采样码值1命令
#define DC_KEDU_DOWN_ASK_0_5V_VALUE2                 0x12  // 直流刻度调整调取0~5V施加值2命令
#define DC_KEDU_DOWN_ASK_0_5V_CODE2                  0x13  // 直流刻度调整调取0~5V采样码值2命令
#define DC_KEDU_DOWN_ASK_4_20mA_VALUE1               0x20  // 直流刻度调整调取4~20mA施加值1命令
#define DC_KEDU_DOWN_ASK_4_20mA_CODE1                0x21  // 直流刻度调整调取4~20mA采样码值1命令
#define DC_KEDU_DOWN_ASK_4_20mA_VALUE2               0x22  // 直流刻度调整调取4~20mA施加值2命令
#define DC_KEDU_DOWN_ASK_4_20mA_CODE2                0x23  // 直流刻度调整调取4~20mA采样码值2命令

#define UP_FUNC_RATIO                                0x41  // 各通道的刻度系数
#define UP_FUNC_RATING                               0x42  // 一次额定值
#define UP_FUNC_RE_IM                                0x50  // 向量
#define UP_FUNC_ZERO                                 0x80  // 零漂

#define DOWN_RTYPE_HAND_SET_MU_ANOLOG                0x51  // 模拟量手动设置
#define DOWN_RTYPE_AUTO_SET_MU_ANOLOG                0x52  // 模拟量自动设置

// #######################################################################################
//		告警信息定义区
// ######################################################################################
// 装置告警信息定义
#define EQU_ALARM_EQU_ERROR                          0  // 装置故障告警
#define EQU_ALARM_RUN_ALM                            1  // 装置运行告警
#define EQU_ALARM_ALM_LIB_ALL                        2  // 告警库状态总
#define EQU_ALARM_ST_FILE_CCD_ERROR                  3  // CCD文件出错
#define EQU_ALARM_ST_FILE_CFG_ERROR                  4  // CFG文件出错
#define EQU_ALARM_ST_SETTING_ERR_ALM                 5  // 定值出错
#define EQU_ALARM_ST_OTHER_ERR_ALM                   6  // 其它出错信息
#define EQU_ALARM_CCD_NOT_SAME_ERROR                 7  // CCD的CRC文件与计算不一致

#define EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM  8   // DIO插件Can0单网断链
#define EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM  9   // DIO插件Can1单网断链
#define EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM 10  // DIO插件Can01双网断链
#define EQU_ALARM_ST_DIO_SLOT_ALM                    11  // DIO插件告警
#define EQU_ALARM_ST_DI_SLOT_ERR_ALM                 12  // DI插件告警或断链
#define EQU_ALARM_ST_DO_SLOT_ERR_ALM                 13  // DO插件告警或断链
#define EQU_ALARM_ST_AI_SLOT_ERR_ALM                 14  // AI插件告警或断链
#define EQU_ALARM_ST_OP_SLOT_ERR_ALM                 15  // OP插件告警或断链
#define EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR           16  // 启动DI插件位置异常
#define EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR       17  // 外部启动DO插件位置异常

#define EQU_ALARM_MMI_BREAK_ALM                      18  // MMI面板Can2断链
#define EQU_ALARM_ST_REC_REALY_MMS_BREAK             19  // 接收控保主机MMS报文断链
#define EQU_ALARM_ST_SEND_REALY_MMS_BREAK            20  // 发送给控保主机MMS报文断链
#define EQU_ALARM_EXCHANGE_PARAMETER_ALM             21  // 改变参数
#define EQU_ALARM_EEPROM_ERR                         22  // EEPROM出错
#define EQU_ALARM_LOST_SELF_EQU_POWER_ALM            23  // 本套装置电源丢失
#define EQU_ALARM_SELF_CHECK_ITEM_ALM                24  // 自检项告警
#define EQU_ALARM_CORE0_IRIGB_CFG_ALM                25  // core0的B码文件配置出错
#define EQU_ALARM_ST_SHARE_CFG_ERROR                 26  // ShareCfg.cfg采样配置出错
#define EQU_ALARM_ST_SCADA_RPMSG_ERROR                27  // A核SCADA RPMessage未就绪或握手超时
#define EQU_ALARM_ST_SFP_CFG_ERR                      28  // 光口配置与FPGA不一致(下发回读校验失败)

// 智能终端运行告警信息定义
#define ST_RUN_ALARM_GOOSESUB_ALM                    0   // GooseSub告警
#define ST_RUN_ALARM_GOOSESUB_BREAK_ALM              1   // GooseSub断链告警
#define ST_RUN_ALARM_GOOSESUB_TEST_UNSAME_ALM        2   // GooseSub检修不一致告警
#define ST_RUN_ALARM_GOOSEPUB_ALM                    3   // GoosePub告警
#define ST_RUN_ALARM_OPTICALPOWER_ALM                4   // 光功率告警
#define ST_RUN_ALARM_TIME_SYNC_SINGLE_ERR            5   // 对时信号异常
#define ST_RUN_ALARM_EQU_TEST_STATE                  6   // 装置检修
#define ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME       7   // 控保主机的DO与Goose插件不一致
#define ST_RUN_ALARM_TIME_DO_SLOT_RELAY_RET_ALM      8   // DO插件接点返校出错
#define ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM           9   // 遥信电源丢失告警
#define ST_RUN_ALARM_CZDY_POWER_LOST_ALM             10  // 操作电源丢失告警
#define ST_RUN_ALARM_CONTROL_CIRCUIT_BREAK_ALM       11  // 控制回路断线告警
#define ST_RUN_ALARM_WZBDY_ALM                       12  // 事故总
#define ST_RUN_ALARM_GOOSESUB_NET_STORM_ALM          13  // GooseSub网络风暴告警
#define ST_RUN_ALARM_LOGIC_FUNC_ALM                  14  // 智能终端逻辑功能异常

// 合并单元运行告警信息定义
#define MU_RUN_ALARM_BIAOBIAN_ERROR                  0  // 标变系数出错
#define MU_RUN_ALARM_AD_SAMP_ERROR                   1  // AD采样告警
#define MU_RUN_ALARM_FT3_SUB_ERROR                   2  // FT3订阅告警
#define MU_RUN_ALARM_FT3_PUB_ERROR                   3  // FT3发布告警
#define MU_RUN_ALARM_METH_SVPUB_ETH_NO_CFG			 4	// 百兆SVPub_92网口没有配置
#define MU_RUN_ALARM_SV_92_PUB_ERROR                 5  // 百兆SVPub_92告警
#define MU_RUN_ALARM_GETH_SV_PUB_ERROR               6  // 接收千兆以太网SV发布告警
#define MU_RUN_ALARM_TIME_SYNC_ERR                   7  // MU同步异常
#define MU_RUN_ALARM_SVPUB_SEND_NO_SYNC_ERR          8  // SV发送失步



// 其它告警定义

// ##########################################################################
//		宏定义区
// #########################################################################
// 宏定义投入功能信息
#define MACRO_FUNC_WATCHDOG_FUNC                     0   // Watchdog功能
#define MACRO_FUNC_KAIPU_TEST_MODE                   1   // 开普送检模式
#define MACRO_FUNC_DI_SLOT_FUNC_RUN                  2   // DI插件功能
#define MACRO_FUNC_DO_SLOT_FUNC_RUN                  3   // DO插件功能
#define MACRO_FUNC_OP_SLOT_FUNC_RUN                  4   // OP插件功能
#define MACRO_FUNC_AI_SLOT_FUNC_RUN                  5   // AI插件功能
#define MACRO_FUNC_MMI_SLOT_FUNC_RUN                 6   // MMI插件功能
#define MACRO_FUNC_AD_SAMP_FUNC_RUN                  7   // AD采集功能
#define MACRO_FUNC_FT3_SUB_FUNC_RUN                  8   // FT3SUB功能
#define MACRO_FUNC_FT3_PUB_FUNC_RUN                  9   // FT3PUB功能
#define MACRO_FUNC_GETH_SV_PUB_FUNC_RUN              10  // FPGA千兆以太网SV发布功能
#define MACRO_FUNC_ETH_MONITOR_SV_PUB_FUNC_RUN       11  // 百兆以太网SV监视发布功能
#define MACRO_FUNC_GOOSESUB_FUNC_RUN                 12  // GooseSub功能
#define MACRO_FUNC_GOOSEPUB_FUNC_RUN                 13  // GoosePub功能
#define MACRO_FUNC_RELAY_MMS_FUNC_RUN                14  // 控保或MMS功能
#define MACRO_FUNC_PLATFORM_TI6442_FUNC_RUN          15  // TI6442平台
#define MACRO_FUNC_PLATFORM_TI829_FUNC_RUN           16  // TI829平台
#define MACRO_FUNC_SMARTDEV_FUNC_RUN                 17  // 智能终端功能
#define MACRO_FUNC_RTDS_AURORA_FUNC_RUN              18  // RTDS的AUTORA功能
#define MACRO_FUNC_PSCODE_FUNC_RUN                   19  // PSCODE功能
#define MACRO_FUNC_STABILITY_TEST_FUNC_RUN           20  // 装置稳定性测试功能投入


// 网络风暴功能
#define NET_STORM_FUNC_ALL_FILTER_EN                 0  // 网络风暴分类过滤总使能
#define NET_STORM_FUNC_GOOSE_FILTER_EN               1  // 开启GOOSE报文过滤
#define NET_STORM_FUNC_SV_FILTER_EN                  2  // 开启SV报文过滤
#define NET_STORM_FUNC_MMS_FILTER_EN                 3  // 开启MMS报文过滤
#define NET_STORM_FUNC_OTHER_FILTER_EN               4  // 开启其它类型报文过滤
#define NET_STORM_FUNC_CRC_REPEAT_EN                 5  // 开启CRC重复报文过滤
#define NET_STORM_FUNC_MAC_CHECK_EN                  6  // 开启MAC地址检查功能

#define	NET_STORM_FUNC_STREAM_CTRL_GOOSESUB_EN		 7	// GooseSub流控功能开启
#define	NET_STORM_FUNC_STREAM_CTRL_SVSUB_EN			 8	// SVSub流控功能开启
#define	NET_STORM_FUNC_STREAM_CTRL_MMS_EN			 9	// MMS流控功能开启
#define	NET_STORM_FUNC_STREAM_CTRL_BC_MC_EN			 10	// 广播流控功能开启
#define	NET_STORM_FUNC_STREAM_CTRL_UC_EN			 11	// 单播流控功能开启

// ######################################################################################
//		调试信息定义区
// ######################################################################################
// 装置调试信息
#define TEST_EQU_READ_CCD_CFG_ERROR_NUMBER           0   // 读CCD和CFG出错次数CCD+1、10 CFG+100、1000
#define TEST_EQU_CAL_CCD_CRC                         1   // CCD文件计算CRC码值
#define TEST_EQU_CORE0_HARD_INT_COST_TIME_US         2   // Core0硬中断花费时间us计时
#define TEST_EQU_CORE1_HARD_INT_COST_TIME_US         3   // Core1硬中断花费时间us计时
#define TEST_EQU_CORE1_HARD_INT_MAX_MIN_PERIOD_US    4   // Core1硬中断周期us,最大*105+最小
#define TEST_EQU_CORE1_SOFT_INT_COST_TIME_800M       5   // Core1软中断花费时间800M计时
#define TEST_EQU_WRITE_FLASH_EEPROM_NUMBER           6   // 写Flash或EEPORM次数,出错*104+正确
#define TEST_EQU_FRC_NOT_CONTINUE_NUMBER             7   // 中断序号不连续
#define TEST_EQU_CORE0_REC_PCIE_METH_OK_NUMBER       8   // Core0接收Pcie百兆以太网OK帧数
#define TEST_EQU_CORE0_REC_PCIE_METH_ERR_INF         9   // Core0接收Pcie百兆以太网出错信息,次数*100+定位
#define TEST_EQU_CORE0_REC_PCIE_METH_STORM_INF1      10   // Core0风暴信息1,报文类型+APPID
#define TEST_EQU_CORE0_REC_PCIE_METH_STORM_INF2      11  // Core0风暴信息2,端口*100H+FPGA状态
#define TEST_EQU_CORE0_REC_PCIE_METH_STORM_NUMBE     12  // Core0风暴帧数

// 其他调试信息
#ifdef STABILITY_TEST_FUNC_RUN
#define TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL1      0  // Core0硬中断负载超过60%次数
#define TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL2      1  // Core0硬中断负载超过65%次数
#define TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL3      2  // Core0硬中断负载超过70%次数
#define TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL4      3  // Core0硬中断负载超过75%次数
#define TEST_EQU_CORE0_HARD_INT_LOAD_OVER_LEVEL5      4  // Core0硬中断负载超过80%次数

#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL1      5  // Core1硬中断负载超过60%次数
#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL2      6  // Core1硬中断负载超过65%次数
#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL3      7  // Core1硬中断负载超过70%次数
#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL4      8  // Core1硬中断负载超过75%次数
#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL5      9  // Core1硬中断负载超过80%次数
#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL6      10  // Core1硬中断负载超过85%次数
#define TEST_EQU_CORE1_HARD_INT_LOAD_OVER_LEVEL7      11  // Core1硬中断负载超过90%次数
#endif

// 智能终端调试信息
#define TEST_ST_RUN_GOOSESUB_DO_CHANGE_NUMBER        0  // GooseSub转开出变位次数
#define TEST_ST_RUN_GOOSESUB_QD_DO_CHANGE_NUMBER     1  // GooseSub转开出启动变位次数
#define TEST_ST_RUN_GOOSESUB_STORM_INF1              2  // GooseSub网络风暴信息1,次数*1000H+FPGA的状态
#define TEST_ST_RUN_GOOSESUB_STORM_INF2              3  // GooseSub网络风暴信息2,端口*1000+AB网
#define TEST_ST_RUN_DIO_RESET_INF                    4  // DI、DO、AI重启信息
#define	TEST_ST_LOGIC_ERR_INF						 5	//智能终端逻辑出错信息,次数*1000+间隔*100+定位

// 合并单元调试信息
#define TEST_MU_RUN_SV_92_NOT_SEND_INF               0   // SVPub不能发送出错信息,次数*100+定位
#define TEST_MU_RUN_SVPub_92_SYNC_INF                1   // SVPub同步信息, 9-2输出失步计数*1000+变化次数
#define TEST_MU_RUN_SV_92_CNT_ERR_NUMBER             2   // SVPub的CNT异常信息,超范围*105+跳变次数
#define TEST_MU_RUN_INPUT_OUT_LIB_DATA_INVALID_INF   3   // 填写对齐数据库无效信息,次数*100+定位
#define TEST_MU_RUN_SV_92_SEND_INVALID_INF           4   // 9-2输出无效检修信息,次数*100+定位
#define TEST_MU_RUN_SV_92_SEND_OK_NUMBER             5   // 9-2正确发送个数
#define TEST_MU_RUN_SV_92_SEND_CNT0_DELAY_100NS      6   // 9-2SV发送延时(100ns),CNT=0-PPS
#define TEST_MU_RUN_GETH_SPI_ALIGN_DELAY_100NS_P     7   // SPI配置千兆发送延时(100ns)和对齐延时点数,延时*1000 +点数
#define TEST_MU_RUN_GETH_REC_OK_NUMBER               8   // 千兆接收正确次数
#define TEST_MU_RUN_GETH_SYNC_LOST_NUMBER		     9   // 千兆同失步跳变次数，失到同*105+同到失
#define	TEST_MU_RUN_GETH_SYNC_LOST_CONTINUE_S		 10	  //千兆同步失步持续时间s,同步*105+失步
#define TEST_MU_RUN_GETH_REC_INVALID_NUMBER          11   // 千兆接收无效标志次数
#define TEST_MU_RUN_GETH_LOST_NUMBER                 12  // 千兆接收回调空帧和丢帧次数,回调*100000+丢帧
#define TEST_MU_RUN_GETH_FPGA_SEND_CNT0_DELAY_100NS  13  // 千兆网FPGA发送延时(100ns),CNT=0-PPS

#define TEST_MU_RUN_FT3SUB_LOST_NUMBER				 14  // FT3接收回调空帧和丢帧次数,回调*100000+丢帧
#define TEST_MU_RUN_AD_SAMP_ERR_INF                  15  // AD采样出错信息,次数*100+定位
#define TEST_MU_RUN_AD_SAMP_LOST_REPORT_NUM          16  // AD采样回调出错和丢帧次数,回调*100000+丢帧
#define TEST_MU_RUN_REC_AD_SAMP_OK_NUM               17  // AD采样接收OK帧数
#define TEST_MU_RUN_AD_REC_LAGRANGE_LOST_INF         18  // AD插值丢帧信息,次数*100+定位
#define TEST_MU_RUN_AD_REC_LAGRANGE_INVALID_INF      19  // AD插值无效信息,次数*100+定位
#define TEST_MU_RUN_AD_5V_LOW_NUMBER			     20  // AD采样5V越低限次数,越I限*10000+越II限
#define TEST_MU_FRC_ERR_NUMBER                       21  // FRC异常次数,重复*10000+跳变

// 其它调试信息
#define	TEST_OTHER_SVPUB_SEND_NUMBER				0	//百兆SV发送次数
#define	TEST_OTHER_SVPUB_SEND_LOST_NUMBER			1	//百兆SV发送丢帧次数
#define	TEST_OTHER_MIN_HARD_PERIOD_TIME_US			2	//最小硬中断间隔us数
#define	TEST_OTHER_MAX_HARD_PERIOD_TIME_US			3	//最大硬中断间隔us数
#define	TEST_OTHER_MAX_CORE1_HARD_INT_COST_TIEM_US	4	//硬中断花费最大时间us
#define	TEST_OTHER_GETH_LOST_NUMBER					5	//千兆以太网接收丢帧次数


// ##############################################################################
#define MAX_REPORT_INDEX_NUM_ONE_FRAME               10  // 一帧能够上送的最大报告索引条数

// CFG、CCD、定值文件出错的详细信息
typedef struct
{
    int8  string_title[24];
    int8  string_line1[24];
    int8  string_line2[24];
    uint8 param1;
    uint8 param2;
    uint8 param3;
    uint8 param4;
    uint8 param5;
} ALM_DESCRIBE_STRUCT;

#define MAX_CFG_ALM_ITEM 0x1f

typedef struct
{
    uint8               alm_item_number;                     // 填入的项数
    ALM_DESCRIBE_STRUCT alm_describe[MAX_CFG_ALM_ITEM + 1];  // 内容
} EACH_TYPE_ALM_STRUCT;

typedef struct
{
    EACH_TYPE_ALM_STRUCT ccd_file_alm;      // CCD文件 出错信息
    EACH_TYPE_ALM_STRUCT cfg_file_alm;      // CFG文件 出错信息
    EACH_TYPE_ALM_STRUCT setting_file_alm;  // 定值文件 出错信息
    EACH_TYPE_ALM_STRUCT other_alm;         // 其它出错信息
} CCD_CFG_SETTING_ALM_INF_STRUCT;

// #####################################################################################
// 主控CPU发送给工具上送信息执行程序
typedef struct
{
    uint8 main_interface_ID;    // 主界面序号
    uint8 sub1_interface_ID;    // 分界面1序号
    uint8 sub2_interface_ID;    // 分界面2序号
    void *send_2_tools_up_cmd;  // 发送给工具的命令
} SEND_2_TOOLS_CMD_PROG_STRUCT;

// ###########################################################################
// 装置启动信息定义
typedef struct
{
    uint32 Write_Equ_restart_report_flag;  // 写装置重启报告标志
    uint32 Equ_Total_hot_start_number;     // 装置总的热重启动次数
    uint32 last_start_time_soc;            // 最后启动时间
    uint32 soft_active_start_number;       // 装置主动重启次数
    uint32 soft_active_start_Src;          // 装置主动重启原因
    uint32 soft_active_start_time_soc;     // 装置主动重启时间
    uint32 soft_active_start_param1;       // 重启参数1
    uint32 soft_active_start_param2;       // 重启参数2
    uint32 soft_active_start_param3;       // 重启参数3
    uint32 soft_active_start_param4;       // 重启参数4
    uint32 soft_active_start_param5;       // 重启参数5
    uint32 soft_active_start_param6;       // 重启参数6

} EQU_RESTART_INF_STRUCT;

// 调试信息的分信息
typedef struct
{
    uint16 Prog_Err_Location;  // 程序出错定位
    uint16 Prog_Err_Number;    // 程序出错计数

    uint32 GoosePub_tag_err_number[PII_MAX_GOOSE_PUB_NUM];  // GoosePub的Tag出错次数
    uint32 GoosePub_index_err_number;                       // 填GoosePub的tag出错时序号出错次数
    uint32 GoosePub_err_tag;                                // 出错的tag号
    uint32 GoosePub_tag_err_location;                       // 出错的程序定位

    uint16 File_Err_Locate;
    uint16 File_Err_number;

    uint32 core0_hard_int_cost_time_us;    // Core0硬中断花费时间25M计时
    uint32 core1_hard_int_cost_time_us;    // Core1硬中断花费时间25M计时
	uint32	Max_core1_hard_int_peroid_us;	//Core1硬中断最大周期
	uint32	Min_core1_hard_int_peroid_us;	//Core1硬中断最小周期

    uint32 core1_soft_int_cost_time_800M;  // Core1软中断花费时间800M计时

#ifdef STABILITY_TEST_FUNC_RUN
    uint32 core1_hard_int_load_over_level1_cnt;   // Core1硬中断负载等级1的次数
    uint32 core1_hard_int_load_over_level2_cnt;   // Core1硬中断负载等级2的次数
    uint32 core1_hard_int_load_over_level3_cnt;   // Core1硬中断负载等级3的次数
    uint32 core1_hard_int_load_over_level4_cnt;   // Core1硬中断负载等级4的次数
    uint32 core1_hard_int_load_over_level5_cnt;   // Core1硬中断负载等级5的次数
    uint32 core1_hard_int_load_over_level6_cnt;   // Core1硬中断负载等级6的次数
    uint32 core1_hard_int_load_over_level7_cnt;   // Core1硬中断负载等级7的次数

    uint32 core0_hard_int_load_over_level1_cnt;  // Core0硬中断负载等级1的次数
    uint32 core0_hard_int_load_over_level2_cnt;  // Core0硬中断负载等级2的次数
    uint32 core0_hard_int_load_over_level3_cnt;  // Core0硬中断负载等级3的次数
    uint32 core0_hard_int_load_over_level4_cnt;  // Core0硬中断负载等级4的次数
    uint32 core0_hard_int_load_over_level5_cnt;  // Core0硬中断负载等级5的次数
#endif

    uint32 SVPub_92_not_send_location;      // SVPub不能发送定位
    uint32 SVPub_92_not_send_number;        // SVPub不能发送计数
    uint32 SVPub_92_Data_Invalid_location;  // SVPub数据无效检修定位
    uint32 SVPub_92_Data_Invalid_number;    // SVPub数据无效检修次数

    uint32 AD_err_location;  // AD出错定位
    uint32 AD_err_number;    // AD出错计数

    uint32 input_out_lib_Data_Invalid_location;  // 填写对齐数据库无效定位
    uint32 input_out_lib_Data_Invalid_number;    // 填写对齐数据库无效次数

    uint32 AD_Lagrange_Lost_location;  // AD插值丢帧定位
    uint32 AD_Lagrange_Lost_number;    // AD插值丢帧次数

    uint32 AD_Lagrange_Invalid_location;  // AD插值无效定位
    uint32 AD_Lagrange_Invalid_number;    // AD插值无效次数

    uint32 GooseSub_Net_storm_Eth_ID;      // GooseSub网络风暴端口序号
    uint32 GooseSub_Net_storm_AB_Port_ID;  // GooseSub网络风暴AB网
    uint32 GooseSub_Net_storm_Fpga_state;  // GooseSub的FPGA的状态
    uint32 GooseSub_Net_storm_Number;      // GooseSub网络风暴次数

    uint32 write_flash_eeprom_OK_number;   // 写EEPROM/flash正确次数
    uint32 write_flash_eeprom_Err_number;  // 写EEPROM/flash出错次数

    uint32 Geth_rec_lost_number;  // 千兆接收丢帧出错次数
    uint32 Geth_call_err_number;  // 千兆回调出错次数


	uint32	Geth_sync_2_lost_number;		//千兆同步到失步次数
	uint32	Geth_lost_2_sync_number;		//千兆失步到同步次数

	uint32	Geth_sync_continue_time_s;		//千兆同步持续时间s
	uint32	Geth_lost_continue_time_s;		//千兆失步持续时间s
	uint32	rec_Geth_sync_flag;				//SWITCH_ON--接收到同步标志，SWITCH_OFF--失步标志，0-断链

    uint32 FT3_Sub_rec_lost_number;  // FT3Sub接收丢帧出错次数
    uint32 FT3_Sub_call_err_number;	// FT3Sub回调出错次数

    uint32 AD_rec_lost_number;  // AD接收丢帧出错次数
    uint32 AD_call_err_number;  // AD回调出错次数

    uint32 SVPub_92_sync_change_number;  // SVPub同步变化次数
    uint32 SVPub_92_lost_sync_number;    // SVPub失去同步计数

    uint32 SVPub_cnt_err_number;   // SVPub的cnt出错次数，超范围和跳变时不到0
    uint32 SVPub_cnt_jump_number;  // SVPub的跳变次数

	uint32	ST_logic_run_err_number;		//智能终端逻辑出错计数
	uint32	ST_logic_run_err_location;		//智能终端逻辑出错定位
	uint32	ST_logic_run_err_Gap_ID;		//智能终端逻辑出错间隔

	uint32	mu_test_inf_5V_L;				//低于5VI段定值次数
	uint32	mu_test_inf_5V_LL;				//低于5VII段定值次数

} MAIN_CTRL_INF_DIS_INTER_STRUCT;

typedef struct
{
    float32 value;              // 运行值
    uint32  value_change_flag;  // 数据改变标志
} EACH_EQU_RUN_INF_STRUCT;

// 工具监视信息
typedef struct
{
    /*
     * Source:
     *   CPEMC_2A/common/middleware/tools_monitor/include/tools_monitor_public.h
     * Reason:
     *   Common monitor scheduler fields are embedded as one base member so the
     *   public field list is maintained only in common. App-only fields remain
     *   below and continue to be owned by Core1 application code.
     */
    TOOLS_MONITOR_RUN_INF_BASE base;

    EQU_RESTART_INF_STRUCT         Equ_restart_inf;  // 装置重启信息
    MAIN_CTRL_INF_DIS_INTER_STRUCT Main_Ctrl_inf_dis_inter;

    uint32 Irigb_sync_delay_time_s;  // 同步过程延时时间(秒)

    uint32 rec_Can_all_DIO_slot;  // 已接收到所有DIO插件Can报文

    uint32 GoosePub_Alm_delay_100ms;
    uint32 GooseSub_Alm_delay_100ms;
	uint32	all_Src_SV_cfg_param_change_flag;			//all_Src_SV_cfg结构体参数修改标志

} TOOLS_MONITOR_RUN_INF_STRUCT;

#define MAX_COMM_PORT_NUMBER 2  // 每条报文通讯口个数

// 通信中断、恢复判断
/*
 * Source:
 *   CPEMC_2A/common/middleware/tools_monitor/include/tools_monitor_public.h
 * Reason:
 *   The common communication-state field layout is now defined once in common
 *   and reused by the application through typedef aliases.
 */
typedef TOOLS_MONITOR_ETH_PORT_COMM_INF_BASE EACH_ETH_PORT_COMM_INF_STRUCT;

// 通讯状态统计信息
typedef TOOLS_MONITOR_ETH_COMM_STATE_BASE EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT;


#define FT3SUB_CPU_REC_SOCKET_OK_NUMBER          0  // FT3Sub的CPU接收正确帧数
#define FT3SUB_CPU_REC_SOCKET_ERR_NUMBER         1   // FT3Sub的CPU接收错误帧数
#define FT3SUB_CPU_REC_ERR_LOCATE                2   // FT3Sub的CPU接收出错定位
#define FT3SUB_CPU_REC_INVALID_NUMBER            3   // FT3Sub的CPU接收无效帧数
#define FT3SUB_CPU_REC_LOST_NUMBER               4   // FT3Sub的CPU接收丢帧次数
#define FT3SUB_CPU_REC_PERIOD_US			     5   // FT3Sub接收间隔us
#define FT3SUB_CPU_REC_SAMP_STATE		         6   // FT3Sub接收状态
#define FT3SUB_CPU_EQU_LOGIC_ID			         7   // FT3Sub逻辑设备序号,配置*104+报文
#define FT3SUB_FPGA_LOGIC_NAME_ERR_NUMBER        8  // FPGA逻辑设备名错误次数

#define FT3SUB_FPGA_REC_ERR_NUMBER               10  // FT3Sub的FPGA接收出错次数
#define FT3SUB_FPGA_REC_ERR_LOCATION             11  // FT3Sub的FPGA接收出错定位
#define FT3SUB_FPGA_INTERPOLATE_OK_NUMBER        12  // FT3Sub的FPGA插值正确次数
#define FT3SUB_FPGA_LOST_INTERPOLATE_OK_NUMBER   13  // FT3Sub的FPGA丢点插值正确次数
#define FT3SUB_FPGA_INTERPOLATE_ERR_NUMBER		 14  // FT3Sub的FPGA插值出错次数
#define	FT3SUB_FPGA_CH0_INVALID_INTERPOLATE_ERR_NUMBER					15	// FT3Sub的FPGA的CH1品质异常无插值次数
#define	FT3SUB_FPGA_CH1_INVALID_INTERPOLATE_ERR_NUMBER					16	// FT3Sub的FPGA的CH2品质异常无插值次数
#define	FT3SUB_FPGA_CH2_INVALID_INTERPOLATE_ERR_NUMBER					17	// FT3Sub的FPGA的CH3品质异常无插值次数
#define	FT3SUB_FPGA_CH3_INVALID_INTERPOLATE_ERR_NUMBER					18	// FT3Sub的FPGA的CH4品质异常无插值次数

typedef TOOLS_MONITOR_FT3_COMM_STATE_BASE EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT;


// 一个网口占2个Bit，奇数号Bit1-为发送，偶数号Bit2--为接收
typedef struct
{
    /*
     * Source:
     *   CPEMC_2A/common/middleware/tools_monitor/include/tools_monitor_public.h
     * Reason:
     *   Common scheduler states are embedded as one base member and registered
     *   through tools_monitor_register_comm_state(). Application-only states stay
     *   below so Goose/SV/MMI business logic remains in Core1 app code.
     */
    TOOLS_MONITOR_ALL_COMM_STATE_BASE base;

#ifdef GOOSESUB_FUNC_RUN
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT GooseSub_comm_state_monitor_inf[PII_MAX_GOOSE_SUB_NUM];  // GooseSub通讯监视信息
#ifdef DO_SLOT_FUNC_RUN
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT GooseSub_comm_state_monitor_inf_qd[PII_MAX_GOOSE_SUB_NUM];  // GooseSub启动帧通讯监视信息
#endif
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT GooseSub_comm_state_monitor_inf_common;  // GooseSub共用部分通讯监视信息
#endif

#ifdef GOOSEPUB_FUNC_RUN
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT GoosePub_comm_state_monitor_inf[PII_MAX_GOOSE_PUB_NUM];  // GoosePub通讯监视信息
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT GoosePub_comm_state_monitor_inf_common;                  // GoosePub共用部分通讯监视信息
#endif

#ifdef RELAY_MMS_FUNC_RUN
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT Relay_MMS_comm_state_monitor_inf;  // 控保主机和MMS通讯监视信息
#endif


//    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT MMI_comm_state_monitor;  // MMI通讯监视
	EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT	MMI_comm_state_monitor;  // MMI通讯监视
} ALL_COMM_STATE_MONITOR_INF_STRUCT;

typedef struct 
{
    uint16_t  slot_ID;                    // 插件序号
    uint16_t  fpga_err_locate;			  // 出错定位
    uint32_t  fpga_err_cnt;  			  // FPGA通用故障计数,若发生故障则计数器+1

} APP_FPGA_MONITOR_INF_STRUCT;

typedef struct
{
    uint32 Soc_Time;     // Soc时间
    uint32 Start_Index;  // Soc时间所发生报告起始地址
    uint32 count;        // Soc时间所发生报告个数
} SOC_BLOCK_INDEX_CONTENT_STRUCT;


typedef struct
{
    uint32 end_addr;
    uint32 start_addr;
} EACH_RAM_ADDR_STRUCT;
#define RAM_MAX_NUM 30
typedef struct
{
    uint16               RamNum;  // 有效文件个数
    EACH_RAM_ADDR_STRUCT each_ram_addr[RAM_MAX_NUM];
} CPU_RAM_ADDR_STRUCT;


// ############################################################################
void init_monitor_prog(void);
int8 input_st_2_tools_up_inf_main(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_heart(uint8 *p_buff, uint32 *p_report_len);
int8 input_st_2_tools_comm_DIO_cfg(uint8 *p_buff, uint32 *p_report_len);

int32 CallReportIndex_Index(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count);
int32 CallReportIndex_Time(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count);
int32 CallReportIndex_Index_Ex(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count);
int32 CallReportIndex_Time_Ex(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 index_offset, uint32 count);
int32 CallReportDat(uint8 *p_buff, uint32 *p_report_len, uint32 report_type, uint32 report_index);
/*
 * Source:
 *   This typedef originally lived only in the application monitor header.
 * Reason:
 *   tools_menu_item.h is now a common wrapper and may define the same type first.
 *   Keep the public type name but protect it with the common guard to avoid
 *   duplicate typedef errors while preserving existing application includes.
 */
#ifndef TOOLS_MONITOR_HANDLER_TYPE_DEFINED
#define TOOLS_MONITOR_HANDLER_TYPE_DEFINED 1
typedef int8 (*handler)(uint8 *p_buff, uint32 *p_report_len);
#endif
int8 check_ram_area_ok_TI6442(uint32 *p_uint32);

extern TOOLS_MONITOR_RUN_INF_STRUCT      tools_monitor_run_inf;
extern ALL_COMM_STATE_MONITOR_INF_STRUCT all_comm_state_monitor_inf;  // 工具通讯监视信息

void input_cfg_ini_err_ccd_sub(uint8       error_flag,
                               const int8 *string_title,
                               const int8 *string_line1,
                               const int8 *string_line2,
                               uint8       col_ID,
                               uint8       depth_ID,
                               uint8       line_ID);

extern uint32 iCurrentIndex_Alm;     // 告警报告当前索引
extern uint32 iCurrentIndex_Oper;    // 操作报告当前索引
extern uint32 iCurrentIndex_Active;  // 动作报告当前索引
extern uint32 iCurrentIndex_SOE;     // SOE报告当前索引
extern uint32 iCurrentIndex_Result;  // 结果报告当前索引
extern uint32 iCurrentIndex_Other;   // 结果报告当前索引

extern EACH_INDEX_CONTENT_STRUCT      index_content_found[32];            // 找到的索引内容
extern uint32                         index_found_count;                  // 找到的索引个数
extern uint32                         report_index_send_count;            // 发送的索引个数
extern SOC_BLOCK_INDEX_CONTENT_STRUCT SOC_block_index_content_found[32];  // 找到的索引内容按时间块分类
extern uint32                         index_soc_block_found_count;        // 找到的索引块个数
extern uint32                         report_index_soc_block_send_count;  // 发送的索引块个数
#endif
