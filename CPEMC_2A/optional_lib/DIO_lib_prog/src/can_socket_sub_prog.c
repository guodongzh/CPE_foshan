#include	"../include/all_DIO_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
ALL_CAN_RECEIVE_QUEUE_STRUCT all_can0_receive_queue;  // CAN0接收帧处理队列
ALL_CAN_RECEIVE_QUEUE_STRUCT all_can1_receive_queue;  // CAN1接收帧处理队列

// CAN发送缓存区
ALL_CAN_SEND_QUEUE_STRUCT all_can0_int_send_queue;
ALL_CAN_SEND_QUEUE_STRUCT all_can1_int_send_queue;
// ###############################################################
//		DIO库程序版本定义区域
// ##############################################################
#define PROG_VER_HIGH 1
#define PROG_VER_LOW  0
#define PROG_YEAR     25
#define PROG_MON      6
#define PROG_DATE     23
#define PROG_SUM      0x2563

//填写
void input_prog_ver(void)
{
    EQU_EACH_SLOT_VER_INF_STRUCT *p_Equ_each_slot_ver_inf;
	
    memset((char *)&Equ_all_slot_ver_inf, 0, sizeof(Equ_all_slot_ver_inf));
	Equ_all_slot_ver_inf.send_ask_slot_ver_flag      = SWITCH_ON;
    Equ_all_slot_ver_inf.send_ask_slot_restart_delay = 5000;  // 5秒
    Equ_all_slot_ver_inf.send_setting_shake_time_flag  = SWITCH_ON;
    Equ_all_slot_ver_inf.send_setting_shake_time_delay = 6000;  // 6秒

    p_Equ_each_slot_ver_inf                          = &Equ_all_slot_ver_inf.DIO_lib_ver_inf;

    // 填写DIO库程序版本
    p_Equ_each_slot_ver_inf->rec_flag       = SWITCH_ON;
    p_Equ_each_slot_ver_inf->Prog_Ver_High  = PROG_VER_HIGH;  // 大版本号
    p_Equ_each_slot_ver_inf->Prog_Ver_Low   = PROG_VER_LOW;   // 小版本号
    p_Equ_each_slot_ver_inf->Prog_Ver_Ascii = 0;              // 非标版本号，不是非标版本 为0
    p_Equ_each_slot_ver_inf->Prog_year      = PROG_YEAR;      // 程序创建年低
    p_Equ_each_slot_ver_inf->Prog_mon       = PROG_MON;       // 程序创建月
    p_Equ_each_slot_ver_inf->Prog_date      = PROG_DATE;      // 程序创建日
    p_Equ_each_slot_ver_inf->Prog_sum       = PROG_SUM;       // 程序校验和
    p_Equ_each_slot_ver_inf->cfg_sum        = 0;              // 配置校验和
}

void init_CAN_app_param_prog(void)
{
#ifndef	WINNT
    memset(can_rx_shm, 0u, sizeof(can_rx_shm));
    CacheP_wb(can_rx_shm, sizeof(can_rx_shm), CacheP_TYPE_ALLD);
    memset(can_reg_rx_shm, 0u, sizeof(can_reg_rx_shm));
    CacheP_wb(can_reg_rx_shm, sizeof(can_reg_rx_shm), CacheP_TYPE_ALLD);
#endif

	memset(&DIO_task_time,0,sizeof(DIO_task_time));
	memset(&all_DIO_comm_state_monitor_inf,0,sizeof(all_DIO_comm_state_monitor_inf));
    // CAN接收缓存区初始化
    memset((char *)&all_can0_receive_queue, 0, sizeof(all_can0_receive_queue));
    memset((char *)&all_can1_receive_queue, 0, sizeof(all_can1_receive_queue));

    memset((char *)&all_can0_int_rec_socket_report, 0, sizeof(all_can0_int_rec_socket_report));
    memset((char *)&all_can1_int_rec_socket_report, 0, sizeof(all_can1_int_rec_socket_report));
    memset((char *)&all_can1_loop_rec_socket_report, 0, sizeof(all_can1_loop_rec_socket_report));

    // CAN发送缓存区初始化
    memset((char *)&all_can0_int_send_queue, 0, sizeof(all_can0_int_send_queue));
    memset((char *)&all_can1_int_send_queue, 0, sizeof(all_can1_int_send_queue));

    memset((char *)&all_app_int_send_socket, 0, sizeof(all_app_int_send_socket));
    memset((char *)&all_app_loop_send_socket_can1, 0, sizeof(all_app_loop_send_socket_can1));

    memset((char *)&can_repeat_report, 0, sizeof(can_repeat_report));

    memset((char *)&rec_DIO_control_can_socket_queue, 0, sizeof(rec_DIO_control_can_socket_queue));
}

