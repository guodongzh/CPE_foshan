#include "must_all_include.h"

ALL_TYPE_INT_SOE_REPORT_QUEUE_STRUCT	all_type_int_soe_report_queue;
LOOP_REPORT_SAVE_QUEUE_STRUCT Loop_Report_Save_Flash_queue;

// ############################################################################################
void init_report_manage(void)
{
 
    memset(&Loop_Report_Save_Flash_queue, 0, sizeof(Loop_Report_Save_Flash_queue));
	memset(&all_type_int_soe_report_queue,0,sizeof(all_type_int_soe_report_queue));
}

void save_equ_restart_report(void)
{
	DevAlmState[FILE_EQU_RESTART_OK]    = SWITCH_ON;
	DevAlmStateChg[FILE_EQU_RESTART_OK] = SWITCH_ON;
	input_no_param_alarm_report(FILE_EQU_RESTART_OK, 1);
}



// 生成GooseSub的SOE报文
// p_report_buff--SOE报文输出缓存区
// p_Soe_Code_Name--Core名称
// soe_inf --SOE输入信息
// p_Soe_content--报告内容
// p_soe_param--报告参数
int8 GooseSub_Pack_Soe_Report(uint8 *p_report_buff, int8 *p_Soe_Core_Name, StruGsCmdRply *p_GooseSub_soe_inf, int8 *p_Soe_content, int8 *p_soe_param)
{
    uint8					 *p_report_buff_uint8;

    if (p_report_buff == NULL)
    {
        return FALSE;
    }
	

    p_report_buff_uint8 = p_report_buff;

    *p_report_buff_uint8 = 0x80;  // 帧序号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = REPORT_SOE_TYPE_ID;  // 报文类型
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_GooseSub_soe_inf->soc_time & 0xff;  // UTC低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_GooseSub_soe_inf->soc_time >> 8) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_GooseSub_soe_inf->soc_time >> 16) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_GooseSub_soe_inf->soc_time >> 24) & 0xff;  // UTC高
    p_report_buff_uint8++;

    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_GooseSub_soe_inf->uSec_100 & 0xff;  // 100us低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_GooseSub_soe_inf->uSec_100 >> 8) & 0xff;  // 100us高
    p_report_buff_uint8++;

    memcpy(p_report_buff_uint8, p_Soe_Core_Name, 20);  // 插件名称
    p_report_buff_uint8  = p_report_buff_uint8 + 20;
    *p_report_buff_uint8 = 1;								// 点号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = REPORT_DIS_TYPE_HEX;				// 显示按十六进制数显示
    p_report_buff_uint8++;

    *p_report_buff_uint8 = (p_GooseSub_soe_inf->stVal_old & 0xFF);  // 旧值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_GooseSub_soe_inf->stVal_old >> 8) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_GooseSub_soe_inf->stVal_old >> 16) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_GooseSub_soe_inf->stVal_old >> 24) & 0xFF);  // 旧值高位
    p_report_buff_uint8++;

    *p_report_buff_uint8 = (p_GooseSub_soe_inf->stVal_new & 0xFF);  // 新值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_GooseSub_soe_inf->stVal_new  >> 8) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_GooseSub_soe_inf->stVal_new  >> 16) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_GooseSub_soe_inf->stVal_new  >> 24) & 0xFF);  // 新值高位
    p_report_buff_uint8++;

    // 拷贝报告内容
    memcpy(p_report_buff_uint8, p_Soe_content, 30);
    p_report_buff_uint8 += 30;
    // 拷贝报告参数
    memcpy(p_report_buff_uint8, p_soe_param, 42);
    return TRUE;
}

// 生成GooseSub的SOE报文
// p_report_buff--SOE报文输出缓存区
// p_Soe_Code_Name--Core名称
// soe_inf --SOE输入信息
// p_Soe_content--报告内容
// p_soe_param--报告参数
int8 Mctrl_Pack_Soe_Report(uint8 *p_report_buff, int8 *p_Soe_Core_Name, EACH_DIO_SLOT_SOE_INF_STRUCT *p_Mctrl_soe_inf, int8 *p_Soe_content, int8 *p_soe_param)
{
    uint8					 *p_report_buff_uint8;

    if (p_report_buff == NULL)
    {
        return FALSE;
    }
	
    p_report_buff_uint8 = p_report_buff;

    *p_report_buff_uint8 = 0x80;  // 帧序号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = REPORT_SOE_TYPE_ID;  // 报文类型
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_Mctrl_soe_inf->utc_time & 0xff;  // UTC低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Mctrl_soe_inf->utc_time >> 8) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Mctrl_soe_inf->utc_time >> 16) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Mctrl_soe_inf->utc_time >> 24) & 0xff;  // UTC高
    p_report_buff_uint8++;

    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_Mctrl_soe_inf->uSec_100 & 0xff;  // 100us低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Mctrl_soe_inf->uSec_100 >> 8) & 0xff;  // 100us高
    p_report_buff_uint8++;

    memcpy(p_report_buff_uint8, p_Soe_Core_Name, 20);  // 插件名称
    p_report_buff_uint8  = p_report_buff_uint8 + 20;
    *p_report_buff_uint8 = p_Mctrl_soe_inf->Group_SOE_ID;  // 点号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = p_Mctrl_soe_inf->dis_type;  // 显示类型
    p_report_buff_uint8++;

    *p_report_buff_uint8 = (p_Mctrl_soe_inf->value_old & 0xFF);  // 旧值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Mctrl_soe_inf->value_old >> 8) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Mctrl_soe_inf->value_old >> 16) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Mctrl_soe_inf->value_old >> 24) & 0xFF);  // 旧值高位
    p_report_buff_uint8++;

    *p_report_buff_uint8 = (p_Mctrl_soe_inf->value_new & 0xFF);  // 新值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Mctrl_soe_inf->value_new >> 8) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Mctrl_soe_inf->value_new >> 16) & 0xFF);
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Mctrl_soe_inf->value_new >> 24) & 0xFF);  // 新值高位
    p_report_buff_uint8++;

    // 拷贝报告内容
    memcpy(p_report_buff_uint8, p_Soe_content, 30);
    p_report_buff_uint8 += 30;
    // 拷贝报告参数
    memcpy(p_report_buff_uint8, p_soe_param, 42);
    return TRUE;
}

