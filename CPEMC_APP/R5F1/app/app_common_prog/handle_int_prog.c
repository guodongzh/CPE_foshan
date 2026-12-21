/******************************************************************************
*@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
*@file       handle_int_prog.c
*@author     jinyangh
*@date       2025.06.06
*@brief
*@par        History
*Date        Version   Author     Description
*2025.06.06  1.0       jinyangh   Provide application layer interruption templates.
*2026.07.12  1.1       wenjunf    GETH发送改为可视化算法块按需申请和提交。
******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "must_all_include.h"
/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
INIT_PARAM_TEMPLATE_STRUCT param_template;
CLK_TIME_EDGE              Irigb_Clk_Time_Edge_Core0;  // Irigb对时信息

uint32 g_nDspInitDone;

extern uint32 ISR_TimeValues[4];
/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static void        hard_int_function(void* arg);
static void        soft_int_function(void* arg);
static void        const_1ms_int_function(void* arg);
void               pscode_hard_int_function(void);
void               pscode_1ms_int_function(void);

void   handle_int_1ms_main_prog(void);
void   handle_soft_int_GoosePub(void);
typedef bool (*callback_recvfrom_FT3)(uint8_t *p_car_FT3Sub);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
// 修改应用层逻辑时不可修改此函数
void handle_hard_int_prog(void* arg)
{
    // 中断周期由硬中断决定
    (void)arg;
    hard_int_function(NULL);
}

// 修改应用层逻辑时不可修改此函数
void handle_soft_int_prog(void* arg)
{
    // 中断周期由软中断决定
    soft_int_function(arg);
}

// 修改应用层逻辑时不可修改此函数
void handle_1ms_int_prog(void* arg)
{
	uint32 i;

    // 固定为1ms的中断，由swi软中断调用
    (void)arg;
    const_1ms_int_function(NULL);


    for (i = 0; i < task_cfg.loop_task_number; i++)
    {
        task_loop_rt[i].task_time++;
    }

    for (i = 0; i < task_cfg.intr_task_number; i++)
    {
        task_intr_rt[i].task_time++;
    }

    // 以驱动层软中断的周期为时间片，触发应用层注册的中断
    for (i = 0; i < task_cfg.intr_task_number; i++)
    {
        if ((task_intr_rt[i].task_time * SOFT_INT_TIME_US) >= task_cfg.intr_task_def[i].task_period_time_us)
        {
            HwiP_post(intr_num[i]);
            task_intr_rt[i].task_time = 0;
        }
    }
}

// 在硬中断中需要处理的事情
static void hard_int_function(void* arg)
{
    
#ifndef PSCODE_FUNC_RUN
    static uint32 Hard_Int_Frc_cnt_expect = 0;
	#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
		static uint32 nFrc_old = 0;
	#endif
#endif	

#ifdef	GETH_SV_PUB_FUNC_RUN
	ALL_GETH_PUB_SAMP_SRC_LIB_STRUCT		*p_all_Geth_Pub_samp_src_lib;
	EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT		*p_each_time_Geth_Pub_samp_src_lib;
#endif
	(void)arg;

	 if(ISR_TimeValues[0]> tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Max_core1_hard_int_peroid_us)
	 {
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Max_core1_hard_int_peroid_us = ISR_TimeValues[0];
	 }

	 if(ISR_TimeValues[0]< tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Min_core1_hard_int_peroid_us)
	 {
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Min_core1_hard_int_peroid_us = ISR_TimeValues[0];
	 }

	 if(ISR_TimeValues[0]> tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MAX_HARD_PERIOD_TIME_US])
	 {
		tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MAX_HARD_PERIOD_TIME_US] = ISR_TimeValues[0];
	 }

	 if(ISR_TimeValues[0]< tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MIN_HARD_PERIOD_TIME_US])
	 {
		tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MIN_HARD_PERIOD_TIME_US] = ISR_TimeValues[0];
	 }
	 

#ifdef PSCODE_FUNC_RUN
    if ((g_core_runtime_state.pscode_func_run_enable == SWITCH_ON) && (g_share_samp_runtime_cfg.valid == SWITCH_ON))
    {
        pscode_hard_int_function();
    }
#endif
    // TODO 百兆接收归类可根据不同控制周期进行灵活分配任务执行周期
#ifndef PSCODE_FUNC_RUN
    inet_fpga_to_rxfifo(); // 从管理核的百兆报文共享内存中取出本核需要的报文归类
    if ((task_time.prog_init_over_flag != SWITCH_ON) && (task_time.start_time < 20))
    {  // 初始化没有完成
        return;
    }
    // TODO 根据不同对时源选择执行对IO插件的对时
    memcpy((int8 *)&gps_sync_inf.Irigb_Clk_Time_Edge,&Irigb_Clk_Time_Edge_Core0,sizeof(CLK_TIME_EDGE));

	#ifdef	KAIPU_TEST_MODE
		if(equ_func_define.Time_manage_run_flag==SWITCH_ON)				//对时管理功能投入,则采用同步时间管理的UTC时间
		{
	//B码的SOC时间
			Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_IRIGB_SOC]=gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;	
	//时间管理的SOC时间
			Goose_Time_manage_inf.monitor_time_manage_inf[MONITOR_TIME_MANAGE_SOC]=gps_sync_inf.Irigb_Clk_Time_Edge.time_manage_nUTC;	

			gps_sync_inf.Irigb_Clk_Time_Edge.nUTC  =gps_sync_inf.Irigb_Clk_Time_Edge.time_manage_nUTC;
		}    
	#endif


	#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
		if ((gps_sync_inf.Irigb_Clk_Time_Edge.nFrc == 0) && (gps_sync_inf.Irigb_Clk_Time_Edge.nFrc != nFrc_old))
		{  // 在秒沿时刻，发送Can网对时报文,为了防止nFrc一直为0
			send_Time_Can_Report(ST_MAIN_CTRL_CORE1_CAN_ID, CPU_2_DIO_CAN_GROUP_ID);
		}
		nFrc_old = gps_sync_inf.Irigb_Clk_Time_Edge.nFrc;
		hard_int_DIO_main_task_prog();
	#endif
    task_time.GoosePub_hard_int_cnt += 1; // GoosePub发送计时器
    if (Hard_Int_Frc_cnt_expect != gps_sync_inf.Irigb_Clk_Time_Edge.nFrc)
    {  // 中断序号不连续
        tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_FRC_NOT_CONTINUE_NUMBER]++;
    }
    Hard_Int_Frc_cnt_expect = gps_sync_inf.Irigb_Clk_Time_Edge.nFrc + 1;
    if (Hard_Int_Frc_cnt_expect >= SAMP_RATED_DOT_1SEC)
    {
        Hard_Int_Frc_cnt_expect = 0;
    }
#endif

#ifdef FT3_SUB_FUNC_RUN
    if (equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag == SWITCH_ON)
    {
        if (ft3_rxfifo_to_app(app_recvfrom_FT3Sub_main, 32) <= 0)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_call_err_number++;		// FT3回调出错+1
        }
    }
#endif

#ifdef AD_SAMP_FUNC_RUN
    if (ad_rxfifo_to_app(handle_AD_samp_report_prog_5000) == -1)
    {  // 处理AD采集报文
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.AD_call_err_number++;
    }
#endif

#ifdef GETH_SV_PUB_FUNC_RUN
    if(platform_comm_geth_rxfifo_to_app(app_recvfrom_geth, 16)==-1)
    {
        if(task_time.start_time>5)						//5秒后统计
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Geth_call_err_number++;
        }
    }
//清接收标志
	p_all_Geth_Pub_samp_src_lib=&all_SV_samp_src_lib.all_Geth_Pub_samp_src_lib;
	p_each_time_Geth_Pub_samp_src_lib =&p_all_Geth_Pub_samp_src_lib->each_time_Geth_Pub_sv_lib_data[p_all_Geth_Pub_samp_src_lib->Geth_Pub_clear_p];
	p_each_time_Geth_Pub_samp_src_lib->rec_flag =0;  
	p_all_Geth_Pub_samp_src_lib->Geth_Pub_clear_p++;
	p_all_Geth_Pub_samp_src_lib->Geth_Pub_clear_p &=MAX_SAMP_BUFF_NUMBER;
#endif

#ifdef ETH_MONITOR_SV_PUB_FUNC_RUN
    if(all_send_IEC92_buff.each_iec61850_sv_send[0].eth_send_mask!=0)					//9-2SV发送网口已配置
    {
        /* 按配置的百兆SV每周波点数计算硬中断到SV的发送分频。 */
		input_SVPub_realdata();		
        tools_monitor_run_inf.base.mu_alarm_state_flag &=~(1<<MU_RUN_ALARM_METH_SVPUB_ETH_NO_CFG);
    }
    else
    {
        tools_monitor_run_inf.base.mu_alarm_state_flag |=(1<<MU_RUN_ALARM_METH_SVPUB_ETH_NO_CFG);
    }
