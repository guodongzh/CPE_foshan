//#ifndef SMARTDEV_FUNC
#include "../include/all_DIO_include.h"

// ############################################################################
//	与Statcom的开出接口程序
// ############################################################################
// 向CAN网发送开出命令，及启动命令
// Dest_DO_ID--目标DO的序号（从0开始)，Statcom_DO_state_new-新的DO状态，Statcom_state_old--以前的Do状态
void CSDdoQProcess_statcom(uint8_t Dest_DO_ID, uint16_t Statcom_DO_state_new)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint8_t                                 tempDoState, tempDoStateLast, temp, tempData;
    uint8_t                                 F6F7Grp;
    uint32_t                                loop_group;
    uint8_t                                 SrcCanID;
    uint8_t                                 DestCanID;
    uint8_t                                 DO_state_new[2];

    p_each_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0];
    if (Dest_DO_ID >= MAX_DOCPU_NUM)
    {  // Can地址超范围
        p_each_comm_state_monitor_inf->send_socket_err_number++;
        p_each_comm_state_monitor_inf->send_err_locate = 10;
        return;
    }

    //    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[Dest_DO_ID].cfg_flag != SWITCH_ON)
    //    {
    //        p_each_comm_state_monitor_inf->send_socket_err_number++;
    //        p_each_comm_state_monitor_inf->send_err_locate = 10;
    //        return;
    //    }
    DO_state_new[0]                                    = Statcom_DO_state_new & 0xff;
    DO_state_new[1]                                    = (Statcom_DO_state_new >> 8) & 0x3f;
    ST_DIO_RT_data_lib.total_doStateCSD[Dest_DO_ID][1] = ST_DIO_RT_data_lib.total_doStateCSD[Dest_DO_ID][1] & 0x3F;
    if ((DO_state_new[0] == ST_DIO_RT_data_lib.total_doStateCSD[Dest_DO_ID][0]) && (DO_state_new[1] == ST_DIO_RT_data_lib.total_doStateCSD[Dest_DO_ID][1]))
    {
        return;
    }
    // 判断第一组开出是否有变化
    for (loop_group = 0; loop_group < 2; loop_group++)
    {
        tempDoState     = DO_state_new[loop_group];
        tempDoStateLast = ST_DIO_RT_data_lib.total_doStateCSD[Dest_DO_ID][loop_group];
        if (tempDoState != tempDoStateLast)
        {
            temp = tempDoStateLast & tempDoState;
            if (tempDoState > temp)
            {                                   // 判断动作
                tempData = tempDoState - temp;  // tempData用于比较跳闸命令变化
                if (tempData != 0)
                {
                    F6F7Seq[Dest_DO_ID]++;
                    if (F6F7Seq[Dest_DO_ID] >= 255)
                    {
                        F6F7Seq[Dest_DO_ID] = 2;
                    }
                    F6F7Grp   = (uint8_t)(loop_group + 1);
                    SrcCanID  = ST_MAIN_CTRL_CORE1_CAN_ID;
                    DestCanID = Dest_DO_ID + DO_BASE_CAN_ID;
                    Send_Do_Start(F6F7Seq[Dest_DO_ID], F6F7Grp, tempData, SrcCanID, DestCanID);
                }
            }
            if (tempDoStateLast > temp)
            {  // 判断收回
                tempData = tempDoStateLast - temp;
                if (tempData != 0)
                {
                    F6F7Seq[Dest_DO_ID]++;
                    if (F6F7Seq[Dest_DO_ID] >= 255)
                    {
                        F6F7Seq[Dest_DO_ID] = 2;
                    }

                    F6F7Grp   = (uint8_t)(loop_group + 1);
                    SrcCanID  = ST_MAIN_CTRL_CORE1_CAN_ID;
                    DestCanID = Dest_DO_ID + DO_BASE_CAN_ID;
                    Send_Do_Reset(F6F7Seq[Dest_DO_ID], F6F7Grp, tempData, SrcCanID, DestCanID);
                }
            }
            ST_DIO_RT_data_lib.total_doStateCSD[Dest_DO_ID][loop_group]     = tempDoState;
            ST_DIO_RT_data_lib_bak.total_doStateCSD[Dest_DO_ID][loop_group] = tempDoState;
        }
    }
}
//#endif