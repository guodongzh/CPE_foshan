#include "must_all_include.h"

#ifdef MMI_SLOT_FUNC_RUN

ALL_APP_16BYTE_SEND_SOCKET_STRUCT all_app_mmi_send_socket_can2;  // can2网应用发送队列
ALL_CAN_SEND_QUEUE_STRUCT         all_can2_mmi_loop_send_queue;
ALL_CAN_RECEIVE_QUEUE_STRUCT      all_can2_mmi_receive_queue;       // CAN2接收帧处理队列
ALL_CAN_REC_SOCKET_REPORT_STRUCT  all_can2_loop_rec_socket_report;  // CAN2接收MMI循环整帧报文

// Led灯状态相关变量
uint8 GooseSubCmd_Led_State[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD];  // GooseSub开出的Led状态

LED_RTDB_LIB_STRUCT    Led_rtdb_lib[MAX_MMI_LED_NUMBER];  // 灯的实时数据库
LED_MONITOR_INF_STRUCT Led_monitor_inf;

int8 input_can2_mmi_queue_from_app_socket(void);
void app_input_can2_MMI_socket(EACH_APP_16BYTE_SEND_BUFF_STRUCT *p_app_mmi_send_buff_src);
void Send_Led_Drive_change(uint8 MMI_StNum, uint8 Led_No, uint8 LedState, uint8 Src_CanID, uint8 Dest_CanID);
void Send_Led_Drive_State(uint8 Led1_No, uint8 *P_LedState, uint8 Src_CanID, uint8 Dest_CanID);

// MMI 初始化程序
void init_Led_mmi_prog(void)
{

    memset((char *)&all_can2_mmi_loop_send_queue, 0, sizeof(all_can2_mmi_loop_send_queue));
    memset((char *)&all_can2_loop_rec_socket_report, 0, sizeof(all_can2_loop_rec_socket_report));
    memset((char *)&all_can2_mmi_receive_queue, 0, sizeof(all_can2_mmi_receive_queue));
    memset((char *)&all_app_mmi_send_socket_can2, 0, sizeof(all_app_mmi_send_socket_can2));
    memset((char *)&GooseSubCmd_Led_State, 0, sizeof(GooseSubCmd_Led_State));
    memset((char *)&Led_rtdb_lib, 0, sizeof(Led_rtdb_lib));
    memset((char *)&Led_monitor_inf, 0, sizeof(Led_monitor_inf));
}

void all_green_lamp_on(void)
{
    uint16 loop_i;
    uint8  lamp_st[5];

    for (loop_i = 0; loop_i < (MAX_MMI_LED_NUMBER + 4) / 5; loop_i++)
    {
        lamp_st[0] = LED_COLOR_NORMAL_GREEN;
        lamp_st[1] = LED_COLOR_NORMAL_GREEN;
        lamp_st[2] = LED_COLOR_NORMAL_GREEN;
        lamp_st[3] = LED_COLOR_NORMAL_GREEN;
        lamp_st[4] = LED_COLOR_NORMAL_GREEN;

        Send_Led_Drive_State(5 * loop_i + 1, &lamp_st[0], ST_MAIN_CTRL_CORE1_CAN_ID, MMI_CPU_CAN_ID);
        delay_ms_app(10);  // 延时10毫秒
    }
}

void all_lamp_off(void)
{
    uint16 loop_i;
    uint8  lamp_st[5];

    for (loop_i = 0; loop_i < (MAX_MMI_LED_NUMBER + 4) / 5; loop_i++)
    {
        lamp_st[0] = 0;
        lamp_st[1] = 0;
        lamp_st[2] = 0;
        lamp_st[3] = 0;
        lamp_st[4] = 0;

        Send_Led_Drive_State(5 * loop_i + 1, &lamp_st[0], ST_MAIN_CTRL_CORE1_CAN_ID, MMI_CPU_CAN_ID);
        delay_ms_app(10);  // 延时10毫秒
    }
}