#endif

#ifdef MMI_SLOT_FUNC_RUN
    Can2_send_hard_int_task();
    can_txfifo_to_fpga(CAN2_APP_ID);
#endif

#ifdef  AURORA_RTDS_FUNC_RUN
    pull_aurora_frm_to_pcie(&g_train_tx[6]);  // Aurora数据进快速6号列车大车厢
#endif

#ifndef PSCODE_FUNC_RUN
    send_to_ethernet();
#endif

#ifdef ETH_MONITOR_SV_PUB_FUNC_RUN
    // TODO 注意区分Statcom-lite装置上前4个百兆口由A核控制，需要修改默认的定值参数
    hw_enet_pcie_send_train_to_fpga();  // 外部以太网Core1直接拉车到FPGA
#endif
    Read_ShareRam_Clk_time_Edge(&Irigb_Clk_Time_Edge_Core0);
    // 驱动硬中断花费时间
    // ISR_TimeValues[0]：硬中断间隔
    // ISR_TimeValues[1]：R0没用
    // ISR_TimeValues[2]：硬中断总执行时间
    // ISR_TimeValues[3]：硬中断最大执行时间
    if (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_cost_time_us < ISR_TimeValues[2])
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_hard_int_cost_time_us = ISR_TimeValues[2];
    }

	if(tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MAX_CORE1_HARD_INT_COST_TIEM_US]<ISR_TimeValues[2])
	{
		tools_monitor_run_inf.base.other_test_inf[TEST_OTHER_MAX_CORE1_HARD_INT_COST_TIEM_US]=ISR_TimeValues[2];
	}

