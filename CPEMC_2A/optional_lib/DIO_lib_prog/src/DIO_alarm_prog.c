#ifdef	SMARTDEV_FUNC
#include "must_all_include.h"
#endif

#include	"../include/all_DIO_include.h"

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN) ||(defined OP_SLOT_FUNC_RUN))
uint8_t DevAlmState_DIO_lib[MAX_DIO_ALARM_ITEM_NUMBER + 1];
uint8_t DevAlmStateChg_DIO_lib[MAX_DIO_ALARM_ITEM_NUMBER + 1];

DIO_LIB_TOOLS_MONITOR_RUN_INF_STRUCT	DIO_lib_tools_monitor_run_inf;

ALL_SLOT_ALARM_FLAG_STRUCT	all_slot_alarm_flag;

#ifdef DI_SLOT_FUNC_RUN
// 判断各插件的全遥信报文(心跳报文)没有收到
void DI_lib_judge_slot_can_heart_break_1s(void)
{

    EACH_GROUP_STATE_STRUCT *p_each_Group_DI_state;

    EACH_CAN_PORT_COMM_INF_STRUCT          *p_can_port_comm_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;

#ifdef	SMARTDEV_FUNC
    INPUT_ALM_REPORT_INF_STRUCT         Alm_Report_inf;
    int8                                param[50];
#endif

    uint32_t                              loop_slot;

    uint32_t                              each_slot_break_flag;
    uint32_t                              each_slot_location_err_flag;
	uint32_t							  DI_Slot_err_flag;

	DI_Slot_err_flag =0;
	all_slot_alarm_flag.all_DI_slot_location_err_flag =0;
    for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
    {
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_slot];
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }

        // 判断DI插件断链
        p_each_Group_DI_state = &ST_DIO_RT_data_lib.DI_Slot_Group[loop_slot];
        p_can_port_comm_inf       = &p_can_comm_state_monitor_inf->each_port_comm_inf;