void all_red_lamp_on(void)
{
    uint16 loop_i;
    uint8  lamp_st[5];

    for (loop_i = 0; loop_i < (MAX_MMI_LED_NUMBER + 4) / 5; loop_i++)
    {
        lamp_st[0] = LED_COLOR_NORMAL_RED;
        lamp_st[1] = LED_COLOR_NORMAL_RED;
        lamp_st[2] = LED_COLOR_NORMAL_RED;
        lamp_st[3] = LED_COLOR_NORMAL_RED;
        lamp_st[4] = LED_COLOR_NORMAL_RED;

        Send_Led_Drive_State(5 * loop_i + 1, &lamp_st[0], ST_MAIN_CTRL_CORE1_CAN_ID, MMI_CPU_CAN_ID);
        delay_ms_app(10);  // 延时5毫秒
    }
}

// LED灯上电自检
void led_self_check(void)
{
    static uint8 led_step = 1;

    if (task_time.start_time != led_step)
    {
        return;
    }

    led_step++;
    switch (led_step)
    {
    case 2:
        all_red_lamp_on();
        break;
    case 3:
        all_lamp_off();
        break;
    case 4:
        all_green_lamp_on();
        break;
    case 5:
        all_lamp_off();
        break;
    default:
        all_lamp_off();
        led_step = 100;
        break;
    }
}

// int_flag--中断进入标志
void LedDatabaseRenew(uint8 int_flag)
{
    EACH_LED_G1_CFG_INF_STRUCT *p_each_led_G1_cfg_inf;
    CCD_SARRD_STRUCT           *p_ccd_sAddr;
    uint32                      loop_led;
    uint32                      loop_sAddr;
    uint32                      led_state;

    if (int_flag != SWITCH_ON)
    {  // 非中断模式下执行
        // 运行灯 装置异常熄灭
        if (DevAlmState[ALL_EQU_ALM] == SWITCH_ON)
        {                                   // 装置闭锁标志 装置所有闭锁均置此变量
            Led_rtdb_lib[0].led_state = 0;  // 运行灯灭
        }
        else
        {
            Led_rtdb_lib[0].led_state = LED_COLOR_NORMAL_GREEN;  // 绿灯亮
        }
        // 告警灯
        if (DevAlmState[ALL_RUN_ALM] == SWITCH_ON)
        {                                                      // 装置闭锁标志 装置所有闭锁均置此变量
            Led_rtdb_lib[1].led_state = LED_COLOR_NORMAL_RED;  // 红灯亮
        }
        else
        {
            Led_rtdb_lib[1].led_state = 0;  // 灭
        }
    }

    for (loop_led = 2; loop_led < MAX_MMI_LED_NUMBER; loop_led++)
    {
        p_each_led_G1_cfg_inf = &Equ_G1_cfg_inf.Led_G1_cfg_inf[loop_led];
        if (int_flag == SWITCH_ON)
        {  // 在中断模式下，只检查保持灯
            if (p_each_led_G1_cfg_inf->keep_flag != SWITCH_ON)
            {  ////在中断下非保持灯不刷新
                continue;
            }
        }
        led_state = 0;
        for (loop_sAddr = 0; loop_sAddr < p_each_led_G1_cfg_inf->sAddr_number; loop_sAddr++)
        {
            p_ccd_sAddr = &p_each_led_G1_cfg_inf->sAddr[loop_sAddr];
            switch (p_ccd_sAddr->A_Func_Slot_Type)
            {
            case DI_SLOT_A_TYPE:  // 开入插件
#ifdef	DI_SLOT_FUNC_RUN
                if (ST_DIO_RT_data_lib.Di_Slot_Data_state[p_ccd_sAddr->B_Slot_ID][p_ccd_sAddr->C_Road_ID].val == SWITCH_ON)
                {
                    led_state = SWITCH_ON;
                }
#endif
                break;
            case OP_SLOT_A_TYPE:  // 操作OP插件
#ifdef	OP_SLOT_FUNC_RUN
                if (ST_DIO_RT_data_lib.OP_Slot_Data_state[p_ccd_sAddr->B_Slot_ID][p_ccd_sAddr->C_Road_ID].val == SWITCH_ON)
                {
                    led_state = SWITCH_ON;
                }
#endif
                break;
            case DO_SLOT_A_TYPE:  // 开出插件
#ifdef	DO_SLOT_FUNC_RUN
                if (p_ccd_sAddr->D_member_ID == DO_OUTPUT_D_MEMBER)
                {  // DO继电器接点输出
                    if (ST_DIO_RT_data_lib.Do_Slot_Data_Relay_state[p_ccd_sAddr->B_Slot_ID][p_ccd_sAddr->C_Road_ID].val == SWITCH_ON)
                    {
                        led_state = SWITCH_ON;
                    }
                }
                else if (p_ccd_sAddr->D_member_ID == DO_GOOSESUB_STATE_D_MEMBER)
                {  // DO插件GooseSub状态遥信
                    if (GooseSubCmd_Led_State[p_ccd_sAddr->B_Slot_ID][p_ccd_sAddr->C_Road_ID] == SWITCH_ON)
                    {
                        led_state = SWITCH_ON;
                    }
                }
#endif
                break;
            case EQU_ALM_INF_A_TYPE:  // 装置告警信息
                if (DevAlmState[p_ccd_sAddr->C_Road_ID] == SWITCH_ON)
                {
                    led_state = SWITCH_ON;
                }
                break;
#ifdef	FT3_SUB_FUNC_RUN
			case FT3SUB_ALM_INF_A_TYPE:			//FT3Sub告警
				if(All_FT3Sub_Alm_state[p_ccd_sAddr->B_Slot_ID].FT3Sub_Alm_Flag[p_ccd_sAddr->C_Road_ID]==SWITCH_ON){
					 led_state = SWITCH_ON;
				}
				break;
#endif
            default:

                break;
            }
        }

        if (led_state == SWITCH_ON)
        {  // 灯点亮
            Led_rtdb_lib[loop_led].led_state = p_each_led_G1_cfg_inf->Led_Color;
        }
        else
        {  // 灯灭
            if (p_each_led_G1_cfg_inf->keep_flag != SWITCH_ON)
            {  // 为非保持接点，
                Led_rtdb_lib[loop_led].led_state = 0;
            }
        }
    }
}

