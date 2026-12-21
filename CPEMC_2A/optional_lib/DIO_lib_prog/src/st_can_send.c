#include	"../include/all_DIO_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))


uint8_t     F6F7Seq[15] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

ALL_APP_16BYTE_SEND_SOCKET_STRUCT all_app_int_send_socket[CAN1_APP_ID + 1];

ALL_APP_256BYTE_SEND_SOCKET_STRUCT all_app_loop_send_socket_can1;  // can1网应用发送队列

// 查找CAN发送队列是否忙
// can_queue_flag --CAN队列标志
// 返回: true  --CAN队列空闲
//		false --CAN队列忙
int8_t judge_can_queue_busy(uint8_t can_queue_flag)
{
    ALL_CAN_SEND_QUEUE_STRUCT *p_all_can_send_queue;

    switch (can_queue_flag)
    {
    case CAN0_INT_SEND_QUEUE_FLAG:
        p_all_can_send_queue = &all_can0_int_send_queue;
        break;
    case CAN1_LOOP_SEND_QUEUE_FLAG:
        p_all_can_send_queue = &all_can1_int_send_queue;
        break;
    case CAN1_INT_SEND_QUEUE_FLAG:
        p_all_can_send_queue = &all_can1_int_send_queue;
        break;
    default:
        return false;
    }

    if (p_all_can_send_queue->can_queue_wr_p != p_all_can_send_queue->can_queue_rd_p)  // 队列忙
    {
        return false;
    }
    return true;
}

// 将长帧报文填写CAN网发送缓存区
// p_send_buff 发送缓存区指针
// send_len   发送长度
// p_can_ID   发送CAN_ID
// queuqe_flag 队列标志
int8_t input_can_long_report_2_can_send_queue(uint8_t *p_send_buff, uint32_t send_len, uint32_t can_extender_ID, uint8_t can_queue_flag)
{
    ALL_CAN_SEND_QUEUE_STRUCT *p_all_can_send_queue;
    uint32_t                     can_send_len;
    uint32_t                     over_flag;
    each_can_report_t         *p_each_can_report;
    CAN_EXTENDER_ID_STRUCT    *p_can_extender_ID;
    uint32_t                     loop_i;
    uint32_t                     loop_k;

    switch (can_queue_flag)
    {
    case CAN0_INT_SEND_QUEUE_FLAG:
        p_all_can_send_queue = &all_can0_int_send_queue;
        break;
    case CAN1_LOOP_SEND_QUEUE_FLAG:
        p_all_can_send_queue = &all_can1_int_send_queue;
        break;
    case CAN1_INT_SEND_QUEUE_FLAG:
        p_all_can_send_queue = &all_can1_int_send_queue;
        break;
    default:
        return false;
    }
    // 应用Can帧最长支持256Byte，即32帧
    for (loop_k = 0; loop_k < 32; loop_k++)
    {
        p_each_can_report = &p_all_can_send_queue->can_send_queue[p_all_can_send_queue->can_queue_wr_p];
        can_send_len      = 0;
        over_flag         = 0;
        for (loop_i = 0; loop_i < 8; loop_i++)
        {
            p_each_can_report->can_data[loop_i] = p_send_buff[loop_k * 8 + loop_i];
            can_send_len++;
            if ((loop_k * 8 + loop_i + 1) >= send_len)
            {
                over_flag = SWITCH_ON;
                break;
            }
        }
        p_each_can_report->can_dlen  = can_send_len;  // Can网发送长度
        p_each_can_report->can_efid  = can_extender_ID;
        p_can_extender_ID            = (CAN_EXTENDER_ID_STRUCT *)&p_each_can_report->can_efid;
        p_can_extender_ID->socket_ID = loop_k;  // 帧序号

        if (over_flag == SWITCH_ON)
        {                                             // 发送结束
            p_can_extender_ID->continue_flag = 0x01;  // 续帧标志
        }
        else
        {
            p_can_extender_ID->continue_flag = 0;
        }
        p_all_can_send_queue->can_queue_wr_p++;
        if (p_all_can_send_queue->can_queue_wr_p >= MAX_CAN_SEND_QUEUE_NUMBER)
        {
            p_all_can_send_queue->can_queue_wr_p = 0;
        }
        if (over_flag == SWITCH_ON)
        {           // 发送结束
            break;  // chengenmin 2025-02-14
        }
    }

    return true;
}

