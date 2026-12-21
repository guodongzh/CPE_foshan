/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       net_storm_filter_cfg.c
 *@author     wenjunf
 *@date       2025.12.23
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.12.23  1.0       wenjunf    example
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "../app_common_prog/must_all_include.h"
#include "net_storm_filter_cfg.h"

//网络风暴不投初始化
void app_net_storm_cfg_no_fenbao_func_init(void)
{
    spi_net_storm_filter_cfg_t *p_cfg;
#ifdef GOOSESUB_FUNC_RUN
    tGooseSubCfg *p_GooseSub_cfg;
    uint32        GooseSub_num;
    uint32        loop_i;
    uint32        GooseSub_port_bit;
#endif

    p_cfg = &spi_net_storm_filter_cfg;
    memset(p_cfg, 0, sizeof(*p_cfg));

    /* 报文过滤功能开关：
     * all_filter_en 为 FPGA 侧分类过滤总使能,必须置 1 其它分类位才会生效。
     * 因此 sv_filter_en / mms_filter_en 不要打开(开了对应表为空会把整类报文全丢)。 */
    p_cfg->func_sel_filter.value              = 0;
#ifdef GOOSESUB_FUNC_RUN
    p_cfg->func_sel_filter.bits.all_filter_en   = 1; // 分类过滤总使能(必须)
    p_cfg->func_sel_filter.bits.goose_filter_en = 1;  // 开启GOOSE报文过滤
#endif
    // p_cfg->func_sel_filter.bits.sv_filter_en    = 1; // 本工程无SV订阅,禁开
    // p_cfg->func_sel_filter.bits.mms_filter_en   = 1; // 本工程无MMS接收,禁开
    // p_cfg->func_sel_filter.bits.other_filter_en = 1; // 其他报文过滤(按 other_eth_type 白名单)
    // p_cfg->func_sel_filter.bits.crc_filter_en   = 1; // CRC校验
    // p_cfg->func_sel_filter.bits.mac_check_en    = 1; // MAC地址检查

#ifdef GOOSESUB_FUNC_RUN
    /* ---------------- Goose ---------------- */
    p_cfg->goose_eth_type = 0x88B8;

    GooseSub_num = 0;
    for (loop_i = 0; loop_i < 24; loop_i++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_i];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        p_cfg->goose_table[GooseSub_num].appid = p_GooseSub_cfg->appid;
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {                                                                                     // 为双网
            GooseSub_port_bit = (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1) * 2));  // 1个网口占2个Bit
            GooseSub_port_bit |= (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_B - 1) * 2));
        }
        else
        {  // 为单网
            GooseSub_port_bit = (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1) * 2));
        }
        p_cfg->goose_table[GooseSub_num].eth_port.value = GooseSub_port_bit;
        GooseSub_num++;
    }

    p_cfg->goose_appid_num = GooseSub_num;
#endif


    /* ---------------- MMS ---------------- */
    p_cfg->mms_eth_type = 0x0800;
    p_cfg->mac_addr_num = 8;

    /* ---------------- Other Ethernet ---------------- */
    p_cfg->other_type_num                = 3;
    p_cfg->other_eth_type[0].Ethnet_Type = 0x0800;
    p_cfg->other_eth_type[1].Ethnet_Type = 0x0806;
    p_cfg->other_eth_type[2].Ethnet_Type = ETHTYPE_TOOLS;  // 添加工具报文

    /* ---------------- Flow Control ---------------- */
    p_cfg->flow_ctrl_en.value = 0;
    // p_cfg->flow_ctrl_en.bits.goose_flow_en = 1; // 开启GOOSE报文流控
    // p_cfg->flow_ctrl_en.bits.sv_flow_en    = 1; // 开启SV报文流控
    // p_cfg->flow_ctrl_en.bits.mms_flow_en   = 1; // 开启MMS报文流控
    // p_cfg->flow_ctrl_en.bits.bc_mc_flow_en = 1; // 开启广播/多播报文流控
    // p_cfg->flow_ctrl_en.bits.uc_flow_en    = 1; // 开启UC报文流控

    /* 推荐默认流控参数（文档示例值） */
    p_cfg->goose_flow_period = 50;   // 50ms
    p_cfg->goose_flow_num    = 100;  // 100帧

    p_cfg->sv_flow_period = 20;   // 20ms
    p_cfg->sv_flow_num    = 200;  // 200帧

    p_cfg->mms_flow_period = 100;  // 100ms
    p_cfg->mms_flow_num    = 250;  // 250帧

    p_cfg->bc_mc_flow_period = 200;  // 200ms
    p_cfg->bc_mc_flow_num    = 100;  // 100帧

    p_cfg->uc_flow_period = 100;  // 100ms
    p_cfg->uc_flow_num    = 250;  // 250帧
}