// 复归按钮后，清除保持灯
void reset_clear_keep_led(void)
{
    EACH_LED_G1_CFG_INF_STRUCT *p_each_led_G1_cfg_inf;
    uint32                      loop_led;

    for (loop_led = 2; loop_led < MAX_MMI_LED_NUMBER; loop_led++)
    {
        p_each_led_G1_cfg_inf = &Equ_G1_cfg_inf.Led_G1_cfg_inf[loop_led];

        if (p_each_led_G1_cfg_inf->keep_flag != SWITCH_ON)
        {  ////在中断下非保持灯不刷新
            continue;
        }
        Led_rtdb_lib[loop_led].led_state = 0;  // 将保持灯的状态=0
    }
}

// 花费时间 100ns左右
void refresh_led_state(uint8 int_flag)
{

    if (Led_monitor_inf.led_lock_flag == SWITCH_ON)
    {
        return;
    }
    Led_monitor_inf.led_lock_flag = SWITCH_ON;

    LedDatabaseRenew(int_flag);

    Led_monitor_inf.fresh_led_not_run_time = 0;

    Led_monitor_inf.led_lock_flag = 0;
}

// 面板灯处理
void mmi_led_task_100ms(void)
{
    uint8                       lamp_st[5];
    LED_RTDB_LIB_STRUCT        *p_Led_rtdb_lib;
    EACH_LED_G1_CFG_INF_STRUCT *p_Led_G1_cfg_inf;
    uint32                      loop_i;
    uint32                      Led_chgNum;
    uint8                       chgSeqLed[MAX_MMI_LED_NUMBER];    // 改变灯序号
    uint8                       chgLedState[MAX_MMI_LED_NUMBER];  // 改变灯状态
    static uint8                Led_StNum   = 0;
    static uint16               send_Led_ID = 0;

    // 上电灯自检
    if (task_time.start_time < 6)
    {  // 前5秒灯自检
        led_self_check();
		Led_monitor_inf.led_Send_task_flag = SWITCH_ON;
        return;
    }

    refresh_led_state(0);  // 刷面板灯
    Led_monitor_inf.fresh_led_not_run_time++;
    if (Led_monitor_inf.fresh_led_not_run_time > 10)
    {  // 1秒没有进入刷新程序，开放lcok锁
        Led_monitor_inf.led_lock_flag = 0;
    }

    Led_monitor_inf.led_Send_task_time++;
    if (Led_monitor_inf.led_Send_task_time >= TIMMER_LED_CYCLESEND)
    {
        Led_monitor_inf.led_Send_task_time = 0;
        Led_monitor_inf.led_Send_task_flag = SWITCH_ON;
    }

    Led_chgNum = 0;
    // 检查灯的状态是否有改变
    for (loop_i = 0; loop_i < MAX_MMI_LED_NUMBER; loop_i++)
    {
        p_Led_G1_cfg_inf = &Equ_G1_cfg_inf.Led_G1_cfg_inf[loop_i];
        if (p_Led_G1_cfg_inf->cfg_flag != SWITCH_ON)
        {  // 该灯没有配置
            continue;
        }
        p_Led_rtdb_lib = &Led_rtdb_lib[loop_i];
        if (p_Led_rtdb_lib->led_state != p_Led_rtdb_lib->led_state_old)
        {
            p_Led_rtdb_lib->led_state_old = p_Led_rtdb_lib->led_state;

            chgSeqLed[Led_chgNum]   = loop_i + 1;                // 物理灯编号序号从1开始
            chgLedState[Led_chgNum] = p_Led_rtdb_lib->led_state; /* 物理灯编号序号从1开始 */
            Led_chgNum++;                                        /* 变位开入的个数 */
        }
    }

    if (0 != Led_chgNum)  // 检查是否灯状态有该变
    {
        for (loop_i = 0; loop_i < Led_chgNum; loop_i++)
        {
            Led_StNum++;
            if (Led_StNum >= 255)
            {
                Led_StNum = 1;
            }

            Send_Led_Drive_change(Led_StNum, chgSeqLed[loop_i], chgLedState[loop_i], ST_MAIN_CTRL_CORE1_CAN_ID, MMI_CPU_CAN_ID);

            delay_ms_app(5);
        }
        return;
    }

    if (SWITCH_ON != Led_monitor_inf.led_Send_task_flag) /* 单帧报文即可发送完毕60个灯的状态，不考虑多帧的情况 */
    {
        return;
    }

    for (loop_i = 0; loop_i < 5; loop_i++)
    {
        lamp_st[loop_i] = Led_rtdb_lib[send_Led_ID + loop_i].led_state;  // led状态
    }

	
    Send_Led_Drive_State(send_Led_ID + 1, &lamp_st[0], ST_MAIN_CTRL_CORE1_CAN_ID, MMI_CPU_CAN_ID);

    send_Led_ID = send_Led_ID + 5;
    if (send_Led_ID >= MAX_MMI_LED_NUMBER)
    {                                            // 所有灯发送完毕
        Led_monitor_inf.led_Send_task_flag = 0;  // 清发送标志
        send_Led_ID                        = 0;
    }
}