// 填写循环任务发送Can网的Socket缓存区
void app_input_can1_loop_socket(EACH_APP_256BYTE_SEND_BUFF_STRUCT *p_app_loop_send_buff_src)
{
    ALL_APP_256BYTE_SEND_SOCKET_STRUCT *p_all_app_loop_send_socket;
    EACH_APP_256BYTE_SEND_BUFF_STRUCT  *p_app_loop_send_buff_dest;

    p_all_app_loop_send_socket = &all_app_loop_send_socket_can1;

    p_all_app_loop_send_socket->wr_p &= MAX_APP_256BYTE_CAN_SOCKET_NUMBER;
    p_app_loop_send_buff_dest = &p_all_app_loop_send_socket->app_send_can_socket[p_all_app_loop_send_socket->wr_p];
    memcpy((char *)p_app_loop_send_buff_dest, (char *)p_app_loop_send_buff_src, sizeof(EACH_APP_256BYTE_SEND_BUFF_STRUCT));

    p_all_app_loop_send_socket->wr_p++;
    p_all_app_loop_send_socket->wr_p &= MAX_APP_256BYTE_CAN_SOCKET_NUMBER;

    if (p_all_app_loop_send_socket->rd_p == p_all_app_loop_send_socket->wr_p)
    {  // 已经填满了，wr_p退回，只覆盖一帧
        p_all_app_loop_send_socket->wr_p--;
        p_all_app_loop_send_socket->wr_p &= MAX_APP_256BYTE_CAN_SOCKET_NUMBER;
    }
}

// 填写中断发送Can网的Socket缓存区
void app_input_can_int_socket(EACH_APP_16BYTE_SEND_BUFF_STRUCT *p_app_int_send_buff_src, uint8_t Can_ID)
{
    ALL_APP_16BYTE_SEND_SOCKET_STRUCT *p_all_app_int_send_socket;
    EACH_APP_16BYTE_SEND_BUFF_STRUCT  *p_app_int_send_buff_dest;

    if (Can_ID == CAN0_APP_ID)
    {
        p_all_app_int_send_socket = &all_app_int_send_socket[0];
    }
    else
    {
        p_all_app_int_send_socket = &all_app_int_send_socket[1];
    }

    p_all_app_int_send_socket->wr_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;
    p_app_int_send_buff_dest = &p_all_app_int_send_socket->app_send_can_socket[p_all_app_int_send_socket->wr_p];
    memcpy((char *)p_app_int_send_buff_dest, (char *)p_app_int_send_buff_src, sizeof(EACH_APP_16BYTE_SEND_BUFF_STRUCT));

    p_all_app_int_send_socket->wr_p++;
    p_all_app_int_send_socket->wr_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;

    if (p_all_app_int_send_socket->rd_p == p_all_app_int_send_socket->wr_p)
    {  // 已经填满了，wr_p退回，只覆盖一帧
        p_all_app_int_send_socket->wr_p--;
        p_all_app_int_send_socket->wr_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;
    }
}