#ifdef STABILITY_TEST_FUNC_RUN
    // 上电20s后开始扫描快速光口通信状态
    if (task_time.start_time >= 20)
    {
        uint64_t  port_state = g_train_rx[0].solt1_port_fast_state.value_64;
        uint16_t *err_cnts   = (uint16_t *)&g_slot_port_fast_state_monitor;

        for (uint32_t i = 0; i < 32; i++)
        {
            if (((port_state >> (i * 2)) & 0x3) == 2)
            {
                err_cnts[i]++;
            }
        }

        check_core0_hard_int_load();
        check_core1_hard_int_load();
    }
#endif

#if ((defined GETH_SV_PUB_FUNC_RUN) || (defined PSCODE_FUNC_RUN))
    platform_comm_geth_clear_data_valid_flag();
#endif

#if ((defined FT3_SUB_FUNC_RUN) || (defined PSCODE_FUNC_RUN))
    reset_ft3_diag_processing_flags();
#endif
}

// 在软中断中需要处理的事情
static void soft_int_function(void* arg)
{
#if	((defined DO_SLOT_FUNC_RUN)&&(defined GOOSESUB_FUNC_RUN))
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_common;
#endif

#ifdef PSCODE_FUNC_RUN
    /* 普通路径和PSCODE路径都需要维护控制周期序号。 */
    static uint32 Hard_Int_Frc_cnt_expect = 0;
	#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
		static uint32 nFrc_old = 0;
	#endif
#endif

	uint32 swi_1ms_flag;
    uint32 time_start = 0;
    uint32 time_end   = 0;

    time_start = Get_cpu_PmuReadCntr();  // PMU时钟为800MHz

    if ((task_time.prog_init_over_flag != SWITCH_ON) && (task_time.start_time < 20))
    {  // 初始化没有完成
        return;
    }
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        /* PSCODE运行期通信由算法块库自行处理。 */
        inet_fpga_to_rxfifo();// 从管理核的百兆报文共享内存中取出本核需要的报文归类
		if ((task_time.prog_init_over_flag != SWITCH_ON) && (task_time.start_time < 20))
        {  // 初始化没有完成
           return;
        }
		memcpy((int8 *)&gps_sync_inf.Irigb_Clk_Time_Edge, &Irigb_Clk_Time_Edge_Core0, sizeof(CLK_TIME_EDGE));
	#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
			if ((gps_sync_inf.Irigb_Clk_Time_Edge.nFrc == 0) && (gps_sync_inf.Irigb_Clk_Time_Edge.nFrc != nFrc_old))
			{// 在秒沿时刻，发送Can网对时报文,为了防止nFrc一直为0
				send_Time_Can_Report(ST_MAIN_CTRL_CORE1_CAN_ID, CPU_2_DIO_CAN_GROUP_ID);
			}
			nFrc_old = gps_sync_inf.Irigb_Clk_Time_Edge.nFrc;
			hard_int_DIO_main_task_prog();
	#endif
        task_time.GoosePub_hard_int_cnt += 1;  //GoosePub发送计时器
        if (Hard_Int_Frc_cnt_expect != gps_sync_inf.Irigb_Clk_Time_Edge.nFrc)
        {   // 中断序号不连续
            tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_FRC_NOT_CONTINUE_NUMBER]++;
        }
        Hard_Int_Frc_cnt_expect = gps_sync_inf.Irigb_Clk_Time_Edge.nFrc + 1;
        if (Hard_Int_Frc_cnt_expect >= SAMP_RATED_DOT_1SEC)
        {
            Hard_Int_Frc_cnt_expect = 0;
        }
    }
