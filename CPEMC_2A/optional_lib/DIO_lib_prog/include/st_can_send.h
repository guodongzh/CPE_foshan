#ifndef __ST_CAN_SEND_H_
#define __ST_CAN_SEND_H_                 1



#define CAN0_INT_SEND_QUEUE_FLAG         1  // CAN0中断发送标志
#define CAN1_LOOP_SEND_QUEUE_FLAG        2  // CAN1循环发送标志
#define CAN1_INT_SEND_QUEUE_FLAG         3  // CAN1中断发送标志
#define CAN2_LOOP_SEND_QUEUE_FLAG        4  // CAN1循环发送标志

#define MAX_APP_16BYTE_CAN_BUFF_LENGTH   16  // CAN网中断发送缓存区长度

#define MAX_APP_16BYTE_CAN_SOCKET_NUMBER 0x3f  // CAN网中断发送SOCKET帧数

// 应用层CAN网中断发送
typedef struct
{
    uint32_t can_extender_ID;  // Can_ID 号
    uint32_t send_len;         // 发送长度
    uint8_t  send_buff[MAX_APP_16BYTE_CAN_BUFF_LENGTH];
} EACH_APP_16BYTE_SEND_BUFF_STRUCT;

typedef struct
{
    uint16_t                           rd_p;  // 读指针
    uint16_t                           wr_p;  // 写指针
    EACH_APP_16BYTE_SEND_BUFF_STRUCT app_send_can_socket[MAX_APP_16BYTE_CAN_SOCKET_NUMBER + 1];
} ALL_APP_16BYTE_SEND_SOCKET_STRUCT;

// 循环任务Can应用队列发送
#define MAX_APP_256BYTE_CAN_BUFF_LENGTH 256

typedef struct
{
    uint32_t can_extender_ID;  // Can_ID 号
    uint32_t send_len;         // 发送长度
    uint8_t  send_buff[MAX_APP_256BYTE_CAN_BUFF_LENGTH];
} EACH_APP_256BYTE_SEND_BUFF_STRUCT;

#define MAX_APP_256BYTE_CAN_SOCKET_NUMBER 0x03

typedef struct
{
    uint16_t                            rd_p;  // 读指针
    uint16_t                            wr_p;  // 写指针
    EACH_APP_256BYTE_SEND_BUFF_STRUCT app_send_can_socket[MAX_APP_256BYTE_CAN_SOCKET_NUMBER + 1];
} ALL_APP_256BYTE_SEND_SOCKET_STRUCT;

extern	uint8_t     F6F7Seq[15];

extern ALL_APP_16BYTE_SEND_SOCKET_STRUCT  all_app_int_send_socket[CAN1_APP_ID + 1];
extern ALL_APP_256BYTE_SEND_SOCKET_STRUCT all_app_loop_send_socket_can1;  // can1网应用发送队列

void Can0_1_send_hard_int_task(void);
int8_t input_can_long_report_2_can_send_queue(uint8_t *p_send_buff, uint32_t send_len, uint32_t can_extender_ID, uint8_t can_queue_flag);
int8_t judge_can_queue_busy(uint8_t can_queue_flag);
void app_input_can1_loop_socket(EACH_APP_256BYTE_SEND_BUFF_STRUCT *p_app_int_send_buff_src);
void Send_Do_Start(uint8_t DoSq, uint8_t GrpNo, uint8_t NoInGrp_new, uint8_t SrcCanID, uint8_t DestCanID);
void Send_Do_Reset(uint8_t DoSq, uint8_t GrpNo, uint8_t NoInGrp_new, uint8_t SrcCanID, uint8_t DestCanID);
void app_Switch_Start_Relay_qd(uint8_t QdSq, uint8_t qd_state, uint8_t SrcCanID, uint8_t DestCanID);
void Send_Do_Slot_Register(uint8_t SrcCanID, uint8_t DestCanID);
void send_ask_slot_ver_prog(uint8_t SrcCanID, uint8_t DestCanID, uint8_t Yaoxin_Voltage_Level);
void app_input_can_int_socket(EACH_APP_16BYTE_SEND_BUFF_STRUCT *p_app_int_send_buff_src, uint8_t Can_ID);
void send_set_DI_Slot_shake_time_prog(uint8_t SrcCanID, uint8_t DestCanID, SET_DI_SLOT_SHAKE_TIME_STRUCT *p_DI_shake_time);

#endif