// 将报文发送给工具
void send_Equ_report(uint32 report_type, uint8 *p_uint8)
{
    uint8                     net_send_buff[MAX_NET_SOCKET_LENGTH];
    uint32                    report_len = 0;
    uint8                    *p_msg;
    uint32                    loop_i;
    ENET_SEND_PORT_DEF_STRUCT enet_send_port_def;
    uint32                    bit_map;

	if(monitor_tools_eth_check_send_report.rec_tools_heart_report_flag!=SWITCH_ON){			//连接工具标志
		return;
	}

    p_msg = &net_send_buff[8];  // Data数据指针
    memcpy(p_msg, p_uint8, 122);

    if (REPORT_ACTIVE_TYPE_ID == report_type)
    {                             // 动作报文
        net_send_buff[5] = 0x7F;  // 主界面
        net_send_buff[6] = 2;     // 子界面1
        net_send_buff[7] = 2;     // 子界面2
    }
    else if (REPORT_OPERATE_TYPE_ID == report_type)
    {                             // 操作报文
        net_send_buff[5] = 0x7F;  // 主界面
        net_send_buff[6] = 3;     // 子界面1
        net_send_buff[7] = 2;     // 子界面2
    }
    else if (REPORT_ALM_TYPE_ID == report_type)
    {                             // 告警报文
        net_send_buff[5] = 0x7F;  // 主界面
        net_send_buff[6] = 4;     // 子界面1
        net_send_buff[7] = 2;     // 子界面2
    }
    else if (REPORT_SOE_TYPE_ID == report_type)
    {                             // SOE报文
        net_send_buff[5] = 0x7F;  // 主界面
        net_send_buff[6] = 5;     // 子界面1
        net_send_buff[7] = 2;     // 子界面2
    }
    else if (REPORT_RESULT_TYPE_ID == report_type)
    {                             // 结果报文
        net_send_buff[5] = 0x7F;  // 主界面
        net_send_buff[6] = 0;     // 子界面1
        net_send_buff[7] = 2;     // 子界面2
    }

    else
    {
        return;
    }

    report_len = 122;

    net_send_buff[0] = MONITOR_TOOLS_CAN_ID;                    // 目的Can地址
    net_send_buff[1] = tools_monitor_run_inf.base.self_slot_Can_ID;  // 本插件Can地址
    net_send_buff[2] = CAN_CODE_LOOP_CPU_2_TOOLS_UP_CMD;        // CPU上行给工具命令
    net_send_buff[3] = (report_len + 3) & 0xff;                 // 长度低,2个字节
    net_send_buff[4] = ((report_len + 3) >> 8) & 0xff;          // 长度高,2个字节

    // 计算校验和
    net_send_buff[report_len + 5 + 3] =
        sys_CalcCheckSum_8(&net_send_buff[3], report_len + 3 + 2);  // Modify by jin-chx at 25.01.10 report_len+3->report_len+3 +2

    report_len = report_len + 5 + 3 + 1;  // 5个报文头 + 3个界面 +1个校验和
    if (report_len <= 64)
    {  // 当以太网长度小于64个时，后面补0
        for (loop_i = report_len; loop_i < 64; loop_i++)
        {
            net_send_buff[report_len] = 0;
        }
        report_len = 64;
    }

    memset(&enet_send_port_def, 0, sizeof(enet_send_port_def));
    enet_send_port_def.enet_send_Port_type = tools_monitor_run_inf.base.rec_tools_PortType;  // 发送以太网类型，内网0x41，外网0x02

    bit_map = 0x01;
    for (loop_i = 0; loop_i < tools_monitor_run_inf.base.rec_tools_Src_Port_ID; loop_i++)
    {
        bit_map = bit_map << 1;
    }
#ifdef CPU_PLATFORM_TI829
	enet_send_port_def.nEthMask[1] = bit_map;  // 发送网口号，按Bit定义
#else
    enet_send_port_def.nEthMask[0] = bit_map;  // 发送网口号，按Bit定义
#endif

    statistics_eth_send_number(&enet_send_port_def);

    sendto_raw_socket(0,                                              // 发送优先级
                      ETH_SEND_TOOLS_SOCKET_ID,                       // Socket序号，填写到队列
                      &net_send_buff[0],                              // 报文类型后面的内容
                      report_len,                                     // 报文长度
                      0,                                              // 发送标志
                      enet_send_port_def,                             // 发送的端口
                      &tools_monitor_run_inf.base.slot_2_Tools_DstMac[0],  // 目的MAC地址 ,
                      htons_86(ETHTYPE_TOOLS),                        // 报文类型
                      0);                                             // VLAN
}

// ##############################################################################
//			填写各报文缓存程序区
// #################################################################################
// 填写GOOSESUB订阅的SOE报文
// tGsCmd--报文信息 ，Str56EvtTime--时间时间
int8 GooseSub_Cmd_Soe_Report_Save_Flash(EACH_SOE_INF_STRUCT *p_int_Soe_inf, uint8 *p_report_dest)
{
	StruGsCmdRply					 *p_Goose_cmd_Rply;
    int8                             Soe_Core_Name[21]= {0};  // Core名称
    int8                             Soe_content[31]  = {0};    // 显示内容
    int8                             Soe_param[43]    = {0};      // 参数;
    CCD_SARRD_STRUCT                *p_ccd_sAddr;
	int8							 ret_val;

	p_Goose_cmd_Rply =&p_int_Soe_inf->soe_inf.Goose_cmd_Rply;

    // 填写插件名称
    sprintf(&Soe_Core_Name[0], "主控L1_C1");
    // 填写显示内容
	if (p_int_Soe_inf->Soe_Report_type == GOSUB_SOE_REPORT_TYPE)
    {  // GooseSub的SOE报文
		if(p_Goose_cmd_Rply->ethPort == 0xfe)			//检修不一致
		{
			sprintf(&Soe_content[0], "GoSub_%d,不一致,APPID=%XH", (p_Goose_cmd_Rply->gcbId + 1), p_Goose_cmd_Rply->appId);
		}
		else if(p_Goose_cmd_Rply->ethPort == 0xff)		//GooseSub断链
		{
			sprintf(&Soe_content[0], "GoSub_%d,断链,APPID=%XH", (p_Goose_cmd_Rply->gcbId + 1),  p_Goose_cmd_Rply->appId);
		}
		else
		{
			sprintf(&Soe_content[0], "GoSub_%d,Eth_%d,APPID=%XH", (p_Goose_cmd_Rply->gcbId + 1), p_Goose_cmd_Rply->ethPort, p_Goose_cmd_Rply->appId);
		}
		p_ccd_sAddr = &p_Goose_cmd_Rply->ccd_sAddr;
        sprintf(&Soe_param[0],
                "DataID=%d,A=%d,B=%d,C=%d,D=%d,E=%d",
                p_Goose_cmd_Rply->DataSet_ID,
                p_ccd_sAddr->A_Func_Slot_Type,
                p_ccd_sAddr->B_Slot_ID + 1,
                p_ccd_sAddr->C_Road_ID + 1,
                p_ccd_sAddr->D_member_ID,
                p_ccd_sAddr->E_GoDataType);
    }
    else
    {
        return FALSE;
    }
    ret_val = GooseSub_Pack_Soe_Report(p_report_dest, &Soe_Core_Name[0], p_Goose_cmd_Rply, &Soe_content[0], &Soe_param[0]);

	return ret_val;
}

