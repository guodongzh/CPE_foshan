#include "../app_common_prog/must_all_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))

OPERATE_REALY_STRUCT  operate_relay;

DO_LOGIC_STATE_RET_STRUCT           Do_Logic_state_Ret;  // DO插件返校
DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT Do_logic_state_ret_alm_param;


void collect_Cpu_Logic_realy_state(void);
int8 judge_DO_slot_Logic_Relay_State_not_same_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param);
int8 judge_DO_slot_Cpu_Relay_State_not_same_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param);
int8 judge_DO_slot_LongTime_On_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param);
int8 judge_GooseSub_qd_out_same_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param);

void init_ST_RT_data_lib_prog(void)
{

    memset((char *)&Do_Logic_state_Ret, 0, sizeof(Do_Logic_state_Ret));
    memset((char *)&Do_logic_state_ret_alm_param, 0, sizeof(Do_logic_state_ret_alm_param));
    memset((char *)&Equ_all_slot_ver_inf, 0, sizeof(Equ_all_slot_ver_inf));
	memset((char *)&operate_relay, 0, sizeof(operate_relay));

 
}

// ################################################################################
//			主控上电初始化所有继电器
// ################################################################################
#ifdef DO_SLOT_FUNC_RUN
void power_up_send_all_DO_slot_withdraw_1ms(void)
{
#ifdef	GOOSESUB_FUNC_RUN
    uint16        loop_i;
    uint16        rec_ok_flag;
#endif
    static uint32 rec_Goose_sub_delay_1ms = 0;

    if (DIO_task_time.start_time > (CPU_RESER_WITHDRAW_ALL_SLOT_TIME_S + 2))
    {  // 上电5秒后，不再清继电器
        all_DO_reset.cpu_reset_withdraw_all_slot_flag = 0;
        return;
    }

#ifdef GOOSESUB_FUNC_RUN
    // 判断GooseSub是否接收完毕
    rec_ok_flag = SWITCH_ON;
    for (loop_i = 0; loop_i < all_ccd_GooseSub_inf.GooseSub_number; loop_i++)
    {
        if (pii_gooseSub[loop_i].cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (all_ccd_GooseSub_inf.GooseSub_inf[loop_i].rec_gooseSub_flag != SWITCH_ON)
        {  // 有GooseSub还没有接收
            rec_ok_flag = 0;
            break;
        }
    }
    if (rec_ok_flag == SWITCH_ON)
    {
        rec_Goose_sub_delay_1ms++;
    }
#endif

    if ((DIO_task_time.start_time != CPU_RESER_WITHDRAW_ALL_SLOT_TIME_S) && (rec_Goose_sub_delay_1ms < 500))
    {  // 8秒时，或GooseSub均收齐，则清所有实时库状态为0的继电器
        return;
    }

    if (all_DO_reset.cpu_reset_withdraw_all_slot_flag == SWITCH_ON)
    {                                        // 上电21秒或GOOSESUB订阅全收齐，同步所有开出插件的状态
        CSDdoQProcess_WithDraw_qd_relay();   // 收启动继电器
        CSDdoQProcess_WithDraw_all_relay();  // 收清所有实时库状态为0的继电器
    }
    all_DO_reset.cpu_reset_withdraw_all_slot_flag = 0;
}
#endif

// #####################################################################################
//		DO插件各状态比较程序区
// #####################################################################################

void save_DO_ret_alm_report(uint8 alm_state)
{
#ifdef DO_SLOT_FUNC_RUN
    INPUT_ALM_REPORT_INF_STRUCT Alm_Report_inf;
    int8                        param[48];
    uint32                      ret_val;
    uint32                      loop_i;

    if (alm_state == 0)
    {
        Alm_Report_inf.Alm_new_state = 0;  // 告警状态
        memset(&param[0], 0, sizeof(param));
    }
    else
    {
        Alm_Report_inf.Alm_new_state = 1;  // 告警状态
        switch (Do_logic_state_ret_alm_param.alm_src)
        {
        case 1:
            ret_val                                     = sprintf(&param[0], "log and relay unsame");
            DevAlmState[DO_LOGIC_RELAY_STATE_UNSAME]    = alm_state ? SWITCH_ON : 0;
            DevAlmStateChg[DO_LOGIC_RELAY_STATE_UNSAME] = SWITCH_ON;
            Alm_Report_inf.Alm_ID                       = DO_LOGIC_RELAY_STATE_UNSAME;  // 告警序号
            break;
        case 2:
            ret_val                                    = sprintf(&param[0], "cpu and relay unsame");  // DO主控状态与DO的继电器接点状态不一致
            DevAlmState[MCTL_DO_RELAY_STATE_UNSAME]    = alm_state ? SWITCH_ON : 0;
            DevAlmStateChg[MCTL_DO_RELAY_STATE_UNSAME] = SWITCH_ON;
            Alm_Report_inf.Alm_ID                      = MCTL_DO_RELAY_STATE_UNSAME;  // 告警序号
            break;
        case 3:
            ret_val                               = sprintf(&param[0], "QD long on");  // QD继电器长期闭合
            DevAlmState[QD_RELAY_LONG_TIME_ON]    = alm_state ? SWITCH_ON : 0;
            DevAlmStateChg[QD_RELAY_LONG_TIME_ON] = SWITCH_ON;
            Alm_Report_inf.Alm_ID                 = QD_RELAY_LONG_TIME_ON;  // 告警序号
            break;
        case 4:
            ret_val                                    = sprintf(&param[0], "DO long on");  // DO的瞬动接点长期闭合
            DevAlmState[DO_WINK_RELAY_LONG_TIME_ON]    = alm_state ? SWITCH_ON : 0;
            DevAlmStateChg[DO_WINK_RELAY_LONG_TIME_ON] = SWITCH_ON;
            Alm_Report_inf.Alm_ID                      = DO_WINK_RELAY_LONG_TIME_ON;  // 告警序号
            break;
        case 5:
            ret_val                                  = sprintf(&param[0], "GooseSub QD unsame");  // GooseSub和GooseSub启动状态不一致
            DevAlmState[GOOSESUB_QD_STATE_UNSAME]    = alm_state ? SWITCH_ON : 0;
            DevAlmStateChg[GOOSESUB_QD_STATE_UNSAME] = SWITCH_ON;
            Alm_Report_inf.Alm_ID                    = GOOSESUB_QD_STATE_UNSAME;  // 告警序号
            break;
        default:
            return;
        }
        ret_val += sprintf(&param[ret_val], " ID=%d", Do_logic_state_ret_alm_param.cpu_ID);
        if (Do_logic_state_ret_alm_param.param_num > 2)
        {
            Do_logic_state_ret_alm_param.param_num = 2;
        }
        for (loop_i = 0; loop_i < Do_logic_state_ret_alm_param.param_num; loop_i++)
        {
            ret_val += sprintf(&param[ret_val], ",%04XH,", Do_logic_state_ret_alm_param.param[loop_i]);
        }
    }

    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
}

// 功能：DO插件继电器状态、逻辑状态、本地状态比较
void Do_Cpu_Logic_Relay_state_check_1s_main_prog(void)
{
#ifdef DO_SLOT_FUNC_RUN
    static uint32 Do_task_1s = 0;
    static uint32 alm_flag   = 0;

    if (task_time.start_time < DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
    {  // 装置启动前120秒不判告警
        return;
    }
    Do_task_1s++;

    if (Do_task_1s == 1)
    {
        collect_Cpu_Logic_realy_state();
    }
    else if (Do_task_1s == 2)
    {  // 判断出口状态不一致
        if (equ_func_define.DO_Slot_Cmp_Mctrl_DO_State_Same_run_flag == SWITCH_ON)
        {  // 开出逻辑返校功能投入
            if (judge_DO_slot_Logic_Relay_State_not_same_1s(&Do_logic_state_ret_alm_param) == true)
            {  // 判断DO的CPU管脚输出与继电器状态是否一致
                alm_flag = SWITCH_ON;
            }
            if (equ_func_define.DO_Slot_Cmp_Mctrl_DO_State_Same_run_flag != SWITCH_ON)
            {  // 只有在单Core模式下才判断
                if (judge_DO_slot_Cpu_Relay_State_not_same_1s(&Do_logic_state_ret_alm_param) == true)
                {  // 判断主CPU的状态与继电器的状态是否一致
                    alm_flag = SWITCH_ON;
                }
            }
        }
    }
    else if (Do_task_1s == 3)
    {
        if (equ_func_define.Do_Slot_Logic_State_LongTime_On_run_flag == SWITCH_ON)
        {  // 监视长期闭合功能投入
            if (judge_DO_slot_LongTime_On_1s(&Do_logic_state_ret_alm_param) == true)
            {  // 判断启动继电器、出口继电器长期闭合
                alm_flag = SWITCH_ON;
            }
        }
    }
    else if (Do_task_1s == 4)
    {  // 判断GooseSub启动和GooseSub出口的状态是否一致
        if (judge_GooseSub_qd_out_same_1s(&Do_logic_state_ret_alm_param) == true)
        {
            alm_flag = SWITCH_ON;
        }
    }
    else if (Do_task_1s == 5)
    {  // 填告警报文
        if (alm_flag == SWITCH_ON)
        {  // 判断是否告警标志已置
            if ((tools_monitor_run_inf.base.st_alarm_state_flag & (1 << ST_RUN_ALARM_TIME_DO_SLOT_RELAY_RET_ALM)) == 0)
            {
                tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_TIME_DO_SLOT_RELAY_RET_ALM);
                save_DO_ret_alm_report(1);
            }
        }
        else
        {
            Do_Logic_state_Ret.DO_alm_can_addr = 0;
            if ((tools_monitor_run_inf.base.st_alarm_state_flag & (1 << ST_RUN_ALARM_TIME_DO_SLOT_RELAY_RET_ALM)) != 0)
            {
                tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_TIME_DO_SLOT_RELAY_RET_ALM);
                save_DO_ret_alm_report(0);
            }
        }
        Do_task_1s = 0;
        alm_flag   = 0;  // 将告警标志清0
        memset((char *)&Do_logic_state_ret_alm_param, 0, sizeof(Do_logic_state_ret_alm_param));
    }
    else
    {
        Do_task_1s = 0;
    }
#endif
}