// ##################################################################################################
//		报文程序区
// ###################################################################################################
// 向MMI发送Led变位报文，一次发送1个灯状态
// MMI_StNum--报文变位序号
// Led_No--Led的序号，
// LedState --灯的状态
// SrcCanID--源Can地址
// DesCanID--目的Can地址
void Send_Led_Drive_change(uint8 MMI_StNum, uint8 Led_No, uint8 LedState, uint8 Src_CanID, uint8 Dest_CanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_mmi_send_can_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8                            MsgLen;
    uint8                           *p_uint8;
    uint8                           *pU8Rpt;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_mmi_send_can_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_MMI_REC_LAMP_CHANGE;  // MMI灯改变
    p_can_externder_ID->Dest_can_addr = Dest_CanID;                    // 目的地址
    p_can_externder_ID->Src_can_addr  = Src_CanID;                     // 源地址
    p_uint8                           = &App_mmi_send_can_buff.send_buff[0];
    pU8Rpt                            = p_uint8;
    *p_uint8++                        = MMI_StNum;           // 变位序号
    *p_uint8++                        = Led_No;              // 灯序号
    *p_uint8++                        = (~Led_No) & 0xff;    // 灯序号反码
    *p_uint8++                        = LedState;            // 灯状态
    *p_uint8++                        = (~LedState) & 0xff;  // 灯状态反码

    MsgLen     = p_uint8 - pU8Rpt;
    *p_uint8++ = sys_CalcCheckSum_8(pU8Rpt, MsgLen);  // chengenmin 2025-08-13

    App_mmi_send_can_buff.send_len = p_uint8 - pU8Rpt;  // 报文长度

    app_input_can2_MMI_socket(&App_mmi_send_can_buff);
}

