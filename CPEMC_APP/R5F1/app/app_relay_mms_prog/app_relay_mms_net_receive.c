#include <stdio.h>
#include "../app_common_prog/must_all_include.h"

#ifdef RELAY_MMS_FUNC_RUN

// 动作报文处理
int8 handle_Relay_MMS_Close_report(RELAY_MMS_INSIDE_NET_REPORT_STRUCT *p_Relay_mms_inside_net_Report, uint32 Src_Can_ID)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint32                              rec_flag;
    uint16                              rec_StNum;
    uint32                              Relay_mms_can_offset;
    uint16                              cal_crc;
    uint16                              report_crc;
    uint8                              *p_uint8;
    uint32                              group_Num;
    uint32                              loop_group;
    uint32                              loop_i;
    uint8                               group_ID_fan;
    uint8                               group_ID;
    uint8                               out_code;
    uint8                               out_code_fan;
    uint32                              report_len;
    uint32                              Do_ID;
    uint32                              Bit_map;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;
    Relay_mms_can_offset          = Src_Can_ID - MAIN_CTRL_CPU_BASE_CAN_ID;
    rec_flag                      = 0;
    if (Relay_mms_run_inf.DO_StNum_idle_1ms[Relay_mms_can_offset] > 500)
    {  // 不是重复报文全收
        rec_flag = SWITCH_ON;
    }
    p_uint8   = &p_Relay_mms_inside_net_Report->buff[0];
    rec_StNum = p_uint8[1];
    rec_StNum = rec_StNum * 0x100 + p_uint8[0];
    if (judge_can_cnt_add_uint16(rec_StNum, Relay_mms_run_inf.DO_StNum[Relay_mms_can_offset]) == TRUE)
    {  // 为新报文
        rec_flag = SWITCH_ON;
    }
    Relay_mms_run_inf.DO_StNum[Relay_mms_can_offset]          = rec_StNum;
    Relay_mms_run_inf.DO_StNum_idle_1ms[Relay_mms_can_offset] = 0;
    if (rec_flag != SWITCH_ON)
    {  // 为重复帧
        return FALSE;
    }
    group_Num  = p_uint8[2];
    report_len = 4 * group_Num + 3;
    cal_crc    = sys_CalcArrayCrc_16_Interrupt(&p_uint8[0], report_len, 0);
    report_crc = p_uint8[report_len + 1];
    report_crc = report_crc * 0x100 + p_uint8[report_len];
    if (report_crc != cal_crc)
    {  // CRC 不正确
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 10;
        return FALSE;
    }
    // 检查正反码是否正确
    for (loop_group = 0; loop_group < group_Num; loop_group++)
    {
        group_ID     = p_uint8[4 * loop_group + 3];
        group_ID_fan = p_uint8[4 * loop_group + 4];
        out_code     = p_uint8[4 * loop_group + 5];
        out_code_fan = p_uint8[4 * loop_group + 6];
        if ((group_ID != (uint8)(~group_ID_fan)) || (out_code != (uint8)(~out_code_fan)))
        {  // 正反码不一致
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf->rec_err_locate = 11;
            return FALSE;
        }
    }

    // 填写数据库和GoosePub点
    for (loop_group = 0; loop_group < group_Num; loop_group++)
    {
        group_ID = p_uint8[4 * loop_group + 3] - 1;
        out_code = p_uint8[4 * loop_group + 5];
        Bit_map  = 1;
        for (loop_i = 0; loop_i < 8; loop_i++)
        {
            if ((out_code & Bit_map) != 0)
            {

                Do_ID                                                         = 8 * group_ID + loop_i;  // chengenmin 2025-04-02
                MMS_RT_data_lib.Virtual_GoosePub_DO_Boolen_State[0][Do_ID].val = SWITCH_ON;
                GoosePub_Relay_MMS_Virtual_DO_SLot_From(0, Do_ID, SWITCH_ON, 0);  // 填写GoosePub报文
            }
            Bit_map = Bit_map * 2;
        }
    }

    return TRUE;
}