#endif

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    soft_int_DIO_main_task_prog();
#endif

#ifdef MMI_SLOT_FUNC_RUN
    can_rxfifo_to_app(CAN2_APP_ID, rec_can2_callback_prog, 10, NULL);  // Can2网有报文接收
#endif

#ifdef GOOSESUB_FUNC_RUN
	#ifdef DO_SLOT_FUNC_RUN
		if(DIO_task_time.DO_send_Register_flag==SWITCH_ON)				//DO插件注册后，才能接收GooseSub允许接收
		{
			inet_rxfifo_to_app((uint32)ETH_REC_GOOSESUB_SOCKET_ID, pii_EthDecode_Go_main, 20, NULL);  // GOOSE接收处理
		}
		else
			{
				if((task_time.start_time>=5)&&(all_ccd_GooseSub_inf.GooseSub_number>0))
				{
					p_each_comm_state_monitor_inf_common = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_common;
					p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
					p_each_comm_state_monitor_inf_common->rec_err_locate = 6;
				}
		}

		pii_DoCmdfillCanBuf_int_qd();
		pii_DoCmdfillCanBuf_int();  // 判断GooseSub转开出插件的是否有更新的状态，如有向开出插件发送开出报文
		CSDdoQProcess_int_qd();     // 控制启动继电器
		CSDdoQProcess();            // 开出逻辑处理，向CAN网发送开出命令，及启动命令
	#else
		inet_rxfifo_to_app((uint32)ETH_REC_GOOSESUB_SOCKET_ID, pii_EthDecode_Go_main, 20, NULL);  // GOOSE接收处理
	#endif
#endif
#ifdef AURORA_RTDS_FUNC_RUN
    aurora_rxfifo_to_app(Process_Aurora_Trans_main, 20);  // GOOSE接收处理
#endif

#ifdef GOOSEPUB_FUNC_RUN
    swi_1ms_flag = *(uint32 *)arg;
    if (swi_1ms_flag == 0)
    {
        // 1ms程序执行后，就不执行这个
        handle_soft_int_GoosePub();  // 200us处理Goose报文
    }
#endif
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.pscode_func_run_enable == SWITCH_ON)
    {
        send_to_ethernet();
    }
#endif
    time_end = Get_cpu_PmuReadCntr();  // PMU时钟为800MHz

    time_end = time_end - time_start;

    if (tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_soft_int_cost_time_800M < time_end)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.core1_soft_int_cost_time_800M = time_end;
    }
}

