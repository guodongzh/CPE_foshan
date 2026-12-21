#include "math.h"
#ifdef SMARTDEV_FUNC
#include "must_all_include.h"
#endif
#include "../include/all_DIO_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))

// CAN接收缓存区
// CAN1 --接收和发送重要报文（中断）
// CAN2 --接收和发送重要报文（中断）和一般报文（循环）
ALL_CAN_REC_SOCKET_REPORT_STRUCT all_can0_int_rec_socket_report[CPU_2_DIO_CAN_GROUP_ID];   // CAN0接收中断整帧报文
ALL_CAN_REC_SOCKET_REPORT_STRUCT all_can1_int_rec_socket_report[CPU_2_DIO_CAN_GROUP_ID];   // CAN1接收中断整帧报文
ALL_CAN_REC_SOCKET_REPORT_STRUCT all_can1_loop_rec_socket_report[CPU_2_DIO_CAN_GROUP_ID];  // CAN1接收循环整帧报文

CAN_REPEAT_REPORT_STRUCT can_repeat_report[MAIN_CTRL_CPU_BASE_CAN_ID];  // 判断Can网报文的重复

DIO_TASK_TIME_STRUCT DIO_task_time;

int8_t deal_tools_monitor_loop_can_report(void);

extern int8_t judge_can_repeat(uint8_t can_src_ID, ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report);
int8_t        app_handle_DI_soe_report(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report);
int8_t        Receive_Di_State(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket);
int8_t        Receive_Operate_slot_State(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket);
int8_t        Receive_Do_State(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket);
int8_t        Receive_Can1_Loop_Can_AI_Slot_Value(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report);
int8_t        Receive_DIOT_Restart(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket);
// ##################################################################################
//					报文底层拼包处理
// ##################################################################################
// 返回：false--该CAN报文为一键下载报文由底层处理
//		true--该报文由应用处理
bool rec_can0_callback_prog(each_can_report_t *p_can_Info_src)
{
    CAN_EXTENDER_ID_STRUCT *p_can_extender_ID_src;
    each_can_report_t      *p_each_can_report_dest;
    uint32_t                loop_i;

    p_can_extender_ID_src = (CAN_EXTENDER_ID_STRUCT *)&p_can_Info_src->can_efid;
    // 判断是否为一键下载报文，如是的返回底层，由底层处理
    if ((p_can_extender_ID_src->order_code == CAN_CODE_LOOP_DOWNRADE_CMD) || (p_can_extender_ID_src->order_code == CAN_CODE_LOOP_UPGRADE_CMD))
    {
        return false;
    }

    // 检查接收队列写指针是否超出最大队列大小，如果超出则重置为 0
    if (all_can0_receive_queue.can_queue_wr_p >= MAX_CAN_REC_QUEUE_NUMBER)
    {
        all_can0_receive_queue.can_queue_wr_p = 0;
    }

    // 获取接收队列的当前写入位置
    p_each_can_report_dest = &all_can0_receive_queue.can_rec_queue_buff[all_can0_receive_queue.can_queue_wr_p];

    // 复制 CAN 消息的 EFID 和数据长度
    p_each_can_report_dest->can_efid = p_can_Info_src->can_efid;
    p_each_can_report_dest->can_dlen = p_can_Info_src->can_dlen;

    // 复制 CAN 数据内容（假设最大长度为 8 字节）
    for (loop_i = 0; loop_i < 8; loop_i++)
    {
        p_each_can_report_dest->can_data[loop_i] = p_can_Info_src->can_data[loop_i];
    }

    // 更新接收队列写指针
    all_can0_receive_queue.can_queue_wr_p++;

    // 再次检查写指针是否超出范围，如果超出则重置为 0，实现循环队列
    if (all_can0_receive_queue.can_queue_wr_p >= MAX_CAN_REC_QUEUE_NUMBER)
    {
        all_can0_receive_queue.can_queue_wr_p = 0;
    }

    return true;  // 返回 true 表示成功处理消息
}

// 返回：false--该CAN报文为一键下载报文由底层处理
//		true--该报文由应用处理
bool rec_can1_callback_prog(each_can_report_t *p_can_Info_src)
{
    CAN_EXTENDER_ID_STRUCT *p_can_extender_ID_src;
    each_can_report_t      *p_each_can_report_dest;
    uint32_t                loop_i;

    p_can_extender_ID_src = (CAN_EXTENDER_ID_STRUCT *)&p_can_Info_src->can_efid;
    // 判断是否为一键下载报文，如是的返回底层，由底层处理
    if ((p_can_extender_ID_src->order_code == CAN_CODE_LOOP_DOWNRADE_CMD) || (p_can_extender_ID_src->order_code == CAN_CODE_LOOP_UPGRADE_CMD))
    {
        return false;
    }
    if (all_can1_receive_queue.can_queue_wr_p >= MAX_CAN_REC_QUEUE_NUMBER)
    {
        all_can1_receive_queue.can_queue_wr_p = 0;
    }
    p_each_can_report_dest = &all_can1_receive_queue.can_rec_queue_buff[all_can1_receive_queue.can_queue_wr_p];

    p_each_can_report_dest->can_efid = p_can_Info_src->can_efid;
    p_each_can_report_dest->can_dlen = p_can_Info_src->can_dlen;
    for (loop_i = 0; loop_i < 8; loop_i++)
    {
        p_each_can_report_dest->can_data[loop_i] = p_can_Info_src->can_data[loop_i];
    }

    all_can1_receive_queue.can_queue_wr_p++;
    if (all_can1_receive_queue.can_queue_wr_p >= MAX_CAN_REC_QUEUE_NUMBER)
    {
        all_can1_receive_queue.can_queue_wr_p = 0;
    }
    return true;
}

int8_t app_handle_loop_can1_socket(uint8_t DIO_Src_Can_ID)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;
    ALL_CAN_REC_SOCKET_REPORT_STRUCT       *p_all_can_rec_socket_report;
    CAN_EXTENDER_ID_STRUCT                 *p_can_extender_ID;
    uint8_t                                 can_src_ID;

    p_all_can_rec_socket_report = &all_can1_loop_rec_socket_report[DIO_Src_Can_ID];
    p_can_extender_ID           = (CAN_EXTENDER_ID_STRUCT *)&p_all_can_rec_socket_report->can_extender_ID;

    can_src_ID = p_can_extender_ID->Src_can_addr;  // Can目的地址

    if ((can_src_ID >= AI_BASE_CAN_ID) && (can_src_ID < (AI_BASE_CAN_ID + MAX_AICPU_NUM)))
    {  // 为AI插件
        p_comm_state_monitor_inf                                          = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[can_src_ID - AI_BASE_CAN_ID];
        p_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[CAN1_APP_ID] = 0;
		p_comm_state_monitor_inf->rec_socket_can_ID_ok_number[CAN1_APP_ID]++;
    }

    switch (p_can_extender_ID->order_code)
    {
#ifdef AI_SLOT_FUNC_RUN
    case CAN_CODE_LOOP_AI_SEND_VAL:  // AI插件上送的小信号采集报文
        Receive_Can1_Loop_Can_AI_Slot_Value(p_all_can_rec_socket_report);
        break;
#endif

    case CAN_CODE_LOOP_CPU_2_TOOLS_UP_CMD:  // 转发DIO插件发送给工具的报文
        Send_Can1_DIO_2_tools_net_prog(p_all_can_rec_socket_report);
        break;

    default:
        break;
    }

    return true;
}