// 填写主控插件向DI、DO发送Can动作的SOE报文
// MCtrl_DO_Can--报文信息 ，Str56EvtTime--时间时间
int8 MCtrl_Can_DIO_Soe_Report_Save_Flash(EACH_SOE_INF_STRUCT *p_int_Soe_inf, uint8 *p_report_dest)
{
    EACH_DIO_SLOT_SOE_INF_STRUCT	*p_each_DIO_slot_soe_inf;
    int8                             Soe_Core_Name[21]= {0};  // 插件名称
    int8                             Soe_content[31]  = {0};    // 显示内容
    int8                             Soe_param[43]    = {0};      // 参数;
	int8							 ret_val;
 
    memset(&Soe_param, 0, sizeof(Soe_param));  // 没有参数
	p_each_DIO_slot_soe_inf=&p_int_Soe_inf->soe_inf.DIO_soe_save_inf;
    sprintf(&Soe_Core_Name[0], "主控L1_C1");

    // 填写报文内容
    if (p_int_Soe_inf->Soe_Report_type == MCTRL_CAN_DO_SOE_REPORT_TYPE)
    {  // 主控向DO插件发送Can报文
        if (p_each_DIO_slot_soe_inf->operate_flag == SWITCH_ON)
        {
            sprintf(&Soe_content[0], "主控发送动作_Can_DO%d", p_each_DIO_slot_soe_inf->slot_ID + 1);
        }
		else if (p_each_DIO_slot_soe_inf->operate_flag == DO_RESET_SWITCH_ON)
        {
            sprintf(&Soe_content[0], "DO复位发动作_Can_DO%d", p_each_DIO_slot_soe_inf->slot_ID + 1);
        }
        else if (p_each_DIO_slot_soe_inf->operate_flag == SWITCH_OFF)
        {
            sprintf(&Soe_content[0], "主控发送收回_Can_DO%d", p_each_DIO_slot_soe_inf->slot_ID + 1);
        }
		else if(p_each_DIO_slot_soe_inf->operate_flag ==MCTRL_POWERUP_SWITCH_OFF)
		{
			 sprintf(&Soe_content[0], "主控上电收回_Can_DO%d", p_each_DIO_slot_soe_inf->slot_ID + 1);
		}
        else
        {
            sprintf(&Soe_content[0], "主控发送_Can_DO%d", p_each_DIO_slot_soe_inf->slot_ID + 1);
        }
    }
    else if (p_int_Soe_inf->Soe_Report_type == DI_CAN_SOE_REORT_TYPE)
    {  // DI插件
        sprintf(&Soe_content[0], "DI%d_Can", p_each_DIO_slot_soe_inf->slot_ID + 1);
    }

    else if (p_int_Soe_inf->Soe_Report_type == DO_CAN_LOGIC_RET_SOE_REPORT_TYPE)
    {  // DO插件开出逻辑返校
        sprintf(&Soe_content[0], "DO%d_Can_Logic_Ret", p_each_DIO_slot_soe_inf->slot_ID + 1);
    }
    else if (p_int_Soe_inf->Soe_Report_type == DO_CAN_RELAY_RET_SOE_REPORT_TYPE)
    {  // DO插件开出接点返校
        sprintf(&Soe_content[0], "DO%d_Can_Relay_Ret", p_each_DIO_slot_soe_inf->slot_ID + 1);
    }
    // chengenmin 2025-10-20
    else if (p_int_Soe_inf->Soe_Report_type == MCTRL_CAN_DI_QD_SOE_REPORT_TYPE)
    {  // 主控向DI插件发送启动Can报文
        if (p_each_DIO_slot_soe_inf->operate_flag == SWITCH_ON)
        {
            sprintf(&Soe_content[0], "主控发启动动作,Can_DI1");
        }
        else if (p_each_DIO_slot_soe_inf->operate_flag == SWITCH_OFF)
        {
            sprintf(&Soe_content[0], "主控发启动返回,Can_DI1");
        }
		else if (p_each_DIO_slot_soe_inf->operate_flag == MCTRL_POWERUP_SWITCH_OFF)
        {
            sprintf(&Soe_content[0], "主控上电返回,Can_DI1");
        }
        else
        {
            sprintf(&Soe_content[0], "主控发送启动,Can_DI1");
        }
    }
    else if (p_int_Soe_inf->Soe_Report_type == DI_QD_LOGIC_RET_SOE_REPORT_TYPE)
    {  // DI插件逻辑状态
        sprintf(&Soe_content[0], "DI1返回启动逻辑");
    }
    else if (p_int_Soe_inf->Soe_Report_type == DI_QD_RELAY_RET_SOE_REPORT_TYPE)
    {  // DI插件启动继电器状态
        sprintf(&Soe_content[0], "DI1返回启动继电器");
    }
    else if (p_int_Soe_inf->Soe_Report_type == OP_CAN_SOE_REORT_TYPE)
    {  // DI插件
        sprintf(&Soe_content[0], "OP%d_Can", p_each_DIO_slot_soe_inf->slot_ID + 1);
    }
    else
    {
        return FALSE;
    }
    // 填写参数
    ret_val=Mctrl_Pack_Soe_Report(p_report_dest, &Soe_Core_Name[0], &p_int_Soe_inf->soe_inf.DIO_soe_save_inf, &Soe_content[0], &Soe_param[0]);

	return ret_val;

}