// #####################################################################################################
// 将CAN网接收报文拼成整帧报文--循环报文
// can_queue_flag--队列标志
// p_dest_buff--缓存区目的地址
// 返回：true--已接收到完整帧
//		false--还没有收到完整帧
int8_t app_rec_can_socket_put_together_loop(uint8_t can_queue_flag, uint8_t *p_DIO_Src_Can_ID)
{
    ALL_CAN_REC_SOCKET_REPORT_STRUCT   *p_all_can_receive_socket_report;
    ALL_CAN_RECEIVE_QUEUE_STRUCT       *p_all_can_receive_queue;
    each_can_report_t                  *p_each_can_report;
    CAN_EXTENDER_ID_STRUCT             *p_can_extender_ID;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
    uint32_t                              loop_i;
    uint32_t                              loop_j;

    if (can_queue_flag != CAN1_LOOP_REC_QUEUE_FLAG)
    {
        return false;
    }

    p_all_can_receive_queue = &all_can1_receive_queue;
    p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[CAN1_APP_ID];

    for (loop_i = 0; loop_i < MAX_CAN_REC_QUEUE_NUMBER; loop_i++)
    {
        if (p_all_can_receive_queue->can_queue_wr_p == p_all_can_receive_queue->can_queue_loop_rd_p)
        {
            break;
        }
        p_each_can_report = &p_all_can_receive_queue->can_rec_queue_buff[p_all_can_receive_queue->can_queue_loop_rd_p];

        p_can_extender_ID = (CAN_EXTENDER_ID_STRUCT *)&p_each_can_report->can_efid;
        if (p_can_extender_ID->Src_can_addr >= CPU_2_DIO_CAN_GROUP_ID)
        {  // 源地址超范围
            p_all_can_receive_queue->can_queue_loop_rd_p++;
            if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_loop_rd_p = 0;
            }
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 30;
            continue;
        }

        if (p_can_extender_ID->order_code < CAN_CODE_LOOP_TASK_OFFSET)
        {  // 为中断处理命令码
            p_all_can_receive_queue->can_queue_loop_rd_p++;
            if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_loop_rd_p = 0;
            }
            continue;
        }

        p_all_can_receive_socket_report = &all_can1_loop_rec_socket_report[p_can_extender_ID->Src_can_addr];
        *p_DIO_Src_Can_ID               = (uint8_t)p_can_extender_ID->Src_can_addr;

        if (p_can_extender_ID->socket_ID == 0)
        {  // 如为第0帧
            p_all_can_receive_socket_report->rec_report_len       = 0;
            p_all_can_receive_socket_report->expect_rec_socket_ID = 1;
            p_all_can_receive_socket_report->rec_can_order_code   = p_can_extender_ID->order_code;
        }
        else
        {  // 其它帧
            if (p_all_can_receive_socket_report->rec_can_order_code != p_can_extender_ID->order_code)
            {  // 命令码不正确
                p_all_can_receive_queue->can_queue_loop_rd_p++;
                if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
                {
                    p_all_can_receive_queue->can_queue_loop_rd_p = 0;
                }
                p_can_state_monitor_inf->rec_socket_err_number++;
                p_can_state_monitor_inf->rec_err_locate = 31;
                continue;
            }

            if (p_all_can_receive_socket_report->expect_rec_socket_ID != p_can_extender_ID->socket_ID)
            {  // SOCKET_ID 不连续
                p_all_can_receive_queue->can_queue_loop_rd_p++;
                if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
                {
                    p_all_can_receive_queue->can_queue_loop_rd_p = 0;
                }
                p_can_state_monitor_inf->rec_socket_err_number++;
                p_can_state_monitor_inf->rec_err_locate = 32;
                continue;
            }
            p_all_can_receive_socket_report->expect_rec_socket_ID++;
        }
        if (p_each_can_report->can_dlen > 8)
        {
            p_all_can_receive_queue->can_queue_loop_rd_p++;
            if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_loop_rd_p = 0;
            }
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 33;
            continue;
        }
        // chengenmin 2025-08-12
        if (p_all_can_receive_socket_report->rec_report_len > 256)
        {  // 超出长度
            p_all_can_receive_socket_report->rec_report_len = 0;
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 34;
        }

        for (loop_j = 0; loop_j < p_each_can_report->can_dlen; loop_j++)
        {
            p_all_can_receive_socket_report->can_buff[p_all_can_receive_socket_report->rec_report_len] = p_each_can_report->can_data[loop_j];
            p_all_can_receive_socket_report->rec_report_len++;
        }

        p_all_can_receive_queue->can_queue_loop_rd_p++;
        if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
        {
            p_all_can_receive_queue->can_queue_loop_rd_p = 0;
        }
        if (p_can_extender_ID->continue_flag == 1)
        {  // 该帧为末尾帧
            p_all_can_receive_socket_report->can_extender_ID = p_each_can_report->can_efid;
            return true;
        }
    }

    return false;
}

