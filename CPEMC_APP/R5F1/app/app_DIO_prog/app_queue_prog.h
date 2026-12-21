#ifndef __APP_QUEUE_PROG_H_
#define __APP_QUEUE_PROG_H_                               1

#define MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER    10  // 工具发送DIO控制队列深度
#define MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER 80  // GooseSub发送DIO控制队列深度
#define MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER    10  // Logic发送DIO控制队列深度

// 工具发送DIO插件中断处理报文队列（Can_Code<80H)
typedef struct
{
    uint8                              socket_wr_p;     // 写指针
    uint8                              socket_rd_int;   // 中断读指针
    uint8                              socket_rd_loop;  // 循环读指针
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT DIO_control_can_socket[MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER];
} TOOLS_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT;

// Logic发送DIO插件中断处理报文队列（Can_Code<80H)
typedef struct
{
    uint8                              socket_wr_p;     // 写指针
    uint8                              socket_rd_int;   // 中断读指针
    uint8                              socket_rd_loop;  // 循环读指针
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT DIO_control_can_socket[MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER];
} LOGIC_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT;

// GooseSub发送DIO插件中断处理报文队列（Can_Code<80H)
typedef struct
{
    uint8                              socket_wr_p;     // 写指针
    uint8                              socket_rd_int;   // 中断读指针
    uint8                              socket_rd_loop;  // 循环读指针
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT DIO_control_can_socket[MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER];
} GOOSESUB_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT;

extern TOOLS_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    Tools_send_DIO_control_can_socket_queue;     // 工具发送给DIO的socket的队列
extern GOOSESUB_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT GooseSub_send_DIO_control_can_socket_queue;  // GooseSub发送给DIO的socket的队列
extern LOGIC_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    Logic_send_DIO_control_can_socket_queue;     // 逻辑发送给DIO的socket的队列

extern TOOLS_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    qd_Tools_send_DIO_control_can_socket_queue;     // 工具发送给DIO的socket的队列
extern GOOSESUB_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT qd_GooseSub_send_DIO_control_can_socket_queue;  // GooseSub发送给DIO的socket的队列
extern LOGIC_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    qd_Logic_send_DIO_control_can_socket_queue;     // 逻辑发送给DIO的socket的队列

int8 Send_Can1_DIO_2_tools_net_prog(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report);
void push_Tools_send_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8 pop_Tools_send_DIO_control_can_socket_queue(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);
void push_Tools_send_DIO_control_can_socket_queue_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8 pop_Tools_send_DIO_control_can_socket_queue_qd(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);
void push_GooseSub_send_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8 pop_GooseSub_send_DIO_control_can_socket_queue(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);
void push_GooseSub_send_DIO_control_can_socket_queue_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8 pop_GooseSub_send_DIO_control_can_socket_queue_qd(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);
void push_Logic_send_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8 pop_Logic_send_DIO_control_can_socket_queue(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);
void push_Logic_send_DIO_control_can_socket_queue_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8 pop_Logic_send_DIO_control_can_socket_queue_qd(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);

#endif