// 判断带启动的DI插件位置是否正确
		each_slot_location_err_flag = 0;
		if (Equ_DIO_G1_cfg_inf.DO_slot_qd_flag == SWITCH_ON)
		{  // 有DO插件需外部启动
			if (loop_slot == 0)
			{  // DI0插件
				if ((all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[0].QD_state & 0x20) != 0x20)
				{  // 实际DI插件不带启动继电器
					each_slot_location_err_flag = SWITCH_ON;						
				}
			}
			else
			{  // 其它插件
				if ((all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_slot].QD_state & 0x20) == 0x20)
				{  // 实际DI插件带启动继电器
					each_slot_location_err_flag = SWITCH_ON;						
				}
			}
		}
		if ((each_slot_location_err_flag == SWITCH_ON)&&(all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_slot].rec_can_flag==SWITCH_ON))		//该插件已收到报文	
		{
			all_slot_alarm_flag.all_DI_slot_location_err_flag = SWITCH_ON;
			if (p_can_comm_state_monitor_inf->location_err_flag != SWITCH_ON)
			{  // 以前没有告警
				p_can_comm_state_monitor_inf->location_err_flag = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
				Alm_Report_inf.Alm_ID                       = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR;  // 告警序号
				Alm_Report_inf.Alm_new_state                = 1;                         // 告警状态
				sprintf(&param[0], "DI%d", loop_slot + 1);
				Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
			}
		}
		else
		{
			if (p_can_comm_state_monitor_inf->location_err_flag != 0)
			{  // 以前告警
				p_can_comm_state_monitor_inf->location_err_flag = 0;
#ifdef	SMARTDEV_FUNC
				Alm_Report_inf.Alm_ID                       = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR;  // 告警序号
				Alm_Report_inf.Alm_new_state                = 0;                         // 告警状态
				sprintf(&param[0], "DI%d", loop_slot + 1);
				Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
			}
		}

        // 判断通讯
        p_can_port_comm_inf->IdleCnt[0]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[0] = DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }
        p_can_port_comm_inf->IdleCnt[1]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[1] = DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        p_can_comm_state_monitor_inf->not_rec_time_1s++;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_comm_state_monitor_inf->not_rec_time_1s = 2 * DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        // CAN0，CAN1均断链 报DI断链
        each_slot_break_flag = 0;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            all_slot_alarm_flag.all_slot_break_flag            = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag           = SWITCH_ON;
			DI_Slot_err_flag = SWITCH_ON;
        }
        if ((p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME) && (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME))
        {
            all_slot_alarm_flag.all_slot_break_flag            = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag           = SWITCH_ON;
			DI_Slot_err_flag = SWITCH_ON;
        }
        if (each_slot_break_flag == SWITCH_ON)
        {  // DI断链
            if (p_can_port_comm_inf->CommErr_Break_All != SWITCH_ON)
            {
                p_can_port_comm_inf->CommErr_Break_All = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                        // 告警状态
                sprintf(&param[0], "DI%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);		
#endif
            }
			DI_Slot_err_flag = SWITCH_ON;
        }
        else
        {
            if (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON)
            {
                p_can_port_comm_inf->CommErr_Break_All = 0;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                        // 告警状态
                sprintf(&param[0], "DI%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }

        // DI插件告警
        if (p_each_Group_DI_state->slot_alm_state != 0)
        {  // 插件告警
            all_slot_alarm_flag.all_slot_alm_flag = SWITCH_ON;
            if (p_can_port_comm_inf->slot_alm_flag != SWITCH_ON)
            {				
                p_can_port_comm_inf->slot_alm_flag = SWITCH_ON;
				DI_Slot_err_flag = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
                sprintf(&param[0], "DI%d alm=%XH", loop_slot + 1, p_each_Group_DI_state->slot_alm_state);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        else
        {
            if (p_can_port_comm_inf->slot_alm_flag != 0)
            {
                p_can_port_comm_inf->slot_alm_flag = 0;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
                sprintf(&param[0], "DI%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        // 判断CAN0的DI是否断链
        if (p_can_port_comm_inf->CommErr_Break_All != SWITCH_ON)		//没有全断链
        {  // 通讯正常下
            if (p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
            {  // Can0断链
                all_slot_alarm_flag.all_slot_single_can_break_flag = SWITCH_ON;
                all_slot_alarm_flag.all_slot_Can0_single_break_flag       = SWITCH_ON;
                if (p_can_port_comm_inf->CommErr[0] != SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[0]  = SWITCH_ON;
					DI_Slot_err_flag = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
                    sprintf(&param[0], "DI%d Can0", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
            else
            {
                if (p_can_port_comm_inf->CommErr[0] == SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[0]  = 0;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
                    sprintf(&param[0], "DI%d Can0", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }

        // 判断CAN1的DI是否断链
            if (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
            {  // Can1断链
                all_slot_alarm_flag.all_slot_single_can_break_flag = SWITCH_ON;
                all_slot_alarm_flag.all_slot_Can1_single_break_flag       = SWITCH_ON;  // 置Can1断链标志
                if (p_can_port_comm_inf->CommErr[1] != SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[1]  = SWITCH_ON;
					DI_Slot_err_flag = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
                    sprintf(&param[0], "DI%d Can1", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
            else
            {
                if (p_can_port_comm_inf->CommErr[1] != 0)
                {
                    p_can_port_comm_inf->CommErr[1]  = 0;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
                    sprintf(&param[0], "DI%d Can1", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
        }
    }

	if(DI_Slot_err_flag == SWITCH_ON)
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1<<DIO_LIB_EQU_ALARM_ST_DI_SLOT_ERR_ALM);
	}
	else
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1<<DIO_LIB_EQU_ALARM_ST_DI_SLOT_ERR_ALM);
	}

}
#endif

#ifdef DO_SLOT_FUNC_RUN
void DO_lib_judge_slot_can_heart_break_1s(void)
{

    EACH_GROUP_STATE_STRUCT *p_each_Group_DO_state;
    EACH_CAN_PORT_COMM_INF_STRUCT          *p_can_port_comm_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;

#ifdef	SMARTDEV_FUNC
    INPUT_ALM_REPORT_INF_STRUCT         Alm_Report_inf;
    int8                                param[50];
#endif

    uint32_t                              loop_slot;

    uint32_t                              each_slot_break_flag;
    uint32_t                              each_slot_location_err_flag;
	uint32_t							  DO_Slot_err_flag;

	DO_Slot_err_flag		=	0;
	all_slot_alarm_flag.all_DO_slot_location_err_flag=0;
    // DO插件
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_slot];
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        // 外部启动DO插件位置是否正确
        p_each_Group_DO_state = &ST_DIO_RT_data_lib.DO_Slot_Logic_Group[loop_slot];
        p_can_port_comm_inf       = &p_can_comm_state_monitor_inf->each_port_comm_inf;
		
		each_slot_location_err_flag = 0;
		if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].qd_flag == SWITCH_ON)
		{  // 定义该DO插件带启动，则判断该位置DO是否带启动
			if ((p_can_comm_state_monitor_inf->QD_state & 0x10) != 0x10)
			{  // 实际插件不带启动
				each_slot_location_err_flag = SWITCH_ON;
			}
		}
		else
		{  // 定义该DO插件不带启动
			if ((p_can_comm_state_monitor_inf->QD_state & 0x10) == 0x10)
			{  // 实际插件带启动
				each_slot_location_err_flag = SWITCH_ON;               
			}
		}
		if ((each_slot_location_err_flag == SWITCH_ON)&&(all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_slot].rec_can_flag==SWITCH_ON))	//该插件已收到，且有位置异常告警	
		{
			all_slot_alarm_flag.all_DO_slot_location_err_flag = SWITCH_ON;
			if (p_can_comm_state_monitor_inf->location_err_flag != SWITCH_ON)
			{  // 以前没有告警
				p_can_comm_state_monitor_inf->location_err_flag = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
				Alm_Report_inf.Alm_ID                       = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR;  // 告警序号
				Alm_Report_inf.Alm_new_state                = 1;                         // 告警状态
				sprintf(&param[0], "DO%d", loop_slot + 1);
				Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
			}
		}
		else
		{
			if (p_can_comm_state_monitor_inf->location_err_flag != 0)
			{  // 以前告警
				p_can_comm_state_monitor_inf->location_err_flag = 0;
#ifdef	SMARTDEV_FUNC
				Alm_Report_inf.Alm_ID                       = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR;  // 告警序号
				Alm_Report_inf.Alm_new_state                = 0;                         // 告警状态
				sprintf(&param[0], "DO%d", loop_slot + 1);
				Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
			}
		}

        // 判断通讯断链
        p_can_port_comm_inf->IdleCnt[0]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[0] = DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }
        p_can_port_comm_inf->IdleCnt[1]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[1] = DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        p_can_comm_state_monitor_inf->not_rec_time_1s++;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_comm_state_monitor_inf->not_rec_time_1s = 2 * DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        // CAN0，CAN1均断链 报DO断链
        each_slot_break_flag = 0;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            all_slot_alarm_flag.all_slot_break_flag            = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag           = SWITCH_ON;
			DO_Slot_err_flag			   = SWITCH_ON;
        }
        if ((p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME) && (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME))
        {
            all_slot_alarm_flag.all_slot_break_flag            = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag           = SWITCH_ON;
			DO_Slot_err_flag			   = SWITCH_ON;
        }

        if (each_slot_break_flag == SWITCH_ON)
        {  // DO断链
            if (p_can_port_comm_inf->CommErr_Break_All != SWITCH_ON)
            {
                p_can_port_comm_inf->CommErr_Break_All = SWITCH_ON;
				DO_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                        // 告警状态
                sprintf(&param[0], "DO%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);	
#endif
            }
        }
        else
        {
            if (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON)
            {
                p_can_port_comm_inf->CommErr_Break_All = 0;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                        // 告警状态
                sprintf(&param[0], "DO%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        // DO插件告警
        if (p_each_Group_DO_state->slot_alm_state != 0)
        {  // 插件告警
            all_slot_alarm_flag.all_slot_alm_flag = SWITCH_ON;
            if (p_can_port_comm_inf->slot_alm_flag != SWITCH_ON)
            {
                p_can_port_comm_inf->slot_alm_flag = SWITCH_ON;
				DO_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
                sprintf(&param[0], "DO%d alm=%XH", loop_slot + 1, p_each_Group_DO_state->slot_alm_state);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        else
        {
            if (p_can_port_comm_inf->slot_alm_flag != 0)
            {
                p_can_port_comm_inf->slot_alm_flag = 0;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
                sprintf(&param[0], "DO%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        // 判断CAN0的DO是否断链
        if (p_can_port_comm_inf->CommErr_Break_All != SWITCH_ON)
        {  // 通讯正常下
            if (p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
            {  // Can0断链
                all_slot_alarm_flag.all_slot_single_can_break_flag = SWITCH_ON;
                all_slot_alarm_flag.all_slot_Can0_single_break_flag       = SWITCH_ON;
                if (p_can_port_comm_inf->CommErr[0] != SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[0]  = SWITCH_ON;
					DO_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
                    sprintf(&param[0], "DO%d Can0", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
            else
            {
                if (p_can_port_comm_inf->CommErr[0] == SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[0]  = 0;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
                    sprintf(&param[0], "DO%d Can0", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }

        // 判断CAN1的DO是否断链
            if (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
            {  // Can1断链
                all_slot_alarm_flag.all_slot_single_can_break_flag = SWITCH_ON;
                all_slot_alarm_flag.all_slot_Can1_single_break_flag       = SWITCH_ON;  // 置Can1断链标志
                if (p_can_port_comm_inf->CommErr[1] != SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[1]  = SWITCH_ON;
					DO_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
                    sprintf(&param[0], "DO%d Can1", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
            else
            {
                if (p_can_port_comm_inf->CommErr[1] != 0)
                {
                    p_can_port_comm_inf->CommErr[1]  = 0;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
                    sprintf(&param[0], "DO%d Can1", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
        }
    }

	if(DO_Slot_err_flag == SWITCH_ON)
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1<<DIO_LIB_EQU_ALARM_ST_DO_SLOT_ERR_ALM);
	}
	else
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1<<DIO_LIB_EQU_ALARM_ST_DO_SLOT_ERR_ALM);
	}
}
#endif

#ifdef AI_SLOT_FUNC_RUN
void AI_lib_judge_slot_can_heart_break_1s(void)
{
    EACH_AI_SLOT_REC_INF_STRUCT *p_each_AI_Slot_Rec_inf;

    EACH_CAN_PORT_COMM_INF_STRUCT          *p_can_port_comm_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;

#ifdef	SMARTDEV_FUNC
    INPUT_ALM_REPORT_INF_STRUCT         Alm_Report_inf;
    int8                                param[50];
#endif
    uint32_t                              loop_slot;
    uint32_t                              each_slot_break_flag;
	uint32_t							  AI_Slot_err_flag;

	AI_Slot_err_flag = 0;
    // 直流量AI插件,只判Can1网
    for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
    {
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[loop_slot];
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        // AI插件告警
        p_each_AI_Slot_Rec_inf = &ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[loop_slot];  // AI插件告警

        p_can_port_comm_inf = &p_can_comm_state_monitor_inf->each_port_comm_inf;

        p_can_port_comm_inf->IdleCnt[CAN1_APP_ID]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[CAN1_APP_ID] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[CAN1_APP_ID] = DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        p_can_comm_state_monitor_inf->not_rec_time_1s++;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_comm_state_monitor_inf->not_rec_time_1s = 2 * DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }
        each_slot_break_flag = 0;
        // CAN1均断链 报AI断链
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            all_slot_alarm_flag.all_slot_break_flag  = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag = SWITCH_ON;
			AI_Slot_err_flag	=	SWITCH_ON;
        }
        // 判断CAN1的AI是否断链
        if (p_can_port_comm_inf->IdleCnt[CAN1_APP_ID] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            all_slot_alarm_flag.all_slot_break_flag      = SWITCH_ON;
            all_slot_alarm_flag.all_slot_Can1_single_break_flag = SWITCH_ON;  // 置Can1断链标志
            each_slot_break_flag     = SWITCH_ON;
			AI_Slot_err_flag	=	SWITCH_ON;
        }

        if (each_slot_break_flag == SWITCH_ON)
        {  // AI断链
            if (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON)
            {
                p_can_port_comm_inf->CommErr_Break_All = 0;
				AI_Slot_err_flag	=	SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                        // 告警状态
                sprintf(&param[0], "AI%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
			p_each_AI_Slot_Rec_inf->slot_alm_state=0;					//断链，清插件告警标志
			
        }
        else
        {
            if (p_can_port_comm_inf->CommErr_Break_All == 0)
            {
                p_can_port_comm_inf->CommErr_Break_All = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                        // 告警状态
                sprintf(&param[0], "AI%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }

        // AI插件告警
        if (p_each_AI_Slot_Rec_inf->slot_alm_state != 0)
        {  // 插件告警
            all_slot_alarm_flag.all_slot_alm_flag = SWITCH_ON;
            if (p_can_port_comm_inf->slot_alm_flag != SWITCH_ON)
            {
                p_can_port_comm_inf->slot_alm_flag = SWITCH_ON;
				AI_Slot_err_flag	=	SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
                sprintf(&param[0], "AI%d alm=%XH", loop_slot + 1, p_each_AI_Slot_Rec_inf->slot_alm_state);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        else
        {
            if (p_can_port_comm_inf->slot_alm_flag != 0)
            {
                p_can_port_comm_inf->slot_alm_flag = 0;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
                sprintf(&param[0], "AI%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
    }

	if(AI_Slot_err_flag == SWITCH_ON)
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1<<DIO_LIB_EQU_ALARM_ST_AI_SLOT_ERR_ALM);
	}
	else
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1<<DIO_LIB_EQU_ALARM_ST_AI_SLOT_ERR_ALM);
	}

}
#endif


#ifdef OP_SLOT_FUNC_RUN
// 判断各插件的全遥信报文(心跳报文)没有收到
void OP_lib_judge_slot_can_heart_break_1s(void)
{

    EACH_GROUP_STATE_STRUCT *p_each_Group_OP_state;

    EACH_CAN_PORT_COMM_INF_STRUCT          *p_can_port_comm_inf;
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_can_comm_state_monitor_inf;

#ifdef	SMARTDEV_FUNC
    INPUT_ALM_REPORT_INF_STRUCT         Alm_Report_inf;
    int8                                param[50];
#endif
    uint32_t                              loop_slot;
    uint32_t                              each_slot_break_flag;
	uint32_t							  OP_Slot_err_flag;

	OP_Slot_err_flag =0;
    for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
    {
        p_can_comm_state_monitor_inf = &all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[loop_slot];
        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].OP_slot_quit_flag== SWITCH_ON)
		{	//该OP插件为B套，退出，不判断链
			continue;
		}

        // 判断OP插件断链
        p_each_Group_OP_state = &ST_DIO_RT_data_lib.OP_Slot_Group[loop_slot];
        p_can_port_comm_inf       = &p_can_comm_state_monitor_inf->each_port_comm_inf;
		

        // 判断通讯
        p_can_port_comm_inf->IdleCnt[0]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[0] = DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }
        p_can_port_comm_inf->IdleCnt[1]++;  // CAN网没有收到计数
        if (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_port_comm_inf->IdleCnt[1] = DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        p_can_comm_state_monitor_inf->not_rec_time_1s++;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            p_can_comm_state_monitor_inf->not_rec_time_1s = 2 * DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME + 1;
        }

        // CAN0，CAN1均断链 报OP断链
        each_slot_break_flag = 0;
        if (p_can_comm_state_monitor_inf->not_rec_time_1s >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME)
        {
            all_slot_alarm_flag.all_slot_break_flag            = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag           = SWITCH_ON;
			OP_Slot_err_flag			   = SWITCH_ON;
        }
        if ((p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME) && (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_DOUBLE_CAN_BREAK_ALARM_DELAY_TIME))
        {
            all_slot_alarm_flag.all_slot_break_flag            = SWITCH_ON;
			all_slot_alarm_flag.all_slot_Can01_double_break_flag=SWITCH_ON;
            each_slot_break_flag           = SWITCH_ON;
			OP_Slot_err_flag			   = SWITCH_ON;
        }
        if (each_slot_break_flag == SWITCH_ON)
        {  // DI断链
            if (p_can_port_comm_inf->CommErr_Break_All == SWITCH_ON)
            {
                p_can_port_comm_inf->CommErr_Break_All = 0;
				OP_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                        // 告警状态
                sprintf(&param[0], "OP%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);		
#endif
            }
        }
        else
        {
            if (p_can_port_comm_inf->CommErr_Break_All == 0)
            {
                p_can_port_comm_inf->CommErr_Break_All = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                        // 告警状态
                sprintf(&param[0], "OP%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }

        // OP插件告警
        if (p_each_Group_OP_state->slot_alm_state != 0)
        {  // 插件告警
            all_slot_alarm_flag.all_slot_alm_flag = SWITCH_ON;
            if (p_can_port_comm_inf->slot_alm_flag != SWITCH_ON)
            {
                p_can_port_comm_inf->slot_alm_flag = SWITCH_ON;
				OP_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
                sprintf(&param[0], "OP%d alm=%XH", loop_slot + 1, p_each_Group_OP_state->slot_alm_state);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        else
        {
            if (p_can_port_comm_inf->slot_alm_flag != 0)
            {
                p_can_port_comm_inf->slot_alm_flag = 0;
#ifdef	SMARTDEV_FUNC
                Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM;  // 告警序号
                Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
                sprintf(&param[0], "OP%d", loop_slot + 1);
                Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
            }
        }
        // 判断CAN0的OP是否断链
        if (p_can_port_comm_inf->CommErr_Break_All != SWITCH_ON)
        {  // 通讯正常下
            if (p_can_port_comm_inf->IdleCnt[0] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
            {  // Can0断链
                all_slot_alarm_flag.all_slot_single_can_break_flag = SWITCH_ON;
                all_slot_alarm_flag.all_slot_Can0_single_break_flag       = SWITCH_ON;
                if (p_can_port_comm_inf->CommErr[0] != SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[0]  = SWITCH_ON;
					OP_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
                    sprintf(&param[0], "OP%d Can0", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
            else
            {
                if (p_can_port_comm_inf->CommErr[0] == SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[0]  = 0;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
                    sprintf(&param[0], "OP%d Can0", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }

        // 判断CAN1的OP是否断链

            if (p_can_port_comm_inf->IdleCnt[1] >= DIO_SLOT_SINGLE_CAN_BREAK_ALARM_DELAY_TIME)
            {  // Can1断链
                all_slot_alarm_flag.all_slot_single_can_break_flag = SWITCH_ON;
                all_slot_alarm_flag.all_slot_Can1_single_break_flag       = SWITCH_ON;  // 置Can1断链标志
                if (p_can_port_comm_inf->CommErr[1] != SWITCH_ON)
                {
                    p_can_port_comm_inf->CommErr[1]  = SWITCH_ON;
					OP_Slot_err_flag			   = SWITCH_ON;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 1;                               // 告警状态
                    sprintf(&param[0], "OP%d Can1", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
            else
            {
                if (p_can_port_comm_inf->CommErr[1] != 0)
                {
                    p_can_port_comm_inf->CommErr[1]  = 0;
#ifdef	SMARTDEV_FUNC
                    Alm_Report_inf.Alm_ID        = DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK;  // 告警序号
                    Alm_Report_inf.Alm_new_state = 0;                               // 告警状态
                    sprintf(&param[0], "OP%d Can1", loop_slot + 1);
                    Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
                }
            }
        }
    }

	if(OP_Slot_err_flag == SWITCH_ON)
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1<<DIO_LIB_EQU_ALARM_ST_OP_SLOT_ERR_ALM);
	}
	else
	{
		DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1<<DIO_LIB_EQU_ALARM_ST_OP_SLOT_ERR_ALM);
	}
}
#endif


void DIO_lib_judge_slot_can_heart_break_1s(void)
{

#ifdef  SMARTDEV_FUNC
    INPUT_ALM_REPORT_INF_STRUCT         Alm_Report_inf;
    int8                                param[50];
#endif
	memset(&all_slot_alarm_flag,0,sizeof(all_slot_alarm_flag));

#ifdef DI_SLOT_FUNC_RUN
	DI_lib_judge_slot_can_heart_break_1s();
#endif
#ifdef DO_SLOT_FUNC_RUN
	DO_lib_judge_slot_can_heart_break_1s();
#endif
#ifdef AI_SLOT_FUNC_RUN
	AI_lib_judge_slot_can_heart_break_1s();
#endif
#ifdef SMARTDEV_FUNC
#ifdef OP_SLOT_FUNC_RUN
	OP_lib_judge_slot_can_heart_break_1s();
// 操作电源消失
	if(g_LogicResult_Total[ST_LOGIC_RESULT_SINGLE_CZDY_LOST].LogicState==SWITCH_ON){
		if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER]    = SWITCH_ON;
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER] = SWITCH_ON;
        }
	}
	else{
		if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER] == SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER]    = 0;
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CZDY_LOST_POWER] = SWITCH_ON;
        }
	}
// 控制回路断线
	if(g_LogicResult_Total[ST_LOGIC_RESULT_SINGLE_KZHLDX].LogicState==SWITCH_ON){
		if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM]    = SWITCH_ON;
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM] = SWITCH_ON;
        }
	}
	else{
		if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM] == SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM]    = 0;
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_RUN_CONTROL_CIRCUIT_BREAK_ALM] = SWITCH_ON;
        }
	}
#endif
#endif

    // 判断插槽位置出错
    if (all_slot_alarm_flag.all_DI_slot_location_err_flag == SWITCH_ON)
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1 << DIO_LIB_EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR);
    }
    else
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1 << DIO_LIB_EQU_ALARM_ST_QD_DI_SLOT_LOCATE_ERR);
    }

    if (all_slot_alarm_flag.all_DO_slot_location_err_flag == SWITCH_ON)
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1 << DIO_LIB_EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR);
    }
    else
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1 << DIO_LIB_EQU_ALARM_ST_OUT_QD_DO_SLOT_LOCATE_ERR);
    }

    if ((all_slot_alarm_flag.all_DI_slot_location_err_flag == SWITCH_ON) || (all_slot_alarm_flag.all_DO_slot_location_err_flag == SWITCH_ON))
    {  // 插槽位置异常
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR]    = SWITCH_ON;
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR]    = 0;
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR] = SWITCH_ON;
        }
    }

#ifndef	KAIPU_TEST_MODE				//考虑到开普测试DO24V短路，DI会报自检异常，开普测试版本不检
    // 判断DIO告警总
    if (all_slot_alarm_flag.all_slot_alm_flag == SWITCH_ON)
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM]    = SWITCH_ON;			// DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM] = SWITCH_ON;
        }
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_ALM);
    }
    else
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM]    = 0;  // 清DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM] = SWITCH_ON;
        }
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_ALM);
    }
#endif

    // 判断DIO单网断链
    if (all_slot_alarm_flag.all_slot_single_can_break_flag == SWITCH_ON)
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK]    = SWITCH_ON;  // DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK]    = 0;  // 清DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK] = SWITCH_ON;
        }
    }

    // 插件全断链
    if (all_slot_alarm_flag.all_slot_break_flag == SWITCH_ON)
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK]    = SWITCH_ON;  // DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK]    = 0;  // 清DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK] = SWITCH_ON;
        }
    }
//Can0、Can1双网断链
	if(all_slot_alarm_flag.all_slot_Can01_double_break_flag==SWITCH_ON){
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM);

       if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM]    = SWITCH_ON;  // DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM] = SWITCH_ON;