//开普版本
void app_net_storm_cfg_kaipu_init(void)
{
    spi_net_storm_filter_cfg_t *p_cfg;
#ifdef GOOSESUB_FUNC_RUN
    tGooseSubCfg *p_GooseSub_cfg;
    uint32        GooseSub_num;
    uint32        loop_i;
    uint32        GooseSub_port_bit;
#endif

    p_cfg = &spi_net_storm_filter_cfg;
    memset(p_cfg, 0, sizeof(*p_cfg));

    /* 报文过滤功能开关：
     * all_filter_en 为 FPGA 侧分类过滤总使能,必须置 1 其它分类位才会生效。
     * 因此 sv_filter_en / mms_filter_en 不要打开(开了对应表为空会把整类报文全丢)。 */
    p_cfg->func_sel_filter.value              = 0;
    p_cfg->func_sel_filter.bits.all_filter_en   = 1; // 分类过滤总使能(必须)
#ifdef GOOSESUB_FUNC_RUN
    p_cfg->func_sel_filter.bits.goose_filter_en = 1;  // 开启GOOSE报文过滤
#endif
     p_cfg->func_sel_filter.bits.sv_filter_en    = 1; // 本工程无SV订阅,禁开
     p_cfg->func_sel_filter.bits.mms_filter_en   = 1; // 本工程无MMS接收,禁开
     p_cfg->func_sel_filter.bits.other_filter_en = 1; // 其他报文过滤(按 other_eth_type 白名单)
     p_cfg->func_sel_filter.bits.crc_filter_en   = 1; // CRC校验
    // p_cfg->func_sel_filter.bits.mac_check_en    = 1; // MAC地址检查

#ifdef GOOSESUB_FUNC_RUN
    /* ---------------- Goose ---------------- */
    p_cfg->goose_eth_type = 0x88B8;

    GooseSub_num = 0;
    for (loop_i = 0; loop_i < 24; loop_i++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_i];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        p_cfg->goose_table[GooseSub_num].appid = p_GooseSub_cfg->appid;
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {                                                                                     // 为双网
            GooseSub_port_bit = (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1) * 2));  // 1个网口占2个Bit
            GooseSub_port_bit |= (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_B - 1) * 2));
        }
        else
        {  // 为单网
            GooseSub_port_bit = (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1) * 2));
        }
        p_cfg->goose_table[GooseSub_num].eth_port.value = GooseSub_port_bit;
        GooseSub_num++;
    }

    p_cfg->goose_appid_num = GooseSub_num;
#endif

//SV订阅
    p_cfg->sv_eth_type=0x88BA;
    p_cfg->sv_appid_num =0;
    /* ---------------- MMS ---------------- */
    p_cfg->mms_eth_type = 0x8800;				//写了没有用的网络类型
    p_cfg->mac_addr_num = 0;

    /* ---------------- Other Ethernet ---------------- */
    p_cfg->other_type_num                = 0;

    /* ---------------- Flow Control ---------------- */
    p_cfg->flow_ctrl_en.value = 0;
#ifdef GOOSESUB_FUNC_RUN	
    p_cfg->flow_ctrl_en.bits.goose_flow_en = 1; // 开启GOOSE报文流控
#endif	
    // p_cfg->flow_ctrl_en.bits.sv_flow_en    = 1; // 开启SV报文流控
    // p_cfg->flow_ctrl_en.bits.mms_flow_en   = 1; // 开启MMS报文流控
    // p_cfg->flow_ctrl_en.bits.bc_mc_flow_en = 1; // 开启广播/多播报文流控
    // p_cfg->flow_ctrl_en.bits.uc_flow_en    = 1; // 开启UC报文流控

    /* 推荐默认流控参数（文档示例值） */
    p_cfg->goose_flow_period = 50;   // 50ms
    p_cfg->goose_flow_num    = 40;  // 50帧

    p_cfg->sv_flow_period = 20;   // 20ms
    p_cfg->sv_flow_num    = 200;  // 200帧

    p_cfg->mms_flow_period = 100;  // 100ms
    p_cfg->mms_flow_num    = 250;  // 100帧

    p_cfg->bc_mc_flow_period = 200;  // 200ms
    p_cfg->bc_mc_flow_num    = 100;  // 100帧

    p_cfg->uc_flow_period = 100;  // 100ms
    p_cfg->uc_flow_num    = 250;  // 250帧
}