// 向MMI发送Led状态报文，一次最多可以发送4个灯状态
// Led1_No--Led1的序号，
// P_LedState --5个灯的状态
// SrcCanID--源Can地址
// DesCanID--目的Can地址
void Send_Led_Drive_State(uint8 Led1_No, uint8 *P_LedState, uint8 Src_CanID, uint8 Dest_CanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_mmi_send_can_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8                            MsgLen;
    uint8                           *p_uint8;
    uint8                           *pU8Rpt;
    uint32                           loop_i;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_mmi_send_can_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_MMI_REC_LAMP_STATE;  // MMI全状态
    p_can_externder_ID->Dest_can_addr = Dest_CanID;                   // 目的地址
    p_can_externder_ID->Src_can_addr  = Src_CanID;                    // 源地址
    p_uint8                           = &App_mmi_send_can_buff.send_buff[0];
    pU8Rpt                            = p_uint8;
    *p_uint8++                        = Led1_No;  // 灯序号
    for (loop_i = 0; loop_i < 5; loop_i++)
    {  // 5个灯的状态
        if ((Led1_No + loop_i) <= MAX_MMI_LED_NUMBER)
        {
            *p_uint8++ = P_LedState[loop_i];
        }
        else
        {
            *p_uint8++ = 0;
        }
    }

    MsgLen     = p_uint8 - pU8Rpt;
    *p_uint8++ = sys_CalcCheckSum_8(pU8Rpt, MsgLen);  // chengenmin 2025-08-13

    App_mmi_send_can_buff.send_len = p_uint8 - pU8Rpt;  // 报文长度

    app_input_can2_MMI_socket(&App_mmi_send_can_buff);
}

// 填写循环任务发送Can2网的Socket缓存区
void app_input_can2_MMI_socket(EACH_APP_16BYTE_SEND_BUFF_STRUCT *p_app_mmi_send_buff_src)
{
    ALL_APP_16BYTE_SEND_SOCKET_STRUCT *p_all_app_mmi_send_socket;
    EACH_APP_16BYTE_SEND_BUFF_STRUCT  *p_app_mmi_send_buff_dest;

    p_all_app_mmi_send_socket = &all_app_mmi_send_socket_can2;

    p_all_app_mmi_send_socket->wr_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;
    p_app_mmi_send_buff_dest = &p_all_app_mmi_send_socket->app_send_can_socket[p_all_app_mmi_send_socket->wr_p];
    memcpy((char *)p_app_mmi_send_buff_dest, (char *)p_app_mmi_send_buff_src, sizeof(EACH_APP_16BYTE_SEND_BUFF_STRUCT));

    p_all_app_mmi_send_socket->wr_p++;
    p_all_app_mmi_send_socket->wr_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;

    if (p_all_app_mmi_send_socket->rd_p == p_all_app_mmi_send_socket->wr_p)
    {  // 已经填满了，wr_p退回，只覆盖一帧
        p_all_app_mmi_send_socket->wr_p--;
        p_all_app_mmi_send_socket->wr_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;
    }
}