// 收回报文处理
int8 handle_Relay_MMS_Open_report(RELAY_MMS_INSIDE_NET_REPORT_STRUCT *p_Relay_mms_inside_net_Report, uint32 Src_Can_ID)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint32                              rec_flag;
    uint16                              rec_StNum;
    uint32                              Relay_mms_can_offset;
    uint16                              cal_crc;
    uint16                              report_crc;
    uint8                              *p_uint8;
    uint32                              group_Num;
    uint32                              loop_group;
    uint32                              loop_i;
    uint8                               group_ID_fan;
    uint8                               group_ID;
    uint8                               out_code;
    uint8                               out_code_fan;
    uint32                              report_len;
    uint32                              Do_ID;
    uint32                              Bit_map;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;
    Relay_mms_can_offset          = Src_Can_ID - MAIN_CTRL_CPU_BASE_CAN_ID;
    rec_flag                      = 0;
    if (Relay_mms_run_inf.DO_StNum_idle_1ms[Relay_mms_can_offset] > 500)
    {  // 不是重复报文全收
        rec_flag = SWITCH_ON;
    }
    p_uint8   = &p_Relay_mms_inside_net_Report->buff[0];
    rec_StNum = p_uint8[1];
    rec_StNum = rec_StNum * 0x100 + p_uint8[0];
    if (judge_can_cnt_add_uint16(rec_StNum, Relay_mms_run_inf.DO_StNum[Relay_mms_can_offset]) == TRUE)
    {  // 为新报文
        rec_flag = SWITCH_ON;
    }
    Relay_mms_run_inf.DO_StNum[Relay_mms_can_offset]          = rec_StNum;
    Relay_mms_run_inf.DO_StNum_idle_1ms[Relay_mms_can_offset] = 0;
    if (rec_flag != SWITCH_ON)
    {  // 为重复帧
        return FALSE;
    }
    group_Num  = p_uint8[2];
    report_len = 4 * group_Num + 3;
    cal_crc    = sys_CalcArrayCrc_16_Interrupt(&p_uint8[0], report_len, 0);
    report_crc = p_uint8[report_len + 1];
    report_crc = report_crc * 0x100 + p_uint8[report_len];
    if (report_crc != cal_crc)
    {  // CRC 不正确
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 20;
        return FALSE;
    }
    // 检查正反码是否正确
    for (loop_group = 0; loop_group < group_Num; loop_group++)
    {
        group_ID     = p_uint8[4 * loop_group + 3];
        group_ID_fan = p_uint8[4 * loop_group + 4];
        out_code     = p_uint8[4 * loop_group + 5];
        out_code_fan = p_uint8[4 * loop_group + 6];
        if ((group_ID != (uint8)(~group_ID_fan)) || (out_code != (uint8)(~out_code_fan)))
        {  // 正反码不一致
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf->rec_err_locate = 21;
            return FALSE;
        }
    }

    // 填写数据库和GoosePub点
    for (loop_group = 0; loop_group < group_Num; loop_group++)
    {
        group_ID = p_uint8[4 * loop_group + 3] - 1;
        out_code = p_uint8[4 * loop_group + 5];
        Bit_map  = 1;
        for (loop_i = 0; loop_i < 8; loop_i++)
        {
            if ((out_code & Bit_map) != 0)
            {
                Do_ID                                                         = 8 * group_ID + loop_i;  // chengenmin 2025-04-02
                MMS_RT_data_lib.Virtual_GoosePub_DO_Boolen_State[0][Do_ID].val = 0;
                GoosePub_Relay_MMS_Virtual_DO_SLot_From(0, Do_ID, 0, 0);  // 填写GoosePub报文
            }
            Bit_map = Bit_map * 2;
        }
    }

    return TRUE;
}

// 全状态报文处理
int8 handle_Relay_MMS_all_state_report(RELAY_MMS_INSIDE_NET_REPORT_STRUCT *p_Relay_mms_inside_net_Report)
{
    EACH_MMS_LIB_STRUCT *p_Relay_mms_DO_state;
    uint16               road_num;
    uint8               *p_uint8;
    uint32               loop_road;
    uint8                DO_state;

    p_uint8                                             = &p_Relay_mms_inside_net_Report->buff[0];

    if (p_uint8[0] != 1 || p_uint8[4] != 0x81 )
        return FALSE;

    road_num                                            = p_uint8[6] * 0x100 + p_uint8[5];
    //MMS_RT_data_lib.Relay_MMS_Virtual_GoosePub_DO_number = road_num;
    // 填写数据库和GoosePub点
    for (loop_road = 0; loop_road < road_num; loop_road++)
    {
        DO_state             = p_uint8[7 + loop_road];  // chengenmin 2025-04-02
        p_Relay_mms_DO_state = &MMS_RT_data_lib.Virtual_GoosePub_DO_Boolen_State[0][loop_road];
        if ((DO_state & 0x03) == 0x02)
        {  // 为闭合状态
            if(p_Relay_mms_DO_state->val != SWITCH_ON)
            {
                p_Relay_mms_DO_state->val = SWITCH_ON;
                GoosePub_Relay_MMS_Virtual_DO_SLot_From(0, loop_road, SWITCH_ON, 0);  // 填写GoosePub报文
            }
        }
        else
        {
            if(p_Relay_mms_DO_state->val != 0)
            {
                p_Relay_mms_DO_state->val = 0;
                GoosePub_Relay_MMS_Virtual_DO_SLot_From(0, loop_road, 0, 0);  // 填写GoosePub报文
            }
        }
        p_Relay_mms_DO_state->q = DO_state & 0xFC;  // 取高6位

    }

    return TRUE;
}