static void const_1ms_int_function(void* arg)
{
    (void)arg;
    handle_int_1ms_main_prog();
    /* RPMsg已投入并完成A核握手后才进入任务，避免中断内无效函数调用。 */
#ifdef PSCODE_FUNC_RUN
    if (g_core_runtime_state.scada_rpmsg_ready_enable == SWITCH_ON)
    {
        soe_upload();
    }

    /* SOE和PSCODE通信继续运行，只有用户算法块在非法配置时被禁止。 */
    if ((g_core_runtime_state.pscode_func_run_enable == SWITCH_ON) && (g_share_samp_runtime_cfg.valid == SWITCH_ON))
    {
        pscode_1ms_int_function();
    }
#endif
}

#ifdef GOOSEPUB_FUNC_RUN
// 200us处理Goose报文
void handle_soft_int_GoosePub(void)
{
    uint32 alm_bit_map;
    // 当CCD文件的Goose部分出错、CFG文件的Goose部分出错、定值智能终端部分出错、其它出错信息、CCD的CRC文件与计算不一致 不发送GoosePub
    alm_bit_map = (1 << EQU_ALARM_ST_FILE_CCD_ERROR) | (1 << EQU_ALARM_ST_FILE_CFG_ERROR) | (1 << EQU_ALARM_ST_SETTING_ERR_ALM) |
                  (1 << EQU_ALARM_CCD_NOT_SAME_ERROR);
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & alm_bit_map) == 0)
    {
        GoosePub_Send_int_prog();  // 发送GoosePub报文
    }
    else
    {
        input_GoosePub_Common_err_prog(1);
    }
}

void handle_int_100ms_GoosePub(void)
{
    static uint32 task_100ms_ID = 0;
#ifdef GOOSESUB_FUNC_RUN
    input_GooseSub_Alm_GoosePub_int_100ms(0);  // 填写GooseSub断链告警的GoosePub报文
#endif

    task_100ms_ID++;
    switch (task_100ms_ID)
    {
    case 1:

        input_Equ_inf_Run_GoosePub_int_100ms();  // 填写装置的运行信息GoosePub报文
        break;
    case 2:
        input_Eth_Optical_Power_GoosePub_int_100ms(0);  // 填写以太网光功率的GoosePub报文
        break;

    case 3:
#ifdef FT3_SUB_FUNC_RUN
        input_FT3Sub_Alm_GoosePub_int_100ms(0);
#endif
        break;
    case 4:
#ifdef AI_SLOT_FUNC_RUN
        input_AI_Slot_GoosePub_int_100ms();  // 填写AI插件GoosePub报文
#endif
        break;
    default:
        task_100ms_ID = 0;
        break;
    }
}
#endif

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
// 处理DIO
void handle_int_1ms_DIO_prog(void)
{
    int_1ms_DIO_main_task_prog();

#ifdef DO_SLOT_FUNC_RUN
    operate_relay.operate_delay_5s++;
    if (operate_relay.operate_delay_5s >= 5000)
    {
        operate_relay.operate_delay_5s      = 10000;
        operate_relay.GooseSub_operate_flag = 0;
        operate_relay.Tools_operate_flag    = 0;
        operate_relay.Logic_operate_flag    = 0;
    }

    operate_relay.operate_qd_delay_5s++;
    if (operate_relay.operate_qd_delay_5s >= 5000)
    {
        operate_relay.operate_qd_delay_5s      = 10000;
        operate_relay.GooseSub_operate_qd_flag = 0;
        operate_relay.Tools_operate_qd_flag    = 0;
        operate_relay.Logic_operate_qd_flag    = 0;
    }
#endif
}
#endif

