#ifndef __PII_CONFIG_G1_CFG_H__
#define __PII_CONFIG_G1_CFG_H__

// 模型短地址定义A.B.C.D.E.F
// A--插件类型
#define MMI_SLOT_A_TYPE                       1    // 面板
#define MAIN_CTRL_CPU_A_TYPE                  5    // 主控CPU
#define DI_SLOT_A_TYPE                        20   // 开入插件
#define VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE        21   // 虚拟开入插件单点
#define VIRTUAL_DI_SLOT_DBPOS_A_TYPE          22   // 虚拟开入插件双点
#define	OP_SLOT_A_TYPE						  25	//跳合闸操作插件
#define	OP_QUIT_SLOT_A_TYPE					  26	//B套OP插件不插，虚拟跳合闸操作插件
#define DO_SLOT_A_TYPE                        30   // 开出插件成员类型为DO_OUTPUT_D_MEMBER
#define DO_SLOT_COMBINE_A_TYPE                31   // 虚拟组合开出，如分相环境下，三跳、三合，成员类型为DO_OUTPUT_D_MEMBER
#define VIRTUAL_DO_SLOT_COMMON_A_TYPE         32   // 虚拟公用开出，如GooseSub的复归命令，只有一个插件，成员类型为VAL_D_MEMBER
#define VIRTUAL_DO_SLOT_RELAY_A_TYPE          33   // 虚拟开出插件，针对可视化程序输出给GoosePub发布
#define AI_SLOT_A_TYPE                        40   // 直流输入AI插件
#define	VIRTUAL_AI_SLOT_A_TYPE				  41	//虚拟直流输入AI插件
#define AO_SLOT_A_TYPE                        45   // 直流输出AO插件
#define	AD_SAMP_A_TYPE						  50	//AD采集输入
#define	FT3_SUB_SAMP_A_TYPE					  51	//FT3输入模拟量
#define	FT3_PUB_SAMP_A_TYPE					  52	//FT3输出模拟量
#define	T_DELAY_SAMP_A_TYPE					  53	//延时通道
#define	GETH_SUB_SAMP_A_TYPE				  54	//千兆以太网输入
#define	GETH_PUB_SAMP_A_TYPE				  55	//千兆以太网输出
#define	AC_U_GAP_SAMP_A_TYPE				  60	//AC电压间隔组
#define	AC_I_GAP_SAMP_A_TYPE				  61	//AC电流间隔组
#define	AC_U_SINGLE_SAMP_A_TYPE				  62	//AC电压单独
#define	AC_I_SINGLE_SAMP_A_TYPE				  63	//AC电流单独
#define	DC_U_SINGLE_SAMP_A_TYPE				  64	//DC电压单独
#define	DC_I_SINGLE_SAMP_A_TYPE				  65	//DC电流单独
#define EQU_LOGIC_RESULT_A_TYPE               95   // 每组OP装置逻辑点
#define EQU_LOGIC_ALL_RESULT_A_TYPE           96   // 装置逻辑点合成
#define EQU_COMMON_LOGIC_INF_A_TYPE           97  // 装置通用逻辑信息
#define EQU_ALM_INF_A_TYPE                    100  // 装置告警信息
#define GOOSESUB_ALM_INF_A_TYPE               101  // GooseSub告警信息
#define SVSUB_ALM_INF_A_TYPE                  102  // SVSub告警信息
#define FT3SUB_ALM_INF_A_TYPE                 103  // FT3Sub告警信息
#define EQU_RUN_INF_A_TYPE                    110  // 装置运行信息
#define EQU_VER_CRC_A_TYPE                    111  // 装置版本和CRC
#define OPTICAL_POWER_INF_A_TYPE              112  // 光功率信息
#define	VIRTUAL_OPTICAL_POWER_INF_A_TYPE	  113	//虚拟光功率信息
#define	TIME_MANAGE_INF_A_TYPE				  115	//对时管理

// B--插件序号

// C--通道序号

// D--成员名称
#define VAL_D_MEMBER                          1  // 数值
#define VAL_REVERSE_D_MEMBER                  2  // 数值反码

#define DOUBLE_YX_OPEN_D_MEMBER               3  // 双遥信分位
#define DOUBLE_YX_CLOSE_D_MEMBER              4  // 双遥信合位
#define DOUBLE_YX_ALL_D_MEMBER                5  // 遥信双位置