// GooseSub解码主程序
bool handle_Relay_mms_EthDecode_main(NET_RAW_PKG_INFO *pInfo)
{

    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    RELAY_MMS_INSIDE_NET_REPORT_STRUCT *p_Relay_mms_inside_net_Report;
    uint8                              *p_buff_uint8;
    int8                                ret_val=FALSE;
    uint32                              apdu_report_len;
    uint32                              report_sum32;
    uint32                              cal_sum32;


    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;
    if (pInfo->PortType != INSIDE_HECTO_METH_TYPE)
    {  // 该报文只限制内网 以太网端口号出错
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 30;
        return FALSE;
    }

    if (pInfo->nEtherType != (ETHTYPE_RELAY_MMS))
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 31;
        return FALSE;
    }


    // 检查校验和
    p_Relay_mms_inside_net_Report = (RELAY_MMS_INSIDE_NET_REPORT_STRUCT *)pInfo->pRawPkg;

    apdu_report_len               = p_Relay_mms_inside_net_Report->len;
    if (apdu_report_len > 512)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 32;
        return FALSE;
    }
    // 解析控保主机和MMS报文
    cal_sum32    = sys_CalcCheckSum_32((uint32 *)pInfo->pRawPkg, (apdu_report_len) / 4);
    p_buff_uint8 = (uint8 *)&pInfo->pRawPkg[apdu_report_len];  //???? chengenmin 2025-04-01
    report_sum32 = p_buff_uint8[3];
    report_sum32 = report_sum32 * 0x100 + p_buff_uint8[2];
    report_sum32 = report_sum32 * 0x100 + p_buff_uint8[1];
    report_sum32 = report_sum32 * 0x100 + p_buff_uint8[0];
    if (report_sum32 != cal_sum32)
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 33;
        return FALSE;
    }

/*
    if (p_Relay_mms_inside_net_Report->type == RELAY_MMS_2_SELF_ALL_DO_CLOSE_CMD)
    {  // 动作报文
        ret_val = handle_Relay_MMS_Close_report(p_Relay_mms_inside_net_Report, p_Relay_mms_inside_net_Report->Can_Src_Addr);
        p_each_comm_state_monitor_inf->not_rec_time_1s = 0;
    }
    if (p_Relay_mms_inside_net_Report->type == RELAY_MMS_2_SELF_ALL_DO_OPEN_CMD)
    {  // 收回报文
        ret_val = handle_Relay_MMS_Open_report(p_Relay_mms_inside_net_Report, p_Relay_mms_inside_net_Report->Can_Src_Addr);
        p_each_comm_state_monitor_inf->not_rec_time_1s = 0;
    }
    */
	ret_val =FALSE;
    if (p_Relay_mms_inside_net_Report->type == RELAY_MMS_2_SELF_ALL_DO_STATE_CMD)
    {  // 全状态报文
        ret_val                                        = handle_Relay_MMS_all_state_report(p_Relay_mms_inside_net_Report);
        p_each_comm_state_monitor_inf->not_rec_time_1s = 0;
    }
    if (ret_val == TRUE)
    {
        p_each_comm_state_monitor_inf->rec_socket_ok_number++;
    }
    else
    {
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf->rec_err_locate = 36;
    }

    return ret_val;
}