int8_t app_handle_int_can_socket(uint8_t Can_App_ID, uint8_t DIO_Src_Can_ID)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT      each_rec_DIO_control_can_socket;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
    ALL_CAN_REC_SOCKET_REPORT_STRUCT       *p_all_can_rec_socket_report;
    CAN_EXTENDER_ID_STRUCT                 *p_can_extender_ID;
    uint8_t                                 can_src_ID;

    p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[Can_App_ID];

    if (Can_App_ID == CAN0_APP_ID)
    {
        p_all_can_rec_socket_report = &all_can0_int_rec_socket_report[DIO_Src_Can_ID];
    }
    else
    {
        p_all_can_rec_socket_report = &all_can1_int_rec_socket_report[DIO_Src_Can_ID];
    }

    p_can_extender_ID = (CAN_EXTENDER_ID_STRUCT *)&p_all_can_rec_socket_report->can_extender_ID;
    can_src_ID        = p_can_extender_ID->Src_can_addr;
    if (can_src_ID >= MAIN_CTRL_CPU_BASE_CAN_ID)
    {
        p_can_state_monitor_inf->rec_socket_err_number++;
        p_can_state_monitor_inf->rec_err_locate = 50;
        return false;
    }


    if ((can_src_ID >= DO_BASE_CAN_ID) && (can_src_ID < (DO_BASE_CAN_ID + MAX_DOCPU_NUM)) && (Can_App_ID <= CAN1_APP_ID))
    {  // 为DO插件
        p_comm_state_monitor_inf                                         = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[can_src_ID - DO_BASE_CAN_ID];
        p_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[Can_App_ID] = 0;
		p_comm_state_monitor_inf->rec_socket_can_ID_ok_number[Can_App_ID]++;				//该插件的Can网的接收次数+1	
    }
    else if ((can_src_ID >= DI_BASE_CAN_ID) && (can_src_ID < (DI_BASE_CAN_ID + MAX_DICPU_NUM)) && (Can_App_ID <= CAN1_APP_ID))
    {  // 为DI插件
        p_comm_state_monitor_inf                                         = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[can_src_ID - DI_BASE_CAN_ID];
        p_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[Can_App_ID] = 0;
		p_comm_state_monitor_inf->rec_socket_can_ID_ok_number[Can_App_ID]++;				//该插件的Can网的接收次数+1

    }
    else if ((can_src_ID >= OP_BASE_CAN_ID) && (can_src_ID < (OP_BASE_CAN_ID + MAX_OPCPU_NUM)) && (Can_App_ID <= CAN1_APP_ID))
    {  // 为OP插件
        p_comm_state_monitor_inf                                         = &all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[can_src_ID - OP_BASE_CAN_ID];
        p_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[Can_App_ID] = 0;
		p_comm_state_monitor_inf->rec_socket_can_ID_ok_number[Can_App_ID]++;				//该插件的Can网的接收次数+1

    }


    // 如为SOE报文，则需剔除重复报文
    if ((p_can_extender_ID->order_code == CAN_CODE_INT_DI_SEND_SOE) || (p_can_extender_ID->order_code == CAN_CODE_INT_DO_SEND_OUT_STATE_SOE))
    {
        if (judge_can_repeat(can_src_ID, p_all_can_rec_socket_report) == false)
        {
            p_can_state_monitor_inf->rec_socket_ok_number += 100000;  // 重复报文+100000,
            return false;
        }
    }

    if ((p_can_extender_ID->order_code == CAN_CODE_INT_DI_SEND_SOE) || (p_can_extender_ID->order_code == CAN_CODE_INT_DO_SEND_OUT_STATE_SOE) ||
        (p_can_extender_ID->order_code == CAN_CODE_INT_DIOT_SEND_RESTART))
    {  // DI插件的SOE报文,DO插件开出返校报文、重启报文
        each_rec_DIO_control_can_socket.can_efid   = p_all_can_rec_socket_report->can_extender_ID;
        each_rec_DIO_control_can_socket.socket_len = p_all_can_rec_socket_report->rec_report_len;
        each_rec_DIO_control_can_socket.Can_net_ID = Can_App_ID;
        memcpy(&each_rec_DIO_control_can_socket.socket_buff[0], &p_all_can_rec_socket_report->can_buff[0], MAX_DIO_CONTROL_CAN_SOCKET_LENGTH);
        push_rec_DIO_control_can_socket_queue(&each_rec_DIO_control_can_socket);
    }
    else
    {
        p_can_state_monitor_inf->rec_socket_err_number++;
        p_can_state_monitor_inf->rec_err_locate = 51;
        return false;
    }

    return true;
}

// ###############################################################################
//			判断遥信变位的重复帧
// ################################################################################

// 判断新收到的CNT是否满足要求
// report_cnt_new--新的CNT，report_cnt_old-旧的CNT
// 返回：true--CNT递增 ，false--不递增
int8_t judge_can_cnt_add_uint8(uint8_t report_cnt_new, uint8_t report_cnt_old)
{
    if (report_cnt_new == 0)
    {  // 序号为0，则无条件接收
        return true;
    }
    if (report_cnt_old == 0)
    {
        return true;
    }
    if (report_cnt_new == report_cnt_old)
    {  // 重复报文
        return false;
    }

    if ((report_cnt_new >= 0x80) && (report_cnt_old >= 0x80))
    {  // 没有翻转
        if (report_cnt_new > report_cnt_old)
        {
            return true;
        }
        return false;
    }
    if ((report_cnt_new <= 0x80) && (report_cnt_old <= 0x80))
    {
        if (report_cnt_new > report_cnt_old)
        {
            return true;
        }
        return false;
    }

    if ((report_cnt_new < 0x10) && (report_cnt_old > 0xF0))
    {  // CNT翻转
        return true;
    }
    if ((report_cnt_new > 0x10) && (report_cnt_new < 0xF0))
    {
        if ((report_cnt_old > 0x10) && (report_cnt_old < 0xF0))
        {
            if (report_cnt_new > report_cnt_old)
            {
                return true;
            }
        }
    }
    return false;
}

// 判断CAN接收重复报文
// 返回：false--为重复报文
//		true--为新报文
int8_t judge_can_repeat(uint8_t can_src_ID, ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report)
{
    uint8_t rec_report_ID;

    if (can_src_ID >= MAIN_CTRL_CPU_BASE_CAN_ID)
    {  // Can源地址超范围
        return false;
    }

    rec_report_ID = p_all_can_rec_socket_report->can_buff[DI_DO_SLOT_SOE_REPORT_ID_OFFSET];

    if (can_repeat_report[can_src_ID].delay_time > DI_DO_SLOT_SOE_REPEAT_DELAY_TIME_500MS)  // 大于500ms，则认为不同的帧
    {
        can_repeat_report[can_src_ID].delay_time = 0;
        can_repeat_report[can_src_ID].report_ID  = rec_report_ID;
        return true;
    }

    if (can_repeat_report[can_src_ID].report_ID == 0)  // 上电
    {
        can_repeat_report[can_src_ID].delay_time = 0;
        can_repeat_report[can_src_ID].report_ID  = rec_report_ID;
        return true;
    }
    if (rec_report_ID == 0)
    {  // DI插件发出的第一帧，DI其它帧从1开始
        can_repeat_report[can_src_ID].delay_time = 0;
        can_repeat_report[can_src_ID].report_ID  = rec_report_ID;
        return true;
    }

    if (judge_can_cnt_add_uint8(rec_report_ID, can_repeat_report[can_src_ID].report_ID) == false)  // 为以前的报文
    {
        can_repeat_report[can_src_ID].delay_time = 0;
        //       can_repeat_report[can_src_ID].report_ID  = rec_report_ID;  // 刷新序号
        return false;
    }
    // 为新报文
    can_repeat_report[can_src_ID].delay_time = 0;
    can_repeat_report[can_src_ID].report_ID  = rec_report_ID;
    return true;
}