// ##############################################################################
//		告警报告
// ##############################################################################
// 生成告警报文
// p_report_buff--SOE报文输出缓存区
// p_Core_Name--Core名称
// soe_inf --SOE输入信息
// p_param_content--报告字符串
int8 Pack_Alm_Report(uint8 *p_report_buff, int8 *p_Core_name, INPUT_ALM_PACK_REPORT_INF_STRUCT *p_Alm_inf, int8 *p_alm_param)
{
    uint8 *p_report_buff_uint8;

    if (p_report_buff == NULL)
    {
        return FALSE;
    }
    p_report_buff_uint8 = p_report_buff;

    *p_report_buff_uint8 = 0x80;  // 帧序号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = REPORT_ALM_TYPE_ID;  // 告警报文类型
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_Alm_inf->utc_time & 0xff;  // UTC低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Alm_inf->utc_time >> 8) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Alm_inf->utc_time >> 16) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Alm_inf->utc_time >> 24) & 0xff;  // UTC高
    p_report_buff_uint8++;

    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_Alm_inf->uSec_100 & 0xff;  // 100us低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Alm_inf->uSec_100 >> 8) & 0xff;  // 100us高
    p_report_buff_uint8++;

    memcpy(p_report_buff_uint8, p_Core_name, 20);  // Core名称
    p_report_buff_uint8 = p_report_buff_uint8 + 20;

    *p_report_buff_uint8 = p_Alm_inf->Alm_ID;  // 告警序号
    p_report_buff_uint8++;

    *p_report_buff_uint8 = REPORT_DIS_TYPE_UNSIGNED_DEC;  // 显示方式
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Alm_inf->Alm_old_state & 0xFF);  // 旧值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Alm_inf->Alm_old_state >> 8) & 0xFF);  // 旧值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Alm_inf->Alm_old_state >> 16) & 0xFF);  // 旧值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Alm_inf->Alm_old_state >> 24) & 0xFF);  // 旧值高位
    p_report_buff_uint8++;

    *p_report_buff_uint8 = (p_Alm_inf->Alm_new_state & 0xFF);  // 新值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Alm_inf->Alm_new_state >> 8) & 0xFF);  // 新值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Alm_inf->Alm_new_state >> 16) & 0xFF);  // 新值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_Alm_inf->Alm_new_state >> 24) & 0xFF);  // 新值高位
    p_report_buff_uint8++;
    // 告警内容
    memcpy(p_report_buff_uint8, &Alm_Inf_String[p_Alm_inf->Alm_ID][0], MAX_ALARM_LENGTH);  // 拷贝报告内容
    p_report_buff_uint8 = p_report_buff_uint8 + MAX_ALARM_LENGTH;
    // 告警参数
    memcpy(p_report_buff_uint8, p_alm_param, 42);  // 报告参数

    return TRUE;
}

// 填写告警报告
// MCtrl_DO_Can--报文信息 ，Str56EvtTime--时间时间
// p_param--参数信息
void Input_Alm_Report_Save_Flash(INPUT_ALM_REPORT_INF_STRUCT *p_Alm_Report_inf, int8 *p_param)
{
    INPUT_ALM_PACK_REPORT_INF_STRUCT Pack_Alm_inf;
    uint8                            report_buff[128]  = {0};
    int8                             alm_Slot_Name[21] = {0};  // 告警的插件名称

    // 填写插件名称
    sprintf(&alm_Slot_Name[0], "主控L1_C1");
    // 填写参数
    Pack_Alm_inf.Alm_ID   = p_Alm_Report_inf->Alm_ID;      // 告警序号
    Pack_Alm_inf.dis_type = REPORT_DIS_TYPE_UNSIGNED_DEC;  // 无符号十进制显示
    if (p_Alm_Report_inf->Alm_new_state == 1)
    {
        Pack_Alm_inf.Alm_new_state = 1;
        Pack_Alm_inf.Alm_old_state = 0;
    }
    else
    {
        Pack_Alm_inf.Alm_new_state = 0;
        Pack_Alm_inf.Alm_old_state = 1;
    }
    Pack_Alm_inf.utc_time = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
    Pack_Alm_inf.uSec_100 = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;;
    // 填写参数
    Pack_Alm_Report(&report_buff[0], &alm_Slot_Name[0], &Pack_Alm_inf, p_param);
    Push_Loop_Report_Save_Flash_queue(&report_buff[0]);
}

// ##############################################################################
//      操作报告
// ##############################################################################
// 生成操作报文
// p_report_buff--SOE报文输出缓存区
// p_Core_Name--Core名称
// soe_inf --SOE输入信息
// p_param_content--报告字符串
int8 Pack_Operate_Report(uint8 *p_report_buff, int8 *p_Core_name, INPUT_OPERATE_PACK_REPORT_INF_STRUCT *p_operate_inf,int8 *p_content, int8 *p_operate_param)
{
    uint8 *p_report_buff_uint8;

    if (p_report_buff == NULL)
    {
        return FALSE;
    }
    p_report_buff_uint8 = p_report_buff;

    *p_report_buff_uint8 = 0x80;  // 帧序号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = REPORT_OPERATE_TYPE_ID;  // 操作报文类型
    p_report_buff_uint8++;	
    *p_report_buff_uint8 = p_operate_inf->Operate_result;  //操作结果
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_operate_inf->utc_time & 0xff;  // UTC低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_operate_inf->utc_time >> 8) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_operate_inf->utc_time >> 16) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_operate_inf->utc_time >> 24) & 0xff;  // UTC高
    p_report_buff_uint8++;

    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_operate_inf->uSec_100 & 0xff;  // 100us低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_operate_inf->uSec_100 >> 8) & 0xff;  // 100us高
    p_report_buff_uint8++;

    memcpy(p_report_buff_uint8, p_Core_name, 20);  // Core名称
    p_report_buff_uint8 = p_report_buff_uint8 + 20;

    *p_report_buff_uint8 = p_operate_inf->Operate_ID;  // 操作序号
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_operate_inf->dis_type;  // 显示方式
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_operate_inf->Operate_old_state & 0xFF);  // 旧值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_operate_inf->Operate_old_state >> 8) & 0xFF);  // 旧值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_operate_inf->Operate_old_state >> 16) & 0xFF);  // 旧值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_operate_inf->Operate_old_state >> 24) & 0xFF);  // 旧值高位
    p_report_buff_uint8++;

    *p_report_buff_uint8 = (p_operate_inf->Operate_new_state & 0xFF);  // 新值低位
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_operate_inf->Operate_new_state >> 8) & 0xFF);  // 新值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_operate_inf->Operate_new_state >> 16) & 0xFF);  // 新值
    p_report_buff_uint8++;
    *p_report_buff_uint8 = ((p_operate_inf->Operate_new_state >> 24) & 0xFF);  // 新值高位
    p_report_buff_uint8++;
    // 操作内容
    memcpy(p_report_buff_uint8, p_content, strlen(p_content));
    p_report_buff_uint8 = p_report_buff_uint8 + MAX_OPERATE_LENGTH;
    // 参数
    memcpy(p_report_buff_uint8, p_operate_param, 42);  // 报告参数

    return TRUE;
}