//标准版本
void app_net_storm_cfg_normal_init(void)
{
    spi_net_storm_filter_cfg_t *p_cfg;
#ifdef GOOSESUB_FUNC_RUN
    tGooseSubCfg *p_GooseSub_cfg;
    uint32        GooseSub_num;
    uint32        loop_i;
    uint32        GooseSub_port_bit;
#endif

    p_cfg = &spi_net_storm_filter_cfg;
    memset(p_cfg, 0, sizeof(*p_cfg));

    /* 报文过滤功能开关：
     * all_filter_en 为 FPGA 侧分类过滤总使能,必须置 1 其它分类位才会生效。
     * 因此 sv_filter_en / mms_filter_en 不要打开(开了对应表为空会把整类报文全丢)。 */
    p_cfg->func_sel_filter.value              = 0;
    p_cfg->func_sel_filter.bits.all_filter_en   = 1; // 分类过滤总使能(必须)
#ifdef GOOSESUB_FUNC_RUN
    p_cfg->func_sel_filter.bits.goose_filter_en = 1;  // 开启GOOSE报文过滤
#endif
     p_cfg->func_sel_filter.bits.sv_filter_en    = 1; // 本工程无SV订阅,禁开
     p_cfg->func_sel_filter.bits.mms_filter_en   = 1; // 本工程无MMS接收,禁开
    p_cfg->func_sel_filter.bits.other_filter_en = 1; // 其他报文过滤(按 other_eth_type 白名单)
    p_cfg->func_sel_filter.bits.crc_filter_en   = 1; // CRC校验
    // p_cfg->func_sel_filter.bits.mac_check_en    = 1; // MAC地址检查

#ifdef GOOSESUB_FUNC_RUN
    /* ---------------- Goose ---------------- */
    p_cfg->goose_eth_type = 0x88B8;

    GooseSub_num = 0;
    for (loop_i = 0; loop_i < 24; loop_i++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_i];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        p_cfg->goose_table[GooseSub_num].appid = p_GooseSub_cfg->appid;
        if (GOOSESUB_DOUBLE_NET == p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)
        {                                                                                     // 为双网
            GooseSub_port_bit = (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1) * 2));  // 1个网口占2个Bit
            GooseSub_port_bit |= (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_B - 1) * 2));
        }
        else
        {  // 为单网
            GooseSub_port_bit = (1u << ((p_GooseSub_cfg->Goosesub_net.GcbVport_A - 1) * 2));
        }
        p_cfg->goose_table[GooseSub_num].eth_port.value = GooseSub_port_bit;
        GooseSub_num++;
    }

    p_cfg->goose_appid_num = GooseSub_num;
#endif

//SV订阅
    p_cfg->sv_eth_type=0x88BA;
    p_cfg->sv_appid_num =0;
    /* ---------------- MMS ---------------- */
    p_cfg->mms_eth_type = 0x8800;				//写了没有用的网络类型
    p_cfg->mac_addr_num = 0;

    /* ---------------- Other Ethernet ---------------- */
    p_cfg->other_type_num                = 3;
    p_cfg->other_eth_type[0].Ethnet_Type = 0x0800;
    p_cfg->other_eth_type[1].Ethnet_Type = 0x0806;
    p_cfg->other_eth_type[2].Ethnet_Type = ETHTYPE_TOOLS;  // 添加工具报文

    /* ---------------- Flow Control ---------------- */
    p_cfg->flow_ctrl_en.value = 0;
#ifdef GOOSESUB_FUNC_RUN
    p_cfg->flow_ctrl_en.bits.goose_flow_en = 1; // 开启GOOSE报文流控
