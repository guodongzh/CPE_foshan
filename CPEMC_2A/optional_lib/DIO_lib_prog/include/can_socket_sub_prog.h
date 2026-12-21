#ifndef __CAN_SOCKET_SUB_PROG_H_
#define __CAN_SOCKET_SUB_PROG_H_  1

// 队列数
#define MAX_CAN_REC_QUEUE_NUMBER  80  // 最大CAN接收队列处理数
#define MAX_CAN_SEND_QUEUE_NUMBER 40  // 最大CAN发送队列数

#define CAN_EXTENDED_BIT          ((uint32_t)0x00000004U)  // FF-Bit2=1, FT-Bit1 Bit0-保留，扩展帧+数据帧
#define CAN_REMOTE_BIT            ((uint32_t)0x00000002U)  // FT-Bit1=1 远程帧
#define CAN_SEL_EXTENDED_DATA_BIT ((uint32_t)0x00000006U)  // FF=1-扩展, FT=0-数据，扩展帧+数据帧

// ####################################################################################
//					CAN接收定义
// ####################################################################################

typedef struct
{
    uint32_t            can_queue_wr_p;                                // 队列写指针
    uint32_t            can_queue_int_rd_p;                            // 队列中断任务读指针
    uint32_t            can_queue_loop_rd_p;                           // 队列循环任务读指针
    each_can_report_t can_rec_queue_buff[MAX_CAN_REC_QUEUE_NUMBER];  // CAN缓存区
} ALL_CAN_RECEIVE_QUEUE_STRUCT;

// ###################################################################################################
//			CAN发送定义
// ###################################################################################################
// 每个CAN发送帧队列
typedef struct
{
    uint32_t            can_queue_wr_p;                             // 队列写指针
    uint32_t            can_queue_rd_p;                             // 队列读指针
    each_can_report_t can_send_queue[MAX_CAN_SEND_QUEUE_NUMBER];  // CAN缓存区
} ALL_CAN_SEND_QUEUE_STRUCT;

extern ALL_CAN_RECEIVE_QUEUE_STRUCT all_can0_receive_queue;      // CAN0接收帧处理队列
extern ALL_CAN_RECEIVE_QUEUE_STRUCT all_can1_receive_queue;      // CAN1接收帧处理队列
extern ALL_CAN_RECEIVE_QUEUE_STRUCT all_can2_mmi_receive_queue;  // CAN1接收帧处理队列

extern ALL_CAN_SEND_QUEUE_STRUCT all_can0_int_send_queue;
extern ALL_CAN_SEND_QUEUE_STRUCT all_can1_int_send_queue;

void init_CAN_app_param_prog(void);
void input_prog_ver(void);
void app_deal_can_error_prog(uint32_t can_perip);
int8_t app_rec_can_socket_put_together_loop(uint8_t can_queue_flag, uint8_t *p_DIO_Src_Can_ID);
int8_t app_rec_can_socket_put_together_int(uint8_t can_queue_flag, uint8_t *p_DIO_Src_Can_ID);
int8_t app_Can_queue_send_prog(uint32_t can_perip, each_can_report_t *p_can_report);
void check_FPGA_Can_busy_1s(void);
#endif