// 检查控保主机的DO状态与GoosePub插件的状态是否一致
void check_Relay_MMS_DO_state_DBlib_unsame_1min(void)
{
    uint32 alm_flag;
    uint32 loop_road;

    alm_flag = 0;
    for (loop_road = 0; loop_road < MMS_RT_data_lib.Relay_MMS_Virtual_GoosePub_DO_number; loop_road++)
    {
        if (MMS_RT_data_lib.Virtual_GoosePub_DO_Boolen_State[0][loop_road].val !=
            MMS_RT_data_lib.Relay_MMS_Virtual_GoosePub_DO_Boolen_all_State[0][loop_road].val)
        {
            alm_flag = SWITCH_ON;
            break;
        }
    }

    if (alm_flag == SWITCH_ON)
    {
        tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME]++;
        if (tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME] >= 3)
        {
            tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME] = 4;
        }
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME);
        if (DevAlmState[EQU_RELAY_2_GOPUB_DO_STATE_UNSAME] != SWITCH_ON)
        {
            DevAlmState[EQU_RELAY_2_GOPUB_DO_STATE_UNSAME]    = SWITCH_ON;
            DevAlmStateChg[EQU_RELAY_2_GOPUB_DO_STATE_UNSAME] = TRUE;
            input_no_param_alarm_report(EQU_RELAY_2_GOPUB_DO_STATE_UNSAME, 1);
        }
    }
    else
    {
        tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME] = 0;
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_REALY_MMS_DO_STATE_UNSAME);
        if (DevAlmState[EQU_RELAY_2_GOPUB_DO_STATE_UNSAME] == SWITCH_ON)
        {
            DevAlmState[EQU_RELAY_2_GOPUB_DO_STATE_UNSAME]    = 0;
            DevAlmStateChg[EQU_RELAY_2_GOPUB_DO_STATE_UNSAME] = TRUE;
            input_no_param_alarm_report(EQU_RELAY_2_GOPUB_DO_STATE_UNSAME, 0);
        }
    }
}

// 判断控保主机和MMS内网网络断链
void judge_relay_mms_net_break_1s(void)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_comm_state_monitor_inf;

    p_comm_state_monitor_inf = &all_comm_state_monitor_inf.Relay_MMS_comm_state_monitor_inf;
    p_comm_state_monitor_inf->not_rec_time_1s++;
    p_comm_state_monitor_inf->not_send_time_1s++;
    // 接收控保主机和MMS断链
    if (p_comm_state_monitor_inf->not_rec_time_1s >= ALARM_DELAY_LONG_120)
    {
        p_comm_state_monitor_inf->not_rec_time_1s = ALARM_DELAY_LONG_120 + 1;
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ST_REC_REALY_MMS_BREAK);
        if (DevAlmState[EQU_REC_RELAY_MMS_INNET_BREAK] != SWITCH_ON)
        {
            DevAlmState[EQU_REC_RELAY_MMS_INNET_BREAK]    = SWITCH_ON;
            DevAlmStateChg[EQU_REC_RELAY_MMS_INNET_BREAK] = SWITCH_ON;
        }
    }
    else
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_ST_REC_REALY_MMS_BREAK);
        if (DevAlmState[EQU_REC_RELAY_MMS_INNET_BREAK] == SWITCH_ON)
        {
            DevAlmState[EQU_REC_RELAY_MMS_INNET_BREAK]    = 0;
            DevAlmStateChg[EQU_REC_RELAY_MMS_INNET_BREAK] = SWITCH_ON;
        }
    }

    // 发送给控保主机和MMS报文阻塞
    if (p_comm_state_monitor_inf->not_send_time_1s >= ALARM_DELAY_LONG_120)
    {
        p_comm_state_monitor_inf->not_send_time_1s = ALARM_DELAY_LONG_120 + 1;
        tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1 << EQU_ALARM_ST_SEND_REALY_MMS_BREAK);
        if (DevAlmState[EQU_SEND_2_RELAY_MMS_INNET_BREAK] != SWITCH_ON)
        {
            DevAlmState[EQU_SEND_2_RELAY_MMS_INNET_BREAK]    = SWITCH_ON;
            DevAlmStateChg[EQU_SEND_2_RELAY_MMS_INNET_BREAK] = SWITCH_ON;
        }
    }
    else
    {
        tools_monitor_run_inf.base.Equ_alarm_state_flag &= ~(1 << EQU_ALARM_ST_SEND_REALY_MMS_BREAK);
        if (DevAlmState[EQU_SEND_2_RELAY_MMS_INNET_BREAK] == SWITCH_ON)
        {
            DevAlmState[EQU_SEND_2_RELAY_MMS_INNET_BREAK]    = 0;
            DevAlmStateChg[EQU_SEND_2_RELAY_MMS_INNET_BREAK] = SWITCH_ON;
        }
    }
}

#endif