// 将应用Socket缓存区填入CAN发送队列
// 输入：app_Can_ID--CAN序号 CAN0_APP_ID--CAN0，CAN1_APP_ID--CAN1
int8_t input_can_int_queue_from_app_socket(uint8_t app_Can_ID)
{
    ALL_APP_16BYTE_SEND_SOCKET_STRUCT *p_all_app_int_send_socket_src;
    EACH_APP_16BYTE_SEND_BUFF_STRUCT  *p_each_app_int_send_buff_src;
    uint8_t                              can_queue_flag;

    if (app_Can_ID == CAN0_APP_ID)
    {
        can_queue_flag                = CAN0_INT_SEND_QUEUE_FLAG;
        p_all_app_int_send_socket_src = &all_app_int_send_socket[0];
    }
    else
    {
        can_queue_flag                = CAN1_INT_SEND_QUEUE_FLAG;
        p_all_app_int_send_socket_src = &all_app_int_send_socket[1];
    }
    if (p_all_app_int_send_socket_src->rd_p == p_all_app_int_send_socket_src->wr_p)
    {  // SOCKET 发送缓存区空
        return false;
    }

    p_each_app_int_send_buff_src = &p_all_app_int_send_socket_src->app_send_can_socket[p_all_app_int_send_socket_src->rd_p];
    p_all_app_int_send_socket_src->rd_p++;
    p_all_app_int_send_socket_src->rd_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;
    // 填写CAN队列发送缓存区
    input_can_long_report_2_can_send_queue(&p_each_app_int_send_buff_src->send_buff[0],
                                           p_each_app_int_send_buff_src->send_len,
                                           p_each_app_int_send_buff_src->can_extender_ID,
                                           can_queue_flag);

    return true;
}

// 将应用循环任务的Socket缓存区填入CAN发送队列
int8_t input_can1_loop_queue_from_app_socket(void)
{
    ALL_APP_256BYTE_SEND_SOCKET_STRUCT *p_all_app_loop_send_socket_src;
    EACH_APP_256BYTE_SEND_BUFF_STRUCT  *p_each_app_loop_send_buff_src;

    p_all_app_loop_send_socket_src = &all_app_loop_send_socket_can1;
    if (p_all_app_loop_send_socket_src->rd_p == p_all_app_loop_send_socket_src->wr_p)
    {  // SOCKET 发送缓存区空
        return false;
    }

    p_each_app_loop_send_buff_src = &p_all_app_loop_send_socket_src->app_send_can_socket[p_all_app_loop_send_socket_src->rd_p];
    p_all_app_loop_send_socket_src->rd_p++;
    p_all_app_loop_send_socket_src->rd_p &= MAX_APP_256BYTE_CAN_SOCKET_NUMBER;
    // 填写CAN队列发送缓存区
    input_can_long_report_2_can_send_queue(&p_each_app_loop_send_buff_src->send_buff[0],
                                           p_each_app_loop_send_buff_src->send_len,
                                           p_each_app_loop_send_buff_src->can_extender_ID,
                                           CAN1_LOOP_SEND_QUEUE_FLAG);

    return true;
}
 