void collect_Cpu_Logic_realy_state(void)
{
#ifdef DO_SLOT_FUNC_RUN

#ifdef GOOSESUB_FUNC_RUN
    GOOSESUB_DO_DATA_STRUCT *p_GooseSub_DO_data;
    uint32                   loop_i;
    uint32                   tool_state;
    uint32                   GooseSub_or_state;
    uint32                   bit_map;
    uint32                   loop_map;
#endif
    uint32                   temp_uint32;
    uint32                   loop_cpu;


    // 获得CPU插件的各开出插件继电器状态
    for (loop_cpu = 0; loop_cpu < MAX_DOCPU_NUM; loop_cpu++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_cpu].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            Do_Logic_state_Ret.cpu_Do_Real_state[loop_cpu]    = 0;
            Do_Logic_state_Ret.cpu_Do_Real_state_qd[loop_cpu] = 0;
            continue;
        }
        temp_uint32                                    = ST_DIO_RT_data_lib.total_doStateCSD[loop_cpu][1];
        temp_uint32                                    = temp_uint32 * 0x100 + ST_DIO_RT_data_lib.total_doStateCSD[loop_cpu][0];
        Do_Logic_state_Ret.cpu_Do_Real_state[loop_cpu] = temp_uint32;

        temp_uint32 = ST_DIO_RT_data_lib_qd.total_doStateCSD[loop_cpu][1];
        temp_uint32 = temp_uint32 * 0x100 + ST_DIO_RT_data_lib_qd.total_doStateCSD[loop_cpu][0];

        Do_Logic_state_Ret.cpu_Do_Real_state_qd[loop_cpu] = temp_uint32;