#endif
    // p_cfg->flow_ctrl_en.bits.sv_flow_en    = 1; // 开启SV报文流控
    // p_cfg->flow_ctrl_en.bits.mms_flow_en   = 1; // 开启MMS报文流控
    // p_cfg->flow_ctrl_en.bits.bc_mc_flow_en = 1; // 开启广播/多播报文流控
    // p_cfg->flow_ctrl_en.bits.uc_flow_en    = 1; // 开启UC报文流控

    /* 推荐默认流控参数（文档示例值） */
    p_cfg->goose_flow_period = 50;   // 50ms
    p_cfg->goose_flow_num    = 40;  // 50帧

    p_cfg->sv_flow_period = 20;   // 20ms
    p_cfg->sv_flow_num    = 200;  // 200帧

    p_cfg->mms_flow_period = 100;  // 100ms
    p_cfg->mms_flow_num    = 250;  // 100帧

    p_cfg->bc_mc_flow_period = 200;  // 200ms
    p_cfg->bc_mc_flow_num    = 100;  // 100帧

    p_cfg->uc_flow_period = 100;  // 100ms
    p_cfg->uc_flow_num    = 250;  // 250帧
}
// ########################################################################################
//			GooseSub风暴程序区
// #########################################################################################
#ifdef GOOSESUB_FUNC_RUN
// 预防风暴后，长时间未有报文进来
void CheckGooseSub_Net_Storm_100ms_Loop(void)
{
    int32                  loop_net, loop_port;
    GOOSESUB_STORM_STRUCT *p_GooseSub_storm;

    // 预防风暴后，长时间未有报文进来,清风暴标志
    for (loop_net = 0; loop_net < PII_MAX_GOOSE_SUB_NUM; loop_net++)
    {
        for (loop_port = 0; loop_port < 2; loop_port++)
        {
            p_GooseSub_storm = &GooseSub_Storm[loop_net][loop_port];
            if (p_GooseSub_storm->Rec_NetStorm_Number_100ms == 0)
            {  // 100ms没有收到风暴帧，则清风暴标志
                p_GooseSub_storm->Net_Stream_Storm_flag = 0;
				p_GooseSub_storm->Net_CRC_Equ_Storm_flag = 0;
            }
            p_GooseSub_storm->Rec_NetStorm_Number_100ms = 0;
        }
    }
}