#define DO_OUTPUT_D_MEMBER                    10  // 主控CPU控制DO输出
#define DO_RELAY_STATE_D_MEMBER               11  // DO插件继电器接点状态遥信
#define DO_LOGIC_STATE_D_MEMBER               12  // DO插件逻辑状态遥信
#define DO_GOOSESUB_STATE_D_MEMBER            13  // DO插件GooseSub状态遥信
#define VIRTUAL_DO_GOOSEPUB_D_MEMBER          14  // 虚拟DO插件GoosePub，针对控保从GoosePub输出的虚拟开出

#define SEND_OPTICAL_POWER_VAL_D_MEMBER       20  // 发送光功率浮点数
#define REC_OPTICAL_POWER_VAL_D_MEMBER        21  // 接收光功率浮点数
#define SEND_OPTICAL_POWER_HI_ALM_D_MEMBER    22  // 发送光功率越上限
#define SEND_OPTICAL_POWER_LO_ALM_D_MEMBER    23  // 发送光功率越下限
#define REC_OPTICAL_POWER_HI_ALM_D_MEMBER     24  // 接收光功率越上限
#define REC_OPTICAL_POWER_LO_ALM_D_MEMBER     25  // 接收光功率越下限

#define GOOSESUB_A_NET_BREAK_D_MEMBER         30  // GooseSub的A网断链
#define GOOSESUB_B_NET_BREAK_D_MEMBER         31  // GooseSub的B网断链
#define GOOSESUB_ALL_BREAK_D_MEMBER           32  // GooseSub断链总
#define GOOSESUB_REC_CFG_ERR_D_MEMBER         33  // GooseSub接收配置异常
#define GOOSESUB_REC_DATA_ERR_D_MEMBER        34  // GooseSub接收数据出错
#define GOOSESUB_ST_SQ_LONG_TIME_ERR_D_MEMBER 35  // GooseSub的STSQ长期异常
#define GOOSESUB_NET_STORM_D_MEMBER           36  // GooseSub的网络风暴
#define GOOSESUB_ALL_ALARM_D_MEMBER           37  // GooseSub告警总
#define GOOSESUB_TEST_NOT_SAME_D_MEMBER       38  // GooseSub检修不一致


// E--数据类型
#define TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE       1   // 遥信逻辑状态、单点位置
#define TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE    2   // 遥信双点数据类型
#define TP_UINT8_TYPE_E_DATA_TYPE             5   // uint8的数据类型
#define TP_INT8_TYPE_E_DATA_TYPE              6   // int8的数据类型
#define TP_UINT16_TYPE_E_DATA_TYPE            7   // uint16的数据类型
#define TP_INT16_TYPE_E_DATA_TYPE             8   // int16的数据类型
#define TP_UINT32_TYPE_E_DATA_TYPE            9   // uint32的数据类型
#define TP_INT32_TYPE_E_DATA_TYPE             10  // int32的数据类型
#define TP_FLOAT32_TYPE_E_DATA_TYPE           15  // 32位浮点数据类型
#define TP_DO_OUTPUT_E_DATA_TYPE              20  // 开出动作
#define TP_TIMESTAMP_E_DATA_TYPE              30  // 时间t
#define TP_QUALITY_E_DATA_TYPE                40  // 品质Q

// ####################################################################
#define MAX_EQU_INF_NAME_LENGTH               32  // 装置名称字符个数

typedef struct
{
    uint8 cfg_flag;  // 已配置标志
} MMI_G1_CFG_INF_STRUCT;


#define MAX_LED_SADDR_NUMBER 6

// 面板灯定义
typedef struct
{
    uint8 cfg_flag;                              // 已配置标志
    uint8 Led_Color;                             // 灯颜色--Bit1~Bit4 –定义灯的颜色  1-红灯  2-绿灯  3—黄灯
                                                 // Bit5—定义是否闪动  1-闪动  0—不闪动
    uint8            keep_flag;                  // 保持标志 SWITCH_ON-保持 SWITCH_OFF-非保持
    uint8            mutil_Core_And_Logic_flag;  // 多核的灯与逻辑标志 其它--或逻辑 SWITCH_ON-与逻辑
    uint32           sAddr_number;               // 短地址个数
    CCD_SARRD_STRUCT sAddr[MAX_LED_SADDR_NUMBER];
} EACH_LED_G1_CFG_INF_STRUCT;