void Can0_1_send_hard_int_task(void)
{
    each_can_report_t *p_can_report;
    uint8_t              send_flag;

    // CAN0发送任务
    send_flag = false;
    if (all_can0_int_send_queue.can_queue_wr_p == all_can0_int_send_queue.can_queue_rd_p)
    {  // 判断队列是否空,如队列没有空，则不从应用取报文填队列
        if (input_can_int_queue_from_app_socket(CAN0_APP_ID) == true)
        {  // 应用层SOCKET有等待发送的报文
            send_flag = true;
        }
    }
    else
    {
        send_flag = true;
    }

    if (send_flag == true)
    {  // 队列有发送任务
        p_can_report = &all_can0_int_send_queue.can_send_queue[all_can0_int_send_queue.can_queue_rd_p];
        if (app_Can_queue_send_prog(CAN0_APP_ID, p_can_report) == true)
        {  // 发送成功
            all_can0_int_send_queue.can_queue_rd_p++;
            if (all_can0_int_send_queue.can_queue_rd_p >= MAX_CAN_SEND_QUEUE_NUMBER)
            {
                all_can0_int_send_queue.can_queue_rd_p = 0;
            }
        }
    }

    // CAN1中断队列发送任务
    send_flag = false;
    if (all_can1_int_send_queue.can_queue_wr_p == all_can1_int_send_queue.can_queue_rd_p)
    {  // 判断队列是否空
        if (input_can_int_queue_from_app_socket(CAN1_APP_ID) == true)
        {  // 应用层SOCKET有等待发送的报文
            send_flag = true;
        }
    }
    else
    {
        send_flag = true;
    }
    if (send_flag == true)
    {  // 队列有发送任务
        p_can_report = &all_can1_int_send_queue.can_send_queue[all_can1_int_send_queue.can_queue_rd_p];
        if (app_Can_queue_send_prog(CAN1_APP_ID, p_can_report) == true)
        {  // 发送成功
            all_can1_int_send_queue.can_queue_rd_p++;
            if (all_can1_int_send_queue.can_queue_rd_p >= MAX_CAN_SEND_QUEUE_NUMBER)
            {
                all_can1_int_send_queue.can_queue_rd_p = 0;
            }
        }
        return;  // Can1有队列发送，则不再填Can1队列
    }

// 判断Can1的循环队列发送任务
	send_flag = false;
// 判断队列是否空,如队列没有空，则不从应用取报文填队列
     if (input_can1_loop_queue_from_app_socket() == true)
	{  // 应用层SOCKET有等待发送的报文
		send_flag = true;
	}

    if (send_flag == true)
    {  // 队列有发送任务
        p_can_report = &all_can1_int_send_queue.can_send_queue[all_can1_int_send_queue.can_queue_rd_p];
        if (app_Can_queue_send_prog(CAN1_APP_ID, p_can_report) == true)
        {  // 发送成功
            all_can1_int_send_queue.can_queue_rd_p++;
            if (all_can1_int_send_queue.can_queue_rd_p >= MAX_CAN_SEND_QUEUE_NUMBER)
            {
                all_can1_int_send_queue.can_queue_rd_p = 0;
            }
        }
        return;  // Can1有队列发送，则不再填Can1队列
    }
}


#ifdef	DO_SLOT_FUNC_RUN 
// ##################################################################################
// 函数名称:app_Switch_Start_Relay_qd
// 函数描述:发送启动报文
// 输入参数:QD_Sq--启动序号;qd_state--启动状态0xaa-启动 0x55-收回;SrcCanID--CAN网源地址;DesCanID--CAN目标地址
// 输出参数:无
// ##################################################################################
void app_Switch_Start_Relay_qd(uint8_t QD_Sq, uint8_t qd_state, uint8_t SrcCanID, uint8_t DestCanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8_t                            MsgLen;
    uint8_t                           *p_uint8;
    uint8_t                           *pU8Rpt;
    uint16_t                           crc = 0;


    if (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state != qd_state)
    {
        all_DIO_comm_state_monitor_inf.qd_relay_state.st_qd_change_number++;  // 启动变化次数+1
    }


    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_DI_REC_QD;  // 开入插件启动报文
    p_can_externder_ID->Dest_can_addr = DestCanID;               // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;                // 源地址
    // 填写报文缓存区
    p_uint8                    = &App_int_send_buff.send_buff[0];
    pU8Rpt                     = p_uint8;
    *p_uint8++                 = 3;          // 长度
    *p_uint8++                 = QD_Sq;      // 序号
    *p_uint8++                 = qd_state;   // 启动正码
    *p_uint8++                 = ~qd_state;  // 启动反码
    MsgLen                     = (uint8_t)(p_uint8 - pU8Rpt);
    crc                        = sys_CalcArrayCrc_16_Interrupt(pU8Rpt + 1, MsgLen - 1, 0);
    *p_uint8++                 = crc & 0x00FF;         // CRC低
    *p_uint8++                 = (crc & 0xFF00) >> 8;  // CRC高
    App_int_send_buff.send_len = p_uint8 - pU8Rpt;     // 报文长度

    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
//    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
}