// 判断CAN接收报文，重复报文判断延时
void add_can_repeat_time_1ms(void)
{
    uint16_t loop_i;

    for (loop_i = 0; loop_i < CPU_2_DIO_CAN_GROUP_ID; loop_i++)
    {
        can_repeat_report[loop_i].delay_time++;
        if (can_repeat_report[loop_i].delay_time >= 10000)
        {
            can_repeat_report[loop_i].delay_time = 10000;
        }
    }
}

// #############################################################################################
//		实际报文处理
// #############################################################################################
// 处理中断任务的DIO报文
void handle_DIO_Can_MsInttask_main(void)
{
    uint32_t                           loop_i;
    uint8_t                            MsgTyp;
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT rec_can_socket;
    CAN_EXTENDER_ID_STRUCT            *p_can_externder_ID;
    uint8_t                            SrcCanID;

    for (loop_i = 0; loop_i < 10; loop_i++)
    {
        if (true != pop_rec_DIO_control_can_socket_queue(INT_1MS_TASK, &rec_can_socket))
        {
            return;
        }
        p_can_externder_ID = (CAN_EXTENDER_ID_STRUCT *)&rec_can_socket.can_efid;
        MsgTyp             = p_can_externder_ID->order_code;

        switch (MsgTyp)
        {
#ifdef DI_SLOT_FUNC_RUN
        case CAN_CODE_INT_DI_SEND_SOE:  // 开入插件报文
            SrcCanID = p_can_externder_ID->Src_can_addr;

            if ((SrcCanID >= DI_BASE_CAN_ID) && (SrcCanID < (DI_BASE_CAN_ID + MAX_DICPU_NUM)))
            {                                       // DI插件
                Receive_Di_State(&rec_can_socket);  // 为DI插件
            }
#ifdef OP_SLOT_FUNC_RUN
            else if((SrcCanID >= OP_BASE_CAN_ID)&&(SrcCanID < (OP_BASE_CAN_ID + MAX_OPCPU_NUM)))
            {  // 为操作插件
				if(Equ_DIO_G1_cfg_inf.OP_slot_run_flag==SWITCH_ON)		//有OP插件
				{
					Receive_Operate_slot_State(&rec_can_socket);
				}
            }
#endif
            break;
#endif

#ifdef DO_SLOT_FUNC_RUN
        case CAN_CODE_INT_DO_SEND_OUT_STATE_SOE:  // 开出板的当前状态
            Receive_Do_State(&rec_can_socket);
            break;
#endif
        case CAN_CODE_INT_DIOT_SEND_RESTART:  // 各插件重启报文
            Receive_DIOT_Restart(&rec_can_socket);
            break;
        default:
            break;
        }
    }
}

// #############################################################################
//		各插件重启报文
// #############################################################################

// 接收插件插件启动报文处理
int8_t Receive_DIOT_Restart(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    CAN_EXTENDER_ID_STRUCT                 *p_can_externder_ID;
    uint8_t                                 SrcCanID;
    uint8_t                                 cal_sum;
    uint8_t                                 report_sum;
    uint32_t                                report_len;
    uint32_t                                loop_i;
    uint32_t                                restart_param;
    uint16_t                                DIO_sum_16;
    EQU_EACH_SLOT_VER_INF_STRUCT           *p_Equ_each_slot_ver_inf;
    uint8_t                                *p_uint8;

    p_can_externder_ID            = (CAN_EXTENDER_ID_STRUCT *)&p_rec_can_socket->can_efid;
    SrcCanID                      = p_can_externder_ID->Src_can_addr;
    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
    if ((SrcCanID < DO_BASE_CAN_ID) || (SrcCanID >= CPU_2_DIO_CAN_GROUP_ID))
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 60;
        return false;
    }

    // 检查校验和是否正确
    if (p_rec_can_socket->socket_len != 24)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 61;
        return false;
    }
    if (p_rec_can_socket->socket_buff[0] != 22)
    {  // 长度不正确
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 62;
        return false;
    }
    report_len = p_rec_can_socket->socket_len;
    report_sum = p_rec_can_socket->socket_buff[report_len - 1];
    cal_sum    = 0;
    for (loop_i = 0; loop_i < report_len - 1; loop_i++)
    {
        cal_sum += p_rec_can_socket->socket_buff[loop_i];
    }
    if (cal_sum != report_sum)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 63;
        return false;
    }
    // 填写各插件的版本和重启信息
    if (SrcCanID < (DO_BASE_CAN_ID + MAX_DOCPU_NUM))
    {
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - DO_BASE_CAN_ID].rec_flag  = SWITCH_ON;
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - DO_BASE_CAN_ID].slot_type = DO_SLOT_TYPE;
        p_Equ_each_slot_ver_inf                                                 = &Equ_all_slot_ver_inf.DO_Slot_ver_inf[SrcCanID - DO_BASE_CAN_ID];
    }
    else if (SrcCanID < (DI_BASE_CAN_ID + MAX_DICPU_NUM))
    {
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - DI_BASE_CAN_ID].rec_flag  = SWITCH_ON;
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - DI_BASE_CAN_ID].slot_type = DI_SLOT_TYPE;
        p_Equ_each_slot_ver_inf                                                 = &Equ_all_slot_ver_inf.DI_Slot_ver_inf[SrcCanID - DI_BASE_CAN_ID];
    }
    else if (SrcCanID < (AI_BASE_CAN_ID + MAX_AICPU_NUM))
    {
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - AI_BASE_CAN_ID].rec_flag  = SWITCH_ON;
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - AI_BASE_CAN_ID].slot_type = AI_SLOT_TYPE;
        p_Equ_each_slot_ver_inf                                                 = &Equ_all_slot_ver_inf.AI_Slot_ver_inf[SrcCanID - AI_BASE_CAN_ID];
    }
    else if (SrcCanID < (OP_BASE_CAN_ID + MAX_OPCPU_NUM))
    {
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - OP_BASE_CAN_ID].rec_flag  = SWITCH_ON;
        Equ_all_slot_ver_inf.Equ_Slot_type[SrcCanID - OP_BASE_CAN_ID].slot_type = OP_SLOT_TYPE;
        p_Equ_each_slot_ver_inf                                                 = &Equ_all_slot_ver_inf.OP_Slot_ver_inf[SrcCanID - OP_BASE_CAN_ID];
    }

    else
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 64;
        return false;
    }
    p_uint8                              = &p_rec_can_socket->socket_buff[1];
    p_Equ_each_slot_ver_inf->Restart_src = *p_uint8;  // 重启原因
    p_uint8++;
    p_Equ_each_slot_ver_inf->Restart_ID = *p_uint8;  // 重启序号
    p_uint8++;
    restart_param                          = p_uint8[3];
    restart_param                          = restart_param * 0x100 + p_uint8[2];
    restart_param                          = restart_param * 0x100 + p_uint8[1];
    restart_param                          = restart_param * 0x100 + p_uint8[0];
    p_uint8                                = p_uint8 + 4;
    p_Equ_each_slot_ver_inf->Restart_param = restart_param;  // 重启参数
    p_Equ_each_slot_ver_inf->Prog_Ver_High = *p_uint8;       // 大版本号
    p_uint8++;
    p_Equ_each_slot_ver_inf->Prog_Ver_Low = *p_uint8;  // 小版本号
    p_uint8++;
    p_Equ_each_slot_ver_inf->Prog_Ver_Ascii = *p_uint8;  // 非标ASCII码
    p_uint8++;
    p_Equ_each_slot_ver_inf->Prog_year = *p_uint8;  // 年
    p_uint8++;
    p_Equ_each_slot_ver_inf->Prog_mon = *p_uint8;  // 月
    p_uint8++;
    p_Equ_each_slot_ver_inf->Prog_date = *p_uint8;  // 日
    p_uint8++;
    DIO_sum_16                                   = p_uint8[1];
    DIO_sum_16                                   = (DIO_sum_16 * 0x100) + p_uint8[0];
    p_Equ_each_slot_ver_inf->Prog_sum            = DIO_sum_16;  // 程序校验和
    p_uint8                                      = p_uint8 + 2;
    DIO_sum_16                                   = p_uint8[1];
    DIO_sum_16                                   = (DIO_sum_16 * 0x100) + p_uint8[0];
    p_Equ_each_slot_ver_inf->cfg_sum             = DIO_sum_16;  // 配置校验和
    p_uint8                                      = p_uint8 + 2;
    p_Equ_each_slot_ver_inf->Yaoxin_Volage_Level = *p_uint8;  // 遥信电压
    p_Equ_each_slot_ver_inf->rec_flag            = SWITCH_ON;

