#ifndef __APP_RELAY_MMS_NET_SEND_H_INCLUDE__
#define __APP_RELAY_MMS_NET_SEND_H_INCLUDE__


#define GOOSE_SLOT_CORE1_CAN_ID               MAIN_CTRL_CPU_BASE_CAN_ID + 1  // 控保主机Goose插件的Can源地址

// 命令码定义
// 上行报文
#define SELF_2_RELAY_MMS_ALL_YAOXIN_STATE_CMD 0x01  // 本插件向MMS和控保发送全遥信订阅报文
#define SELF_2_RELAY_MMS_ALL_ANALOG_CMD       0x10  // 本插件向MMS和控保发送全模拟量报文
// 下行报文
#define RELAY_MMS_2_SELF_ALL_DO_STATE_CMD     0xA0  // MMS和控保向本插件发送全开出报文
#define RELAY_MMS_2_SELF_ALL_DO_CLOSE_CMD     0xA1  // MMS和控保向本插件发送开出动作报文
#define RELAY_MMS_2_SELF_ALL_DO_OPEN_CMD      0xA2  // MMS和控保向本插件发送开出收回报文

//
#define MAX_RELAY_MMS_ETH_REPORT_LENGTH       1024   // 向MMS和控保发送报文长度
#define SEND_RELAY_MMS_REPORT_HEART_TIME_1MS  20000  // 向MMS和控保发送心跳

#define MAX_MMS_SEND_PERIOD                   0x03  // 向控保和MMS发送报文周期

typedef struct
{
    uint8 cfg_flag;
    uint8 relay_mms_cfg_flag;  // 控保配置标志
    uint8 ccd_cfg_flag;        // ccd配置标志
} EACH_VIRTUAL_DI_DO_ROAD_CFG_FLAG_STRUCT;

typedef struct
{
    EACH_VIRTUAL_DI_DO_ROAD_CFG_FLAG_STRUCT Virtual_DI_DO_Road[MAX_VIRTUAL_DI_NUM_IN_BORAD];
} EACH_SLOT_VIRTUAL_CFG_STRUCT;

// 虚拟DI、DO的配置信息
typedef struct
{
    // 虚拟DI、DO插件配置
    EACH_SLOT_VIRTUAL_CFG_STRUCT Virtual_GooseSub_DI_Slot_Boolean_cfg[MAX_VIRTUAL_DICPU_NUMBER];  // GooseSub的虚拟单点开入，用于控保和MMS的输入
    EACH_SLOT_VIRTUAL_CFG_STRUCT Virtual_GooseSub_DI_Slot_Dbpos_cfg[MAX_VIRTUAL_DICPU_NUMBER];    // GooseSub的虚拟双点开入，用于控保和MMS的输入

    EACH_SLOT_VIRTUAL_CFG_STRUCT Virtual_GoosePub_DO_Slot_cfg[MAX_VIRTUAL_DOCPU_NUMBER];  // GoosePub的虚拟开出，用于控保和MMS的输出

    uint32 send_period[MAX_MMS_SEND_PERIOD + 1];  // 发送周期

} RELAY_MMS_CFG_STRUCT;

#define MAX_RELAY_MMS_CPU_NUMBER 8  // 控保主机个数

// 运行标志
typedef struct
{
    uint16 DO_StNum[MAX_RELAY_MMS_CPU_NUMBER];
    uint16 DO_StNum_idle_1ms[MAX_RELAY_MMS_CPU_NUMBER];  // 空闲时间
    uint32 change_send_Relay_mms_DI_Sub_flag;            // 状态改变发送给控保和MMS遥信报文标志
    uint32 change_send_Relay_mms_Analog_Sub_flag;        // 数值改变发送给控保和MMS模拟量报文标志
    uint32 send_Relay_mms_DI_Sub_time_1ms;               // 发送给控保和MMS遥信报文计时
    uint32 send_Relay_mms_Analog_Sub_time_1ms;           // 发送给控保和MMS模拟量报文计时
    uint32 send_DI_period_time_ID;                       // 发送DI时间长度
} RELAY_MMS_RUN_INF_STRUCT;

void init_relay_mms_prog(void);

extern RELAY_MMS_CFG_STRUCT     Relay_mms_cfg;      // MMS和控保发送点配置信息
extern RELAY_MMS_RUN_INF_STRUCT Relay_mms_run_inf;  // MMS和控保发送点运行信息

int8 send_2_relay_mms_net_main_1ms_int(void);

#endif
