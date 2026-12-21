#include "../app_common_prog/must_all_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))

TOOLS_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    Tools_send_DIO_control_can_socket_queue;     // 工具发送给DIO的socket的队列
GOOSESUB_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT GooseSub_send_DIO_control_can_socket_queue;  // GooseSub发送给DIO的socket的队列
LOGIC_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    Logic_send_DIO_control_can_socket_queue;     // 逻辑发送给DIO的socket的队列

TOOLS_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    qd_Tools_send_DIO_control_can_socket_queue;     // 工具发送给DIO的socket的队列
GOOSESUB_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT qd_GooseSub_send_DIO_control_can_socket_queue;  // GooseSub发送给DIO的socket的队列
LOGIC_SEND_DIO_CONTROL_CAN_SOCKET_QUEUE_STRUCT    qd_Logic_send_DIO_control_can_socket_queue;     // 逻辑发送给DIO的socket的队列

// ######################################################################################
void init_queue_prog(void)
{
    memset((char *)&Tools_send_DIO_control_can_socket_queue, 0, sizeof(Tools_send_DIO_control_can_socket_queue));
    memset((char *)&GooseSub_send_DIO_control_can_socket_queue, 0, sizeof(GooseSub_send_DIO_control_can_socket_queue));
    memset((char *)&Logic_send_DIO_control_can_socket_queue, 0, sizeof(Logic_send_DIO_control_can_socket_queue));

    memset((char *)&qd_Tools_send_DIO_control_can_socket_queue, 0, sizeof(qd_Tools_send_DIO_control_can_socket_queue));
    memset((char *)&qd_GooseSub_send_DIO_control_can_socket_queue, 0, sizeof(qd_GooseSub_send_DIO_control_can_socket_queue));
    memset((char *)&qd_Logic_send_DIO_control_can_socket_queue, 0, sizeof(qd_Logic_send_DIO_control_can_socket_queue));

}