#ifdef DO_SLOT_FUNC_RUN
    if ((SrcCanID >= DO_BASE_CAN_ID) && (SrcCanID < (DO_BASE_CAN_ID + MAX_DOCPU_NUM)))
    {                                                // 如为DO插件，则需要立即DO发送注册报文
        DIO_task_time.DO_Register_task_20s = 19900;  // 100ms后向DO发送注册报文

        all_DO_reset.do_reset_act.Do_Reset_Flag[SrcCanID - DO_BASE_CAN_ID] = SWITCH_ON;  // 置收到复位标志
        all_DO_reset.do_reset_act.rec_Do_reset_flag                        = SWITCH_ON;
    }

    if (SrcCanID == DI_BASE_CAN_ID)
    {  // 如为开入插件1，带启动继电器，则将启动状态清0
        ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state = 0;
    }
#endif

    return true;
}
#endif
// ########################################################################
// 函数名称:Receive_Di_State
// 函数描述:接收开入插件报文
// 输入参数:u32_TaskId--任务标志;p_rec_can_socket-CAN网报文指针;
// 输出参数:无
// 返回值:1--成功;0--失败
// 备注:
// ########################################################################
#ifdef DI_SLOT_FUNC_RUN

// 接收开入插件处理
int8_t Receive_Di_State(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_each_comm_state_monitor_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    CAN_EXTENDER_ID_STRUCT                 *p_can_externder_ID;
    EACH_DIO_LIB_STRUCT                    *p_each_DIO_lib;
    QD_RELAY_STATE_STRUCT                  *p_qd_relay_state;  // 启动继电器状态
    EACH_GROUP_STATE_STRUCT                *p_each_Group_DI_state;
    uint8_t                                 SrcCanID;
    uint8_t                                 cal_sum;
    uint8_t                                 report_sum;
    uint8_t                                 report_len;
    uint8_t                                 bit_map;
    uint8_t                                 loop_i;
    uint32_t                                loop_road;
    uint32_t                                state_change_flag;
    uint32_t                                state_offset;
    uint32_t                                rec_soc;
    uint32_t                                rec_100us;
    uint32_t                                sel_soc;
    uint32_t                                sel_100us;
    uint32_t                                cpu_ID;
    uint32_t                                road_ID;
    uint32_t                                Refresh_DataFlag;
    static uint32_t                         First_Run[MAX_DICPU_NUM] = {SWITCH_ON};
    uint8_t                                 qd_state_new;
    uint8_t                                 qd_state_old;
    uint8_t                                 qd_state;
    uint8_t                                 Can_net_ID;
    uint8_t                                *p_statcom_state;
    uint8_t                                *p_aurora_data;

    (void)p_aurora_data;

    Can_net_ID = p_rec_can_socket->Can_net_ID;
    if (Can_net_ID > CAN2_APP_ID)
    {
        Can_net_ID = 0;
    }

    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&p_rec_can_socket->can_efid;
    SrcCanID                          = p_can_externder_ID->Src_can_addr;
    p_can_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[Can_net_ID];

    if ((SrcCanID < DI_BASE_CAN_ID) || (SrcCanID >= (DI_BASE_CAN_ID + MAX_DICPU_NUM)))
    {
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 70;
        return false;
    }

    if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[SrcCanID - DI_BASE_CAN_ID].cfg_flag != SWITCH_ON)
    {  // 没有配置
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 71;
    }

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[SrcCanID - DI_BASE_CAN_ID];
    // 检查校验和是否正确
    if (p_rec_can_socket->socket_len != 16)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 72;
        return false;
    }
    if (p_rec_can_socket->socket_buff[0] != 14)
    {  // 报文长度不正确
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 73;
        return false;
    }
    report_len = p_rec_can_socket->socket_len;
    report_sum = p_rec_can_socket->socket_buff[report_len - 1];
    cal_sum    = 0;
    for (loop_i = 0; loop_i < report_len - 1; loop_i++)
    {
        cal_sum += p_rec_can_socket->socket_buff[loop_i];
    }
    if (cal_sum != report_sum)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 74;
        return false;
    }

    p_can_each_comm_state_monitor_inf->rec_socket_ok_number++;

    if ((p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] == SWITCH_ON) &&
        (p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] == SWITCH_ON))
    {
        Refresh_DataFlag = SWITCH_ON;
    }
    else
    {
        Refresh_DataFlag = 0;
    }

    rec_soc = p_rec_can_socket->socket_buff[9] + (p_rec_can_socket->socket_buff[10] << 8) + (p_rec_can_socket->socket_buff[11] << 16) + (p_rec_can_socket->socket_buff[12] << 24);

    rec_100us = p_rec_can_socket->socket_buff[14];
    rec_100us = rec_100us * 0x100 + p_rec_can_socket->socket_buff[13];
    DIO_choice_soe_time(&sel_soc, &sel_100us, rec_soc, rec_100us);
    // 取开入插件的告警状态
    p_each_Group_DI_state                 = &ST_DIO_RT_data_lib.DI_Slot_Group[SrcCanID - DI_BASE_CAN_ID];
    p_each_Group_DI_state->slot_alm_state = p_rec_can_socket->socket_buff[8];
    // 取开入状态
    state_offset      = 2;
    state_change_flag = 0;
    for (loop_i = 0; loop_i < 4; loop_i++)
    {
        bit_map = 1;
        for (loop_road = 0; loop_road < 8; loop_road++)
        {
            cpu_ID  = SrcCanID - DI_BASE_CAN_ID;
            road_ID = 8 * loop_i + loop_road;
            if (road_ID >= MAX_DI_NUM_IN_BOARD)
            {  // 超范围
                break;
            }
            p_statcom_state = &ST_DIO_RT_data_lib.Statcom_DI_state[cpu_ID][road_ID];
            p_each_DIO_lib  = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];

            if ((p_rec_can_socket->socket_buff[state_offset + loop_i] & bit_map) == bit_map)
            {
                *p_statcom_state = 1;

                if (p_each_DIO_lib->val != SWITCH_ON)
                {  // 闭合
                    state_change_flag   = SWITCH_ON;
                    p_each_DIO_lib->val = SWITCH_ON;
#ifdef	GOOSEPUB_FUNC_RUN
                    GoosePub_DI_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - DI_BASE_CAN_ID]);
#endif
#ifdef  AURORA_RTDS_FUNC_RUN
                    Trans_DI_To_Aurora();
#endif
                }
                else
                {
                    p_each_DIO_lib->val = SWITCH_ON;
                    if (Refresh_DataFlag == SWITCH_ON)
                    {  // 断链后需要刷新
#ifdef	GOOSEPUB_FUNC_RUN
                        GoosePub_DI_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - DI_BASE_CAN_ID]);
#endif
#ifdef  AURORA_RTDS_FUNC_RUN
                        Trans_DI_To_Aurora();