// 填写操作报告
// MCtrl_DO_Can--报文信息 ，Str56EvtTime--时间时间
// p_param--参数信息
void Input_Operate_Report_Save_Flash(INPUT_OPERATE_REPORT_INF_STRUCT *p_Operate_Report_inf,int8 *p_content, int8 *p_param)
{
    INPUT_OPERATE_PACK_REPORT_INF_STRUCT Pack_Operate_inf;
    uint8                            report_buff[128]      = {0};
    int8                             Operate_Slot_Name[21] = {0};  // 告警的插件名称

    // 填写插件名称
    sprintf(&Operate_Slot_Name[0], "主控L1_C1");
    // 填写参数
    Pack_Operate_inf.Operate_ID   = p_Operate_Report_inf->Operate_ID;      // 告警序号
    Pack_Operate_inf.dis_type = p_Operate_Report_inf->state_dis_mode;  // 显示
	Pack_Operate_inf.Operate_result=p_Operate_Report_inf->Operate_result;	//操作结果

    Pack_Operate_inf.Operate_new_state = p_Operate_Report_inf->Operate_new_state;
    Pack_Operate_inf.Operate_old_state = p_Operate_Report_inf->Operate_old_state;

    Pack_Operate_inf.utc_time = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
    Pack_Operate_inf.uSec_100 = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;;
    // 填写参数
    Pack_Operate_Report(&report_buff[0], &Operate_Slot_Name[0], &Pack_Operate_inf,p_content,p_param);
    Push_Loop_Report_Save_Flash_queue(&report_buff[0]);
}

// ##############################################################################
//		结果报告
// ##############################################################################
// 生成结果报文
// p_report_buff--结果报文输出缓存区
// result--结果
// p_Core_Name--Core名称
// p_Res_inf --结果信息信息
// p_content--报告内容
// p_res_param--参数
int8 Pack_Result_Report(uint8                            *p_report_buff,
                        uint8                             result,
                        int8                             *p_Core_name,
                        INPUT_RES_PACK_REPORT_INF_STRUCT *p_Res_inf,
                        int8                             *p_content,
                        int8                             *p_res_param)
{
    uint8 *p_report_buff_uint8;

    if (p_report_buff == NULL)
    {
        return FALSE;
    }
    p_report_buff_uint8 = p_report_buff;

    *p_report_buff_uint8 = 0x80;  // 帧序号
    p_report_buff_uint8++;
    *p_report_buff_uint8 = REPORT_RESULT_TYPE_ID;  // 告警报文类型
    p_report_buff_uint8++;
    *p_report_buff_uint8 = result;  // 结果
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_Res_inf->utc_time & 0xff;  // UTC低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Res_inf->utc_time >> 8) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Res_inf->utc_time >> 16) & 0xff;  // UTC
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Res_inf->utc_time >> 24) & 0xff;  // UTC高
    p_report_buff_uint8++;

    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;
    *p_report_buff_uint8 = 0;  // 备用
    p_report_buff_uint8++;

    *p_report_buff_uint8 = p_Res_inf->uSec_100 & 0xff;  // 100us低
    p_report_buff_uint8++;
    *p_report_buff_uint8 = (p_Res_inf->uSec_100 >> 8) & 0xff;  // 100us高
    p_report_buff_uint8++;

    memcpy(p_report_buff_uint8, p_Core_name, 20);  // Core名称
    p_report_buff_uint8 = p_report_buff_uint8 + 20;

    p_report_buff_uint8 = p_report_buff_uint8 + 10;
    // 结果内容
    memcpy(p_report_buff_uint8, p_content, strlen(p_content));
    p_report_buff_uint8 = p_report_buff_uint8 + MAX_RESULT_LENGTH;
    // 结果参数
    memcpy(p_report_buff_uint8, p_res_param, 42);  // 报告参数

    return TRUE;
}

// 填写结果报告
// result--结果  ，p_content--内容
// p_param--参数信息
void Send_Result_Report_Without_Save_Flash(uint8 result, int8 *p_content, int8 *p_param)
{
    INPUT_RES_PACK_REPORT_INF_STRUCT Pack_Res_inf;
    uint8                            report_buff[128]  = {0};
    int8                             Res_Slot_Name[21] = {0};  // 告警的插件名称

    // 填写插件名称
    sprintf(&Res_Slot_Name[0], "主控L1_C1");
    // 填写参数

    Pack_Res_inf.utc_time = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
	Pack_Res_inf.uSec_100 = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;

    // 填写参数
    Pack_Result_Report(&report_buff[0], result, &Res_Slot_Name[0], &Pack_Res_inf, p_content, p_param);
    send_Equ_report(report_buff[1], &report_buff[0]);  // 直接向工具发送SOE报文
}