// 告警点与面板灯运行灯和告警灯的关系定义
typedef struct
{
    uint8 cfg_flag;          // 已配置标志
    uint8 run_alm_led_flag;  // 点运行告警灯
    uint8 equ_err_led_flag;  // 点装置异常灯
} EACH_ALM_G1_CFG_INF_STRUCT;

// GooseSub网口定义
typedef struct
{
    uint32  SFP_run_cfg;                         // 光模块投运标志
	uint32	SFP_Type;							//光模块类型
	uint32	FT3_Type[2];							//FT3Sub或FT3Pub类型，0x10-FT3Sub，0x11-FT3Pub
    uint32  CommPortCfg;						// 每个单板对应端口数配置，1-单网、2--双网、3--异源双网
} ETH_SFP_NET_INF_STRUCT;

#define MAX_RELAY_MMS_CFG_NUMBER 256  // 控保最大点数

typedef struct
{
    uint8            Relay_mms_cfg;  // 控保和MMS配置标志
    CCD_SARRD_STRUCT ccd_sAddr;      // 短地址
} EACH_RELAY_MMS_ROAD_INF_STRUCT;

typedef struct
{
    uint8                          cfg_flag;                                      // 已配置标志
    uint8                          can_addr;                                      // Can地址
    uint16                         cfg_number;                                    // cfg配置点数
    uint8                          Mac_addr[6];                                   // Mac地址
    EACH_RELAY_MMS_ROAD_INF_STRUCT Relay_mms_Road_inf[MAX_RELAY_MMS_CFG_NUMBER];  // 每路配置信息
} EACH_TYPE_RELAY_MMS_CFG_STRUCT;

typedef struct
{
    // G1.cfg的配置
    EACH_TYPE_RELAY_MMS_CFG_STRUCT Relay_MMS_DI_Sub_inf;      // 控保订阅DI点，由Goose插件发送给控保主机或master插件
    EACH_TYPE_RELAY_MMS_CFG_STRUCT Relay_MMS_Analog_Sub_inf;  // 控保订阅模拟量点，由Goose插件发送给控保主机或master插件
    EACH_TYPE_RELAY_MMS_CFG_STRUCT Relay_MMS_DO_Pub_inf;      // 控保发布DO点，由Goose插件接收控保主机或master插件
} ALL_RELAY_MMS_CFG_INF_STRUCT;

typedef struct
{
    uint32 cfg_flag;                                  // 已初始化标志
    uint32 file_Cfg_Crc;                              // G1.cfg的CRC校验码值
    uint32 file_cfg_Len;                              // G1.cfg的文件长度
    uint32 DevType_Code;                              // 装置类型代码，用于程序功能配置
    int8   Equ_ccd_type[MAX_EQU_INF_NAME_LENGTH];     // 装置类型
    int8   Equ_ccd_ver[MAX_EQU_INF_NAME_LENGTH];      // CCD版本
    int8   Equ_ccd_Factory[MAX_EQU_INF_NAME_LENGTH];  // CCD的厂家

    MMI_G1_CFG_INF_STRUCT MMI_G1_cfg_inf;

    EACH_LED_G1_CFG_INF_STRUCT Led_G1_cfg_inf[MAX_MMI_LED_NUMBER];     // 灯配置
    EACH_ALM_G1_CFG_INF_STRUCT Alm_G1_cfg_inf[MAX_ALARM_ITEM_NUMBER];  // 告警配置

    uint32 Eth_SFP_Number;                                            // G1.cfg中实际配置的光模块数量
    ETH_SFP_NET_INF_STRUCT Eth_SFP_Net_Inf[MAX_ETH_NETPORT_NUMBER]; 	 // 光模块及网络信息信息

    ALL_RELAY_MMS_CFG_INF_STRUCT all_Relay_mms_cfg_inf;  // 控保和MMS订阅和发布信息
} EQU_G1_CFG_INF_STRUCT;

extern EQU_G1_CFG_INF_STRUCT Equ_G1_cfg_inf;

/* 兼容保留：旧的整文件读取入口，当前主路径已切到 common 统一读取。 */
uint8 *read_G1_cfg_file(void);
/* common 在统一读文件后仍复用本函数，把 G1.cfg 内容映射回旧业务结构。 */
void   read_G1_cfg_sub_main(uint8 *p_cfgfile_content);
void   cmp_ccd_equ_type_inf_ok(void);
uint16 cmp_equ_func_lib_string(uint8 *p_int8);

#endif