#endif
                    }
                }
            }
            else
            {
				*p_statcom_state = 0;				

                if (p_each_DIO_lib->val == SWITCH_ON)		//以前为合
                {  									
					state_change_flag   = SWITCH_ON;                    
					p_each_DIO_lib->val = SWITCH_OFF;
#ifdef	GOOSEPUB_FUNC_RUN
					GoosePub_DI_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - DI_BASE_CAN_ID]);					
#endif
#ifdef  AURORA_RTDS_FUNC_RUN
                    Trans_DI_To_Aurora();
#endif
                }
                else
                {
                    p_each_DIO_lib->val = SWITCH_OFF;
                    if (Refresh_DataFlag == SWITCH_ON)
                    {  // 断链后需要刷新
#ifdef	GOOSEPUB_FUNC_RUN
                        GoosePub_DI_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - DI_BASE_CAN_ID]);
#endif
#ifdef  AURORA_RTDS_FUNC_RUN
                        Trans_DI_To_Aurora();
#endif
                    }
                }
            }
            bit_map = bit_map * 2;
        }
    }

    if (state_change_flag == SWITCH_ON)			
    {  // 开入状态改变，填写SOE报文
		if(First_Run[SrcCanID - DI_BASE_CAN_ID]==0)			//第1帧不判SOE
		{
			judge_DI_Slot_SOE_prog(sel_soc, sel_100us, SrcCanID, &p_rec_can_socket->socket_buff[0]);
			p_each_comm_state_monitor_inf->rec_state_change_number++;
		}

        for (loop_i = 0; loop_i < 4; loop_i++)
        {
            p_each_Group_DI_state->state[loop_i] = p_rec_can_socket->socket_buff[loop_i + state_offset];  // 更新状态
        }
    }

    p_each_comm_state_monitor_inf->QD_state                                 = p_rec_can_socket->socket_buff[state_offset + 4];  // 启动状态
    ST_DIO_RT_data_lib.DI_Slot_Group[SrcCanID - DI_BASE_CAN_ID].Voltage_24V = p_rec_can_socket->socket_buff[state_offset + 5];  // 24V 放大5倍
    p_each_comm_state_monitor_inf->slot_alarm_state                         = p_rec_can_socket->socket_buff[state_offset + 6];  // 获取告警状态

    p_each_comm_state_monitor_inf->rec_socket_ok_number++;
    p_each_comm_state_monitor_inf->rec_can_flag    = SWITCH_ON;
    p_each_comm_state_monitor_inf->not_rec_time_1s = 0;

    state_change_flag = 0;
    if (SrcCanID == DI_BASE_CAN_ID)
    {  // 第0块DI插件
        ST_DIO_RT_data_lib.Received_check_Di_slot_Flag = SWITCH_ON;
        p_qd_relay_state                               = &all_DIO_comm_state_monitor_inf.qd_relay_state;
        if (p_qd_relay_state->DI_slot_qd_relay_state == SWITCH_ON)
        {
            qd_state_old = 1;
        }
        else
        {
            qd_state_old = 0;
        }

        qd_state = p_rec_can_socket->socket_buff[state_offset + 4];  // 启动状态
        if ((qd_state & 0x80) == 0x80)
        {  // 启动继电器接点返校
            if (p_qd_relay_state->DI_slot_qd_relay_state != SWITCH_ON)
            {
                state_change_flag = SWITCH_ON;
            }
            p_qd_relay_state->DI_slot_qd_relay_state = SWITCH_ON;
        }
        else
        {
            if (p_qd_relay_state->DI_slot_qd_relay_state == SWITCH_ON)
            {
                state_change_flag = SWITCH_ON;
            }
            p_qd_relay_state->DI_slot_qd_relay_state = SWITCH_OFF;
        }
        if ((state_change_flag == SWITCH_ON) && (First_Run[SrcCanID - DI_BASE_CAN_ID] == 0))  // 第1帧不判SOE
        {
            p_qd_relay_state->DI_qd_change_number++;
            if (p_qd_relay_state->DI_slot_qd_relay_state == SWITCH_ON)
            {
                qd_state_new = 1;
            }
            else
            {
                qd_state_new = 0;
            }
            input_DI_qd_Slot_SOE_prog(DI_QD_RELAY_RET_SOE_REPORT_TYPE, sel_soc, sel_100us, SrcCanID, qd_state_new, qd_state_old, 0);
        }

        if (p_qd_relay_state->DI_slot_qd_logic_state == SWITCH_ON)
        {
            qd_state_old = 1;
        }
        else
        {
            qd_state_old = 0;
        }

        state_change_flag = 0;
        if ((qd_state & 0x40) == 0x40)
        {  // 启动继电器逻辑状态
            if (p_qd_relay_state->DI_slot_qd_logic_state != SWITCH_ON)
            {
                state_change_flag = SWITCH_ON;
            }
            p_qd_relay_state->DI_slot_qd_logic_state = SWITCH_ON;
        }
        else
        {
            if (p_qd_relay_state->DI_slot_qd_logic_state == SWITCH_ON)
            {
                state_change_flag = SWITCH_ON;
            }
            p_qd_relay_state->DI_slot_qd_logic_state = SWITCH_OFF;
        }

        if ((state_change_flag == SWITCH_ON) && (First_Run[SrcCanID - DI_BASE_CAN_ID] == 0))  // 第1帧不判SOE
        {
            p_qd_relay_state->DI_qd_change_number++;
            if (p_qd_relay_state->DI_slot_qd_logic_state == SWITCH_ON)
            {
                qd_state_new = 1;
            }
            else
            {
                qd_state_new = 0;
            }
            input_DI_qd_Slot_SOE_prog(DI_QD_LOGIC_RET_SOE_REPORT_TYPE, sel_soc, sel_100us, SrcCanID, qd_state_new, qd_state_old, 0);
        }
    }

    First_Run[SrcCanID - DI_BASE_CAN_ID] = 0;

    return true;
}
#endif

// ########################################################################
// 函数名称:Receive_Operate_slot_State
// 函数描述:接收开入插件报文
// 输入参数:u32_TaskId--任务标志;p_rec_can_socket-CAN网报文指针;
// 输出参数:无
// 返回值:1--成功;0--失败
// 备注:
// ########################################################################
#ifdef OP_SLOT_FUNC_RUN

