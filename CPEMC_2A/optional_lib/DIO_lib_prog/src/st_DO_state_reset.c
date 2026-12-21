#ifdef	SMARTDEV_FUNC 
#include "must_all_include.h"
#endif
#include	"../include/all_DIO_include.h"

uint8_t QD_seq = 0;

#ifdef	DO_SLOT_FUNC_RUN 

ALL_DO_RESET_STRUCT all_DO_reset;

void Mctrl_Send_Do_soe(uint8_t GrpNo, uint8_t NoInGrp_new, uint8_t NoInGrp_old, uint8_t DestCanID, uint8_t operate_flag);
void get_soc_time(uint32_t *p_soc,uint32_t *p_100us);
void input_DI_qd_Slot_SOE_prog(uint32_t Soe_Type,
                               uint32_t sel_soc,
                               uint32_t sel_100us,
                               uint8_t  SrcCanID,
                               uint8_t  qd_state_new,
                               uint8_t  qd_state_old,
                               uint8_t  operate_flag);

void init_st_DO_state_reset_prog(void)
{
    memset((char *)&all_DO_reset, 0, sizeof(all_DO_reset));
    all_DO_reset.cpu_reset_withdraw_all_slot_flag = SWITCH_ON;  // 一进1ms中断就清除继电器
}


// 上电，清不经启动继电器
void CSDdoQProcess_WithDraw_all_relay(void)
{
    uint16_t                loop_slot;
    uint16_t                loop_group;
    uint8_t                 tempDoState, tempDoStateLast;
    uint8_t                 tempData;
    uint8_t                 DestCanID;
    uint8_t                 SrcCanID;
    DO_G1_CFG_INF_STRUCT *p_DO_G1_cfg_inf;

    // 只考虑收回命令
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        p_DO_G1_cfg_inf = &Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot];
        if (p_DO_G1_cfg_inf->cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }

        if (p_DO_G1_cfg_inf->qd_flag == SWITCH_ON)
        {  // 该插件经启动
            continue;
        }

        for (loop_group = 0; loop_group < MAX_DO_GROUP_CAN_RPT; loop_group++)
        {                                                                              // 组数
            tempDoStateLast = 0xFF;                                                    // 默认为以前均闭合
            tempDoState     = ST_DIO_RT_data_lib.total_doStateCSD[loop_slot][loop_group];  // 当前实时继电器状态
            tempData        = (~tempDoState) & 0xff;                                   // 0 --收回，取反
            if ((loop_group % 1) == 1)
            {  // 对于偶数组，只有6个开出
                tempData        = tempData & 0x3F;
                tempDoState     = tempDoState & 0x3F;
                tempDoStateLast = tempDoStateLast & 0x3F;
            }
            if (0 != tempData)
            {
                SrcCanID  = ST_MAIN_CTRL_CORE1_CAN_ID;
                DestCanID = loop_slot + DO_BASE_CAN_ID;
                F6F7Seq[loop_slot]++;
                if (F6F7Seq[loop_slot] >= 255)
                {
                    F6F7Seq[loop_slot] = 1;
                }
                Send_Do_Reset(F6F7Seq[loop_slot], loop_group + 1, tempData, SrcCanID, DestCanID);  // CAN2发送开出复归报文
                Mctrl_Send_Do_soe(loop_group + 1, tempDoState, tempDoStateLast, DestCanID, MCTRL_POWERUP_SWITCH_OFF);
            }
        }
    }
}

// 上电，收启动继电器
void CSDdoQProcess_WithDraw_qd_relay(void)
{
    uint32_t sel_soc;
    uint32_t sel_100us;

    // 当前状态不在启动状态
    if (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state != SWITCH_ON)
    {  // 当前启动继电器在分的状态
        // 启动继电器收回
        QD_seq++;
        if (QD_seq >= 255)
        {
            QD_seq = 1;
        }
        app_Switch_Start_Relay_qd(QD_seq, SWITCH_OFF, ST_MAIN_CTRL_CORE1_CAN_ID, DI_BASE_CAN_ID);  // 收回启动继电器

		get_soc_time(&sel_soc,&sel_100us);
        input_DI_qd_Slot_SOE_prog(MCTRL_CAN_DI_QD_SOE_REPORT_TYPE, sel_soc, sel_100us, ST_MAIN_CTRL_CORE1_CAN_ID, 0, 1, MCTRL_POWERUP_SWITCH_OFF); 

	}
}

// ################################################################################
//			不经启动继电器的DO重启后，主控该插件的继电器
// ################################################################################
void deal_DO_reset_report_prog_1ms(void)
{
    uint32_t                loop_slot;
    uint32_t                loop_group;
    DO_G1_CFG_INF_STRUCT *p_DO_G1_cfg_inf;
    uint8_t                 tempDoState;
    uint8_t                 tempDoStateLast;
    uint8_t                 DestCanID;
    uint8_t                 SrcCanID;

    if (DIO_task_time.start_time < 100)
    {  // 启动100秒内不重置复位DO
        return;
    }

    if (all_DO_reset.do_reset_act.rec_Do_reset_flag != SWITCH_ON)
    {
        return;
    }
#if SMARTDEV_FUNC 
    if (Tools_send_DIO_control_can_socket_queue.socket_rd_int != Tools_send_DIO_control_can_socket_queue.socket_wr_p)
    {
        return;
    }
    if (qd_Tools_send_DIO_control_can_socket_queue.socket_rd_int != qd_Tools_send_DIO_control_can_socket_queue.socket_wr_p)
    {
        return;
    }
    if (GooseSub_send_DIO_control_can_socket_queue.socket_rd_int != GooseSub_send_DIO_control_can_socket_queue.socket_wr_p)
    {
        return;
    }
    if (qd_GooseSub_send_DIO_control_can_socket_queue.socket_rd_int != qd_GooseSub_send_DIO_control_can_socket_queue.socket_wr_p)
    {
        return;
    }
#endif
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        p_DO_G1_cfg_inf = &Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot];
        if (p_DO_G1_cfg_inf->cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        if (p_DO_G1_cfg_inf->qd_flag == SWITCH_ON)
        {  // 该插件经启动，不置位
            continue;
        }
        if (all_DO_reset.do_reset_act.Do_Reset_Flag[loop_slot] != SWITCH_ON)
        {  // 该插件没有复位
            continue;
        }

        for (loop_group = 0; loop_group < MAX_DO_GROUP_CAN_RPT; loop_group++)
        {
            if (ST_DIO_RT_data_lib.total_doStateCSD[loop_slot][loop_group] == 0)
            {  // 合成位置为0，不再判别
                continue;
            }
            tempDoState     = ST_DIO_RT_data_lib.total_doStateCSD[loop_slot][loop_group];  // 当前实时继电器状态
            tempDoStateLast = ~tempDoState;
            SrcCanID        = ST_MAIN_CTRL_CORE1_CAN_ID;
            DestCanID       = loop_slot + DO_BASE_CAN_ID;
            F6F7Seq[loop_slot]++;
            if (F6F7Seq[loop_slot] >= 255)
            {
                F6F7Seq[loop_slot] = 1;
            }
            Send_Do_Start(F6F7Seq[loop_slot], loop_group + 1, tempDoState, SrcCanID, DestCanID);  // CAN2发送开出复归报文
            Mctrl_Send_Do_soe(loop_group + 1, tempDoState, tempDoStateLast, DestCanID, DO_RESET_SWITCH_ON);
        }
        all_DO_reset.do_reset_act.Do_Reset_Flag[loop_slot] = 0;
    }
    all_DO_reset.do_reset_act.rec_Do_reset_flag = 0;
}


#endif