// 将长帧报文填写CAN网发送缓存区
// p_send_buff 发送缓存区指针
// send_len   发送长度
// p_can_ID   发送CAN_ID
int8 input_can2_MMI_long_report_2_can_send_queue(uint8 *p_send_buff, uint8 send_len, uint32 can_extender_ID)
{
    ALL_CAN_SEND_QUEUE_STRUCT *p_all_can_send_queue;
    uint32                     can_send_len;
    uint32                     over_flag;
    each_can_report_t         *p_each_can_report;
    CAN_EXTENDER_ID_STRUCT    *p_can_extender_ID;
    uint32                     loop_i;
    uint32                     loop_k;

    p_all_can_send_queue = &all_can2_mmi_loop_send_queue;

    for (loop_k = 0; loop_k < 16; loop_k++)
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

    return TRUE;
}

// 将应用Socket缓存区填入CAN发送队列
// 输入：app_Can_ID--CAN序号 CAN0_APP_ID--CAN0，CAN1_APP_ID--CAN1
int8 input_can2_mmi_queue_from_app_socket(void)
{
    ALL_APP_16BYTE_SEND_SOCKET_STRUCT *p_all_app_can2_mmi_send_socket_src;
    EACH_APP_16BYTE_SEND_BUFF_STRUCT  *p_each_app_can2_mmi_send_buff_src;

    p_all_app_can2_mmi_send_socket_src = &all_app_mmi_send_socket_can2;

    if (p_all_app_can2_mmi_send_socket_src->rd_p == p_all_app_can2_mmi_send_socket_src->wr_p)
    {  // SOCKET 发送缓存区空
        return FALSE;
    }

    p_each_app_can2_mmi_send_buff_src = &p_all_app_can2_mmi_send_socket_src->app_send_can_socket[p_all_app_can2_mmi_send_socket_src->rd_p];
    p_all_app_can2_mmi_send_socket_src->rd_p++;
    p_all_app_can2_mmi_send_socket_src->rd_p &= MAX_APP_16BYTE_CAN_SOCKET_NUMBER;
    // 填写CAN队列发送缓存区
    input_can2_MMI_long_report_2_can_send_queue(&p_each_app_can2_mmi_send_buff_src->send_buff[0],
                                                p_each_app_can2_mmi_send_buff_src->send_len,
                                                p_each_app_can2_mmi_send_buff_src->can_extender_ID);

    return TRUE;
}

void Can2_send_hard_int_task(void)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
    each_can_report_t *p_can_report;
    uint8              send_flag;

    // CAN0发送任务
    send_flag = FALSE;
    if (all_can2_mmi_loop_send_queue.can_queue_wr_p == all_can2_mmi_loop_send_queue.can_queue_rd_p)
    {  // 判断队列是否空,如队列没有空，则不从应用取报文填队列
        if (input_can2_mmi_queue_from_app_socket() == TRUE)
        {  // 应用层SOCKET有等待发送的报文
            send_flag = TRUE;
        }
    }
    else
    {
        send_flag = TRUE;
    }

    if (send_flag == TRUE)
    {  // 队列有发送任务
        p_can_report = &all_can2_mmi_loop_send_queue.can_send_queue[all_can2_mmi_loop_send_queue.can_queue_rd_p];
        if (app_Can_queue_send_prog(CAN2_APP_ID, p_can_report) == TRUE)
        {  // 发送成功
			p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[CAN2_APP_ID];
			p_can_state_monitor_inf->send_socket_ok_number++;
            all_can2_mmi_loop_send_queue.can_queue_rd_p++;
            if (all_can2_mmi_loop_send_queue.can_queue_rd_p >= MAX_CAN_SEND_QUEUE_NUMBER)
            {
                all_can2_mmi_loop_send_queue.can_queue_rd_p = 0;
            }
        }
    }
}

