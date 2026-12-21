
#include	"../include/all_DIO_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
REC_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT rec_DIO_control_can_socket_queue;  // 接收DIO的socket的队列

// ########################################################################################
//		接收DIO的SOE报文队列
// ########################################################################################
// 压入接收DIO的socket的队列
void push_rec_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
    if (rec_DIO_control_can_socket_queue.socket_wr_p >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        rec_DIO_control_can_socket_queue.socket_wr_p    = 0;
        rec_DIO_control_can_socket_queue.socket_rd_int  = 0;
        rec_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_comm_state_monitor_inf->rec_err_locate   = 20;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest = &rec_DIO_control_can_socket_queue.DIO_control_can_socket[rec_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)p_each_DIO_control_can_socket_dest, (char *)p_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    rec_DIO_control_can_socket_queue.socket_wr_p++;
    if (rec_DIO_control_can_socket_queue.socket_wr_p >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        rec_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 从接收DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8_t pop_rec_DIO_control_can_socket_queue(uint8_t task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{

    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8_t                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
    if (task_flag == INT_1MS_TASK)
    {  // 中断处理任务
        rec_socket_rd_p = rec_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            rec_DIO_control_can_socket_queue.socket_rd_int = rec_DIO_control_can_socket_queue.socket_wr_p;
            p_each_comm_state_monitor_inf->rec_err_locate  = 21;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            return false;
        }
        if (rec_socket_rd_p == rec_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return false;
        }
        p_each_DIO_control_can_socket_src = &rec_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
            rec_DIO_control_can_socket_queue.socket_rd_int++;
            if (rec_DIO_control_can_socket_queue.socket_rd_int >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                rec_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_comm_state_monitor_inf->rec_err_locate = 22;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            return false;
        }
        memcpy((char *)p_DIO_control_can_socket_dest, (char *)p_each_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        rec_DIO_control_can_socket_queue.socket_rd_int++;
        if (rec_DIO_control_can_socket_queue.socket_rd_int >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            rec_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {  // 循环处理任务
        rec_socket_rd_p = rec_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            rec_DIO_control_can_socket_queue.socket_rd_loop = rec_DIO_control_can_socket_queue.socket_wr_p;
            p_each_comm_state_monitor_inf->rec_err_locate   = 23;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            return false;
        }
        if (rec_socket_rd_p == rec_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return false;
        }
        p_each_DIO_control_can_socket_src = &rec_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        memcpy((char *)p_DIO_control_can_socket_dest, (char *)p_each_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));

        rec_DIO_control_can_socket_queue.socket_rd_loop++;
        if (rec_DIO_control_can_socket_queue.socket_rd_loop >= MAX_REC_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            rec_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return true;
}


#endif