// ##################################################################################################
//		工具队列
// #################################################################################################
// 压入工具发送DIO的socket的队列
void push_Tools_send_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (Tools_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        Tools_send_DIO_control_can_socket_queue.socket_wr_p    = 0;
        Tools_send_DIO_control_can_socket_queue.socket_rd_int  = 0;
        Tools_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_can_comm_state_monitor_inf->send_err_locate         = 40;
        p_each_can_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest =
        &Tools_send_DIO_control_can_socket_queue.DIO_control_can_socket[Tools_send_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)p_each_DIO_control_can_socket_dest, (char *)p_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    Tools_send_DIO_control_can_socket_queue.socket_wr_p++;
    if (Tools_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        Tools_send_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 从工具发送DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8 pop_Tools_send_DIO_control_can_socket_queue(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (task_flag == INT_1MS_TASK)
    {
        rec_socket_rd_p = Tools_send_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Tools_send_DIO_control_can_socket_queue.socket_rd_int = Tools_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate        = 41;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == Tools_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &Tools_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 清中断处理标志
            Tools_send_DIO_control_can_socket_queue.socket_rd_int++;
            if (Tools_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                Tools_send_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_can_comm_state_monitor_inf->send_err_locate = 42;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        memcpy((char *)p_DIO_control_can_socket_dest, (char *)p_each_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        Tools_send_DIO_control_can_socket_queue.socket_rd_int++;
        if (Tools_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Tools_send_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {
        rec_socket_rd_p = Tools_send_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Tools_send_DIO_control_can_socket_queue.socket_rd_loop = Tools_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate         = 43;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == Tools_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &Tools_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        memcpy((char *)p_DIO_control_can_socket_dest, (char *)p_each_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));

        Tools_send_DIO_control_can_socket_queue.socket_rd_loop++;
        if (Tools_send_DIO_control_can_socket_queue.socket_rd_loop >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Tools_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return TRUE;
}

// 启动压入工具发送DIO的socket的队列
void push_Tools_send_DIO_control_can_socket_queue_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p    = 0;
        qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int  = 0;
        qd_Tools_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_can_comm_state_monitor_inf->send_err_locate            = 44;
        p_each_can_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest =
        &qd_Tools_send_DIO_control_can_socket_queue.DIO_control_can_socket[qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)p_each_DIO_control_can_socket_dest, (char *)p_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p++;
    if (qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 启动从工具发送DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8 pop_Tools_send_DIO_control_can_socket_queue_qd(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (task_flag == INT_1MS_TASK)
    {
        rec_socket_rd_p = qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int = qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate           = 45;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &qd_Tools_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 清中断处理标志
            qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int++;
            if (qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_can_comm_state_monitor_inf->send_err_locate = 46;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        memcpy((char *)p_DIO_control_can_socket_dest, (char *)p_each_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int++;
        if (qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {
        rec_socket_rd_p = qd_Tools_send_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Tools_send_DIO_control_can_socket_queue.socket_rd_loop = qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate            = 47;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &qd_Tools_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        memcpy((char *)p_DIO_control_can_socket_dest, (char *)p_each_DIO_control_can_socket_src, sizeof(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT));

        qd_Tools_send_DIO_control_can_socket_queue.socket_rd_loop++;
        if (qd_Tools_send_DIO_control_can_socket_queue.socket_rd_loop >= MAX_TOOLS_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Tools_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return TRUE;
}

// ##################################################################################################
//		GooseSub队列
// #################################################################################################
// 压入GooseSub发送DIO的socket的队列
void push_GooseSub_send_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (GooseSub_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {  // 越界
        GooseSub_send_DIO_control_can_socket_queue.socket_wr_p    = 0;
        GooseSub_send_DIO_control_can_socket_queue.socket_rd_int  = 0;
        GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_can_comm_state_monitor_inf->send_err_locate            = 50;
        p_each_can_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest =
        &GooseSub_send_DIO_control_can_socket_queue.DIO_control_can_socket[GooseSub_send_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)&p_each_DIO_control_can_socket_dest->socket_buff[0],
           (char *)&p_DIO_control_can_socket_src->socket_buff[0],
           MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    GooseSub_send_DIO_control_can_socket_queue.socket_wr_p++;
    if (GooseSub_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        GooseSub_send_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 从GooseSub发送DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8 pop_GooseSub_send_DIO_control_can_socket_queue(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{

    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (task_flag == INT_1MS_TASK)
    {
        rec_socket_rd_p = GooseSub_send_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            GooseSub_send_DIO_control_can_socket_queue.socket_rd_int = GooseSub_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate           = 51;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == GooseSub_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &GooseSub_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
            GooseSub_send_DIO_control_can_socket_queue.socket_rd_int++;
            if (GooseSub_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                GooseSub_send_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_can_comm_state_monitor_inf->send_err_locate = 52;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        GooseSub_send_DIO_control_can_socket_queue.socket_rd_int++;
        if (GooseSub_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            GooseSub_send_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {
        rec_socket_rd_p = GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop = GooseSub_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate            = 53;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == GooseSub_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &GooseSub_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);

        GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop++;
        if (GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return TRUE;
}

// 启动压入GooseSub发送DIO的socket的队列
void push_GooseSub_send_DIO_control_can_socket_queue_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {  // 越界
        qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p    = 0;
        qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int  = 0;
        qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_can_comm_state_monitor_inf->send_err_locate               = 54;
        p_each_can_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest =
        &qd_GooseSub_send_DIO_control_can_socket_queue.DIO_control_can_socket[qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)&p_each_DIO_control_can_socket_dest->socket_buff[0],
           (char *)&p_DIO_control_can_socket_src->socket_buff[0],
           MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p++;
    if (qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 从GooseSub发送DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8 pop_GooseSub_send_DIO_control_can_socket_queue_qd(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{

    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (task_flag == INT_1MS_TASK)
    {
        rec_socket_rd_p = qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int = qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate              = 55;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &qd_GooseSub_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
            qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int++;
            if (qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_can_comm_state_monitor_inf->send_err_locate = 56;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int++;
        if (qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {
        rec_socket_rd_p = qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop = qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate               = 57;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &qd_GooseSub_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];
        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);

        qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop++;
        if (qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop >= MAX_GOOSESUB_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return TRUE;
}

// ##################################################################################################
//		逻辑队列
// #################################################################################################
// 压入Logic发送DIO的socket的队列
void push_Logic_send_DIO_control_can_socket_queue(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (Logic_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        Logic_send_DIO_control_can_socket_queue.socket_wr_p    = 0;
        Logic_send_DIO_control_can_socket_queue.socket_rd_int  = 0;
        Logic_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_can_comm_state_monitor_inf->send_err_locate         = 60;
        p_each_can_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest =
        &Logic_send_DIO_control_can_socket_queue.DIO_control_can_socket[Logic_send_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)&p_each_DIO_control_can_socket_dest->socket_buff[0],
           (char *)&p_DIO_control_can_socket_src->socket_buff[0],
           MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    Logic_send_DIO_control_can_socket_queue.socket_wr_p++;
    if (Logic_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        Logic_send_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 从Logic发送DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8 pop_Logic_send_DIO_control_can_socket_queue(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{

    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (task_flag == INT_1MS_TASK)
    {
        rec_socket_rd_p = Logic_send_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Logic_send_DIO_control_can_socket_queue.socket_rd_int = Logic_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate        = 61;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == Logic_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &Logic_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];

        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
            Logic_send_DIO_control_can_socket_queue.socket_rd_int++;
            if (Logic_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                Logic_send_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_can_comm_state_monitor_inf->send_err_locate = 62;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        Logic_send_DIO_control_can_socket_queue.socket_rd_int++;
        if (Logic_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Logic_send_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {
        rec_socket_rd_p = Logic_send_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Logic_send_DIO_control_can_socket_queue.socket_rd_loop = Logic_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate         = 63;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == Logic_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &Logic_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];

        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);

        Logic_send_DIO_control_can_socket_queue.socket_rd_loop++;
        if (Logic_send_DIO_control_can_socket_queue.socket_rd_loop >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            Logic_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return TRUE;
}

// 压入Logic发送DIO的socket的队列
void push_Logic_send_DIO_control_can_socket_queue_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_src)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_dest;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p    = 0;
        qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int  = 0;
        qd_Logic_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        p_each_can_comm_state_monitor_inf->send_err_locate            = 64;
        p_each_can_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_DIO_control_can_socket_dest =
        &qd_Logic_send_DIO_control_can_socket_queue.DIO_control_can_socket[qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p];

    memcpy((char *)&p_each_DIO_control_can_socket_dest->socket_buff[0],
           (char *)&p_DIO_control_can_socket_src->socket_buff[0],
           MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
    p_each_DIO_control_can_socket_dest->int_handle_flag = SWITCH_ON;  // 置中断处理标志

    qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p++;
    if (qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
    {
        qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p = 0;
    }
}

// 从Logic发送DIO的socket的队列中取数
// task_int_flag:任务处理标志，MAIN_LOOP_TASK--循环队列处理 INT_1MS_TASK--1ms中断队列处理
int8 pop_Logic_send_DIO_control_can_socket_queue_qd(uint8 task_flag, EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_DIO_control_can_socket_dest)
{

    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_each_DIO_control_can_socket_src;
    uint8                               rec_socket_rd_p;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;

    p_each_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];

    if (task_flag == INT_1MS_TASK)
    {
        rec_socket_rd_p = qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int;
        if (rec_socket_rd_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int = qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate           = 65;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &qd_Logic_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];

        if (p_each_DIO_control_can_socket_src->int_handle_flag != SWITCH_ON)
        {
            p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
            qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int++;
            if (qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
            {
                qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int = 0;
            }
            p_each_can_comm_state_monitor_inf->send_err_locate = 66;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
        p_each_DIO_control_can_socket_src->int_handle_flag = 0;  // 置中断处理标志
        qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int++;
        if (qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Logic_send_DIO_control_can_socket_queue.socket_rd_int = 0;
        }
    }
    else
    {
        rec_socket_rd_p = qd_Logic_send_DIO_control_can_socket_queue.socket_rd_loop;
        if (rec_socket_rd_p >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Logic_send_DIO_control_can_socket_queue.socket_rd_loop = qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p;
            p_each_can_comm_state_monitor_inf->send_err_locate            = 67;
            p_each_can_comm_state_monitor_inf->send_socket_err_number++;
            return FALSE;
        }
        if (rec_socket_rd_p == qd_Logic_send_DIO_control_can_socket_queue.socket_wr_p)
        {  // 空
            return FALSE;
        }
        p_each_DIO_control_can_socket_src = &qd_Logic_send_DIO_control_can_socket_queue.DIO_control_can_socket[rec_socket_rd_p];

        memcpy((char *)&p_DIO_control_can_socket_dest->socket_buff[0],
               (char *)&p_each_DIO_control_can_socket_src->socket_buff[0],
               MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);

        qd_Logic_send_DIO_control_can_socket_queue.socket_rd_loop++;
        if (qd_Logic_send_DIO_control_can_socket_queue.socket_rd_loop >= MAX_LOGIC_SEND_DIO_CONTROL_SOCKET_QUEUE_NUMBER)
        {
            qd_Logic_send_DIO_control_can_socket_queue.socket_rd_loop = 0;
        }
    }

    return TRUE;
}
#endif