// 接收操作插件处理
int8_t Receive_Operate_slot_State(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_each_comm_state_monitor_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    CAN_EXTENDER_ID_STRUCT                 *p_can_externder_ID;
    EACH_DIO_LIB_STRUCT                    *p_each_DIO_lib;
    EACH_GROUP_STATE_STRUCT                *p_each_Group_OP_state;
    uint8_t                                 SrcCanID;
    uint8_t                                 cal_sum;
    uint8_t                                 report_sum;
    uint8_t                                 report_len;
    uint8_t                                 bit_map;
    uint8_t                                 loop_i;
    uint32_t                                loop_road;
    uint32_t                                state_change_flag;
    uint32_t                                state_offset;
    uint32_t                                rec_soc;
    uint32_t                                rec_100us;
    uint32_t                                sel_soc;
    uint32_t                                sel_100us;
    uint32_t                                cpu_ID;
    uint32_t                                road_ID;
    uint8_t                                 Can_net_ID;
    uint32_t                                Refresh_DataFlag;
#ifndef	WINNT
    (void)Refresh_DataFlag;
#endif
    static uint32_t                         First_Run[MAX_OPCPU_NUM] = {SWITCH_ON};

    Can_net_ID = p_rec_can_socket->Can_net_ID;
    if (Can_net_ID > CAN2_APP_ID)
    {
        Can_net_ID = 0;
    }

    p_can_externder_ID = (CAN_EXTENDER_ID_STRUCT *)&p_rec_can_socket->can_efid;
    SrcCanID           = p_can_externder_ID->Src_can_addr;

    p_can_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[Can_net_ID];

    if ((SrcCanID < OP_BASE_CAN_ID) || (SrcCanID >= (OP_BASE_CAN_ID + MAX_OPCPU_NUM)))
    {
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 100;
        return false;
    }

    if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[SrcCanID - OP_BASE_CAN_ID].cfg_flag != SWITCH_ON)
    {  // 没有配置
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 101;
    }

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[SrcCanID - OP_BASE_CAN_ID];
    // 检查校验和是否正确
    if (p_rec_can_socket->socket_len != 16)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 102;
        return false;
    }
    if (p_rec_can_socket->socket_buff[0] != 14)
    {  // 报文长度不正确
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 103;
        return false;
    }
    report_len = p_rec_can_socket->socket_len;
    report_sum = p_rec_can_socket->socket_buff[report_len - 1];
    cal_sum    = 0;
    for (loop_i = 0; loop_i < report_len - 1; loop_i++)
    {
        cal_sum += p_rec_can_socket->socket_buff[loop_i];
    }
    if (cal_sum != report_sum)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 104;
        return false;
    }

    p_can_each_comm_state_monitor_inf->rec_socket_ok_number++;

    if ((p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] == SWITCH_ON) &&
        (p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] == SWITCH_ON))
    {
        Refresh_DataFlag = SWITCH_ON;
    }
    else
    {
        Refresh_DataFlag = 0;
    }

    rec_soc = p_rec_can_socket->socket_buff[9] + (p_rec_can_socket->socket_buff[10] << 8) + (p_rec_can_socket->socket_buff[11] << 16) + (p_rec_can_socket->socket_buff[12] << 24);

    rec_100us = p_rec_can_socket->socket_buff[14];
    rec_100us = rec_100us * 0x100 + p_rec_can_socket->socket_buff[13];
    DIO_choice_soe_time(&sel_soc, &sel_100us, rec_soc, rec_100us);
    // 取开入插件的告警状态
    p_each_Group_OP_state                 = &ST_DIO_RT_data_lib.OP_Slot_Group[SrcCanID - OP_BASE_CAN_ID];
    p_each_Group_OP_state->slot_alm_state = p_rec_can_socket->socket_buff[8];
    // 取开入状态
    state_offset      = 2;
    state_change_flag = 0;
    for (loop_i = 0; loop_i < 4; loop_i++)
    {
        bit_map = 1;
        for (loop_road = 0; loop_road < 8; loop_road++)
        {
            cpu_ID  = SrcCanID - OP_BASE_CAN_ID;
            road_ID = 8 * loop_i + loop_road;
            if (road_ID >= MAX_OP_NUM_IN_BOARD)
            {  // 超范围
                break;
            }
            p_each_DIO_lib = &ST_DIO_RT_data_lib.OP_Slot_Data_state[cpu_ID][road_ID];
            if ((p_rec_can_socket->socket_buff[state_offset + loop_i] & bit_map) == bit_map)  // 当前状态为1
            {
                if (p_each_DIO_lib->val != SWITCH_ON)
                {  // 闭合
                    state_change_flag   = SWITCH_ON;
                    p_each_DIO_lib->val = SWITCH_ON;
#if	((defined SMARTDEV_FUNC) && (defined GOOSEPUB_FUNC_RUN))
                    GoosePub_OP_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - OP_BASE_CAN_ID]);
#endif
                }
#if	((defined SMARTDEV_FUNC) && (defined GOOSEPUB_FUNC_RUN))
                else
                {

                    if (Refresh_DataFlag == SWITCH_ON)
                    {  // 断链后需要刷新
                        GoosePub_OP_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - OP_BASE_CAN_ID]);
                    }
                }
#endif
            }
            else  // 当前状态为1
            {
                if (p_each_DIO_lib->val == SWITCH_ON)  // 以前为合
                {                                      // 断开
                    state_change_flag   = SWITCH_ON;
                    p_each_DIO_lib->val = SWITCH_OFF;
#if	((defined SMARTDEV_FUNC) && (defined GOOSEPUB_FUNC_RUN))
                    GoosePub_OP_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - OP_BASE_CAN_ID]);
#endif
                }
#if	((defined SMARTDEV_FUNC) && (defined GOOSEPUB_FUNC_RUN))
                else
                {
                    p_each_DIO_lib->val = SWITCH_OFF;
                    if (Refresh_DataFlag == SWITCH_ON)
                    {  // 断链后需要刷新
                        GoosePub_OP_Slot_SingleDiData_From(sel_soc, sel_100us, cpu_ID, road_ID, First_Run[SrcCanID - OP_BASE_CAN_ID]);
                    }
                }
#endif
            }
            bit_map = bit_map * 2;
        }
    }
#ifdef SMARTDEV_FUNC
    if (state_change_flag == SWITCH_ON)  // 第1帧不判SOE
    {
        if (First_Run[SrcCanID - OP_BASE_CAN_ID] == 0)
        {
            // 开入状态改变，填写SOE报文
            judge_OP_Slot_SOE_prog(sel_soc, sel_100us, SrcCanID, &p_rec_can_socket->socket_buff[0]);
        }
        // 更新实时状态
        for (loop_i = 0; loop_i < 4; loop_i++)
        {
            p_each_Group_OP_state->state[loop_i] = p_rec_can_socket->socket_buff[loop_i + state_offset];  // 更新状态
        }
    }
#endif
    p_each_comm_state_monitor_inf->slot_alarm_state = p_rec_can_socket->socket_buff[state_offset + 6];  // 获取告警状态

    p_each_comm_state_monitor_inf->rec_socket_ok_number++;
    p_each_comm_state_monitor_inf->rec_can_flag    = SWITCH_ON;
    p_each_comm_state_monitor_inf->not_rec_time_1s = 0;

    First_Run[SrcCanID - OP_BASE_CAN_ID] = 0;

    return TRUE;
}
#endif