#ifdef  SMARTDEV_FUNC
            Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
            sprintf(&param[0], "CAN01双断链");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif

	   }

	}
	else{
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN01_DOUBLE_BREAK_ALM);

       if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM]    = 0;  // 清DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM] = SWITCH_ON;
#ifdef  SMARTDEV_FUNC
            Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_EQU_CAN01_DOUBLE_BREAK_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
            sprintf(&param[0], "CAN01双断链");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif

        }
	}

    // 判断CAN0断链
    if (all_slot_alarm_flag.all_slot_Can0_single_break_flag == SWITCH_ON)
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM);

        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM]    = SWITCH_ON;  // DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM] = SWITCH_ON;
#ifdef  SMARTDEV_FUNC
            Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
            sprintf(&param[0], "CAN0断链");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
        }
    }
    else
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN0_SINGLE_BREAK_ALM);

        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM]    = 0;  // 清DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM] = SWITCH_ON;
#ifdef  SMARTDEV_FUNC
            Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_EQU_CAN0_SINGLE_BREAK_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
            sprintf(&param[0], "CAN0断链");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
        }
    }
    // 判断CAN1断链
    if (all_slot_alarm_flag.all_slot_Can1_single_break_flag == SWITCH_ON)
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag |= (1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM);

        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM] != SWITCH_ON)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM]    = SWITCH_ON;  // DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM] = SWITCH_ON;
#ifdef  SMARTDEV_FUNC
            Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
            sprintf(&param[0], "CAN1断链");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
        }
    }
    else
    {
        DIO_lib_tools_monitor_run_inf.Equ_alarm_state_flag &= ~(1 << DIO_LIB_EQU_ALARM_ST_DIO_SLOT_CAN1_SINGLE_BREAK_ALM);

        if (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM] != 0)
        {
            DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM]    = 0;  // 清DIO插件告警
            DevAlmStateChg_DIO_lib[DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM] = SWITCH_ON;
#ifdef  SMARTDEV_FUNC
            Alm_Report_inf.Alm_ID          = DEVALMSTATE_DIO_LIB_EQU_CAN1_SINGLE_BREAK_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
            sprintf(&param[0], "CAN1断链");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
#endif
        }
     }
}

#endif