#ifdef DI_SLOT_FUNC_RUN
//复归遥信变位处理
void check_DI_Reset_yaoxin(void)
{
static uint8 Reset_state_old=0;

	if(ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_ALM_RESET_DI].val!=Reset_state_old)
	{
		if (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_ALM_RESET_DI].val == SWITCH_ON)  // 读装置的复归状态
		{
			if(Reset_state_old!=SWITCH_ON)			//以前不是复归状态
			{
				all_resetcmd_flag.g_u8RstFlag_Mst[DI_RST] = SWITCH_ON;			//置DI复位标志      
			}	
			if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_DI_SLOT_RST]!=SWITCH_ON)
			{
				if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]!=SWITCH_ON)
				{
					all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]=SWITCH_ON;
					all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_ALL_RST]=SWITCH_ON;			//状态改变
				}				
				all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_DI_SLOT_RST]=SWITCH_ON;
				all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_DI_SLOT_RST]=SWITCH_ON;
			}
		}
		else
		{
			if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_DI_SLOT_RST]!=0)
			{
				all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_DI_SLOT_RST]=0;
				all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_DI_SLOT_RST]=SWITCH_ON;
				all_Equ_Logic_inf.Equ_Rst_set_flag=SWITCH_ON;
				all_Equ_Logic_inf.Equ_Rst_Logic_clear_delay_100ms=0;				//10秒后清复归标志
			}
		}
		Reset_state_old=ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_ALM_RESET_DI].val;		
	}
   
}



void handle_int_1ms_DI_slot_prog(void)
{
    SET_DI_SLOT_SHAKE_TIME_STRUCT DI_slot_shake_time;
    uint32                        loop_slot;
    uint8                         voltage_level;

    // 上电召唤DIO插件的版本
    if (Equ_all_slot_ver_inf.send_ask_slot_ver_flag == SWITCH_ON)
    {
        if (Equ_all_slot_ver_inf.send_ask_slot_restart_delay > 0)
        {
            Equ_all_slot_ver_inf.send_ask_slot_restart_delay--;
            if (Equ_all_slot_ver_inf.send_ask_slot_restart_delay == 0)
            {
                Equ_all_slot_ver_inf.send_ask_slot_ver_flag = 0;
                voltage_level                               = Equ_DIO_G1_cfg_inf.Yaoxin_Power_Level;       // 遥信电压
                send_ask_slot_ver_prog(ST_MAIN_CTRL_CORE1_CAN_ID, CPU_2_DIO_CAN_GROUP_ID, voltage_level);  // 设置遥信电压
            }
        }
    }

    // 设定DI的去抖延时
    if (Equ_all_slot_ver_inf.send_setting_shake_time_flag == SWITCH_ON)
    {
        if (Equ_all_slot_ver_inf.send_setting_shake_time_delay > 0)
        {
            Equ_all_slot_ver_inf.send_setting_shake_time_delay--;
            if (Equ_all_slot_ver_inf.send_setting_shake_time_delay == 0)
            {
                Equ_all_slot_ver_inf.send_setting_shake_time_flag = 0;
                if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_ST_FILE_CFG_ERROR)) == 0)
                {   // 定值正确
                    // 向DI发送去抖延时
                    for (loop_slot = 0; loop_slot < MAX_DICPU_NUM; loop_slot++)
                    {
                        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
                        {  // 该插件没有投运
                            continue;
                        }
                        DI_slot_shake_time.comm_shake_time     = Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].DI_Shake_Delay_ms;
                        DI_slot_shake_time.special_road_number = 0;
                        send_set_DI_Slot_shake_time_prog(ST_MAIN_CTRL_CORE1_CAN_ID, loop_slot + DI_BASE_CAN_ID, &DI_slot_shake_time);
                    }
                    // 向OP发送去抖延时
                    for (loop_slot = 0; loop_slot < MAX_OPCPU_NUM; loop_slot++)
                    {
                        if (Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
                        {  // 该插件没有投运
                            continue;
                        }
                        DI_slot_shake_time.comm_shake_time     = Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].DI_Shake_Delay_ms;
                        DI_slot_shake_time.special_road_number = 0;
                        send_set_DI_Slot_shake_time_prog(ST_MAIN_CTRL_CORE1_CAN_ID, loop_slot + OP_BASE_CAN_ID, &DI_slot_shake_time);
                    }
                }
            }
        }
    }

    // 遥信电源丢失
    if (ST_DIO_RT_data_lib.Di_Slot_Data_state[SPECIAL_DI_FUNC_SLOT][SPECIAL_DI_FUNC_YAOXIN_POWER_DI].val == SWITCH_ON)
    {  // 遥信电源有
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM);
    }
    else
    {  // 丢失
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_YAOXIN_POWER_LOST_ALM);
    }

    if (equ_func_define.yaoxin_power_lost_lock_check_state == SWITCH_ON)
    {                                            // 遥信电源丢失瞬间保持检修状态
        yaoxin_lost_keep_Check_EnableProcess();  // 装置检修压板状态是否改变
    }
    else
    {
        Check_EnableProcess();  // 装置检修压板状态是否改变
    }

	check_DI_Reset_yaoxin();		//复归开入遥信判断
}
#endif