// 将CAN网接收报文拼成整帧报文--面板Can报文
// can_queue_flag--队列标志
// p_dest_buff--缓存区目的地址
// 返回：TRUE--已接收到完整帧
//		FALSE--还没有收到完整帧
int8 app_rec_can2_socket_put_together_mmi_loop(void)
{
    ALL_CAN_REC_SOCKET_REPORT_STRUCT   *p_all_can_receive_socket_report;
    ALL_CAN_RECEIVE_QUEUE_STRUCT       *p_all_can_receive_queue;
    each_can_report_t                  *p_each_can_report;
    CAN_EXTENDER_ID_STRUCT             *p_can_extender_ID;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
    uint32                              loop_i;
    uint32                              loop_j;

    p_all_can_receive_queue = &all_can2_mmi_receive_queue;
    p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[CAN2_APP_ID];

    for (loop_i = 0; loop_i < MAX_CAN_REC_QUEUE_NUMBER; loop_i++)
    {
        if (p_all_can_receive_queue->can_queue_wr_p == p_all_can_receive_queue->can_queue_loop_rd_p)
        {
            break;
        }
        p_each_can_report = &p_all_can_receive_queue->can_rec_queue_buff[p_all_can_receive_queue->can_queue_loop_rd_p];

        p_can_extender_ID = (CAN_EXTENDER_ID_STRUCT *)&p_each_can_report->can_efid;
        if (p_can_extender_ID->Src_can_addr != MMI_CPU_CAN_ID)
        {  // 源地址不正确
            p_all_can_receive_queue->can_queue_loop_rd_p++;
            if (p_all_can_receive_queue->can_queue_loop_rd_p >= MAX_CAN_REC_QUEUE_NUMBER)
            {
                p_all_can_receive_queue->can_queue_loop_rd_p = 0;
            }
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 10;
            continue;
        }

        p_all_can_receive_socket_report = &all_can2_loop_rec_socket_report;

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
                p_can_state_monitor_inf->rec_err_locate = 11;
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
                p_can_state_monitor_inf->rec_err_locate = 12;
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
            p_can_state_monitor_inf->rec_err_locate = 13;
            continue;
        }
        if (p_all_can_receive_socket_report->rec_report_len > 120)
        {  // 超出长度
            p_all_can_receive_socket_report->rec_report_len = 0;
            p_can_state_monitor_inf->rec_socket_err_number++;
            p_can_state_monitor_inf->rec_err_locate = 14;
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
            return TRUE;
        }
    }
    return FALSE;
}

// 返回：FALSE--该CAN报文为一键下载报文由底层处理
//		TRUE--该报文由应用处理
bool rec_can2_callback_prog(each_can_report_t *p_can_Info_src)
{
    // CAN_EXTENDER_ID_STRUCT	*p_can_extender_ID_src;
    each_can_report_t *p_each_can_report_dest;
    uint32             loop_i;

    //	p_can_extender_ID_src=(CAN_EXTENDER_ID_STRUCT *)&p_can_Info_src->can_efid;

    if (all_can2_mmi_receive_queue.can_queue_wr_p >= MAX_CAN_REC_QUEUE_NUMBER)
    {
        all_can2_mmi_receive_queue.can_queue_wr_p = 0;
    }
    p_each_can_report_dest = &all_can2_mmi_receive_queue.can_rec_queue_buff[all_can2_mmi_receive_queue.can_queue_wr_p];

    p_each_can_report_dest->can_efid = p_can_Info_src->can_efid;
    p_each_can_report_dest->can_dlen = p_can_Info_src->can_dlen;
    for (loop_i = 0; loop_i < 8; loop_i++)
    {
        p_each_can_report_dest->can_data[loop_i] = p_can_Info_src->can_data[loop_i];
    }

    all_can2_mmi_receive_queue.can_queue_wr_p++;
    if (all_can2_mmi_receive_queue.can_queue_wr_p >= MAX_CAN_REC_QUEUE_NUMBER)
    {
        all_can2_mmi_receive_queue.can_queue_wr_p = 0;
    }
    return TRUE;
}