// 判断风暴
// 输入	GooseSub_ID--GooseSub的序号
//			EthNo  --网口号 从0开始
int8 Judge_GooseSub_Storm(NET_RAW_PKG_INFO *pInfo, uint32 GooseSub_ID, uint32 EthNo)
{

    tGooseSubCfg          *p_GooseSub_cfg;
    tGOOSESUB_STSQ_STRUCT *p_GooseSub_stsq;
    GOOSESUB_STORM_STRUCT *p_GooseSub_storm;
	uint32				  Storm_start_flag;
#ifdef DO_SLOT_FUNC_RUN
    tGOOSESUB_STSQ_STRUCT *p_GooseSub_stsq_qd;
#endif

    if ((GooseSub_ID >= PII_MAX_GOOSE_SUB_NUM) || (EthNo >= 2))
    {
        return FALSE;
    }
    p_GooseSub_storm = &GooseSub_Storm[GooseSub_ID][EthNo];

    // 风暴发生
    if ((pInfo->NetStorm_State & (FPGA_NET_STORM_CRC_EQU_FLAG | FPGA_NET_STORM_GOOSESUB_STREAM_FLAG)) != 0)  // 有风暴
    {
        // 置风暴监视信息
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_Eth_ID     = (pInfo->Src_Port_ID >> 1) + 1;
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_AB_Port_ID = EthNo + 1;
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_Fpga_state = pInfo->NetStorm_State;
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GooseSub_Net_storm_Number++;  // GooseSub网络风暴次数

        p_GooseSub_storm->Rec_NetStorm_Number_100ms++;
		p_GooseSub_storm->Rec_GooseSub_NetStorm_Cnt++;
        if (p_GooseSub_storm->Rec_GooseSub_NetStorm_Cnt > MAX_NET_STORM_ACK_NUMBER)
        {
			Storm_start_flag=0;
			if((pInfo->NetStorm_State &  FPGA_NET_STORM_GOOSESUB_STREAM_FLAG)!=0)		//流控风暴
			{
				if (p_GooseSub_storm->Net_Stream_Storm_flag != SWITCH_ON)							//网络风暴刚发生
				{  // 流控风暴标志没有置
					Storm_start_flag=SWITCH_ON;
					p_GooseSub_storm->Net_Stream_Storm_flag=SWITCH_ON;
				}
			}
	        if((pInfo->NetStorm_State &  FPGA_NET_STORM_CRC_EQU_FLAG)!=0)		//CRC相等风暴  
			{
				if(p_GooseSub_storm->Net_CRC_Equ_Storm_flag!=SWITCH_ON)
				{
					Storm_start_flag=SWITCH_ON;
					p_GooseSub_storm->Net_CRC_Equ_Storm_flag = SWITCH_ON;
				}			
			}

			if(Storm_start_flag==SWITCH_ON)						//风暴刚开始
			{
                p_GooseSub_stsq = &gooseSub_stsq[GooseSub_ID];  // 风暴刚确认，则将该APPID的所有网口st、sq均清0，风暴后第一帧无条件接收
                p_GooseSub_stsq->stNum_port_new[0] = 0;
                p_GooseSub_stsq->sqNum_port_new[0] = 0;
                p_GooseSub_stsq->stNum_port_new[1] = 0;
                p_GooseSub_stsq->sqNum_port_new[1] = 0;
                p_GooseSub_stsq->StNum             = 0;
                p_GooseSub_stsq->SqNum             = 0;
#ifdef DO_SLOT_FUNC_RUN
                // 清除启动的ST、SQ
                p_GooseSub_stsq_qd                    = &gooseSub_stsq_qd[GooseSub_ID];
                p_GooseSub_stsq_qd->stNum_port_new[0] = 0;
                p_GooseSub_stsq_qd->sqNum_port_new[0] = 0;
                p_GooseSub_stsq_qd->stNum_port_new[1] = 0;
                p_GooseSub_stsq_qd->sqNum_port_new[1] = 0;
                p_GooseSub_stsq_qd->StNum             = 0;
                p_GooseSub_stsq_qd->SqNum             = 0;
#endif
            }
        }
		
        p_GooseSub_storm->Rec_GooseSub_No_NetStorm_Cnt = 0;  //

		if((pInfo->NetStorm_State & FPGA_NET_STORM_CRC_EQU_FLAG)==FPGA_NET_STORM_CRC_EQU_FLAG)
		{
            GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Net_Storm_Alm_inf.alm_flag_new[EthNo]    = SWITCH_ON;  // 置风暴告警标志
            GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Net_Storm_Alm_inf.alm_no_err_time[EthNo] = 0;          // 清无风暴计数
		}

        if ((pInfo->NetStorm_State & FPGA_NET_STORM_GOOSESUB_STREAM_FLAG) == FPGA_NET_STORM_GOOSESUB_STREAM_FLAG)  // 有GooseSub流控风暴，将本网口的St、Sq清0
        {			
			p_GooseSub_stsq                        = &gooseSub_stsq[GooseSub_ID];
			p_GooseSub_stsq->stNum_port_new[EthNo] = 0;
			p_GooseSub_stsq->sqNum_port_new[EthNo] = 0;
#ifdef DO_SLOT_FUNC_RUN
			// 清除启动的ST、SQ
			p_GooseSub_stsq_qd                        = &gooseSub_stsq_qd[GooseSub_ID];
			p_GooseSub_stsq_qd->stNum_port_new[EthNo] = 0;
			p_GooseSub_stsq_qd->sqNum_port_new[EthNo] = 0;
#endif
		
            GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Net_Storm_Alm_inf.alm_flag_new[EthNo]    = SWITCH_ON;  // 置风暴告警标志
            GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Net_Storm_Alm_inf.alm_no_err_time[EthNo] = 0;          // 清无风暴计数
        }
    }
    else
    {  // 风暴没有发生
        if ((p_GooseSub_storm->Net_Stream_Storm_flag == SWITCH_ON)||(p_GooseSub_storm->Net_CRC_Equ_Storm_flag == SWITCH_ON))
        {  // 风暴标志已置
            p_GooseSub_storm->Rec_GooseSub_No_NetStorm_Cnt++;
            if (p_GooseSub_storm->Rec_GooseSub_No_NetStorm_Cnt > MAX_NET_STORM_ACK_NUMBER)
            {
                p_GooseSub_storm->Net_Stream_Storm_flag = 0;  // 则清风暴标志
				p_GooseSub_storm->Net_CRC_Equ_Storm_flag =0;
            }
        }
        p_GooseSub_storm->Rec_GooseSub_NetStorm_Cnt = 0;    // 风暴次数清0
        if ((p_GooseSub_storm->Net_Stream_Storm_flag != SWITCH_ON) &&(p_GooseSub_storm->Net_CRC_Equ_Storm_flag !=SWITCH_ON)) // 没有风暴标志
        {
            GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Net_Storm_Alm_inf.alm_flag_new[EthNo] = 0;   // 清风暴告警标志
            GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_Net_Storm_Alm_inf.alm_no_err_time[EthNo]++;  // 清无风暴计数
        }
    }

    // 当前为流控风暴，且风暴标志已置 则将St、Sq清0 如双网均为风暴 将St总、Sq总清0
    if ((p_GooseSub_storm->Net_Stream_Storm_flag == SWITCH_ON)&&((pInfo->NetStorm_State & FPGA_NET_STORM_GOOSESUB_STREAM_FLAG) == FPGA_NET_STORM_GOOSESUB_STREAM_FLAG))
    {
        p_GooseSub_cfg = &pii_gooseSub[GooseSub_ID];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 双网
            // 2个网均有风暴
            if ((GooseSub_Storm[GooseSub_ID][0].Net_Stream_Storm_flag == SWITCH_ON) && (GooseSub_Storm[GooseSub_ID][1].Net_Stream_Storm_flag == SWITCH_ON))
            {
                p_GooseSub_stsq                    = &gooseSub_stsq[GooseSub_ID];
                p_GooseSub_stsq->stNum_port_new[0] = 0;
                p_GooseSub_stsq->sqNum_port_new[0] = 0;
                p_GooseSub_stsq->stNum_port_new[1] = 0;
                p_GooseSub_stsq->sqNum_port_new[1] = 0;
                p_GooseSub_stsq->StNum             = 0;
                p_GooseSub_stsq->SqNum             = 0;
#ifdef DO_SLOT_FUNC_RUN
                // 清启动
                p_GooseSub_stsq_qd                    = &gooseSub_stsq_qd[GooseSub_ID];
                p_GooseSub_stsq_qd->stNum_port_new[0] = 0;
                p_GooseSub_stsq_qd->sqNum_port_new[0] = 0;
                p_GooseSub_stsq_qd->stNum_port_new[1] = 0;
                p_GooseSub_stsq_qd->sqNum_port_new[1] = 0;
                p_GooseSub_stsq_qd->StNum             = 0;
                p_GooseSub_stsq_qd->SqNum             = 0;
#endif
            }
            // A网风暴 B网正常
            else if ((GooseSub_Storm[GooseSub_ID][0].Net_Stream_Storm_flag == SWITCH_ON) && (GooseSub_Storm[GooseSub_ID][1].Net_Stream_Storm_flag != SWITCH_ON))
            {
                p_GooseSub_stsq                    = &gooseSub_stsq[GooseSub_ID];
                p_GooseSub_stsq->stNum_port_new[0] = p_GooseSub_stsq->stNum_port_new[1];
                p_GooseSub_stsq->sqNum_port_new[0] = p_GooseSub_stsq->sqNum_port_new[1];
                p_GooseSub_stsq->StNum             = p_GooseSub_stsq->stNum_port_new[1];
                p_GooseSub_stsq->SqNum             = p_GooseSub_stsq->sqNum_port_new[1];
// 清启动
#ifdef DO_SLOT_FUNC_RUN
                p_GooseSub_stsq_qd                    = &gooseSub_stsq_qd[GooseSub_ID];
                p_GooseSub_stsq_qd->stNum_port_new[0] = p_GooseSub_stsq_qd->stNum_port_new[1];
                p_GooseSub_stsq_qd->sqNum_port_new[0] = p_GooseSub_stsq_qd->sqNum_port_new[1];
                p_GooseSub_stsq_qd->StNum             = p_GooseSub_stsq_qd->stNum_port_new[1];
                p_GooseSub_stsq_qd->SqNum             = p_GooseSub_stsq_qd->sqNum_port_new[1];
#endif
            }
            // A网正常 B网风暴
            else if ((GooseSub_Storm[GooseSub_ID][0].Net_Stream_Storm_flag != SWITCH_ON) && (GooseSub_Storm[GooseSub_ID][1].Net_Stream_Storm_flag == SWITCH_ON))
            {
                p_GooseSub_stsq                    = &gooseSub_stsq[GooseSub_ID];
                p_GooseSub_stsq->stNum_port_new[1] = p_GooseSub_stsq->stNum_port_new[0];
                p_GooseSub_stsq->sqNum_port_new[1] = p_GooseSub_stsq->sqNum_port_new[0];
                p_GooseSub_stsq->StNum             = p_GooseSub_stsq->stNum_port_new[0];
                p_GooseSub_stsq->SqNum             = p_GooseSub_stsq->sqNum_port_new[0];
// 清启动
#ifdef DO_SLOT_FUNC_RUN
                p_GooseSub_stsq_qd                    = &gooseSub_stsq_qd[GooseSub_ID];
                p_GooseSub_stsq_qd->stNum_port_new[1] = p_GooseSub_stsq_qd->stNum_port_new[0];
                p_GooseSub_stsq_qd->sqNum_port_new[1] = p_GooseSub_stsq_qd->sqNum_port_new[0];
                p_GooseSub_stsq_qd->StNum             = p_GooseSub_stsq_qd->stNum_port_new[0];
                p_GooseSub_stsq_qd->SqNum             = p_GooseSub_stsq_qd->sqNum_port_new[0];
#endif
            }
        }
        else
        {  // 单网
            p_GooseSub_stsq                        = &gooseSub_stsq[GooseSub_ID];
            p_GooseSub_stsq->stNum_port_new[EthNo] = 0;
            p_GooseSub_stsq->sqNum_port_new[EthNo] = 0;
            p_GooseSub_stsq->StNum                 = 0;
            p_GooseSub_stsq->SqNum                 = 0;
// 清启动
#ifdef DO_SLOT_FUNC_RUN
            p_GooseSub_stsq_qd                        = &gooseSub_stsq_qd[GooseSub_ID];
            p_GooseSub_stsq_qd->stNum_port_new[EthNo] = 0;
            p_GooseSub_stsq_qd->sqNum_port_new[EthNo] = 0;
            p_GooseSub_stsq_qd->StNum                 = 0;
            p_GooseSub_stsq_qd->SqNum                 = 0;
#endif
        }
    }