#ifdef	GOOSESUB_FUNC_RUN
        // 获得GooseSub逻辑状态
        bit_map           = 1;
        GooseSub_or_state = 0;
        for (loop_i = 0; loop_i < MAX_DO_NUM_IN_BOARD; loop_i++)
        {
            p_GooseSub_DO_data = &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[loop_cpu][loop_i];
            for (loop_map = 0; loop_map < p_GooseSub_DO_data->mapValueNum; loop_map++)
            {
                if (0 != p_GooseSub_DO_data->recValueValid[loop_map])
                {  // 为有效状态
                    if (p_GooseSub_DO_data->recDataBuf[loop_map].value.StVal == SWITCH_ON)
                    {  // 只要有1个动作，则动作
                        GooseSub_or_state |= bit_map;
                        break;
                    }
                }
            }
            bit_map = bit_map * 2;
        }

        tool_state                                         = ST_DIO_RT_data_lib.doStateCSD[TOOL_OR_SEQ][loop_cpu][1] & 0xff;
        tool_state                                         = tool_state * 0x100 + (ST_DIO_RT_data_lib_qd.doStateCSD[TOOL_OR_SEQ][loop_cpu][0] & 0xff);
        Do_Logic_state_Ret.cpu_Do_logic_or_state[loop_cpu] = (GooseSub_or_state | tool_state);
#endif

        // DO插件的逻辑状态合并
        temp_uint32                                               = ST_DIO_RT_data_lib.DO_Slot_Logic_Group[loop_cpu].state[1];
        temp_uint32                                               = temp_uint32 * 0x100 + ST_DIO_RT_data_lib.DO_Slot_Logic_Group[loop_cpu].state[0];
        Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[loop_cpu] = temp_uint32;
        // DO插件的继电器状态合并
        temp_uint32                                               = ST_DIO_RT_data_lib.DO_Slot_Relay_Group[loop_cpu].state[1];
        temp_uint32                                               = temp_uint32 * 0x100 + ST_DIO_RT_data_lib.DO_Slot_Relay_Group[loop_cpu].state[0];
        Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[loop_cpu] = temp_uint32;
    }
#endif
}

// 判断DO插件逻辑和继电器状态不一致
int8 judge_DO_slot_Logic_Relay_State_not_same_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param)
{
    int8 ret_val = false;
#ifdef DO_SLOT_FUNC_RUN
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;
    uint32                              loop_i;

    // 开出逻辑、开出继电器是否不一致
    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_i];
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i]        = 0;
            Do_Logic_state_Ret.dis_total_logic_relay_state_not_same_number[loop_i] = 0;
            continue;
        }

        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {  // 断链
            // 逻辑和继电器不一致
            if (Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
            {
                Do_Logic_state_Ret.all_alm_location = 4;
                Do_Logic_state_Ret.alm_slot_ID      = loop_i + 1;
                Do_Logic_state_Ret.all_alm_number++;
                ret_val                            = true;
                Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

                p_Do_logic_state_ret_alm_param->alm_src   = 1;
                p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                p_Do_logic_state_ret_alm_param->param_num = 0;
            }
            continue;
        }

        // 判断逻辑状态和继电器状态是否一致，只比较有效的返校点
        if ((Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[loop_i] & 0x3FFF) != (Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[loop_i] & 0x3FFF))
        {
            Do_Logic_state_Ret.dis_total_logic_relay_state_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            if (Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
            {
                Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i] = DO_LOGIC_ALM_DELAY_2MIN + 1;
                Do_Logic_state_Ret.all_alm_location                             = 5;
                Do_Logic_state_Ret.alm_slot_ID                                  = loop_i + 1;
                Do_Logic_state_Ret.all_alm_number++;
                ret_val                            = true;
                Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

                p_Do_logic_state_ret_alm_param->alm_src   = 1;
                p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                p_Do_logic_state_ret_alm_param->param_num = 2;
                p_Do_logic_state_ret_alm_param->param[0]  = Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[loop_i] & 0x3FFF;
                p_Do_logic_state_ret_alm_param->param[1]  = Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[loop_i] & 0x3FFF;
            }
        }
        else
        {
            Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i] = 0;
        }
    }
#endif
    return ret_val;
}

