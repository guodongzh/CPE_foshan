#ifndef __DIO_QUEUE_PROG_H_
#define __DIO_QUEUE_PROG_H_                               1

#define MAIN_LOOP_TASK                                    1  // 循环处理任务
#define INT_1MS_TASK                                      2  // 1ms中断处理任务

#define MAX_DIO_CONTROL_CAN_SOCKET_LENGTH                 24  // 报文长度最长为17Byte
#define MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER           80  // 接收DIO控制队列深度


// 每个控制帧队列
typedef struct
{
    uint8_t  int_handle_flag;                                 // 中断程序处理指针
    uint32_t can_efid;                                        // 扩展CAN的ID 接收29Bit的ID
    uint8_t  Can_net_ID;                                      // can网序号
    uint8_t  socket_len;                                      // 数据长度
    uint8_t  socket_buff[MAX_DIO_CONTROL_CAN_SOCKET_LENGTH];  // 接收到的数据
} EACH_DIO_CONTROL_CAN_SOCKET_STRUCT;

// DIO插件中断处理报文队列（Can_Code<80H)
typedef struct
{
    uint8_t                              socket_wr_p;     // 写指针
    uint8_t                              socket_rd_int;   // 中断读指针
    uint8_t                              socket_rd_loop;  // 循环读指针
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT DIO_control_can_socket[MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER];
} REC_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT;


extern REC_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT           rec_DIO_control_can_socket_queue;            // 接收DIO的socket的队列

void push_rec_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src);
int8_t pop_rec_DIO_control_can_socket_queue(uint8_t task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest);

#endif