/*************************************************************************
函数名称:Receive_Do_State
函数描述:接收开出插件报文
输入参数:u32_TaskId--任务标志;p_rec_can_socket-CAN网报文指针;
输出参数:无
返回值:1--成功;0--失败
备注:
**************************************************************************/
#ifdef DO_SLOT_FUNC_RUN
// 接收开入插件处理
int8_t Receive_Do_State(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT *p_rec_can_socket)
{

    DO_SLOT_QD_RELAY_STATE_STRUCT *p_DO_slot_qd_realy_state;  // 开出插件启动状态

    UTC_TIME utc_time;
    uint32_t cpu_ID;
#ifndef	WINNT
    (void)cpu_ID;
#endif
    uint8_t  qd_state;

    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_each_comm_state_monitor_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    CAN_EXTENDER_ID_STRUCT                 *p_can_externder_ID;
    EACH_DIO_LIB_STRUCT                    *p_each_DIO_lib;
    EACH_DIO_LIB_STRUCT                    *p_each_DIO_lib_bak;
    EACH_GROUP_STATE_STRUCT                *p_each_Group_DO_state;
    uint8_t                                 SrcCanID;
    uint8_t                                 cal_sum;
    uint8_t                                 report_sum;
    uint8_t                                 report_len;
    uint8_t                                 bit_map;
    uint8_t                                 loop_i;
    uint32_t                                loop_road;
    uint32_t                                state_change_flag;
    uint32_t                                state_offset;
    uint32_t                                road_ID;
    uint32_t                                rec_soc;
    uint32_t                                rec_100us;
    uint32_t                                sel_soc;
    uint32_t                                sel_100us;
    uint8_t                                 Can_net_ID;
    static uint32_t                         First_Run[MAX_DOCPU_NUM] = {SWITCH_ON};

    Can_net_ID = p_rec_can_socket->Can_net_ID;
    if (Can_net_ID > CAN2_APP_ID)
    {
        Can_net_ID = 0;
    }

    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&p_rec_can_socket->can_efid;
    SrcCanID                          = p_can_externder_ID->Src_can_addr;
    p_can_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[Can_net_ID];
    if ((SrcCanID < DO_BASE_CAN_ID) || (SrcCanID >= (DO_BASE_CAN_ID + MAX_DOCPU_NUM)))
    {
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 80;
        return false;
    }

    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[SrcCanID - DO_BASE_CAN_ID].cfg_flag != SWITCH_ON)
    {  // 没有配置
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 81;
    }

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[SrcCanID - DO_BASE_CAN_ID];
    // 检查校验和是否正确
    if (p_rec_can_socket->socket_len != 16)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 82;
        return false;
    }
    if (p_rec_can_socket->socket_buff[0] != 14)
    {  // 报文长度不正确
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 83;
        return false;
    }
    report_len = p_rec_can_socket->socket_len;
    report_sum = p_rec_can_socket->socket_buff[report_len - 1];
    cal_sum    = 0;
    for (loop_i = 0; loop_i < report_len - 1; loop_i++)
    {
        cal_sum += p_rec_can_socket->socket_buff[loop_i];
    }
    if (cal_sum != report_sum)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 84;
        return false;
    }

    p_can_each_comm_state_monitor_inf->rec_socket_ok_number++;

    // chengenmin 2025-11-05
    rec_soc = p_rec_can_socket->socket_buff[9] + (p_rec_can_socket->socket_buff[10] << 8) + (p_rec_can_socket->socket_buff[11] << 16) + (p_rec_can_socket->socket_buff[12] << 24);

    rec_100us = p_rec_can_socket->socket_buff[14];
    rec_100us = rec_100us * 0x100 + p_rec_can_socket->socket_buff[13];
    DIO_choice_soe_time(&sel_soc, &sel_100us, rec_soc, rec_100us);
    // 取开出插件的告警状态放到逻辑的数据库中
    p_each_Group_DO_state                 = &ST_DIO_RT_data_lib.DO_Slot_Logic_Group[SrcCanID - DO_BASE_CAN_ID];
    p_each_Group_DO_state->slot_alm_state = p_rec_can_socket->socket_buff[8];

    // 填写继电器接点状态
    state_offset      = 2;
    state_change_flag = 0;
    for (loop_i = 0; loop_i < 2; loop_i++)
    {
        bit_map = 1;
        for (loop_road = 0; loop_road < 8; loop_road++)
        {
            road_ID = 8 * loop_i + loop_road;
            if (road_ID >= MAX_DO_NUM_IN_BOARD)
            {  // 超范围
                break;
            }
            p_each_DIO_lib     = &ST_DIO_RT_data_lib.Do_Slot_Data_Relay_state[SrcCanID - DO_BASE_CAN_ID][road_ID];
            p_each_DIO_lib_bak = &ST_DIO_RT_data_lib_bak.Do_Slot_Data_Relay_state[SrcCanID - DO_BASE_CAN_ID][road_ID];
            if ((p_rec_can_socket->socket_buff[state_offset + loop_i] & bit_map) == bit_map)
            {
                p_each_DIO_lib->val = SWITCH_ON;  // 闭合
            }
            else
            {
                p_each_DIO_lib->val = SWITCH_OFF;  // 断开
            }
            bit_map = bit_map * 2;
            if (p_each_DIO_lib_bak->val != p_each_DIO_lib->val)
            {
                state_change_flag       = SWITCH_ON;
                p_each_DIO_lib_bak->val = p_each_DIO_lib->val;

                utc_time.utc_secs = sel_soc;
                utc_time.uSec_100 = rec_100us;
                cpu_ID            = SrcCanID - DO_BASE_CAN_ID;
#ifdef GOOSEPUB_FUNC_RUN
                GoosePub_DO_Ret_From(utc_time, cpu_ID, road_ID, DO_SLOT_RELAY_STATE, p_each_DIO_lib->val, 0);  // DO继电器接点变位返校序号
#endif            
			}
        }
    }

    if (state_change_flag == SWITCH_ON)  // 第1帧不判SOE
    {
        if (First_Run[SrcCanID - DO_BASE_CAN_ID] == 0)
        {
            p_each_comm_state_monitor_inf->rec_state_change_number++;
            judge_DO_Slot_SOE_prog(DO_CAN_RELAY_RET_SOE_REPORT_TYPE, sel_soc, sel_100us, SrcCanID, &p_rec_can_socket->socket_buff[state_offset]);
        }
        // 继电器返校
        p_each_Group_DO_state = &ST_DIO_RT_data_lib.DO_Slot_Relay_Group[SrcCanID - DO_BASE_CAN_ID];
        for (loop_i = 0; loop_i < 2; loop_i++)
        {  // 更新状态
            p_each_Group_DO_state->state[loop_i] = p_rec_can_socket->socket_buff[state_offset + loop_i];
        }
    }

    // 填写开出逻辑状态
    state_change_flag = 0;
    for (loop_i = 0; loop_i < 2; loop_i++)
    {
        bit_map = 1;
        for (loop_road = 0; loop_road < 8; loop_road++)
        {
            road_ID = 8 * loop_i + loop_road;
            if (road_ID >= MAX_DO_NUM_IN_BOARD)
            {  // 超范围
                break;
            }
            p_each_DIO_lib     = &ST_DIO_RT_data_lib.Do_Slot_Data_logic_state[SrcCanID - DO_BASE_CAN_ID][road_ID];
            p_each_DIO_lib_bak = &ST_DIO_RT_data_lib_bak.Do_Slot_Data_logic_state[SrcCanID - DO_BASE_CAN_ID][road_ID];
            if ((p_rec_can_socket->socket_buff[state_offset + 3 + loop_i] & bit_map) == bit_map)
            {
                if (p_each_DIO_lib->val != SWITCH_ON)
                {
                    state_change_flag = SWITCH_ON;  // 置状态变化标志
                }
                p_each_DIO_lib->val = SWITCH_ON;  // 闭合
            }
            else
            {
                if (p_each_DIO_lib->val == SWITCH_ON)
                {
                    state_change_flag = SWITCH_ON;  // 置状态变化标志
                }
                p_each_DIO_lib->val = SWITCH_OFF;  // 断开
            }
            bit_map = bit_map * 2;
            if (p_each_DIO_lib_bak->val != p_each_DIO_lib->val)
            {

                p_each_DIO_lib_bak->val = p_each_DIO_lib->val;
                utc_time.utc_secs       = sel_soc;
                utc_time.uSec_100       = rec_100us;
                cpu_ID                  = SrcCanID - DO_BASE_CAN_ID;
#ifdef GOOSEPUB_FUNC_RUN
                GoosePub_DO_Ret_From(utc_time, cpu_ID, road_ID, DO_SLOT_LOGIC_STATE, p_each_DIO_lib->val, 0);  // DO逻辑变位返校序号
#endif            
			}
        }
    }
    //
    p_each_comm_state_monitor_inf->QD_state =
        p_rec_can_socket->socket_buff[state_offset + 2];                                                // 填写开出插件是否为经外部启动插件Bit7=1，最高位Bit7---本板启动继电器逻辑状态
    p_each_comm_state_monitor_inf->slot_alarm_state = p_rec_can_socket->socket_buff[state_offset + 6];  // 填写告警状态

    if (state_change_flag == SWITCH_ON)  // 第1帧不判SOE
    {
        if (First_Run[SrcCanID - DO_BASE_CAN_ID] == 0)
        {
            p_each_comm_state_monitor_inf->rec_state_change_number++;
            judge_DO_Slot_SOE_prog(DO_CAN_LOGIC_RET_SOE_REPORT_TYPE, sel_soc, sel_100us, SrcCanID, &p_rec_can_socket->socket_buff[state_offset + 3]);
        }
        // 逻辑返校
        p_each_Group_DO_state = &ST_DIO_RT_data_lib.DO_Slot_Logic_Group[SrcCanID - DO_BASE_CAN_ID];
        for (loop_i = 0; loop_i < 2; loop_i++)
        {  // 更新状态
            p_each_Group_DO_state->state[loop_i] = p_rec_can_socket->socket_buff[state_offset + 3 + loop_i];
        }
    }

    p_each_comm_state_monitor_inf->rec_socket_ok_number++;
    p_each_comm_state_monitor_inf->rec_can_flag    = SWITCH_ON;
    p_each_comm_state_monitor_inf->not_rec_time_1s = 0;

    // 获取DO插件的启动状态
    state_change_flag = 0;

    p_DO_slot_qd_realy_state = &all_DIO_comm_state_monitor_inf.DO_slot_qd_realy_state[SrcCanID - DO_BASE_CAN_ID];
    qd_state                 = p_rec_can_socket->socket_buff[state_offset + 2];
    if ((qd_state & 0x80) == 0x80)
    {  // 本板启动继电器接点返校
        if (p_DO_slot_qd_realy_state->DO_slot_qd_relay_state != SWITCH_ON)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DO_slot_qd_relay_state = SWITCH_ON;
    }
    else
    {
        if (p_DO_slot_qd_realy_state->DO_slot_qd_relay_state != SWITCH_OFF)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DO_slot_qd_relay_state = SWITCH_OFF;
    }
    if ((qd_state & 0x40) == 0x40)
    {  // DI插件启动状态
        if (p_DO_slot_qd_realy_state->DI_slot_qd_state != SWITCH_ON)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DI_slot_qd_state = SWITCH_ON;
    }
    else
    {
        if (p_DO_slot_qd_realy_state->DI_slot_qd_state != SWITCH_OFF)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DI_slot_qd_state = SWITCH_OFF;
    }

    if ((qd_state & 0x20) == 0x20)
    {  // 电源24V状态
        if (p_DO_slot_qd_realy_state->DO_24V_state != SWITCH_ON)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DO_24V_state = SWITCH_ON;
    }
    else
    {
        if (p_DO_slot_qd_realy_state->DO_24V_state != SWITCH_OFF)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DO_24V_state = SWITCH_OFF;
    }
    qd_state = p_rec_can_socket->socket_buff[state_offset + 5];
    if ((qd_state & 0x80) == 0x80)
    {  // 本板启动逻辑状态
        if (p_DO_slot_qd_realy_state->DO_slot_qd_logic_state != SWITCH_ON)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DO_slot_qd_logic_state = SWITCH_ON;
    }
    else
    {
        if (p_DO_slot_qd_realy_state->DO_slot_qd_logic_state != SWITCH_OFF)
        {
            state_change_flag = SWITCH_ON;
        }
        p_DO_slot_qd_realy_state->DO_slot_qd_logic_state = SWITCH_OFF;
    }

    if (state_change_flag == SWITCH_ON)
    {
        p_DO_slot_qd_realy_state->DO_qd_change_number++;
    }

    First_Run[SrcCanID - DO_BASE_CAN_ID] = 0;

    return true;
}