//MMI复归报文
int8 Receive_Can2_Loop_Can_MMI_Reset(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report)
{
	EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
	uint8	*p_buff;
	uint8	cal_sum;

	p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[CAN2_APP_ID];

	p_buff =&p_all_can_rec_socket_report->can_buff[0];
	cal_sum =sys_CalcCheckSum_8(p_buff,2);
	if(p_buff[2]!=cal_sum){
		p_can_state_monitor_inf->rec_socket_err_number++;
		p_can_state_monitor_inf->rec_err_locate =20;
		return FALSE;
	}
	if(p_buff[1]!=0xAA){
		p_can_state_monitor_inf->rec_socket_err_number++;
		p_can_state_monitor_inf->rec_err_locate =21;
		return FALSE;
	}

	p_can_state_monitor_inf->rec_socket_ok_number++;
	p_can_state_monitor_inf->not_rec_time_1s=0;


	all_resetcmd_flag.g_u8RstFlag_Mst[MMI_RST] = SWITCH_ON;
	return TRUE;
}

//MMI心跳报文
int8 Receive_Can2_Loop_Can_MMI_Heart(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_state_monitor_inf;
	EQU_EACH_SLOT_VER_INF_STRUCT	*p_Equ_each_slot_Ver_inf;
	uint8	*p_buff;
	uint16	prog_sum;

	p_can_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[CAN2_APP_ID];

	p_buff =&p_all_can_rec_socket_report->can_buff[0];

	p_Equ_each_slot_Ver_inf =&Equ_all_slot_ver_inf.MMI_Ver_inf;
	p_Equ_each_slot_Ver_inf->rec_flag=SWITCH_ON;
	p_Equ_each_slot_Ver_inf->Prog_Ver_High=p_buff[0];
	p_Equ_each_slot_Ver_inf->Prog_Ver_Low=p_buff[1];

	Led_monitor_inf.MMI_slot_alm_state=p_buff[2];					//MMI插件告警状态
	p_Equ_each_slot_Ver_inf->Prog_year=p_buff[3];
	p_Equ_each_slot_Ver_inf->Prog_mon=p_buff[4];
	p_Equ_each_slot_Ver_inf->Prog_date=p_buff[5];

	prog_sum=p_buff[7];									//高位
	prog_sum = (prog_sum>>8)&0xff00 + p_buff[6];
	p_Equ_each_slot_Ver_inf->Prog_sum=prog_sum;

	p_can_state_monitor_inf->rec_socket_ok_number++;
	p_can_state_monitor_inf->not_rec_time_1s=0;

	return TRUE;
}

// 接收面板的Can网报文
int8 app_handle_loop_can2_socket(void)
{
    ALL_CAN_REC_SOCKET_REPORT_STRUCT   *p_all_can_rec_socket_report;
    CAN_EXTENDER_ID_STRUCT             *p_can_extender_ID;
    uint8_t                               can_src_ID;

    p_all_can_rec_socket_report = &all_can2_loop_rec_socket_report;
    p_can_extender_ID           = (CAN_EXTENDER_ID_STRUCT *)&p_all_can_rec_socket_report->can_extender_ID;

    can_src_ID = p_can_extender_ID->Src_can_addr;  // Can源地址

	if (can_src_ID != MMI_CPU_CAN_ID){				//
		return FALSE;
	}

    switch (p_can_extender_ID->order_code)
    {

    case CAN_CODE_MMI_SEND_RESET:  // MMI复归报文
        Receive_Can2_Loop_Can_MMI_Reset(p_all_can_rec_socket_report);
        break;

    case CAN_CODE_MMI_SEND_HEART:  // MMI心跳报文
        Receive_Can2_Loop_Can_MMI_Heart(p_all_can_rec_socket_report);
        break;

    default:
        break;
    }

    return TRUE;
}

//检查Led的MMI告警
void check_MMI_alm_break_1s(void)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;

	p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[CAN2_APP_ID];
	p_can_comm_state_monitor_inf->not_rec_time_1s++;

    if((p_can_comm_state_monitor_inf->not_rec_time_1s >= ALARM_DELAY_LONG_120)||(Led_monitor_inf.MMI_slot_alm_state!=0))
    {
        p_can_comm_state_monitor_inf->not_rec_time_1s = 2 * ALARM_DELAY_LONG_120 + 1;
		tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_MMI_BREAK_ALM);

    }
	else{
		tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1<<EQU_ALARM_MMI_BREAK_ALM);
	}

}

#endif