// 1ms软中断处理程序
void handle_int_1ms_main_prog(void)
{
    static uint32 task_100ms_int = 0;

    task_100ms_int++;
    task_time.PowerOnWaitTime_int_1ms++;
    if (task_time.PowerOnWaitTime_int_1ms >= (10 * MAX_WAIT_DISTATE_TIME))
    {
        task_time.PowerOnWaitTime_int_1ms = 10 * MAX_WAIT_DISTATE_TIME;
    }

    task_time.DI_slot_qd_relay_operate_1ms++;
    if (task_time.DI_slot_qd_relay_operate_1ms >= 100000)
    {
        task_time.DI_slot_qd_relay_operate_1ms = 100000;
    }

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    handle_int_1ms_DIO_prog();
#endif

#ifdef OP_SLOT_FUNC_RUN
	if(Equ_DIO_G1_cfg_inf.OP_slot_run_flag==SWITCH_ON)
	{
		ST_Gap_Logic_main_INT_1ms();               // 间隔智能终端逻辑处理
		#ifdef GOOSEPUB_FUNC_RUN
			LogicResult_Send_GoosePub_main_1ms_int();  // 逻辑GoosePub发布
		#endif
	}
#endif

#ifdef GOOSESUB_FUNC_RUN
    add_judge_repeat_GooseSub_delay_1ms();
    add_judge_repeat_GooseSub_delay_qd_1ms();

    pii_GooseSub_Break_Cnt_1ms_int();
#ifdef DO_SLOT_FUNC_RUN
    if ((all_DO_reset.cpu_reset_withdraw_all_slot_flag == SWITCH_ON) && (task_time.start_time < (CPU_RESER_WITHDRAW_ALL_SLOT_TIME_S + 12)))
    {                                              // 上电8秒收回状态=0的开出状态,考虑到不影响GoosePub
        power_up_send_all_DO_slot_withdraw_1ms();  // 上电判断是否发送开出收回命令
    }
#endif
#ifdef CPU_PLATFORM_TI6442         //
    pii_Virtual_Do_Comm_CanBuf();  // GooseSub虚拟开出处理
#endif
#endif

#ifdef RELAY_MMS_FUNC_RUN
    inet_rxfifo_to_app((uint32)ETH_REC_RELAY_MMS_SOCKET_ID, handle_Relay_mms_EthDecode_main, 20, NULL);  // 控保主机和MMS接收处理
    send_2_relay_mms_net_main_1ms_int();
#endif

#ifdef GOOSEPUB_FUNC_RUN
    handle_Reset_Key_1ms_int_prog();     // 处理复归按钮中断部分程序
    Judge_Alm_GoosePub_1ms_int_prog();  // 判断告警点GoosePub
	Judge_Equ_Logic_state_GoosePub_1ms_int_prog();
#ifdef GOOSESUB_FUNC_RUN
    Judge_Equ_TestEna_Change_1ms_int();  // 判断检修压板是否变位
#endif

    if (task_100ms_int >= 100)
    {
        handle_int_100ms_GoosePub();
		clear_Equ_Rst_flag_int_100ms();
        task_100ms_int = 0;
    }
    // 当CCD文件的Goose部分出错、CFG文件的Goose部分出错、定值智能终端部分出错、其它出错信息、CCD的CRC文件与计算不一致 不发送GoosePub
    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & 0x1C) == 0)
    {
        GoosePub_Send_int_prog();  // 发送GoosePub报文
    }
#endif

#ifdef MMI_SLOT_FUNC_RUN
    if (Led_monitor_inf.led_lock_flag != SWITCH_ON)
    {
        if (all_resetcmd_flag.clear_Keep_led_state_flag == SWITCH_ON)
        {
            reset_clear_keep_led();
            all_resetcmd_flag.clear_Keep_led_state_flag = 0;
        }
        refresh_led_state(SWITCH_ON);
    }
#endif
}
