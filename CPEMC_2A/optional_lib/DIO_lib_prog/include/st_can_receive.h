#ifndef __ST_CAN_RECEIVE_H_
#define __ST_CAN_RECEIVE_H_                    1

// 接收队列标志

#define CAN0_INT_REC_QUEUE_FLAG                0x11  // CAN0中断队列接收标志
#define CAN1_LOOP_REC_QUEUE_FLAG               0x12  // CAN1循环队列接收标志
#define CAN1_INT_REC_QUEUE_FLAG                0x13  // CAN1中断队列接收标志

// SOE报文序号偏移量
#define DI_DO_SLOT_SOE_REPORT_ID_OFFSET        1   // DI、DO的SOE报文序号偏移量
#define DI_DO_SLOT_SOE_REPEAT_DELAY_TIME_500MS 500  // DI、DO的SOE重复报文确认延时
// CAN网判重发
typedef struct
{
    uint32_t delay_time;   // 延时
    uint8_t  can_code_ID;  // Can码命令码
    uint8_t  report_ID;    // 报文序号
} CAN_REPEAT_REPORT_STRUCT;


#define MAX_CAN_SOCKET_LENGTH         260  // 最大CAN的SOCKET报文长度256

// 此处为帧ID结构，不包含帧信息（如扩展帧\标准帧标识，远程帧\数据帧标识）
typedef struct
{
    uint32_t order_code : 8;     // 命令码 ID28~ID21	此处为最低位
    uint32_t Dest_can_addr : 7;  // CAN目的地址 ID20~ID14
    uint32_t Src_can_addr : 7;   // CAN源地址 ID13~ID7
    uint32_t Bak : 1;            // 备用 ID6
    uint32_t continue_flag : 1;  // 续帧标志 ID5
    uint32_t socket_ID : 5;      // 帧序号   ID4~ID0
    uint32_t null_X : 3;         // 空	            此处为最高位
} CAN_EXTENDER_ID_STRUCT;

typedef struct
{
    uint32_t rec_report_len;        // 接收报文长度
    uint32_t expect_rec_socket_ID;  // 下次希望接收的socket序号
    uint32_t can_extender_ID;       // 扩展的ID序号
    uint32_t rec_can_order_code;    // 接收Can网报文命令码
    uint8_t  can_buff[MAX_CAN_SOCKET_LENGTH];
} ALL_CAN_REC_SOCKET_REPORT_STRUCT;


typedef struct
{
    uint32_t start_time;
    uint32_t DO_Register_task_20s;  // 向DO插件发送注册报文
	uint32_t DO_send_Register_first_flag;	//第1次发送，连发4次
	uint32_t DO_send_Register_flag;			//已发送DO的注册报文
} DIO_TASK_TIME_STRUCT;


extern DIO_TASK_TIME_STRUCT DIO_task_time;
extern ALL_CAN_REC_SOCKET_REPORT_STRUCT all_can0_int_rec_socket_report[CPU_2_DIO_CAN_GROUP_ID];   // CAN0接收中断整帧报文
extern ALL_CAN_REC_SOCKET_REPORT_STRUCT all_can1_loop_rec_socket_report[CPU_2_DIO_CAN_GROUP_ID];  // CAN1接收循环整帧报文
extern ALL_CAN_REC_SOCKET_REPORT_STRUCT all_can1_int_rec_socket_report[CPU_2_DIO_CAN_GROUP_ID];   // CAN1接收中断整帧报文
extern CAN_REPEAT_REPORT_STRUCT         can_repeat_report[MAIN_CTRL_CPU_BASE_CAN_ID];

int8_t app_handle_loop_can1_socket(uint8_t DIO_Src_Can_ID);

int8_t app_handle_int_can_socket(uint8_t Can_App_ID, uint8_t DIO_Src_Can_ID);
bool rec_can0_callback_prog(each_can_report_t *p_can_Info);
bool rec_can1_callback_prog(each_can_report_t *p_can_Info);
void add_can_repeat_time_1ms(void);
void handle_DIO_Can_MsInttask_main(void);

#endif