// 判断主控状态与DO状态不一致
int8 judge_DO_slot_Cpu_Relay_State_not_same_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param)
{
    int8 ret_val = false;
#ifdef DO_SLOT_FUNC_RUN
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;
    uint16                              loop_i;

    // 主CPU状态、开出继电器是否不一致
    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {  // 4
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_i];
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i]        = 0;
            Do_Logic_state_Ret.dis_total_cpu_Relay_state_not_same_number[loop_i] = 0;
            continue;
        }

        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {  // 断链
            // 主CPU和继电器不一致
            if (Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
            {
                Do_Logic_state_Ret.all_alm_location = 2;
                Do_Logic_state_Ret.alm_slot_ID      = loop_i + 1;
                Do_Logic_state_Ret.all_alm_number++;
                ret_val                            = true;
                Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

                p_Do_logic_state_ret_alm_param->alm_src   = 2;
                p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                p_Do_logic_state_ret_alm_param->param_num = 0;
            }
            continue;
        }

        // 判断主CPU状态和继电器状态是否一致,只比较有效的返校点
        if ((Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[loop_i] & 0x3FFF) != (Do_Logic_state_Ret.cpu_Do_Real_state[loop_i] & 0x3FFF))
        {
            Do_Logic_state_Ret.dis_total_cpu_Relay_state_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            if (Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
            {
                Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i] = DO_LOGIC_ALM_DELAY_2MIN + 1;
                Do_Logic_state_Ret.all_alm_location                           = 3;
                Do_Logic_state_Ret.alm_slot_ID                                = loop_i + 1;
                Do_Logic_state_Ret.all_alm_number++;
                ret_val                            = true;
                Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

                p_Do_logic_state_ret_alm_param->alm_src   = 2;
                p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                p_Do_logic_state_ret_alm_param->param_num = 2;
                p_Do_logic_state_ret_alm_param->param[0]  = Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[loop_i] & 0x3FFF;
                p_Do_logic_state_ret_alm_param->param[1]  = Do_Logic_state_Ret.cpu_Do_Real_state[loop_i] & 0x3FFF;
            }
        }
        else
        {
            Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i] = 0;
        }
    }
#endif
    return ret_val;
}

// 判断DO插件瞬动接点长期闭合
int8 judge_DO_slot_LongTime_On_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param)
{
    int8 ret_val = false;
#ifdef DO_SLOT_FUNC_RUN
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;
    uint16                              loop_i;
    uint32                              longtime_switch_on_flag;

    longtime_switch_on_flag = 0;

    // 判CPU插件启动状态长期闭合
    if (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state == SWITCH_ON)
    {  // 启动继电器打开
        Do_Logic_state_Ret.Qd_state_LongTime_On_Time_1s += JUDGE_DO_STATE_ALM_PERIOD_S;
        longtime_switch_on_flag                 = SWITCH_ON;
        Do_Logic_state_Ret.all_longtime_on_slot = ST_MAIN_CTRL_CORE1_CAN_ID + 1;
    }
    else
    {
        Do_Logic_state_Ret.Qd_state_LongTime_On_Time_1s = 0;
    }
    if (Do_Logic_state_Ret.Qd_state_LongTime_On_Time_1s >= DO_LONGTIME_ON_ALM_DELAY_10MIN)
    {
        Do_Logic_state_Ret.Qd_state_LongTime_On_Time_1s = DO_LONGTIME_ON_ALM_DELAY_10MIN + 1;
        Do_Logic_state_Ret.all_alm_location             = 12;
        Do_Logic_state_Ret.alm_slot_ID                  = 20;
        Do_Logic_state_Ret.all_alm_number++;
        ret_val                            = true;
        Do_Logic_state_Ret.DO_alm_can_addr = ST_MAIN_CTRL_CORE1_CAN_ID + 1;

        p_Do_logic_state_ret_alm_param->alm_src   = 3;
        p_Do_logic_state_ret_alm_param->cpu_ID    = 1;
        p_Do_logic_state_ret_alm_param->param_num = 0;
    }

    // 判断DO插件CPU的管脚长期闭合
    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {  // 4
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_i];
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] = 0;
            continue;
        }

        // 开出插件断链不判，CAN0，CAN1均断链 ,如已告警则保持以前的状态,计数值不加
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {  // 断链
            if (Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] >= DO_LONGTIME_ON_ALM_DELAY_10MIN)
            {
                Do_Logic_state_Ret.all_alm_location = 14;
                Do_Logic_state_Ret.alm_slot_ID      = loop_i + 1;
                Do_Logic_state_Ret.all_alm_number++;
                ret_val                            = true;
                Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

                p_Do_logic_state_ret_alm_param->alm_src   = 4;
                p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                p_Do_logic_state_ret_alm_param->param_num = 0;
            }
            continue;
        }
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].qd_flag != SWITCH_ON)
        {  // 不经启动继电器
            Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] = 0;
            continue;
        }

        if (Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[loop_i] != 0)
        {  // 有闭合的继电器
            Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            longtime_switch_on_flag                 = SWITCH_ON;
            Do_Logic_state_Ret.all_longtime_on_slot = loop_i + DO_BASE_CAN_ID + 1;
        }
        else
        {
            Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] = 0;
        }
        if (Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] >= DO_LONGTIME_ON_ALM_DELAY_10MIN)
        {
            Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] = DO_LONGTIME_ON_ALM_DELAY_10MIN + 1;
            Do_Logic_state_Ret.all_alm_location                           = 15;
            Do_Logic_state_Ret.alm_slot_ID                                = loop_i + 1;
            Do_Logic_state_Ret.all_alm_number++;
            ret_val                            = true;
            Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

            p_Do_logic_state_ret_alm_param->alm_src   = 4;
            p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
            p_Do_logic_state_ret_alm_param->param_num = 1;
            p_Do_logic_state_ret_alm_param->param[0]  = Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[loop_i] & 0x3FFF;
        }
    }

    if (longtime_switch_on_flag == SWITCH_ON)
    {
        Do_Logic_state_Ret.all_longtime_on_number += JUDGE_DO_STATE_ALM_PERIOD_S;
    }
    else
    {
        Do_Logic_state_Ret.all_longtime_on_number = 0;
        Do_Logic_state_Ret.all_longtime_on_slot   = 0;
    }
#endif
    return ret_val;
}

