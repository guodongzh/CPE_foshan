#ifndef __DIO_ALARM_H_
#define __DIO_ALARM_H_     1

#define	DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME		ALARM_DELAY_LONG_51			//DIO插件单网断链告警延时
#define	DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME		ALARM_DELAY_MID_31			//DIO插件双网断链告警延时

typedef struct
{
    uint32_t                              all_slot_break_flag;             // 插件断链标志
    uint32_t                              all_slot_single_can_break_flag;  // 插件告警标志
    uint32_t                              all_slot_Can0_single_break_flag;		//Can0单网断链
    uint32_t                              all_slot_Can1_single_break_flag;		//Can1单网断链
    uint32_t                              all_slot_Can01_double_break_flag;		//Can01双网断链
    uint32_t                              all_slot_alm_flag;
    uint32_t                              all_DI_slot_location_err_flag;
    uint32_t                              all_DO_slot_location_err_flag;
}ALL_SLOT_ALARM_FLAG_STRUCT;

//装置告警位定义

#define DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM			8  // DIO插件Can0单网断链
#define DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM			9  // DIO插件Can1单网断链
#define DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM		10  // DIO插件Can01双网断链
#define DIO_LIB_EQU_ALARM_ST_DIO_SLOT_ALM                11  // DIO插件告警
#define	DIO_LIB_EQU_ALARM_ST_DI_SLOT_ERR_ALM			 12		//DI插件异常
#define	DIO_LIB_EQU_ALARM_ST_DO_SLOT_ERR_ALM			 13		//DO插件异常
#define	DIO_LIB_EQU_ALARM_ST_AI_SLOT_ERR_ALM			 14		//AI插件异常
#define	DIO_LIB_EQU_ALARM_ST_OP_SLOT_ERR_ALM			 15		//OP插件异常
#define DIO_LIB_EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR       16  // 启动DI插件位置异常
#define DIO_LIB_EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR   17  // 外部启动DO插件位置异常
#define DIO_LIB_EQU_ALARM_ST_CAN0_SINGLE_BREAK_ALM       17  // Can0单网断链
#define DIO_LIB_EQU_ALARM_ST_CAN1_SINGLE_BREAK_ALM       18  // Can1单网断链
#define DIO_LIB_EQU_ALARM_ST_CAN01_DOUBLE_BREAK_ALM      19  // Can01双网断链


#define MAX_DIO_ALARM_ITEM_NUMBER               150  // 告警条数
// 装置内部通讯类
#define DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM                   21  // CAN0网CPU通讯中断
#define DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM                   22  // CAN1网CPU通讯中断
#define DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM                  23  // CAN01双网CPU通讯中断

// 插件类(40~49)
#define DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM                    40  // DIO插件告警
#define DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK       41  // DIO插件单网断链
#define DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK              42  // DIO插件断链
#define DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR             43  // DIO插件位置异常,带启动DI、经启动DO

#define DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER					 76  // 操作电源消失
#define DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM        77  // 控制回路断线

extern uint8_t DevAlmState_DIO_lib[MAX_DIO_ALARM_ITEM_NUMBER + 1];
extern uint8_t DevAlmStateChg_DIO_lib[MAX_DIO_ALARM_ITEM_NUMBER + 1];

#endif