// ##################################################################################
// 函数名称:Send_Do_Start
// 函数描述:发送开出合报文
// 输入参数:DoNo--启动序号;GrpNo--开出组号;NoInGrp_new--开出组内编号新值;rcCanID--CAN网源地址;DesCanID--CAN目标地址
// 输出参数:无
// ##################################################################################
void Send_Do_Start(uint8_t DoSq, uint8_t GrpNo, uint8_t NoInGrp_new, uint8_t SrcCanID, uint8_t DestCanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8_t                            MsgLen;
    uint8_t                           *p_uint8;
    uint8_t                           *pU8Rpt;
    uint16_t                           crc = 0;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_DO_REC_OUT_CLOSE;  // 开出动作报文
    p_can_externder_ID->Dest_can_addr = DestCanID;                      // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;                       // 源地址
    // 填写报文缓存区
    p_uint8    = &App_int_send_buff.send_buff[0];
    pU8Rpt     = p_uint8;
    *p_uint8++ = 5;             // 长度
    *p_uint8++ = DoSq;          // 序号
    *p_uint8++ = GrpNo;         // 开出组号正码
    *p_uint8++ = ~GrpNo;        // 开出组号反码
    *p_uint8++ = NoInGrp_new;   // 组内编码正码
    *p_uint8++ = ~NoInGrp_new;  // 组内编码反码
    MsgLen     = (uint8_t)(p_uint8 - pU8Rpt);

    crc                        = sys_CalcArrayCrc_16_Interrupt(pU8Rpt + 1, MsgLen - 1, 0);
    *p_uint8++                 = crc & 0x00FF;         // CRC低
    *p_uint8++                 = (crc & 0xFF00) >> 8;  // CRC高
    App_int_send_buff.send_len = p_uint8 - pU8Rpt;     // 报文长度
    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
 //   app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
}

// ##################################################################################
// 函数名称:Send_Do_Reset
// 函数描述:发送开出收回报文
// 输入参数:DoNo--启动序号;GrpNo--开出组号;NoInGrp_new--开出组内编号新值;NoInGrp_old--开出组内编号旧值，CanNet--CAN网号;SrcCanID--CAN网源地址;DesCanID--CAN目标地址
// 输出参数:无
// ##################################################################################
void Send_Do_Reset(uint8_t DoSq, uint8_t GrpNo, uint8_t NoInGrp_new, uint8_t SrcCanID, uint8_t DestCanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8_t                            MsgLen;
    uint8_t                           *p_uint8;
    uint8_t                           *pU8Rpt;
    uint16_t                           crc = 0;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_DO_REC_OUT_OPEN;  // 开出动作报文
    p_can_externder_ID->Dest_can_addr = DestCanID;                     // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;                      // 源地址
    // 填写报文缓存区
    p_uint8    = &App_int_send_buff.send_buff[0];
    pU8Rpt     = p_uint8;
    *p_uint8++ = 5;             // 长度
    *p_uint8++ = DoSq;          // 序号
    *p_uint8++ = GrpNo;         // 开出组号正码
    *p_uint8++ = ~GrpNo;        // 开出组号反码
    *p_uint8++ = NoInGrp_new;   // 组内编码正码
    *p_uint8++ = ~NoInGrp_new;  // 组内编码反码
    MsgLen     = (uint8_t)(p_uint8 - pU8Rpt);

    crc                        = sys_CalcArrayCrc_16_Interrupt(pU8Rpt + 1, MsgLen - 1, 0);
    *p_uint8++                 = crc & 0x00FF;         // CRC低
    *p_uint8++                 = (crc & 0xFF00) >> 8;  // CRC高
    App_int_send_buff.send_len = p_uint8 - pU8Rpt;     // 报文长度
    // 双网各连发2帧
    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
//    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
}