#ifdef DO_SLOT_FUNC_RUN
// GooseSub与启动不一致
int8 judge_GooseSub_qd_out_same_1s(DO_LOGIC_STATE_RET_ALM_PARAM_STRUCT *p_Do_logic_state_ret_alm_param)
{
    int8   ret_val = false;
    uint16 loop_i;
    uint32 BitMap;

    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            Do_Logic_state_Ret.Do_state_Cpu_out_qd_not_same_number[loop_i]        = 0;
            Do_Logic_state_Ret.dis_total_cpu_out_qd_state_not_same_number[loop_i] = 0;
            continue;
        }
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_i].qd_flag != SWITCH_ON)
        {  // 该插件不经启动
            Do_Logic_state_Ret.Do_state_Cpu_out_qd_not_same_number[loop_i]        = 0;
            Do_Logic_state_Ret.dis_total_cpu_out_qd_state_not_same_number[loop_i] = 0;
            continue;
        }

        // 判断GooseSub启动和GooseSub出口的状态
        if (Do_Logic_state_Ret.cpu_Do_Real_state[loop_i] != Do_Logic_state_Ret.cpu_Do_Real_state_qd[loop_i])
        {
            Do_Logic_state_Ret.dis_total_cpu_out_qd_state_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            Do_Logic_state_Ret.Do_state_Cpu_out_qd_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
            if (Do_Logic_state_Ret.Do_state_Cpu_out_qd_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
            {
                Do_Logic_state_Ret.Do_state_Cpu_out_qd_not_same_number[loop_i] = DO_LOGIC_ALM_DELAY_2MIN + 1;
                Do_Logic_state_Ret.all_alm_location                            = 1;
                Do_Logic_state_Ret.alm_slot_ID                                 = loop_i + 1;
                Do_Logic_state_Ret.all_alm_number++;
                ret_val                            = true;
                Do_Logic_state_Ret.DO_alm_can_addr = loop_i + DO_BASE_CAN_ID + 1;

                p_Do_logic_state_ret_alm_param->alm_src   = 5;
                p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                p_Do_logic_state_ret_alm_param->param_num = 2;
                p_Do_logic_state_ret_alm_param->param[0]  = Do_Logic_state_Ret.cpu_Do_Real_state[loop_i];
                p_Do_logic_state_ret_alm_param->param[1]  = Do_Logic_state_Ret.cpu_Do_Real_state_qd[loop_i];
            }
        }
        else
        {
            Do_Logic_state_Ret.Do_state_Cpu_out_qd_not_same_number[loop_i] = 0;
        }

        // 判断all_rt_goose_data_lib.GooseSub_Do_dataBuffer逻辑或后的结果与实际CPU输出状态是否一致
        BitMap = (1 << ST_RUN_ALARM_GOOSESUB_TEST_UNSAME_ALM) | (1 << ST_RUN_ALARM_GOOSESUB_ALM);
        // 在检修不一致或断链情况下不判
        if ((tools_monitor_run_inf.base.st_alarm_state_flag & BitMap) == 0)
        {
            if (Do_Logic_state_Ret.cpu_Do_Real_state[loop_i] != Do_Logic_state_Ret.cpu_Do_logic_or_state[loop_i])
            {
                Do_Logic_state_Ret.dis_total_cpu_out_real_logic_state_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
                Do_Logic_state_Ret.Do_state_Cpu_out_real_logic_not_same_number[loop_i] += JUDGE_DO_STATE_ALM_PERIOD_S;
                if (Do_Logic_state_Ret.Do_state_Cpu_out_real_logic_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
                {
                    Do_Logic_state_Ret.Do_state_Cpu_out_real_logic_not_same_number[loop_i] = DO_LOGIC_ALM_DELAY_2MIN + 1;
                    Do_Logic_state_Ret.all_alm_location                                    = 2;
                    Do_Logic_state_Ret.alm_slot_ID                                         = loop_i + 1;
                    Do_Logic_state_Ret.all_alm_number++;
                    ret_val                            = true;
                    Do_Logic_state_Ret.DO_alm_can_addr = loop_i + 1;

                    p_Do_logic_state_ret_alm_param->alm_src   = 6;
                    p_Do_logic_state_ret_alm_param->cpu_ID    = loop_i + 1;
                    p_Do_logic_state_ret_alm_param->param_num = 2;
                    p_Do_logic_state_ret_alm_param->param[0]  = Do_Logic_state_Ret.cpu_Do_Real_state[loop_i];
                    p_Do_logic_state_ret_alm_param->param[1]  = Do_Logic_state_Ret.cpu_Do_logic_or_state[loop_i];
                }
            }
            else
            {
                Do_Logic_state_Ret.Do_state_Cpu_out_real_logic_not_same_number[loop_i] = 0;
            }
        }
    }

    return ret_val;
}