// ############################################################################################
//			报告存盘队列
// ############################################################################################
// 弹出中断的SOE信息队列
int8 Pop_Int_soe_inf_queue(uint8 *p_report_dest)
{
    EACH_SOE_INF_STRUCT				*p_int_Soe_inf;
	int8							ret_val;

	if(all_type_int_soe_report_queue.soe_wr_p==all_type_int_soe_report_queue.soe_rd_p){		//报文队列空
		return FALSE;
	}
	ret_val = FALSE;
	p_int_Soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_rd_p];
	all_type_int_soe_report_queue.soe_rd_p++;
	all_type_int_soe_report_queue.soe_rd_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;

	switch(p_int_Soe_inf->Soe_Report_type){
		case	MCTRL_CAN_DO_SOE_REPORT_TYPE:			  // 1 主控发送给DO的Can出口命令
		case	MCTRL_CAN_DI_QD_SOE_REPORT_TYPE:   // 2 主控发送给DI的Can启动命令			
		case	DI_CAN_SOE_REORT_TYPE:             // 3 Can网接收DI的SOE报文			
		case	DI_QD_LOGIC_RET_SOE_REPORT_TYPE:   // 4 DI插件启动逻辑返校		
		case	DI_QD_RELAY_RET_SOE_REPORT_TYPE:   // 5 DI插件启动接点返校			
		case	DO_CAN_LOGIC_RET_SOE_REPORT_TYPE:  // 6 DO插件开出逻辑返校			
		case	DO_CAN_RELAY_RET_SOE_REPORT_TYPE:  // 7 DO插件开出接点返校
		case	OP_CAN_SOE_REORT_TYPE:				//11 Can网接收OP的SOE报文
			ret_val=MCtrl_Can_DIO_Soe_Report_Save_Flash(p_int_Soe_inf,p_report_dest);
			break;
		case	GOSUB_SOE_REPORT_TYPE:             // 9 GooseSub
			ret_val=GooseSub_Cmd_Soe_Report_Save_Flash(p_int_Soe_inf,p_report_dest);
			break;
		case	GOPUB_SOE_REPORT_TYPE:             // 10 GoosePub
			break;	
		default:

			return FALSE;

	}

    return ret_val;
}

// 压入循环的存盘的队列
void Push_Loop_Report_Save_Flash_queue(uint8 *p_report_src)
{
    EACH_REPORT_BUFF_STRUCT            *p_each_Soe_net_socket_dest;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_eth_comm_state_monitor_inf;

    p_each_eth_comm_state_monitor_inf = &all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf;

    if (Loop_Report_Save_Flash_queue.socket_wr_p >= MAX_LOOP_REPORT_SAVE_QUEUE_NUMBER)
    {
        Loop_Report_Save_Flash_queue.socket_wr_p       = 0;
        Loop_Report_Save_Flash_queue.socket_rd_p       = 0;
        p_each_eth_comm_state_monitor_inf->send_err_locate = 64;
        p_each_eth_comm_state_monitor_inf->send_socket_err_number++;
    }

    p_each_Soe_net_socket_dest = &Loop_Report_Save_Flash_queue.each_Report[Loop_Report_Save_Flash_queue.socket_wr_p];

    memcpy((char *)&p_each_Soe_net_socket_dest->report_buff[0], p_report_src, MAX_SAVE_REPORT_LENGTH);

    Loop_Report_Save_Flash_queue.socket_wr_p++;
    if (Loop_Report_Save_Flash_queue.socket_wr_p >= MAX_LOOP_REPORT_SAVE_QUEUE_NUMBER)
    {
        Loop_Report_Save_Flash_queue.socket_wr_p = 0;
    }
}

// 弹出循环的存盘的队列
int8 Pop_Loop_Report_Save_Flash_queue(uint8 *p_report_dest)
{
    EACH_REPORT_BUFF_STRUCT            *p_each_Soe_net_socket_src;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_eth_comm_state_monitor_inf;
    uint8                               rec_socket_rd_p;

    p_each_eth_comm_state_monitor_inf = &all_comm_state_monitor_inf.base.Tools_comm_state_monitor_inf;

    rec_socket_rd_p = Loop_Report_Save_Flash_queue.socket_rd_p;
    if (rec_socket_rd_p >= MAX_LOOP_REPORT_SAVE_QUEUE_NUMBER)
    {
        Loop_Report_Save_Flash_queue.socket_rd_p       = Loop_Report_Save_Flash_queue.socket_wr_p;
        p_each_eth_comm_state_monitor_inf->send_err_locate = 65;
        p_each_eth_comm_state_monitor_inf->send_socket_err_number++;
        return FALSE;
    }
    if (rec_socket_rd_p == Loop_Report_Save_Flash_queue.socket_wr_p)
    {  // 空
        return FALSE;
    }
    p_each_Soe_net_socket_src = &Loop_Report_Save_Flash_queue.each_Report[rec_socket_rd_p];

    memcpy((char *)p_report_dest, (char *)&p_each_Soe_net_socket_src->report_buff[0], MAX_SAVE_REPORT_LENGTH);
    Loop_Report_Save_Flash_queue.socket_rd_p++;
    if (Loop_Report_Save_Flash_queue.socket_rd_p >= MAX_LOOP_REPORT_SAVE_QUEUE_NUMBER)
    {
        Loop_Report_Save_Flash_queue.socket_rd_p = 0;
    }

    return TRUE;
}

// #################################################################################
//			填写SOE原始信息程序区
// #################################################################################
#ifdef	GOOSESUB_FUNC_RUN
void input_GooseSub_cmd_SOE_inf_prog(StruGsCmdRply *tGsCmd)
{
    EACH_SOE_INF_STRUCT					*p_GooseSub_soe_inf;

	p_GooseSub_soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_wr_p];
	all_type_int_soe_report_queue.soe_wr_p++;
	all_type_int_soe_report_queue.soe_wr_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;

	memcpy(&p_GooseSub_soe_inf->soe_inf.Goose_cmd_Rply, tGsCmd, sizeof(StruGsCmdRply));
	p_GooseSub_soe_inf->Soe_Report_type = GOSUB_SOE_REPORT_TYPE;
}

#endif