//该网口为CRC相等的风暴，当前帧不是风暴帧，则接收
	if((p_GooseSub_storm->Net_CRC_Equ_Storm_flag==SWITCH_ON)&&((pInfo->NetStorm_State & (FPGA_NET_STORM_CRC_EQU_FLAG | FPGA_NET_STORM_GOOSESUB_STREAM_FLAG))== 0))
	{
		return FALSE;
	}

    if (p_GooseSub_storm->Net_Stream_Storm_flag == SWITCH_ON)  // 以前为流控风暴，则丢弃
    {
        return TRUE;
    }
	if(p_GooseSub_storm->Net_CRC_Equ_Storm_flag == SWITCH_ON)	//以前为CRC相等风暴，则丢弃
	{
		return TRUE;
	}

    return FALSE;
}

int8 Judge_GooseSub_Storm_qd(NET_RAW_PKG_INFO *pInfo, uint32 GooseSub_ID, uint32 EthNo)
{
    GOOSESUB_STORM_STRUCT *p_GooseSub_storm;

    if ((GooseSub_ID >= PII_MAX_GOOSE_SUB_NUM) || (EthNo >= 2))
    {
        return FALSE;
    }
    p_GooseSub_storm = &GooseSub_Storm[GooseSub_ID][EthNo];

//该网口为CRC相等的风暴，当前帧不是风暴帧，则接收
	if((p_GooseSub_storm->Net_CRC_Equ_Storm_flag==SWITCH_ON)&&((pInfo->NetStorm_State & (FPGA_NET_STORM_CRC_EQU_FLAG | FPGA_NET_STORM_GOOSESUB_STREAM_FLAG))== 0))
	{
		return FALSE;
	}

    if (p_GooseSub_storm->Net_Stream_Storm_flag == SWITCH_ON)  // 有流控风暴标志
    {
        return TRUE;
    }

	if(p_GooseSub_storm->Net_CRC_Equ_Storm_flag == SWITCH_ON)	//以前为CRC相等风暴，则丢弃
	{
		return TRUE;
	}


    return FALSE;
}

#endif