// 发送注册报文
void Send_Do_Slot_Register(uint8_t SrcCanID, uint8_t DestCanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8_t                           *p_uint8;
    uint8_t                           *pU8Rpt;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_DO_REC_REGISTER;  // 主控CPU向DO注册开出功能
    p_can_externder_ID->Dest_can_addr = DestCanID;                     // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;                      // 源地址
    // 填写报文缓存区
    p_uint8    = &App_int_send_buff.send_buff[0];
    pU8Rpt     = p_uint8;
    *p_uint8++ = 2;          // 长度
    *p_uint8++ = SrcCanID;   // Can源地址
    *p_uint8++ = ~SrcCanID;  // Can源地址反码

    App_int_send_buff.send_len = p_uint8 - pU8Rpt;  // 报文长度


    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
	if(DIO_task_time.DO_send_Register_first_flag==SWITCH_ON)			// 双网各连发2帧
	{
		app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
		app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
		DIO_task_time.DO_send_Register_first_flag=0;
	}
	DIO_task_time.DO_send_Register_flag=SWITCH_ON;
}
#endif

// 发送召唤各插件版本号
// Yaoxin_Voltage_Level--遥信电压等级
void send_ask_slot_ver_prog(uint8_t SrcCanID, uint8_t DestCanID, uint8_t Yaoxin_Voltage_Level)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8_t                           *p_uint8;
    uint8_t                           *pU8Rpt;
    uint16_t                          MsgLen;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_DIO_REC_ASK_VER;  // 主控发送召唤各插件的版本和CRC、重启信息
    p_can_externder_ID->Dest_can_addr = DestCanID;                     // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;                      // 源地址
    // 填写报文缓存区
    p_uint8 = &App_int_send_buff.send_buff[0];
    pU8Rpt  = p_uint8;

    *p_uint8++                 = 2;                     // 长度
    *p_uint8++                 = 0x01;                  // 重启信息、程序CRC和配置CRC
    *p_uint8++                 = Yaoxin_Voltage_Level;  // 遥信电源电压等级
    MsgLen                     = (uint16_t)(p_uint8 - pU8Rpt);
    *p_uint8++                 = sys_CalcCheckSum_8(&pU8Rpt[0], MsgLen);  // 校验和
    App_int_send_buff.send_len = p_uint8 - pU8Rpt;                        // 报文长度

    // 双网各连发2帧
    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
}



#ifdef	 DI_SLOT_FUNC_RUN 

// 发送设置DI插件去抖延时
// Yaoxin_Voltage_Level--遥信电压等级
void send_set_DI_Slot_shake_time_prog(uint8_t SrcCanID, uint8_t DestCanID, SET_DI_SLOT_SHAKE_TIME_STRUCT *p_DI_shake_time)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8_t                           *p_uint8;
    uint8_t                           *pU8Rpt;
    uint8_t                            MsgLen;
    uint16_t                           temp_uint16;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_DIO_SETTING_DI_SHAKE_TIME;  // 主控发送召唤各插件的版本和CRC、重启信息
    p_can_externder_ID->Dest_can_addr = DestCanID;                               // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;                                // 源地址
    // 填写报文缓存区
    p_uint8 = &App_int_send_buff.send_buff[0];
    pU8Rpt  = p_uint8;

    *p_uint8++                 = 4;     // 长度
    *p_uint8++                 = 0x01;  // 设定去抖延时
    temp_uint16                = (uint16_t)p_DI_shake_time->comm_shake_time;
    *p_uint8++                 = temp_uint16 & 0xff;         // 通用去抖延时低
    *p_uint8++                 = (temp_uint16 >> 8) & 0xff;  // 通用去抖延时高
    *p_uint8++                 = 0;                          // 特殊通道个数
    MsgLen                     = (uint8_t)(p_uint8 - pU8Rpt);
    *p_uint8++                 = sys_CalcCheckSum_8(&pU8Rpt[0], MsgLen);  // 校验和
    App_int_send_buff.send_len = p_uint8 - pU8Rpt;                        // 报文长度

    // 双网各连发2帧
    app_input_can_int_socket(&App_int_send_buff, CAN0_APP_ID);
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
}
#endif

#endif