// 获得开出返校的逻辑状态
void get_alm_DO_State_Logic_err_inf(void)
{
    uint32 temp_uint32;
    uint32 bit_map;
    uint16 loop_i;

    // 开出逻辑状态出错信息，出错次数*104+序号*102+定位
    temp_uint32                                               = Do_Logic_state_Ret.all_alm_number;
    temp_uint32                                               = temp_uint32 * 100 + Do_Logic_state_Ret.alm_slot_ID;
    temp_uint32                                               = temp_uint32 * 100 + Do_Logic_state_Ret.all_alm_location;
    Do_Logic_state_Ret.Do_alm_monitor[DO_STATE_LOGIC_ERR_INF] = temp_uint32;

    // 启动继电器告警,bit1-长期闭合告警
    temp_uint32 = 0;

    if (Do_Logic_state_Ret.Qd_state_LongTime_On_Time_1s >= DO_LONGTIME_ON_ALM_DELAY_10MIN)
    {
        temp_uint32 |= 1;
    }
    Do_Logic_state_Ret.Do_alm_monitor[DO_STATE_QDJ_ALM] = htonl_86(temp_uint32);

    // DO输出CPU插件和继电器不一致告警,1bit--1个插件
    temp_uint32 = 0;
    bit_map     = 1;
    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {  // MAX_DOCPU_NUM
        if (Do_Logic_state_Ret.Do_state_Cpu_Relay_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
        {
            temp_uint32 |= bit_map;
        }
        bit_map = bit_map * 2;
    }
    Do_Logic_state_Ret.Do_alm_monitor[DO_STATE_CPU_LOGIC_NOT_SAME_ALM] = htonl_86(temp_uint32);
    // DO输出继电器和逻辑不一致告警,1bit--1个插件
    temp_uint32 = 0;
    bit_map     = 1;
    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {  // MAX_DOCPU_NUM
        if (Do_Logic_state_Ret.Do_state_Logic_Relay_not_same_number[loop_i] >= DO_LOGIC_ALM_DELAY_2MIN)
        {
            temp_uint32 |= bit_map;
        }
        bit_map = bit_map * 2;
    }
    Do_Logic_state_Ret.Do_alm_monitor[DO_STATE_RELAY_LOGIC_NOT_SAME_ALM] = htonl_86(temp_uint32);

    // 继电器长期闭合告警,1bit--1个插件
    temp_uint32 = 0;
    bit_map     = 1;
    for (loop_i = 0; loop_i < MAX_DOCPU_NUM; loop_i++)
    {  // MAX_DOCPU_NUM
        if (Do_Logic_state_Ret.Do_state_Logic_LongTime_On_Time_1s[loop_i] >= DO_LONGTIME_ON_ALM_DELAY_10MIN)
        {
            temp_uint32 |= bit_map;
        }
        bit_map = bit_map * 2;
    }
    Do_Logic_state_Ret.Do_alm_monitor[DO_STATE_RELAY_LONGTIME_ON_ALM] = htonl_86(temp_uint32);

    // 启动继电器状态,bit1-CPU启动状态
    temp_uint32 = 0;
    // CPU插件实时状态
    if (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state == SWITCH_ON)
    {
        temp_uint32 |= 0x1;
    }
    if (all_DIO_comm_state_monitor_inf.qd_relay_state.DI_slot_qd_relay_state == SWITCH_ON)
    {  // DI1的启动继电器的状态
        temp_uint32 |= 0x2;
    }
    Do_Logic_state_Ret.Do_alm_monitor[DO_STATE_QDJ_STATE] = htonl_86(temp_uint32);

    // 继电器逻辑长期闭合计时*102+DO序号
    temp_uint32                                            = Do_Logic_state_Ret.all_longtime_on_number;
    temp_uint32                                            = temp_uint32 * 100 + Do_Logic_state_Ret.all_longtime_on_slot;
    Do_Logic_state_Ret.Do_alm_monitor[DO_LONGTIME_RUN_INF] = temp_uint32;
}

// 获得开出返校的逻辑状态
void get_each_DO_State_Logic_err_inf(void)
{
    uint32 temp_uint32;

    // 各插件的状态监视
    // DO1的各状态
    temp_uint32 = 0;
    if (all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[0].not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
    {  // 断链
        temp_uint32 = 0x80000000;
    }
    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[0].cfg_flag != SWITCH_ON)
    {  // 该插件没有投运
        temp_uint32 |= 0x40000000;
    }
    // CPU插件的DO1输出状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO1_OUT_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state[0] & 0xffff);
    // CPU插件的DO1启动状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO1_QD_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state_qd[0] & 0xffff);
    // DO1的逻辑状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_LOGIC_DO1_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[0] & 0xffff));
    // DO1的继电器接点状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_RELAY_DO1_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[0] & 0xffff));
    // DO1的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑
    temp_uint32 = Do_Logic_state_Ret.dis_total_logic_relay_state_not_same_number[0] % 40000;
    temp_uint32 = temp_uint32 * 100000 + (Do_Logic_state_Ret.dis_total_cpu_Relay_state_not_same_number[0] % 100000);
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_DO1_NOT_SAME_NUMBER] = temp_uint32;

    // DO2插件的各状态
    temp_uint32 = 0;
    if (all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[1].not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
    {  // 断链
        temp_uint32 = 0x80000000;
    }
    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[1].cfg_flag != SWITCH_ON)
    {  // 该插件没有投运
        temp_uint32 |= 0x40000000;
    }
    // CPU插件的DO2状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO2_OUT_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state[1] & 0xffff);
    // CPU插件的DO2启动状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO2_QD_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state_qd[1] & 0xffff);
    // DO2的逻辑状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_LOGIC_DO2_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[1] & 0xffff));
    // DO2的继电器接点状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_RELAY_DO2_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[1] & 0xffff));
    // DO2的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑
    temp_uint32 = Do_Logic_state_Ret.dis_total_logic_relay_state_not_same_number[1] % 40000;
    temp_uint32 = temp_uint32 * 100000 + (Do_Logic_state_Ret.dis_total_cpu_Relay_state_not_same_number[1] % 100000);
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_DO2_NOT_SAME_NUMBER] = temp_uint32;

    // DO3插件的各状态
    temp_uint32 = 0;
    if (all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[2].not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
    {  // 断链
        temp_uint32 = 0x80000000;
    }
    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[2].cfg_flag != SWITCH_ON)
    {  // 该插件没有投运
        temp_uint32 |= 0x40000000;
    }
    // CPU插件的DO3状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO3_OUT_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state[2] & 0xffff);
    // CPU插件的DO3启动状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO3_QD_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state_qd[2] & 0xffff);
    // DO3的逻辑状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_LOGIC_DO3_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[2] & 0xffff));
    // DO3的继电器接点状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_RELAY_DO3_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[2] & 0xffff));
    // DO3的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑
    temp_uint32 = Do_Logic_state_Ret.dis_total_logic_relay_state_not_same_number[2] % 40000;
    temp_uint32 = temp_uint32 * 100000 + (Do_Logic_state_Ret.dis_total_cpu_Relay_state_not_same_number[2] % 100000);
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_DO3_NOT_SAME_NUMBER] = temp_uint32;

    // DO4插件的各状态
    temp_uint32 = 0;
    if (all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[3].not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
    {  // 断链
        temp_uint32 = 0x80000000;
    }
    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[3].cfg_flag != SWITCH_ON)
    {  // 该插件没有投运
        temp_uint32 |= 0x40000000;
    }
    // CPU插件的DO4状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO4_OUT_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state[3] & 0xffff);
    // CPU插件的DO4启动状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_CPU_DO4_QD_STATE] = htonl_86(Do_Logic_state_Ret.cpu_Do_Real_state_qd[3] & 0xffff);
    // DO4的逻辑状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_LOGIC_DO4_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Logic_Data_ret_state[3] & 0xffff));
    // DO4的继电器接点状态
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_RELAY_DO4_STATE] =
        htonl_86(temp_uint32 | (Do_Logic_state_Ret.Do_Slot_Relay_Data_ret_state[3] & 0xffff));
    // DO4的不一致计时累计(秒),继电器和逻辑*105+CPU和逻辑
    temp_uint32 = Do_Logic_state_Ret.dis_total_logic_relay_state_not_same_number[3] % 40000;
    temp_uint32 = temp_uint32 * 100000 + (Do_Logic_state_Ret.dis_total_cpu_Relay_state_not_same_number[3] % 100000);
    Do_Logic_state_Ret.each_Do_Logic_monitor[EACH_DO_STATE_DO4_NOT_SAME_NUMBER] = temp_uint32;
}
#endif

