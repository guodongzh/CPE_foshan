#ifndef __CAN_CONST_DEFINE_H_
#define __CAN_CONST_DEFINE_H_                  1

#define CAN0_APP_ID                            0
#define CAN1_APP_ID                            1
#define CAN2_APP_ID                            2  // 面板

#define MAX_CAN_NET_NUMBER		CAN2_APP_ID + 1  // 最大CAN网个数

// CAN地址
#define DO_BASE_CAN_ID                         0x01  // DO插件CAN基地址(11个）
#define DI_BASE_CAN_ID                         0x0C  // DI插件CAN基地址（11个）
#define AI_BASE_CAN_ID                         0x17  // 直流小信号插件CAN基地址（6个17H~1CH）
#define AO_BASE_CAN_ID                         0x1D  // 4~20mA输出插件CAN基地址（6个1DH~22H）
#define PUR_BASE_CAN_ID                        0x23  // PUR插件CAN基地址（6个23H~28H）
#define OP_BASE_CAN_ID                         0x29  // 操作插件CAN基地址（6个29H~2EH）

#define CPU_2_DIO_CAN_GROUP_ID                 0x3F  // 主控CPU发给DIO组播

#define MMI_CPU_CAN_ID                         0x40                           // MMI面板
#define MAIN_CTRL_CPU_BASE_CAN_ID              0x41                           // 主控CPU基地址 41H~70H
#define ST_MAIN_CTRL_CORE1_CAN_ID              (MAIN_CTRL_CPU_BASE_CAN_ID + 1)  // 智能终端主控Core1的Can地址

#define MONITOR_TOOLS_CAN_ID                   0x7D  // 调试工具
#define DIO_2_CPU_CAN_GROUP_ID                 0x7E  // DIO发给主控CPU组播
#define CAN_BROADCAST_ID                       0x7F  // CAN广播地址

//各插件类型
#define MCTRL_SLOT_TYPE						   0x10	  //主控插件
#define DI_SLOT_TYPE                           0x20  // DI插件类型
#define DO_SLOT_TYPE                           0x30  // DO插件类型
#define AI_SLOT_TYPE                           0x40  // AI插件类型
#define	OP_SLOT_TYPE						   0x50	 // OP插件类型
#define	AO_SLOT_TYPE						   0x60	 // AO插件类型
#define MMI_SLOT_TYPE                          0x70  // MMI插件类型


// CAN命令
#define CAN_CODE_INT_DO_REC_OUT_CLOSE          0x01  // 开出动作报文
#define CAN_CODE_INT_DO_REC_OUT_OPEN           0x02  // 开出收回报文
#define CAN_CODE_INT_DI_REC_QD                 0x03  // 启动和收回报文
#define CAN_CODE_INT_DO_REC_REGISTER           0x04  // 主控CPU向DO注册开出功能
#define CAN_CODE_INT_DIO_REC_ASK_VER           0x05  // 主控发送召唤各插件的版本和CRC、重启信息

#define CAN_CODE_INT_DIO_SETTING_DI_SHAKE_TIME 0x07  // 主控发送设置DI插件去抖延时
#define CAN_CODE_INT_TIME_CMD                  0x08  // CAN网主控对时报文

#define CAN_CODE_INT_DI_SEND_SOE               0x11  // 开入SOE报文
#define CAN_CODE_INT_DO_SEND_OUT_STATE_SOE     0x12  // 开出继电器接点返校状态/开出逻辑状态
#define CAN_CODE_INT_DIOT_SEND_RESTART         0x13  // 各插件发送CPU热获冷重启报文(复位）

#define CAN_CODE_MMI_REC_LAMP_CHANGE           0x21  // 发送给MMI灯变位报文
#define CAN_CODE_MMI_REC_LAMP_STATE            0x22  // 发送给MMI灯状态报文

#define CAN_CODE_MMI_SEND_RESET                0x31  // MMI发送复位按钮按下报文
#define CAN_CODE_MMI_SEND_HEART                0x32  // MMI发送心跳报文

#define CAN_CODE_LOOP_TASK_OFFSET              0x80  // CAN循环处理命令偏移

#define CAN_CODE_LOOP_AI_SEND_VAL              0x83  // AI模拟量插件采样值报文

#define CAN_CODE_LOOP_TOOLS_2_CPU_DOWN_CMD     0x90  // 工具下行给CPU命令
#define CAN_CODE_LOOP_DOWNRADE_CMD             0x92  // 远程升级下行命令

#define CAN_CODE_LOOP_CPU_2_TOOLS_UP_CMD       0xA0  // CPU上行给工具命令
#define CAN_CODE_LOOP_UPGRADE_CMD              0xA2  // 远程升级上行命令


// 各插件容量定义

// DI插件的定义
#define MAX_DICPU_NUM                       11  // 最大DI插件数
#define MAX_DI_NUM_IN_BOARD                 27  // 每个DI插件的开入个数

#define	MAX_OPCPU_NUM						3	//最大OP插件数
#define MAX_OP_NUM_IN_BOARD                 27  // 每个OP插件的开入个数

// DO插件定义
#define MAX_DOCPU_NUM                       11  // 物理开出及其虚拟开出板的总CPU数
#define MAX_DO_NUM_IN_BOARD                 14  // 每个DO插件的开出个数
#define MAX_DO_GROUP_CAN_RPT                2   // CAN报文开出最大组数，每组8个开出


// AI插件定义
#define MAX_AICPU_NUM                       6  // 物理直流输入AI板的总CPU数
#define MAX_AI_NUM_IN_BOARD                 14  // 每个AI插件的直流个数

// AO插件定义
#define MAX_AOCPU_NUM                       6  // 物理直流输出AO板的总CPU数
#define MAX_AO_NUM_IN_BOARD                 14  // 每个AO插件的直流个数

#endif