#ifdef DI_SLOT_FUNC_RUN
//判断DI的SOE报文程序
void judge_DI_Slot_SOE_prog(uint32 sel_soc, uint32 sel_us_100, uint8 SrcCanID, uint8 *p_report_buff)
{
    EACH_SOE_INF_STRUCT				*p_DI_Slot_Soe_inf;
	EACH_DIO_SLOT_SOE_INF_STRUCT	*p_each_DIO_slot_soe_inf;
    EACH_GROUP_STATE_STRUCT			*p_each_Group_DI_state;
    uint32                   loop_i;
    uint32                   state_offset;
    uint32                   state_new;
    uint32                   state_old;

    state_new             = 0;
    state_old             = 0;
    p_each_Group_DI_state = &ST_DIO_RT_data_lib.DI_Slot_Group[SrcCanID - DI_BASE_CAN_ID];
    state_offset          = 2;

    for (loop_i = 0; loop_i < 4; loop_i++)
    {
        state_new = (state_new << 8) | p_report_buff[(3 - loop_i) + state_offset];
        state_old = (state_old << 8) | p_each_Group_DI_state->state[(3 - loop_i)];
    }
    state_new = state_new & 0x07FFFFFF;  // 遥信只有27路
    state_old = state_old & 0x07FFFFFF;
    if (state_new != state_old)
    {  // 状态有变化
		p_DI_Slot_Soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_wr_p];
		all_type_int_soe_report_queue.soe_wr_p++;
		all_type_int_soe_report_queue.soe_wr_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;

        // 填写DI的Can网遥信SOE报文
		p_DI_Slot_Soe_inf->Soe_Report_type	=DI_CAN_SOE_REORT_TYPE;      // 报文类型
		p_each_DIO_slot_soe_inf=&p_DI_Slot_Soe_inf->soe_inf.DIO_soe_save_inf;

		p_each_DIO_slot_soe_inf->utc_time			=sel_soc;					 //UTC时间
		p_each_DIO_slot_soe_inf->uSec_100			=sel_us_100;				//100us数
        p_each_DIO_slot_soe_inf->operate_flag    = 0;
        p_each_DIO_slot_soe_inf->Dest_Can_Addr   = SrcCanID;  // 目的地址
        p_each_DIO_slot_soe_inf->Group_SOE_ID    = 1;
        p_each_DIO_slot_soe_inf->slot_ID         = SrcCanID - DI_BASE_CAN_ID;  // 插件序号
        p_each_DIO_slot_soe_inf->value_new       = state_new;
        p_each_DIO_slot_soe_inf->value_old       = state_old;
		p_each_DIO_slot_soe_inf->dis_type		=	REPORT_DIS_TYPE_HEX;	// 显示按十六进制数显示
    }
}

// 填写启动的SOE报文
void input_DI_qd_Slot_SOE_prog(uint32 Soe_Type,
                               uint32 sel_soc,
                               uint32 sel_100us,
                               uint8  SrcCanID,
                               uint8  qd_state_new,
                               uint8  qd_state_old,
                               uint8  operate_flag)
{
	EACH_SOE_INF_STRUCT				*p_DI_Slot_Soe_inf;
	EACH_DIO_SLOT_SOE_INF_STRUCT	*p_each_DIO_slot_soe_inf;



	p_DI_Slot_Soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_wr_p];
	all_type_int_soe_report_queue.soe_wr_p++;
	all_type_int_soe_report_queue.soe_wr_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;
	
    // 填写SOE报文
	p_DI_Slot_Soe_inf->Soe_Report_type	=Soe_Type;					// 报文类型
	p_each_DIO_slot_soe_inf=&p_DI_Slot_Soe_inf->soe_inf.DIO_soe_save_inf;

	p_each_DIO_slot_soe_inf->utc_time			=sel_soc;									 //UTC时间
	p_each_DIO_slot_soe_inf->uSec_100			=sel_100us;									//100us数
	p_each_DIO_slot_soe_inf->operate_flag    = operate_flag;
    p_each_DIO_slot_soe_inf->Dest_Can_Addr   = SrcCanID;  // 目的地址
    p_each_DIO_slot_soe_inf->Group_SOE_ID    = 0;
    p_each_DIO_slot_soe_inf->slot_ID         = SrcCanID - DI_BASE_CAN_ID;  // 插件序号

    p_each_DIO_slot_soe_inf->value_new       = qd_state_new;
    p_each_DIO_slot_soe_inf->value_old       = qd_state_old;
	p_each_DIO_slot_soe_inf->dis_type		=	REPORT_DIS_TYPE_UNSIGNED_DEC;			//显示数据类型按十进制无符号显示
}
#endif

#ifdef OP_SLOT_FUNC_RUN
//判断DI的SOE报文程序
void judge_OP_Slot_SOE_prog(uint32 sel_soc, uint32 sel_us_100, uint8 SrcCanID, uint8 *p_report_buff)
{
    EACH_SOE_INF_STRUCT				*p_OP_Slot_Soe_inf;
	EACH_DIO_SLOT_SOE_INF_STRUCT	*p_each_DIO_slot_soe_inf;
    EACH_GROUP_STATE_STRUCT			*p_each_Group_OP_state;
    uint32                   loop_i;
    uint32                   state_offset;
    uint32                   state_new;
    uint32                   state_old;

    state_new             = 0;
    state_old             = 0;
    p_each_Group_OP_state = &ST_DIO_RT_data_lib.OP_Slot_Group[SrcCanID - OP_BASE_CAN_ID];
    state_offset          = 2;

    for (loop_i = 0; loop_i < 4; loop_i++)
    {
        state_new = (state_new << 8) | p_report_buff[(3 - loop_i) + state_offset];
        state_old = (state_old << 8) | p_each_Group_OP_state->state[(3 - loop_i)];
    }
    state_new = state_new & 0x07FFFFFF;  // 遥信只有27路
    state_old = state_old & 0x07FFFFFF;
    if (state_new != state_old)
    {  // 状态有变化
		p_OP_Slot_Soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_wr_p];
		all_type_int_soe_report_queue.soe_wr_p++;
		all_type_int_soe_report_queue.soe_wr_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;

        // 填写DI的Can网遥信SOE报文
		p_OP_Slot_Soe_inf->Soe_Report_type	=OP_CAN_SOE_REORT_TYPE;      // 报文类型
		p_each_DIO_slot_soe_inf=&p_OP_Slot_Soe_inf->soe_inf.DIO_soe_save_inf;

		p_each_DIO_slot_soe_inf->utc_time			=sel_soc;					 //UTC时间
		p_each_DIO_slot_soe_inf->uSec_100			=sel_us_100;				//100us数
        p_each_DIO_slot_soe_inf->operate_flag    = 0;
        p_each_DIO_slot_soe_inf->Dest_Can_Addr   = SrcCanID;  // 目的地址
        p_each_DIO_slot_soe_inf->Group_SOE_ID    = 1;
        p_each_DIO_slot_soe_inf->slot_ID         = SrcCanID - OP_BASE_CAN_ID;  // 插件序号
        p_each_DIO_slot_soe_inf->value_new       = state_new;
        p_each_DIO_slot_soe_inf->value_old       = state_old;
		p_each_DIO_slot_soe_inf->dis_type		=	REPORT_DIS_TYPE_HEX;	// 显示按十六进制数显示
    }
}
#endif