#endif

#ifdef AI_SLOT_FUNC_RUN
// 处理AI插件的小信号模拟量
// 只有Can1网
// 输入：p_all_can_rec_socket_report--Can网报文
int8_t Receive_Can1_Loop_Can_AI_Slot_Value(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report)
{

    float32_t delat_value_float32;

    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_each_comm_state_monitor_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    CAN_EXTENDER_ID_STRUCT                 *p_can_externder_ID;
    EACH_ANA_LIB_STRUCT                    *p_each_ana_lib;
    uint8_t                                 SrcCanID;
    uint8_t                                 cal_sum;
    uint8_t                                 report_len;
    uint8_t                                 road_number;
    uint8_t                                *p_uint8;
    uint32_t                                temp_uint32;
    uint32_t                               *p_uint32;
    float32_t                              *p_float32;
    uint32_t                                loop_i;
    float32_t                               vlv_value;

    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&p_all_can_rec_socket_report->can_extender_ID;
    SrcCanID                          = p_can_externder_ID->Src_can_addr;
    p_can_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[1];
    if ((SrcCanID < AI_BASE_CAN_ID) || (SrcCanID >= (AI_BASE_CAN_ID + MAX_AICPU_NUM)))
    {
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 90;
        return false;
    }
    if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[SrcCanID - AI_BASE_CAN_ID].cfg_flag != SWITCH_ON)
    {  // 没有配置
        p_can_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_can_each_comm_state_monitor_inf->rec_err_locate = 91;
    }

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[SrcCanID - AI_BASE_CAN_ID];

    // 判断报文的正确性
    report_len  = p_all_can_rec_socket_report->can_buff[0];
    road_number = p_all_can_rec_socket_report->can_buff[1];
    if (report_len != 4 * road_number + 1)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 92;
        return false;
    }
    if ((report_len + 2) != (uint8_t)p_all_can_rec_socket_report->rec_report_len)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 93;
        return false;
    }
    cal_sum = sys_CalcCheckSum_8(&p_all_can_rec_socket_report->can_buff[0], report_len + 1);
    if (cal_sum != p_all_can_rec_socket_report->can_buff[report_len + 1])
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 94;
        return false;
    }
    if (road_number > MAX_AI_NUM_IN_BOARD)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 95;
        return false;
    }
    p_each_comm_state_monitor_inf->rec_socket_ok_number++;
    p_each_comm_state_monitor_inf->rec_can_flag = SWITCH_ON;

    p_each_comm_state_monitor_inf->not_rec_time_1s = 0;  // Add by jin-chx at 25.12.11 for AI Break Alarm Reset
    p_can_each_comm_state_monitor_inf->rec_socket_ok_number++;

    ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[SrcCanID - AI_BASE_CAN_ID].AI_Slot_Rec_Road_Number = road_number;
    p_uint8                                                                               = &p_all_can_rec_socket_report->can_buff[2];
    for (loop_i = 0; loop_i < road_number; loop_i++)
    {
        temp_uint32    = p_uint8[4 * loop_i + 3];
        temp_uint32    = (temp_uint32 * 0x100) + p_uint8[4 * loop_i + 2];
        temp_uint32    = (temp_uint32 * 0x100) + p_uint8[4 * loop_i + 1];
        temp_uint32    = (temp_uint32 * 0x100) + p_uint8[4 * loop_i];
        p_uint32       = &temp_uint32;
        p_float32      = (float32_t *)p_uint32;
        p_each_ana_lib = &ST_DIO_RT_data_lib.AI_Slot_Data_Value[SrcCanID - AI_BASE_CAN_ID][loop_i];

        delat_value_float32 = ST_DIO_RT_data_lib.GoosePub_AI_Slot_Data_Value[SrcCanID - AI_BASE_CAN_ID][loop_i] - (*p_float32);
        if ((*p_float32) >= 4.0)
        {  // 4~20mA
            vlv_value = AI_SLOT_VAL_EXEC_VLV_20MA;
        }
        else
        {  // 0~5V
            vlv_value = AI_SLOT_VAL_EXEC_VLV_5V;
        }
        if (fabs(delat_value_float32) > vlv_value)
        {
            p_each_ana_lib->Exec_vlv_flag                                                      = SWITCH_ON;
            ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[SrcCanID - AI_BASE_CAN_ID].AI_Slot_Datachg_flag = SWITCH_ON;
            ST_DIO_RT_data_lib.GoosePub_AI_Slot_Data_Value[SrcCanID - AI_BASE_CAN_ID][loop_i]  = (*p_float32);
        }

        p_each_ana_lib->val_float = *p_float32;
        p_each_ana_lib->q         = 0;
    }

    return true;
}

#endif