// #######################################################################################
// 将各DIO插件转发给工具报文
int8 Send_Can1_DIO_2_tools_net_prog(ALL_CAN_REC_SOCKET_REPORT_STRUCT *p_all_can_rec_socket_report)
{
    CAN_EXTENDER_ID_STRUCT   *p_can_extender_ID;
    uint32                    loop_i;
    uint8                     cal_sum;
    uint32                    report_len;
    uint8                     net_send_buff[MAX_NET_SOCKET_LENGTH];
    ENET_SEND_PORT_DEF_STRUCT enet_send_port_def;
    uint32                    bit_map;

    p_can_extender_ID = (CAN_EXTENDER_ID_STRUCT *)&p_all_can_rec_socket_report->can_extender_ID;

    report_len = p_all_can_rec_socket_report->can_buff[0];
    // chengenmin 2025-08-12
    // if(report_len>=120){            //长度不正确
    if (report_len > 256)
    {  // 长度不正确
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_socket_err_number++;
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_err_locate = 10;
        return false;
    }
    // 检查校验和是否正确
    cal_sum = 0;
    for (loop_i = 0; loop_i < report_len + 2; loop_i++)
    {  // chengenmin 2025-08-12
        cal_sum += p_all_can_rec_socket_report->can_buff[loop_i];
    }
    if (cal_sum != p_all_can_rec_socket_report->can_buff[report_len + 2])
    {  // chengenmin 2025-08-12
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_socket_err_number++;
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_err_locate = 11;
        return false;
    }

    switch (p_can_extender_ID->order_code)
    {
    case CAN_CODE_LOOP_CPU_2_TOOLS_UP_CMD:                   // DIO上送给工具
        net_send_buff[0] = MONITOR_TOOLS_CAN_ID;             // CAN目标地址
        net_send_buff[1] = p_can_extender_ID->Src_can_addr;  // CAN源地址
        net_send_buff[2] = p_can_extender_ID->order_code;    // CAN命令码
        for (loop_i = 0; loop_i < report_len + 3; loop_i++)
        {  // chengenmin 2025-08-12
            net_send_buff[3 + loop_i] = p_all_can_rec_socket_report->can_buff[loop_i];
        }

        report_len = report_len + 6;  // chengenmin 2025-08-12
        if (report_len <= 64)
        {  // 当以太网长度小于64个时，后面补0
            for (loop_i = report_len; loop_i < 64; loop_i++)
            {
                net_send_buff[loop_i] = 0;
            }
            report_len = 64;
        }

        memset(&enet_send_port_def, 0, sizeof(enet_send_port_def));
        enet_send_port_def.enet_send_Port_type = tools_monitor_run_inf.base.rec_tools_PortType;  // 发送以太网类型，内网0x41，外网0x02
        bit_map                                = 0x01;
        for (loop_i = 0; loop_i < tools_monitor_run_inf.base.rec_tools_Src_Port_ID; loop_i++)
        {
            bit_map = bit_map << 1;
        }
        enet_send_port_def.nEthMask[0] = bit_map;  // 发送网口号，按Bit定义
        statistics_eth_send_number(&enet_send_port_def);
        if (sendto_raw_socket(0,                                              // 发送优先级
                              ETH_SEND_TOOLS_SOCKET_ID,                       // Socket序号，填写到队列
                              &net_send_buff[0],                              // 报文类型后面的内容
                              report_len,                                     // 报文长度
                              0,                                              // 发送标志
                              enet_send_port_def,                             // 发送的端口
                              &tools_monitor_run_inf.base.slot_2_Tools_DstMac[0],  // 目的MAC地址
                              htons_86(ETHTYPE_TOOLS),                        // 报文类型
                              0) == true)
        {  // VLAN
            all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_socket_ok_number++;
        }
        else
        {
            all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_socket_err_number++;
            all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_err_locate = 12;
        }

        break;

    default:
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_socket_err_number++;
        all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf.send_err_locate = 13;
        return false;
    }

    return true;
}