#ifdef DO_SLOT_FUNC_RUN
void judge_DO_Slot_SOE_prog(uint32 soe_type, uint32 sel_soc, uint32 sel_us_100, uint8 SrcCanID, uint8 *p_report_buff)
{
    EACH_SOE_INF_STRUCT				*p_DO_Slot_Soe_inf;
	EACH_DIO_SLOT_SOE_INF_STRUCT	*p_each_DIO_slot_soe_inf;
    EACH_GROUP_STATE_STRUCT *p_each_Group_DO_state;
    uint32                   loop_i;
    uint32                   state_new;
    uint32                   state_old;

    if (soe_type == DO_CAN_RELAY_RET_SOE_REPORT_TYPE)
    {  // 继电器返校
        p_each_Group_DO_state = &ST_DIO_RT_data_lib.DO_Slot_Relay_Group[SrcCanID - DO_BASE_CAN_ID];
    }
    else
    {  // 逻辑返校
        p_each_Group_DO_state = &ST_DIO_RT_data_lib.DO_Slot_Logic_Group[SrcCanID - DO_BASE_CAN_ID];
    }


    state_new = 0;
    state_old = 0;
    for (loop_i = 0; loop_i < 2; loop_i++)
    {
        state_new = ((state_new << 8) | p_report_buff[1 - loop_i]);
        state_old = ((state_old << 8) | p_each_Group_DO_state->state[1 - loop_i]);
    }
    state_new = state_new & 0x3FFF;  // 开出只有14路
    state_old = state_old & 0x3FFF;  // 开出只有14路
    if (state_new != state_old)
    {
     // 状态有变化
		p_DO_Slot_Soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_wr_p];
		all_type_int_soe_report_queue.soe_wr_p++;
		all_type_int_soe_report_queue.soe_wr_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;
// 填写DO的Can网遥信SOE报文
		p_DO_Slot_Soe_inf->Soe_Report_type	=soe_type;      // 报文类型
		p_each_DIO_slot_soe_inf=&p_DO_Slot_Soe_inf->soe_inf.DIO_soe_save_inf;
		p_each_DIO_slot_soe_inf->utc_time			=sel_soc;					 //UTC时间
		p_each_DIO_slot_soe_inf->uSec_100			=sel_us_100;				//100us数        
        p_each_DIO_slot_soe_inf->Dest_Can_Addr   = SrcCanID;  // 目的地址
        p_each_DIO_slot_soe_inf->Group_SOE_ID    = 1;
        p_each_DIO_slot_soe_inf->slot_ID         = SrcCanID - DO_BASE_CAN_ID;  // 插件序号
        p_each_DIO_slot_soe_inf->value_new       = state_new;
        p_each_DIO_slot_soe_inf->value_old       = state_old;
		p_each_DIO_slot_soe_inf->dis_type		=	REPORT_DIS_TYPE_HEX;	// 显示按十六进制数显示
    }
}


// 主控插件发送DO开出时填写SOE报文
void Mctrl_Send_Do_soe(uint8 GrpNo, uint8 NoInGrp_new, uint8 NoInGrp_old, uint8 DestCanID, uint8 operate_flag)
{
	EACH_SOE_INF_STRUCT				*p_Mctrl_Soe_inf;
	EACH_DIO_SLOT_SOE_INF_STRUCT	*p_each_DIO_slot_soe_inf;
	uint32                   state_new;
    uint32                   state_old;

	p_Mctrl_Soe_inf=&all_type_int_soe_report_queue.each_soe_inf[all_type_int_soe_report_queue.soe_wr_p];
	all_type_int_soe_report_queue.soe_wr_p++;
	all_type_int_soe_report_queue.soe_wr_p &=MAX_INT_SOE_INF_QUEUE_NUMBER;

// 填写SOE报文
	p_Mctrl_Soe_inf->Soe_Report_type	=MCTRL_CAN_DO_SOE_REPORT_TYPE;      // 报文类型
	p_each_DIO_slot_soe_inf=&p_Mctrl_Soe_inf->soe_inf.DIO_soe_save_inf;

    // 填写DO的Can网出口SOE报文
	p_each_DIO_slot_soe_inf->utc_time			=gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;					 //UTC时间
	p_each_DIO_slot_soe_inf->uSec_100			=gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;				//100us数
    p_each_DIO_slot_soe_inf->operate_flag    = operate_flag;  // 操作类型
    p_each_DIO_slot_soe_inf->Dest_Can_Addr   = DestCanID;     // 目的地址
    p_each_DIO_slot_soe_inf->Group_SOE_ID    = 1;
    p_each_DIO_slot_soe_inf->slot_ID         = DestCanID - DO_BASE_CAN_ID;    // 插件序号


    state_new = NoInGrp_new;
    state_old = NoInGrp_old;
    if (GrpNo != 1)
    {                                                                  // 第2组
        state_new = (state_new << 8);  // GrpNo组号从1开始
        state_old = (state_old << 8);  // GrpNo组号从1开始
    }

    p_each_DIO_slot_soe_inf->value_new = state_new & 0xFFFF;  // GrpNo组号从1开始
    p_each_DIO_slot_soe_inf->value_old = state_old & 0xFFFF;  // GrpNo组号从1开始
	p_each_DIO_slot_soe_inf->dis_type		=	REPORT_DIS_TYPE_HEX;	// 显示按十六进制数显示

}


#endif