// 将CAN网接收报文拼成整帧报文--中断处理报文
// can_queue_flag--队列标志
// p_DIO_Src_Can_ID--DIO插件源地址
// 返回：true--已接收到完整帧
//		false--还没有收到完整帧
int8_t app_rec_can_socket_put_together_int(uint8_t can_queue_flag, uint8_t *p_DIO_Src_Can_ID)
{
    ALL_CAN_REC_SOCKET_REPORT_STRUCT   *p_all_can_receive_socket_report;
    ALL_CAN_RECEIVE_QUEUE_STRUCT       *p_all_can_receive_queue;
    each_can_report_t                  *p_each_can_report;
    CAN_EXTENDER_ID_STRUCT             *p_can_extender_ID;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
    uint32_t                              loop_i;
    uint32_t                              loop_j;

    switch (can_queue_flag)
    {
    case CAN0_INT_REC_QUEUE_FLAG:
        p_all_can_receive_queue = &all_can0_receive_queue;
        p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
        break;
    case CAN1_INT_REC_QUEUE_FLAG:
        p_all_can_receive_queue = &all_can1_receive_queue;
        p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[1];
        break;
    default:
        return false;
        break;
    }

    for (loop_i = 0; loop_i < MAX_CAN_REC_QUEUE_NUMBER; loop_i++)
    {
        if (p_all_can_receive_queue->can_queue_wr_p == p_all_can_receive_queue->can_queue_int_rd_p)
        {
            break;
        }

        p_each_can_report = &p_all_can_receive_queue->can_rec_queue_buff[p_all_can_receive_queue->can_queue_int_rd_p];
        p_can_extender_ID = (CAN_EXTENDER_ID_STRUCT *)&p_each_can_report->can_efid;
        if (p_can_extender_ID->order_code >= CAN_CODE_LOOP_TASK_OFFSET)
        {  // 为循环处理命令码
            p_all_can_receive_queue->can_queue_int_rd_p++;
            if (p_all_can_receive_queue->can_queue_int_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_int_rd_p = 0;
            }
            continue;
        }

        if (p_can_extender_ID->Src_can_addr >= CPU_2_DIO_CAN_GROUP_ID)
        {  // 源地址超范围
            p_all_can_receive_queue->can_queue_int_rd_p++;
            if (p_all_can_receive_queue->can_queue_int_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_int_rd_p = 0;
            }
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 40;
            continue;
        }

        *p_DIO_Src_Can_ID = (uint8_t )p_can_extender_ID->Src_can_addr;  // 返回Can源地址
        switch (can_queue_flag)
        {
        case CAN0_INT_REC_QUEUE_FLAG:
            p_all_can_receive_socket_report = &all_can0_int_rec_socket_report[p_can_extender_ID->Src_can_addr];
            break;
        case CAN1_INT_REC_QUEUE_FLAG:
            p_all_can_receive_socket_report = &all_can1_int_rec_socket_report[p_can_extender_ID->Src_can_addr];
            break;
        default:
            return false;
            break;
        }

        if (p_can_extender_ID->socket_ID == 0)
        {  // 如为第0帧
            p_all_can_receive_socket_report->rec_report_len       = 0;
            p_all_can_receive_socket_report->expect_rec_socket_ID = 1;
            p_all_can_receive_socket_report->rec_can_order_code   = p_can_extender_ID->order_code;
        }
        else
        {  // 其它帧
            if (p_all_can_receive_socket_report->rec_can_order_code != p_can_extender_ID->order_code)
            {  // 命令码不正确
                p_all_can_receive_queue->can_queue_int_rd_p++;
                if (p_all_can_receive_queue->can_queue_int_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
                {
                    p_all_can_receive_queue->can_queue_int_rd_p = 0;
                }
                p_can_state_monitor_inf->rec_socket_err_number++;
                p_can_state_monitor_inf->rec_err_locate = 21;
                continue;
            }

            if (p_all_can_receive_socket_report->expect_rec_socket_ID != p_can_extender_ID->socket_ID)
            {  // SOCKET_ID 不连续
                p_all_can_receive_queue->can_queue_int_rd_p++;
                if (p_all_can_receive_queue->can_queue_int_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
                {
                    p_all_can_receive_queue->can_queue_int_rd_p = 0;
                }
                p_can_state_monitor_inf->rec_socket_err_number++;
                p_can_state_monitor_inf->rec_err_locate = 22;
                continue;
            }
            p_all_can_receive_socket_report->expect_rec_socket_ID++;
        }
        if (p_each_can_report->can_dlen > 8)
        {
            p_all_can_receive_queue->can_queue_int_rd_p++;
            if (p_all_can_receive_queue->can_queue_int_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_int_rd_p = 0;
            }
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 23;
            continue;
        }

        if (p_all_can_receive_socket_report->rec_report_len > MAX_CAN_SOCKET_LENGTH)
        {  // 超出长度
            p_all_can_receive_socket_report->rec_report_len = 0;
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 25;
        }

        for (loop_j = 0; loop_j < p_each_can_report->can_dlen; loop_j++)
        {
            p_all_can_receive_socket_report->can_buff[p_all_can_receive_socket_report->rec_report_len] = p_each_can_report->can_data[loop_j];
            p_all_can_receive_socket_report->rec_report_len++;
        }

        p_all_can_receive_queue->can_queue_int_rd_p++;
        if (p_all_can_receive_queue->can_queue_int_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
        {
            p_all_can_receive_queue->can_queue_int_rd_p = 0;
        }
        if (p_can_extender_ID->continue_flag == 1)
        {  // 该帧为末尾帧
            p_all_can_receive_socket_report->can_extender_ID = p_each_can_report->can_efid;
            return true;
        }
    }

    return false;
}

// CAN网发送子程序
//can_perip --Can网序号，从0开始
int8_t app_Can_queue_send_prog(uint32_t can_perip, each_can_report_t *p_can_report)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor;

    p_can_state_monitor = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[can_perip];

    if (Can_send_app(can_perip, (each_can_report_t *)p_can_report) !=true)
    {
        p_can_state_monitor->send_socket_err_number++;
        p_can_state_monitor->send_err_locate = 10;
        return false;
    }
    p_can_state_monitor->send_socket_ok_number++;
    return true;
}

void check_FPGA_Can_busy_1s(void)
{
#ifndef	WINNT
	static uint32_t FPGA_busy_number[3]={0};
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor;
	if(Core_Can_queue_monitor_inf.Can0_fifo_full_number!=FPGA_busy_number[0])
	{
		p_can_state_monitor = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
		p_can_state_monitor->send_socket_err_number +=Core_Can_queue_monitor_inf.Can0_fifo_full_number-FPGA_busy_number[0];
        p_can_state_monitor->send_err_locate = 11;
		FPGA_busy_number[0]=Core_Can_queue_monitor_inf.Can0_fifo_full_number;
	}
	if(Core_Can_queue_monitor_inf.Can1_fifo_full_number!=FPGA_busy_number[1])
	{
		p_can_state_monitor = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[1];
		p_can_state_monitor->send_socket_err_number +=Core_Can_queue_monitor_inf.Can1_fifo_full_number-FPGA_busy_number[1];
        p_can_state_monitor->send_err_locate = 11;
		FPGA_busy_number[1]=Core_Can_queue_monitor_inf.Can1_fifo_full_number;
	}
	if(Core_Can_queue_monitor_inf.Can2_fifo_full_number!=FPGA_busy_number[2])
	{
		p_can_state_monitor = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[2];
		p_can_state_monitor->send_socket_err_number +=Core_Can_queue_monitor_inf.Can2_fifo_full_number-FPGA_busy_number[2];
        p_can_state_monitor->send_err_locate = 11;
		FPGA_busy_number[2]=Core_Can_queue_monitor_inf.Can2_fifo_full_number;
	}
#endif
}
#endif