void send_Time_Can_Report(uint8 SrcCanID, uint8 DestCanID)
{
    EACH_APP_16BYTE_SEND_BUFF_STRUCT App_int_send_buff;
    CAN_EXTENDER_ID_STRUCT          *p_can_externder_ID;
    uint8                           *p_uint8;
    uint8                           *pU8Rpt;
    uint8                            MsgLen;

    // 填写扩展Can_ID
    p_can_externder_ID                = (CAN_EXTENDER_ID_STRUCT *)&App_int_send_buff.can_extender_ID;
    p_can_externder_ID->order_code    = CAN_CODE_INT_TIME_CMD;  // 主控发送召唤各插件的版本和CRC、重启信息
    p_can_externder_ID->Dest_can_addr = DestCanID;              // 目的地址
    p_can_externder_ID->Src_can_addr  = SrcCanID;               // 源地址
    // 填写报文缓存区
    p_uint8 = &App_int_send_buff.send_buff[0];
    pU8Rpt  = p_uint8;

    *p_uint8++ = 6;  // 长度

    *p_uint8++ = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC & 0xFF;  // 秒低位
    *p_uint8++ = (gps_sync_inf.Irigb_Clk_Time_Edge.nUTC >> 8) & 0xff;
    *p_uint8++ = (gps_sync_inf.Irigb_Clk_Time_Edge.nUTC >> 16) & 0xff;
    *p_uint8++ = (gps_sync_inf.Irigb_Clk_Time_Edge.nUTC >> 24) & 0xff;  // 秒高位

    *p_uint8++ = gps_sync_inf.Irigb_Clk_Time_Edge.nLeapSecond;   // 润秒
    *p_uint8++ = gps_sync_inf.Irigb_Clk_Time_Edge.nTimeQuality;  // 对时质量

    MsgLen                     = (uint16)(p_uint8 - pU8Rpt);
    *p_uint8++                 = sys_CalcCheckSum_8(&pU8Rpt[0], MsgLen);  // 校验和
    App_int_send_buff.send_len = p_uint8 - pU8Rpt;                        // 报文长度

    // Can1网发1帧
    app_input_can_int_socket(&App_int_send_buff, CAN1_APP_ID);
}

#ifdef	DI_SLOT_FUNC_RUN
// ##########################################################################
//							检修状态程序区
// ############################################################################
//	装置检修压板状态设置
void Check_EnableProcess(void)
{

    if (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_TEST_DI].val == SWITCH_ON)  // 读装置的检修状态 为检修
    {
        if (GooseSub_testunsame.Equ_TestEna == 0)  // 以前为非检修
        {
            GooseSub_testunsame.Equ_TestEna       = SWITCH_ON;
            GooseSub_testunsame.Equ_TestEnaChgDef = SWITCH_ON;  // 检修状态改变
            tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_EQU_TEST_STATE);
        }
        else
        {
            GooseSub_testunsame.Equ_TestEna = SWITCH_ON;
            tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_EQU_TEST_STATE);
        }
    }
    else  // 当前没有检修
    {
        if (GooseSub_testunsame.Equ_TestEna == SWITCH_ON)  // 以前检修
        {
            GooseSub_testunsame.Equ_TestEna       = 0;
            GooseSub_testunsame.Equ_TestEnaChgDef = SWITCH_ON;
            tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_EQU_TEST_STATE);
        }
        else
        {
            GooseSub_testunsame.Equ_TestEna = 0;
            tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_EQU_TEST_STATE);
        }
    }
}

// 遥信电源丢失瞬间，检修从1->0时，则保持1状态
// 装置检修压板状态设置
void yaoxin_lost_keep_Check_EnableProcess(void)
{



    if (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_YAOXIN_POWER_DI].val != GooseSub_testunsame.yaoxin_lost_power_state)
    {  // 遥信电源消失变位
        GooseSub_testunsame.yaoxin_lost_power_state = ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_YAOXIN_POWER_DI].val;
        GooseSub_testunsame.yaoxin_lost_time_100ms  = 0;  // 计时器清0
    }

    if ((ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_TEST_DI].val == GooseSub_testunsame.real_Equ_TestEna) &&
        (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_YAOXIN_POWER_DI].val == SWITCH_ON))
    {  // 检修状态没有变化
        return;
    }
    GooseSub_testunsame.real_Equ_TestEna = ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_TEST_DI].val;

    if (GooseSub_testunsame.yaoxin_lost_time_100ms < 20)
    {  // 遥信电源丢失2秒期间，
        if (GooseSub_testunsame.real_Equ_TestEna != SWITCH_ON)			//检修压板为分
        {  // 检修状态保持现状,从1到0，则检修保持历史状态
            return;
        }
    }
    Check_EnableProcess();  // 装置检修压板状态是否改变
}
#endif

#ifdef	AI_SLOT_FUNC_RUN
//装置复位后刷新AI的GoosePub点
void reset_refresh_AI_GoosePub(void)
{
	uint32								loop_slot;
	uint32								loop_road;
    EACH_ANA_LIB_STRUCT                 *p_each_ana_lib;

	for(loop_slot=0;loop_slot<MAX_AICPU_NUM;loop_slot++){
		if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
		{											// 没有配置
			continue;
		}
		for(loop_road=0;loop_road<MAX_AI_NUM_IN_BOARD;loop_road++)
		{
			p_each_ana_lib      = &ST_DIO_RT_data_lib.AI_Slot_Data_Value[loop_slot][loop_road];
			p_each_ana_lib->Exec_vlv_flag                                                  = SWITCH_ON;
            ST_DIO_RT_data_lib.GoosePub_AI_Slot_Data_Value[loop_slot][loop_road]= p_each_ana_lib->val_float;
		}
		ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[loop_slot].AI_Slot_Datachg_flag = SWITCH_ON;
	}
}

#endif

#endif

