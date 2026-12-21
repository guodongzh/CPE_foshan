#include <stdio.h>
#include <string.h>
#include "../app_common_prog/must_all_include.h"

#ifdef GOOSEPUB_FUNC_RUN

tGoosePubCfg pii_goosePub[PII_MAX_GOOSE_PUB_NUM];
tGoosePubCfg_change_param pii_goosePub_change_param[PII_MAX_GOOSE_PUB_NUM];
tGooseFrame  pii_goosePub_Data[PII_MAX_GOOSE_PUB_NUM];

#ifdef	DI_SLOT_FUNC_RUN
GOOSEPUB_DATA_CFG_STRUCT GoosePub_DI_Slot_Cfg[MAX_DICPU_NUM][MAX_DI_NUM_IN_BOARD];		// DI遥信插件
#endif

#ifdef	OP_SLOT_FUNC_RUN
GOOSEPUB_DATA_CFG_STRUCT GoosePub_OP_Slot_Cfg[MAX_OPCPU_NUM][MAX_OP_NUM_IN_BOARD];		// OP操作插件
GOOSEPUB_DATA_CFG_STRUCT GoosePub_ST_Logic_Slot_Cfg[MAX_ST_LOGIC_GROUP_NUMBER][MAX_ST_LOGIC_RESULT_NUMBER];		// 智能终端每个操作插件的逻辑
GOOSEPUB_DATA_CFG_STRUCT GoosePub_ST_Logic_Total_Slot_Cfg[MAX_ST_LOGIC_RESULT_NUMBER];		// 智能终端合成逻辑
#endif

#ifdef	DO_SLOT_FUNC_RUN
GOOSEPUB_DATA_CFG_STRUCT GoosePub_DO_Slot_Relay_Ret_Cfg[MAX_DOCPU_NUM][MAX_DO_NUM_IN_BOARD][MAX_DO_SLOT_RET_INF_NUMBER];  // DO插件继电器接点返校
#endif
#ifdef	AI_SLOT_FUNC_RUN
GOOSEPUB_DATA_CFG_STRUCT GoosePub_AI_Slot_Cfg[MAX_AICPU_NUM][MAX_AI_NUM_IN_BOARD];                                        // AI直流输入插件
#endif
GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Gen_Logic_State_Cfg[MAX_EQU_LOGIC_NUMBER];      //装置普通逻辑点

GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Gen_Alm_Cfg[MAX_ALARM_ITEM_NUMBER];                                                 // 主控CPU一般告警
GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Run_Ana_inf_Cfg[MAX_EQU_RUN_INF_NUMBER];  // 主控CPU的电压、温度运行信息
GOOSEPUB_DATA_CFG_STRUCT GoosePub_Equ_Ver_crc_cfg[MAX_EQU_VER_CRC_NUMBER];      // 主控CPU版本和CCD的CRC

GOOSEPUB_DATA_CFG_STRUCT GoosePub_Optiacl_Power_Inf_cfg[MAX_ETH_NETPORT_NUMBER][MAX_OPTICAL_POWER_ITEM];  // 光功率信息

GOOSEPUB_DATA_CFG_STRUCT GoosePub_Rec_GooseSub_Alm_cfg[PII_MAX_GOOSE_SUB_NUM][GOOSESUB_ALM_COUNT];  // GooseSub告警信息信息
#ifdef	FT3_SUB_FUNC_RUN
GOOSEPUB_DATA_CFG_STRUCT GoosePub_Rec_FT3Sub_Alm_cfg[MAX_FT3_PORT_NUMBER][FT3SUB_ALM_COUNT];  // FT3Sub告警信息信息
#endif

GOOSEPUB_DATA_CFG_STRUCT GoosePub_Relay_mms_Virtual_DO_Slot_Cfg[MAX_VIRTUAL_DOCPU_NUMBER][MAX_VIRTUAL_DO_NUM_IN_BORAD];
// ######################################################################
//				GoosePub实时发送程序区
// ######################################################################

// 根据配置发送GOOSE
// GoosePub_ID--GoosePub序号
// pGooseCfg--GoosePub的配置
int pii_sendGoose(tGoosePubCfg *pGoosePub_Cfg,tGoosePubCfg_change_param *p_GoosePub_change_param, uint32 GoosePub_ID)
{
    tGooseFrame                        *senddata;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
    ENET_SEND_PORT_DEF_STRUCT           enet_send_port_def;

    p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[GoosePub_ID];

    if (SWITCH_ON != pGoosePub_Cfg->cfgFlag)
    {
        p_GoosePub_comm_state_monitor_inf->send_err_locate = 20;
        p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
        return FALSE;
    }

    asn1_writeIntn(p_GoosePub_change_param->stNum, pGoosePub_Cfg->apdu.pStNum, FALSE);  // 填写St
    asn1_writeIntn(p_GoosePub_change_param->sqNum, pGoosePub_Cfg->apdu.pSqNum, FALSE);  // 填写sq
    asn1_writeBooln(p_GoosePub_change_param->test, pGoosePub_Cfg->apdu.pTest, FALSE);   // 填写检修

    senddata = pGoosePub_Cfg->data;

    memset(&enet_send_port_def, 0, sizeof(enet_send_port_def));
#ifdef	CPU_PLATFORM_TI829
    enet_send_port_def.enet_send_Port_type = OUTSIDE_KILO_METH_TYPE;  //千兆
    enet_send_port_def.nEthMask[1]         = pGoosePub_Cfg->nEthMask;
    enet_send_port_def.nEthMask[1]         = 0x05;  // 发送网口号，按Bit定义
#else
    enet_send_port_def.enet_send_Port_type = OUTSIDE_HECTO_METH_TYPE ;  // 发送百兆以太网类型，内网0x41，外网0x02
    enet_send_port_def.nEthMask[0]         = pGoosePub_Cfg->nEthMask;
    statistics_eth_send_number(&enet_send_port_def);
#endif

    if (sendto_raw_socket(0,                            // 发送优先级
                          ETH_SEND_GOOSEPUB_SOCKET_ID,  // Socket序号，填写到队列
                          (uint8 *)senddata->apdu,
                          (int32)senddata->eth_length,  // 报文长度
                          0,                            // 发送标志
                          enet_send_port_def,           // 发送的端口
                          (uint8 *)&pGoosePub_Cfg->apdu.dest_mac,
                          htons_86(pGoosePub_Cfg->apdu.EtherType),  // 报文类型
                          htonl_86(pGoosePub_Cfg->apdu.tpid_tci)) == TRUE)
    {
        p_GoosePub_comm_state_monitor_inf->send_socket_ok_number++;
        return TRUE;
    }
    else
    {
        p_GoosePub_comm_state_monitor_inf->send_err_locate = 21;
        p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
    }

    return FALSE;
}

// Goose 发送
int8 GoosePub_Send_int_prog(void)
{
    uint32                               loop_goosePub;
    tGoosePubCfg                       *pGoosePub;
	tGoosePubCfg_change_param			*p_GoosePub_change_param;
    static uint32                       StGoosePubCnt[PII_MAX_GOOSE_PUB_NUM] = {0, 0, 0, 0, 0, 0, 0, 0};
    uint32                              Sys_hard_int_cntTmp;
    static uint32                       InitFlag = 0;
    UTC_TIME                            InitRtcUtcTime;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_eth_comm_state_monitor_inf;
    uint32                              us_100;

	if(task_time.start_time <15)				// GoosePub上电小于 15秒不发送
	{
		input_GoosePub_Common_err_prog(2);
		return FALSE;
	}

    if(all_ccd_GoosePub_inf.GoosePub_Init_Over_Flag != SWITCH_ON)  // Goose上电小于 70秒不发送
    {
        input_GoosePub_Common_err_prog(2);
        if((task_time.start_time > 35)||(tools_monitor_run_inf.rec_Can_all_DIO_slot==SWITCH_ON))
        {  // 在发送前100ms进行填第一帧报文初始值,所有插件均受收齐，GooseSub收齐，且启动大于10秒(考虑启动时清所有继电器的状态，影响GoosePub
            us_100 = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;  // 100us为单位
            RTSocCntUtc_2_GooseUtc_100us(gps_sync_inf.Irigb_Clk_Time_Edge.nUTC, us_100, &InitRtcUtcTime);
            if (InitFlag == 0)  // 更新报文时间戳，状态和值不更新
            {
                GoosePub_Dt_Init(0.0f, &InitRtcUtcTime, 0);  // 第一次填写直流Goose
            }
            else if (InitFlag == 1)
            {
                GoosePub_Equ_Alm_Init(0, &InitRtcUtcTime, 0);  // 第一次填写告警信息
				GoosePub_Equ_Logic_state_Init(0, &InitRtcUtcTime, 0);  // 第一次填写告警信息
            }
           
            else if (InitFlag == 2)
            {
                GoosePub_DO_Init(0, &InitRtcUtcTime, 0);
            }
            else if (InitFlag == 3)
            {
                GoosePub_Equ_ver_CRC_Init(&InitRtcUtcTime, 0);  // 填写运行装置版本信息和CCD的CRC
            }

            else if (InitFlag == 4)
            {
                GoosePub_Rec_GooseSub_Alm_Init(0, &InitRtcUtcTime, 0);  // 接收GooseSub告警状态
            }
			 else if (InitFlag == 5)
            {
                GoosePub_Di_Init(0, &InitRtcUtcTime, 0);  // 填写遥信信息
            }

            else if (InitFlag == 6)
            {
#ifdef	OP_SLOT_FUNC_RUN
				GoosePub_OP_Init(0, &InitRtcUtcTime, 0);		// 填写操作插件信息
                GoosePub_ST_Logic_Init(0, &InitRtcUtcTime, 0);  // 每一组逻辑初始化
				GoosePub_ST_Logic_Total_Init(0, &InitRtcUtcTime, 0);  // 合成逻辑初始化
#endif
            }

			else if(InitFlag == 7)
			{
#ifdef	KAIPU_TEST_MODE
				GoosePub_Time_Manage_Init(0, &InitRtcUtcTime, 0);  // 填写遥信信息
#endif
			}
            else
            {
                all_ccd_GoosePub_inf.GoosePub_Init_Over_Flag = SWITCH_ON;  // Goose发送初始化完毕标志
            }
			InitFlag++;
        	all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common.send_socket_err_number = 0;
        	all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common.send_err_locate        = 0;           
        }
		 return FALSE;
    } 

    for (loop_goosePub = 0; loop_goosePub < all_ccd_GoosePub_inf.all_GoosePub_number; loop_goosePub++)  // Goose发布的数据集个数
    {
        pGoosePub                     = &pii_goosePub[loop_goosePub];  // Goose发布配置
		p_GoosePub_change_param		  =&pii_goosePub_change_param[loop_goosePub];
        p_each_eth_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[loop_goosePub];

        if (GooseSub_testunsame.Equ_TestEna == SWITCH_ON)
        {                         // 装置检修开入是否 为 1
            p_GoosePub_change_param->test = 1;  // 置检修状态
        }
        else
        {
            p_GoosePub_change_param->test = 0;  // 清检修状态
        }
        if ((p_GoosePub_change_param->datachg) || (p_GoosePub_change_param->firstRun == SWITCH_ON))  // Goose变位发送 或首次发送
        {

            p_GoosePub_change_param->datachg = 0;                      // 清Goose发送改变标志
            us_100             = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;  // 100us为单位
            RTSocCntUtc_2_GooseUtc_100us(gps_sync_inf.Irigb_Clk_Time_Edge.nUTC, us_100, &InitRtcUtcTime);

            InitRtcUtcTime.qflags = get_time_quitity();  // 时间品质位

            if ((gps_sync_inf.Irigb_Clk_Time_Edge.nLeapSecond & 0x04) == 0x04)  // 闰秒
            {
                InitRtcUtcTime.qflags |= 0x80;
            }

            asn1_writeUtcTimen(&InitRtcUtcTime, pGoosePub->apdu.pIncTime, FALSE);  // 填写Goose时间戳

            // transmit goose change message
            if (p_GoosePub_change_param->firstRun == SWITCH_ON)  // 发送GoosePub首帧
            {
                p_GoosePub_change_param->firstRun = 0;
                p_GoosePub_change_param->stNum    = 1;
                p_GoosePub_change_param->sqNum    = 1;
            }
            else  // 变位帧
            {
                p_GoosePub_change_param->stNum++;
                if (0 == p_GoosePub_change_param->stNum)  // st反转
                {
                    p_GoosePub_change_param->stNum = 1;
                    p_GoosePub_change_param->sqNum = 1;
                }
                else
                    p_GoosePub_change_param->sqNum = 0;  // 变位后 sqNum =0
            }
            StGoosePubCnt[loop_goosePub]    = task_time.GoosePub_hard_int_cnt;                              // 置当前的时间戳
            p_GoosePub_change_param->retrans_curve_offset = 0;                                                      // 重新2,2,4,8开始
            p_GoosePub_change_param->retrans_timeout      = pGoosePub->timecurve[p_GoosePub_change_param->retrans_curve_offset];  // 取发送间隔
            pii_sendGoose(pGoosePub, p_GoosePub_change_param,loop_goosePub);                                                  // 发送Goose报文
            p_each_eth_comm_state_monitor_inf->send_state_change_number++;
        }
        else  // 没有变位则定时发送
        {
            if (task_time.GoosePub_hard_int_cnt < StGoosePubCnt[loop_goosePub])  // 翻转时
            {
                Sys_hard_int_cntTmp = (0xffffffff - StGoosePubCnt[loop_goosePub]) + task_time.GoosePub_hard_int_cnt;
            }
            else
            {
                Sys_hard_int_cntTmp = task_time.GoosePub_hard_int_cnt - StGoosePubCnt[loop_goosePub];
            }
            if (((Sys_hard_int_cntTmp * HARD_INT_PERIOD_US) / 1000) >= p_GoosePub_change_param->retrans_timeout)			//retrans_timeout--单位为ms 四舍五入
            {
                p_GoosePub_change_param->sqNum++;
                if (p_GoosePub_change_param->sqNum == 0)
                {  // Sq翻转
                    p_GoosePub_change_param->sqNum++;
                }
                if (p_GoosePub_change_param->retrans_curve_offset + 1 < MAX_CURVE_OFFSET)
                {
                    p_GoosePub_change_param->retrans_curve_offset++;
                }
                else if (p_GoosePub_change_param->retrans_curve_offset >= MAX_CURVE_OFFSET)  // 已发送到 5秒间隔
                {
                    p_GoosePub_change_param->retrans_curve_offset = MAX_CURVE_OFFSET - 1;
                }
                StGoosePubCnt[loop_goosePub] = task_time.GoosePub_hard_int_cnt;
                p_GoosePub_change_param->retrans_timeout   = pGoosePub->timecurve[p_GoosePub_change_param->retrans_curve_offset];
                if (p_GoosePub_change_param->retrans_timeout >= pGoosePub->maxTime)
                {
                    p_GoosePub_change_param->retrans_timeout = pGoosePub->maxTime;
                }
                pii_sendGoose(pGoosePub,p_GoosePub_change_param,loop_goosePub);  // 发送心跳报文               
            }
        }
    }

    return TRUE;
}

// ############################################################################################
//				各类数据更新GoosePub报文
// ###########################################################################################
// 填写GoosePub公用部分出错信息
void input_GoosePub_Common_err_prog(uint32 err_ID)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_eth_net_comm_state_monitor_inf;

    p_eth_net_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common;
    p_eth_net_comm_state_monitor_inf->send_socket_err_number++;
    p_eth_net_comm_state_monitor_inf->send_err_locate = err_ID;
}

void input_GoosePub_Common_change_prog(void)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_eth_net_comm_state_monitor_inf;

    p_eth_net_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common;
    p_eth_net_comm_state_monitor_inf->send_state_change_number++;
}

// ###############################################################################
//		GoosePub公用填GoosePub报文程序区
// ###############################################################################
// 填写 GoosePub的逻辑状态共用程序，不带时间戳的GoosePub
// value_uint8=SWITCH_ON 为1  ,其它为0
// FirstBrdRun =SWITCH_ON --为第一次填写
int8 GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(GOOSEPUB_DATA_CFG_STRUCT *pGsPubData, uint8 value_uint8, uint8 FirstBrdRun)
{
    uint16                   k;
    TSINGLEGSPUBDATA_STRUCT *pSingleGsPubData;
    uint16                   TempMapNum;
    uint8                    DiValue;

    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(11);
        return FALSE;
    }
    for (k = 0; k < TempMapNum; k++)
    {
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(12);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(13);
            return FALSE;
        }

        // pii_goosePub[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON; // 只有val置TRUE
        switch (pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:  // 逻辑点
            if (value_uint8 == SWITCH_ON)
            {  // On
                DiValue = 2;
            }
            else
            {  // Off
                DiValue = 1;
            }
            if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                if (asn1_writeBooln(DiValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
                {
                    pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                }                

            }
            break;

        default:
            input_GoosePub_Common_err_prog(14);
            return FALSE;
            break;
        }
    }
    input_GoosePub_Common_change_prog();

    return TRUE;
}

// 填写 GoosePub的浮点数
// 源函数：void Sf61850FloatData_From(uint8 CpuNo, uint8 CfgNo, float32 f32Val)
int8 GoosePub_FloatData_Common_From_prog(GOOSEPUB_DATA_CFG_STRUCT *pGsPubData, float32 value_float32)
{
    uint16                              k;
    TSINGLEGSPUBDATA_STRUCT            *pSingleGsPubData;
    uint32                              u32TempValue;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
    uint16                              TempMapNum;

    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(15);
        return FALSE;
    }
    for (k = 0; k < TempMapNum; k++)
    {
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(16);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(17);
            return FALSE;
        }
        p_GoosePub_comm_state_monitor_inf =
            &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];  // GoosePub序号

        // pii_goosePub[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON; // 只有val置TRUE
        switch (pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType)
        {
        case TP_FLOAT32_TYPE_E_DATA_TYPE:  // 32位浮点数
            // IEC61850为大端
            if (asn1_writeFloatn(value_float32, pSingleGsPubData->p) == TRUE)
            {
                pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
            }
            else
            {
                p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                p_GoosePub_comm_state_monitor_inf->send_err_locate = 22;
            }
            break;

        case TP_INT32_TYPE_E_DATA_TYPE:  // 32位有符号数
            u32TempValue = (int32)value_float32;
            if (asn1_write_signed_Intn(u32TempValue, pSingleGsPubData->p) == TRUE)
            {
                pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
            }
            else
            {
                p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                p_GoosePub_comm_state_monitor_inf->send_err_locate = 23;
                return FALSE;
            }
            break;
        case TP_UINT32_TYPE_E_DATA_TYPE:  // 32位无符号数
            u32TempValue = (uint32)value_float32;
            if (asn1_write_unsigned_Intn(u32TempValue, pSingleGsPubData->p) == TRUE)
            {
                pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
            }
            else
            {
                p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                p_GoosePub_comm_state_monitor_inf->send_err_locate = 24;
                return FALSE;
            }
            break;
        default:
            input_GoosePub_Common_err_prog(18);
            return FALSE;
            break;
        }
    }
    input_GoosePub_Common_change_prog();

    return TRUE;
}

#ifdef DI_SLOT_FUNC_RUN
// #################################################################################
// 收到开入报文后调用，填写Goose发布报文的遥信点(单点)
// 源函数：void Sf61850JfzDiData_From(uint8 *SrcPt,uint8 SrcID)
// 遥信变化时的SOC、100us，CPU序号、通道序号
// 该插件第一次运行标志
int8 GoosePub_DI_Slot_SingleDiData_From(uint32 sel_soc, uint32 sel_100us, uint32 cpu_ID, uint32 road_ID, uint32 FirstBrdRun)
{
    uint8                               k;
    uint8                               TempMapNum;
    uint8                               TempCfgNo;
    uint8                               DiValue;
    uint8                               DiValueChg = 0;
    UTC_TIME                            TempUtcTime;
    GOOSEPUB_DATA_CFG_STRUCT           *pGsPubData;
    TSINGLEGSPUBDATA_STRUCT            *pSingleGsPubData;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
    EACH_DIO_LIB_STRUCT                *p_DI_single_state;        // 单位置
    EACH_DIO_LIB_STRUCT                *p_DI_double_close_state;  // 双位置合位
    EACH_DIO_LIB_STRUCT                *p_DI_double_open_state;   // 双位置分位

/* 
	if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/

    pGsPubData = &GoosePub_DI_Slot_Cfg[cpu_ID][road_ID];
    if (pGsPubData == NULL)
    {
        input_GoosePub_Common_err_prog(30);
        return FALSE;
    }

    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {  // 该点没有GoosePub
        return TRUE;
    }
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(32);
        return FALSE;
    }

    DiValueChg = 0;
    // 检查是否有变位
    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        if (DiValueChg == SWITCH_ON)
        {
            break;
        }
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(33);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(34);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(35);
            return FALSE;
        }
        TempCfgNo = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
        switch (TempCfgNo)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
            p_DI_single_state = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];
            if (p_DI_single_state->val == SWITCH_ON)
            {  // On
                DiValue = 2;
            }
            else
            {  // Off
                DiValue = 1;
            }
            if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                DiValueChg = SWITCH_ON;
            }
            break;
        case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:
            if (pSingleGsPubData->GoosePub_ccd_sAddr.D_member_ID == DOUBLE_YX_OPEN_D_MEMBER)
            {  // 双遥信分位
                p_DI_double_open_state  = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];
                p_DI_double_close_state = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID + 1];
            }
            else if (pSingleGsPubData->GoosePub_ccd_sAddr.D_member_ID == DOUBLE_YX_CLOSE_D_MEMBER)
            {  // 双遥信合位
                p_DI_double_close_state = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];
                p_DI_double_open_state  = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID - 1];
            }
            else
            {
                input_GoosePub_Common_err_prog(36);
                return FALSE;
            }
            DiValue = 0;
            if (p_DI_double_close_state->val == SWITCH_ON)
            {  // 合位
                DiValue = 0x02;
            }
            if (p_DI_double_open_state->val == SWITCH_ON)
            {  // 分位
                DiValue |= 0x01;
            }
            DiValue = (DiValue << 6) & 0xc0;
            if ((DiValue != pSingleGsPubData->p->value.data[1]) || (FirstBrdRun == SWITCH_ON))
            {  // 与GoosePub的点值不一样
                DiValueChg = SWITCH_ON;
            }
            break;
        default:
            break;
        }
        if (DiValueChg == SWITCH_ON)
        {
            break;
        }
    }
    if (DiValueChg != SWITCH_ON)
    {  // 没有变位
        return TRUE;
    }
    // 有变位标志，则填写GoosePub报文
    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(37);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(38);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(39);
            return FALSE;
        }
        p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];

        TempCfgNo         = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
        p_DI_single_state = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];
        switch (TempCfgNo)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
            if (p_DI_single_state->val == SWITCH_ON)
            {  // On
                DiValue = 2;
            }
            else
            {  // Off
                DiValue = 1;
            }
            if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                if (asn1_writeBooln(DiValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
                {
                    pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                }
                else
                {  // 写GoosePub报文出错
                    p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                    p_GoosePub_comm_state_monitor_inf->send_err_locate = 25;
                    return FALSE;
                }
            }
            break;
        case TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE:
            if (pSingleGsPubData->GoosePub_ccd_sAddr.D_member_ID == DOUBLE_YX_OPEN_D_MEMBER)
            {  // 双遥信分位
                p_DI_double_open_state  = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];
                p_DI_double_close_state = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID + 1];
            }
            else if (pSingleGsPubData->GoosePub_ccd_sAddr.D_member_ID == DOUBLE_YX_CLOSE_D_MEMBER)
            {  // 双遥信合位
                p_DI_double_close_state = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID];
                p_DI_double_open_state  = &ST_DIO_RT_data_lib.Di_Slot_Data_state[cpu_ID][road_ID - 1];
            }
            else
            {
                input_GoosePub_Common_err_prog(40);
                return FALSE;
            }
            DiValue = 0;
            if (p_DI_double_close_state->val == SWITCH_ON)
            {  // 合位
                DiValue = 0x02;
            }
            if (p_DI_double_open_state->val == SWITCH_ON)
            {  // 分位
                DiValue |= 0x01;
            }
            DiValue = (DiValue << 6) & 0xc0;
            if ((DiValue != pSingleGsPubData->p->value.data[1]) || (FirstBrdRun == SWITCH_ON))
            {  // 与GoosePub的点值不一样
                if (asn1_writeIntn(DiValue, pSingleGsPubData->p, TRUE) == TRUE)
                {
                    pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                }
                else
                {
                    p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                    p_GoosePub_comm_state_monitor_inf->send_err_locate = 26;
                    return FALSE;
                }
            }
            break;
        case TP_TIMESTAMP_E_DATA_TYPE:
            RTSocCntUtc_2_GooseUtc_100us(sel_soc, sel_100us, &TempUtcTime);
            if (asn1_writeUtcTimen(&TempUtcTime, pSingleGsPubData->p, TRUE) == TRUE)
            {
                pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
            }
            else
            {
                p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                p_GoosePub_comm_state_monitor_inf->send_err_locate = 27;
                return FALSE;
            }
            break;

        default:
            input_GoosePub_Common_err_prog(41);
            DiValue = 0;
            return FALSE;
        }
    }
    input_GoosePub_Common_change_prog();
    return TRUE;
}
#endif

#ifdef	OP_SLOT_FUNC_RUN
// #################################################################################
// 收到操作插件报文后调用，填写Goose发布报文的遥信点(单点)
// 源函数：void Sf61850JfzDiData_From(uint8 *SrcPt,uint8 SrcID)
// 遥信变化时的SOC、100us，CPU序号、通道序号
// 该插件第一次运行标志
int8 GoosePub_OP_Slot_SingleDiData_From(uint32 sel_soc, uint32 sel_100us, uint32 cpu_ID, uint32 road_ID, uint32 FirstBrdRun)
{
    uint8                               k;
    uint8                               TempMapNum;
    uint8                               TempCfgNo;
    uint8                               OPValue;
    uint8                               OPValueChg = 0;
    UTC_TIME                            TempUtcTime;
    GOOSEPUB_DATA_CFG_STRUCT           *pGsPubData;
    TSINGLEGSPUBDATA_STRUCT            *pSingleGsPubData;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
    EACH_DIO_LIB_STRUCT                *p_OP_single_state;        // 单位置
/*
    if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/

    pGsPubData = &GoosePub_OP_Slot_Cfg[cpu_ID][road_ID];
    if (pGsPubData == NULL)
    {
        input_GoosePub_Common_err_prog(50);
        return FALSE;
    }

    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {  // 该点没有GoosePub
        return TRUE;
    }
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(51);
        return FALSE;
    }

    OPValueChg = 0;
    // 检查是否有变位
    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        if (OPValueChg == SWITCH_ON)
        {
            break;
        }
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(52);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(53);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(54);
            return FALSE;
        }
        TempCfgNo = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
        switch (TempCfgNo)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
            p_OP_single_state = &ST_DIO_RT_data_lib.OP_Slot_Data_state[cpu_ID][road_ID];
            if (p_OP_single_state->val == SWITCH_ON)
            {  // On
                OPValue = 2;
            }
            else
            {  // Off
                OPValue = 1;
            }
            if (((OPValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                OPValueChg = SWITCH_ON;
            }
            break;
       
        default:
            break;
        }
        if (OPValueChg == SWITCH_ON)
        {
            break;
        }
    }
    if (OPValueChg != SWITCH_ON)
    {  // 没有变位
        return TRUE;
    }
    // 有变位标志，则填写GoosePub报文
    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(55);
            return FALSE;
        }
        if (pSingleGsPubData->cfg_flag != SWITCH_ON)
        {
            input_GoosePub_Common_err_prog(56);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(57);
            return FALSE;
        }
        p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];

        TempCfgNo         = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型
        p_OP_single_state = &ST_DIO_RT_data_lib.OP_Slot_Data_state[cpu_ID][road_ID];
        switch (TempCfgNo)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
            if (p_OP_single_state->val == SWITCH_ON)
            {  // On
                OPValue = 2;
            }
            else
            {  // Off
                OPValue = 1;
            }
            if (((OPValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                if (asn1_writeBooln(OPValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
                {
                    pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                }
                else
                {  // 写GoosePub报文出错
                    p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                    p_GoosePub_comm_state_monitor_inf->send_err_locate = 25;
                    return FALSE;
                }
            }
            break;
       
        case TP_TIMESTAMP_E_DATA_TYPE:
            RTSocCntUtc_2_GooseUtc_100us(sel_soc, sel_100us, &TempUtcTime);
            if (asn1_writeUtcTimen(&TempUtcTime, pSingleGsPubData->p, TRUE) == TRUE)
            {
                pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
            }
            else
            {
                p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                p_GoosePub_comm_state_monitor_inf->send_err_locate = 27;
                return FALSE;
            }
            break;

        default:
            input_GoosePub_Common_err_prog(58);
            OPValue = 0;
            return FALSE;
        }
    }
    input_GoosePub_Common_change_prog();
    return TRUE;
}


#endif


#ifdef DO_SLOT_FUNC_RUN
// CpuNo--CPU序号，CfgNo--点序号 ,Item_ID-序号，new_value_st--当前状态，sel_soc，sel_100us--变位时间
// 开出继电器返校、逻辑点的GoosePub、GooseSub点
// 源函数 void Sf61850InterDiData_From (uint8 CpuNo,uint8 CfgNo, uint8 DiValue, UTC_TIME* RtUtcTime)
int8 GoosePub_DO_Ret_From(UTC_TIME utc_time, uint32 cpu_ID, uint32 road_ID, uint32 Item_ID, uint8 new_value_st, uint32 FirstBrdRun)
{
    uint8                               k;
    uint8                               TempMapNum;
    uint8                               TempDataType;
    uint8                               DiValue;
    uint8                               DiValueChg = 0;
    UTC_TIME                            TempUtcTime;
    GOOSEPUB_DATA_CFG_STRUCT           *pGsPubData;
    TSINGLEGSPUBDATA_STRUCT            *pSingleGsPubData;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
/*
    if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/

    if (Item_ID >= MAX_DO_SLOT_RET_INF_NUMBER)
    {
        return FALSE;
    }
    pGsPubData = &GoosePub_DO_Slot_Relay_Ret_Cfg[cpu_ID][road_ID][Item_ID];

    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {  // 该点没有GoosePub
        return FALSE;
    }

    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(60);
        return FALSE;
    }
    DiValueChg = 0;
    // 检查是否有变位
    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        if (DiValueChg == SWITCH_ON)
        {
            break;
        }
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(61);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(62);
            return FALSE;
        }
        if (pSingleGsPubData)
        {
            if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
            {
                input_GoosePub_Common_err_prog(63);
                return FALSE;
            }
            TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型

            switch (TempDataType)
            {
            case TP_DO_OUTPUT_E_DATA_TYPE:  // 开出动作
                if (new_value_st == SWITCH_ON)
                {  // On
                    DiValue = 2;
                }
                else
                {  // Off
                    DiValue = 1;
                }
                if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
                {
                    DiValueChg = SWITCH_ON;
                }
                break;
            default:
                break;
            }
        }
    }

    if (DiValueChg != SWITCH_ON)
    {  // 数据没有变化
        return TRUE;
    }

    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(64);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(65);
            return FALSE;
        }

        p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];

        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型

        switch (TempDataType)
        {
        case TP_DO_OUTPUT_E_DATA_TYPE:  // 开出动作
            if (new_value_st == SWITCH_ON)
            {  // On
                DiValue = 2;
            }
            else
            {  // Off
                DiValue = 1;
            }
            if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                DiValueChg                                          = 1;
                if (asn1_writeBooln(DiValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
                {
                    pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                }
                else
                {  // 写GoosePub报文出错
                    p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                    p_GoosePub_comm_state_monitor_inf->send_err_locate = 31;
                    return FALSE;
                }
            }
            break;

        case TP_TIMESTAMP_E_DATA_TYPE:
            RTSocCntUtc_2_GooseUtc_100us(utc_time.utc_secs, utc_time.uSec_100, &TempUtcTime);
            if (asn1_writeUtcTimen(&TempUtcTime, pSingleGsPubData->p, TRUE) == TRUE)
            {
                pii_goosePub_change_param[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
            }
            else
            {
                p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                p_GoosePub_comm_state_monitor_inf->send_err_locate = 32;
                return FALSE;
            }
            break;

        default:
            input_GoosePub_Common_err_prog(66);
            return FALSE;
        }
    }
    input_GoosePub_Common_change_prog();

    return TRUE;
}
#endif

#ifdef RELAY_MMS_FUNC_RUN
// CpuNo--CPU序号，CfgNo--点序号 ,new_value_st--当前状态
// 控保开出给GoosePub
int8 GoosePub_Relay_MMS_Virtual_DO_SLot_From(uint32 cpu_ID, uint32 road_ID, uint8 new_value_st, uint32 FirstBrdRun)
{
    uint8                               k;
    uint8                               TempMapNum;
    uint8                               TempDataType;
    uint8                               DiValue;
    GOOSEPUB_DATA_CFG_STRUCT           *pGsPubData;
    TSINGLEGSPUBDATA_STRUCT            *pSingleGsPubData;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_GoosePub_comm_state_monitor_inf;
/*
    if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/

    pGsPubData = &GoosePub_Relay_mms_Virtual_DO_Slot_Cfg[cpu_ID][road_ID];

    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {  // 该点没有GoosePub
        return FALSE;
    }

    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(71);
        return FALSE;
    }

    for (k = 0; k < TempMapNum; k++)
    {  // 该遥信有TempMapNum个GoosePub
        pSingleGsPubData = &(pGsPubData->SingleGsPubData[k]);
        if (pSingleGsPubData == NULL)
        {
            input_GoosePub_Common_err_prog(72);
            return FALSE;
        }
        if (pSingleGsPubData->PubGcbIndex >= PII_MAX_GOOSE_PUB_NUM)
        {
            input_GoosePub_Common_err_prog(73);
            return FALSE;
        }

        p_GoosePub_comm_state_monitor_inf = &all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[pSingleGsPubData->PubGcbIndex];

        TempDataType = pSingleGsPubData->GoosePub_ccd_sAddr.E_GoDataType;  // 数据类型

        switch (TempDataType)
        {
        case TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE:
            if (new_value_st == SWITCH_ON)
            {  // On
                DiValue = 2;
            }
            else
            {  // Off
                DiValue = 1;
            }
            if (((DiValue - 1) != asn1_readBoolRtn(pSingleGsPubData->p)) || (FirstBrdRun == SWITCH_ON))
            {
                pii_goosePub[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                if (asn1_writeBooln(DiValue - 1, pSingleGsPubData->p, TRUE) == TRUE)
                {
                    pii_goosePub[pSingleGsPubData->PubGcbIndex].datachg = SWITCH_ON;
                }
                else
                {  // 写GoosePub报文出错
                    p_GoosePub_comm_state_monitor_inf->send_socket_err_number++;
                    p_GoosePub_comm_state_monitor_inf->send_err_locate = 33;
                    return FALSE;
                }
            }
            break;

        default:
            input_GoosePub_Common_err_prog(74);
            return FALSE;
        }
    }
    input_GoosePub_Common_change_prog();

    return TRUE;
}
#endif

#ifdef GOOSESUB_FUNC_RUN
// GooseSub断链告警
int8 input_GooseSub_Alm_GoosePub_int_100ms(uint8 FirstBrdRun)
{
    GOOSESUB_ALM_STATE_STRUCT *p_GooseSub_Alm_state;
    tGooseSubCfg              *p_GooseSub_cfg;
    GOOSEPUB_DATA_CFG_STRUCT  *pGsPubData;
    uint32                     loop_GooseSub;
    uint32                     loop_alm;
    uint32                     TempMapNum;

    for (loop_GooseSub = 0; loop_GooseSub < PII_MAX_GOOSE_SUB_NUM; loop_GooseSub++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_GooseSub];
        if (SWITCH_ON != p_GooseSub_cfg->cfgFlag)
        {
            continue;
        }
        for (loop_alm = 0; loop_alm < GOOSESUB_ALM_COUNT; loop_alm++)
        {
            p_GooseSub_Alm_state = &GooseSub_All_Alm_inf[loop_GooseSub].GooseSub_Alm_state;
            if (p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[loop_alm] == SWITCH_ON)
            {  // 判断GooseSub的告警状态是否改变
                p_GooseSub_Alm_state->GooseSub_Alm_Change_Flag[loop_alm] = 0;
                pGsPubData                                               = &GoosePub_Rec_GooseSub_Alm_cfg[loop_GooseSub][loop_alm];
                TempMapNum                                               = pGsPubData->GsPubMapNum;
                if (TempMapNum == 0)
                {
                    continue;
                }
                if (TempMapNum > MAX_GS_PUB_MAP_NUM)
                {
                    input_GoosePub_Common_err_prog(81);
                    continue;
                }
                GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, p_GooseSub_Alm_state->GooseSub_Alm_Flag[loop_alm], FirstBrdRun);
            }
        }
    }
    return TRUE;
}
#endif

#ifdef	FT3_SUB_FUNC_RUN
// 填写FT3Sub的GoosePub告警
int8 input_FT3Sub_Alm_GoosePub_int_100ms(uint8 FirstBrdRun)
{
    FT3SUB_ALM_STATE_STRUCT	   *p_All_FT3Sub_Alm_state;
    FT3SUB_SAMP_FRAME_CFG_STRUCT                *p_FT3Sub_samp_Frame_cfg;
    GOOSEPUB_DATA_CFG_STRUCT  *pGsPubData;
    uint32                     loop_FT3Sub;
    uint32                     loop_alm;
    uint32                     TempMapNum;

    for (loop_FT3Sub = 0; loop_FT3Sub < MAX_FT3_PORT_NUMBER; loop_FT3Sub++)
    {
        p_FT3Sub_samp_Frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_FT3Sub];
        if (SWITCH_ON != p_FT3Sub_samp_Frame_cfg->cfgFlag)
        {
            continue;
        }
        for (loop_alm = 0; loop_alm < FT3SUB_ALM_COUNT; loop_alm++)
        {
            p_All_FT3Sub_Alm_state = &All_FT3Sub_Alm_state[loop_FT3Sub];
            if (p_All_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[loop_alm] == SWITCH_ON)
            {  // 判断FT3Sub的告警状态是否改变
                p_All_FT3Sub_Alm_state->FT3Sub_Alm_Change_Flag[loop_alm] = 0;
                pGsPubData                                               = &GoosePub_Rec_FT3Sub_Alm_cfg[loop_FT3Sub][loop_alm];
                TempMapNum                                               = pGsPubData->GsPubMapNum;
                if (TempMapNum == 0)
                {
                    continue;
                }
                if (TempMapNum > MAX_GS_PUB_MAP_NUM)
                {
                    input_GoosePub_Common_err_prog(91);
					continue;
                }
                GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, p_All_FT3Sub_Alm_state->FT3Sub_Alm_Flag[loop_alm], FirstBrdRun);
            }
        }
    }
    return TRUE;
}
#endif

// 填写光功率的GoosePub信息
int8 input_Eth_Optical_Power_GoosePub_int_100ms(uint8 FirstBrdRun)
{
    EACH_OPTICAL_POWER_INF_STUCT *p_Optical_Power_Inf;
    GOOSEPUB_DATA_CFG_STRUCT     *pGsPubData;
    uint32                        loop_Port;
    uint32                        TempMapNum;
    uint8                         alm_val;

    for (loop_Port = 0; loop_Port < MAX_ETH_NETPORT_NUMBER; loop_Port++)
    {
		if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_Port].SFP_run_cfg!=SWITCH_ON){		//该光模块没有投运
			continue;
		}
        p_Optical_Power_Inf = &Equ_Run_Inf_DB_Lib.optical_power_inf[0][loop_Port];
        if (p_Optical_Power_Inf->Send_OpticPowerChg == SWITCH_ON)
        {  // 发送光功率改变
            p_Optical_Power_Inf->Send_OpticPowerChg = 0;
            pGsPubData                              = &GoosePub_Optiacl_Power_Inf_cfg[loop_Port][SEND_OPTICAL_POWER_VAL_ID];
            TempMapNum                              = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(100);
                continue;
            }
            GoosePub_FloatData_Common_From_prog(pGsPubData, p_Optical_Power_Inf->send_optical_power_val);
        }

        if (p_Optical_Power_Inf->Rec_OpticPowerChg == SWITCH_ON)
        {  // 接收光功率改变
            p_Optical_Power_Inf->Rec_OpticPowerChg = 0;
            pGsPubData                             = &GoosePub_Optiacl_Power_Inf_cfg[loop_Port][REC_OPTICAL_POWER_VAL_ID];
            TempMapNum                             = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(101);
                continue;
            }
            GoosePub_FloatData_Common_From_prog(pGsPubData, p_Optical_Power_Inf->rec_optical_power_val);
        }

        if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_change_flag == SWITCH_ON)
        {  // 发送光功率越上限告警状态
            p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_change_flag = 0;
            pGsPubData = &GoosePub_Optiacl_Power_Inf_cfg[loop_Port][SEND_OPTICAL_POWER_HIGH_ALM];
            TempMapNum = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(102);
                continue;
            }
            if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_SEND_HI].Optical_power_alm_flag == SWITCH_ON)
            {
                alm_val = 1;
            }
            else
            {
                alm_val = 0;
            }
            GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, alm_val, FirstBrdRun);
        }
        if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_change_flag == SWITCH_ON)
        {  // 发送光功率越下限告警状态
            p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_change_flag = 0;
            pGsPubData = &GoosePub_Optiacl_Power_Inf_cfg[loop_Port][SEND_OPTICAL_POWER_LOW_ALM];
            TempMapNum = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(103);
                continue;
            }
            if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_SEND_LO].Optical_power_alm_flag == SWITCH_ON)
            {
                alm_val = 1;
            }
            else
            {
                alm_val = 0;
            }
            GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, alm_val, FirstBrdRun);
        }

        if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_change_flag == SWITCH_ON)
        {  // 接收光功率越上限告警状态
            p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_change_flag = 0;
            pGsPubData = &GoosePub_Optiacl_Power_Inf_cfg[loop_Port][REC_OPTICAL_POWER_HIGH_ALM];
            TempMapNum = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(104);
                continue;
            }
            if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_REC_HI].Optical_power_alm_flag == SWITCH_ON)
            {
                alm_val = 1;
            }
            else
            {
                alm_val = 0;
            }
            GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, alm_val, FirstBrdRun);
        }
        if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_change_flag == SWITCH_ON)
        {  // 接收光功率越下限告警状态
            p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_change_flag = 0;
            pGsPubData = &GoosePub_Optiacl_Power_Inf_cfg[loop_Port][REC_OPTICAL_POWER_LOW_ALM];
            TempMapNum = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(105);
                continue;
            }
            if (p_Optical_Power_Inf->Optical_power_alm[OPTICAL_ALM_REC_LO].Optical_power_alm_flag == SWITCH_ON)
            {
                alm_val = 1;
            }
            else
            {
                alm_val = 0;
            }
            GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, alm_val, FirstBrdRun);
        }
    }
    return TRUE;
}

#ifdef AI_SLOT_FUNC_RUN
// 填写AI插件的GoosePub报文
int8 input_AI_Slot_GoosePub_int_100ms(void)
{
    uint32                    loop_slot;
    uint32                    loop_road;
    EACH_ANA_LIB_STRUCT      *p_each_ana_Lib;
    uint32                    TempMapNum;
    GOOSEPUB_DATA_CFG_STRUCT *pGsPubData;
    float32                   AI_value_float;
/*
    if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/

    for (loop_slot = 0; loop_slot < MAX_AICPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该直流插件没有投运
            continue;
        }
        if (ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[loop_slot].AI_Slot_Datachg_flag != SWITCH_ON)
        {  // 该直流插件没有变化
            continue;
        }
        ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[loop_slot].AI_Slot_Datachg_flag = 0;
        if (ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[loop_slot].AI_Slot_Rec_Road_Number > MAX_AI_NUM_IN_BOARD)
        {
            continue;
        }
        for (loop_road = 0; loop_road < ST_DIO_RT_data_lib.AI_Slot_Rec_Inf[loop_slot].AI_Slot_Rec_Road_Number; loop_road++)
        {
            p_each_ana_Lib = &ST_DIO_RT_data_lib.AI_Slot_Data_Value[loop_slot][loop_road];
            if (p_each_ana_Lib->Exec_vlv_flag != SWITCH_ON)
            {  // 该模拟量有变化
                continue;
            }
            p_each_ana_Lib->Exec_vlv_flag = 0;

            pGsPubData = &GoosePub_AI_Slot_Cfg[loop_slot][loop_road];
            TempMapNum = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(110);
                continue;
            }

            AI_value_float = ST_DIO_RT_data_lib.AI_Slot_Data_Value[loop_slot][loop_road].val_float;

            GoosePub_FloatData_Common_From_prog(pGsPubData, AI_value_float);
        }
    }
    return TRUE;
}
#endif

// 填写运行信息的GoosePub
int8 input_Equ_inf_Run_GoosePub_int_100ms(void)
{
    EACH_EQU_RUN_INF_STRUCT  *p_each_equ_run_inf;
    GOOSEPUB_DATA_CFG_STRUCT *pGsPubData;
    uint8                     TempMapNum;
    uint32                    loop_i;

    for (loop_i = 0; loop_i < MAX_EQU_RUN_INF_NUMBER; loop_i++)
    {
        p_each_equ_run_inf = &Equ_Run_Inf_DB_Lib.Equ_run_inf[loop_i];
        if (p_each_equ_run_inf->value_change_flag == SWITCH_ON)
        {  // 值有跳变
            p_each_equ_run_inf->value_change_flag = 0;
            pGsPubData                            = &GoosePub_Equ_Run_Ana_inf_Cfg[loop_i];
            TempMapNum                            = pGsPubData->GsPubMapNum;
            if (TempMapNum == 0)
            {
                continue;
            }
            if (TempMapNum > MAX_GS_PUB_MAP_NUM)
            {
                input_GoosePub_Common_err_prog(120);
                continue;
            }

            GoosePub_FloatData_Common_From_prog(pGsPubData, p_each_equ_run_inf->value);
        }
    }

    return TRUE;
}

// #############################################################################################
// 填装置逻辑状态, CfgNo逻辑状态有改变时调用
int8 GoosePub_Equ_Logic_state_From(uint32 CfgNo, uint32 FirstRun)
{
    GOOSEPUB_DATA_CFG_STRUCT *pGsPubData;
    uint32                    TempMapNum;
/*
    if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/


    pGsPubData = &GoosePub_Equ_Gen_Logic_State_Cfg[CfgNo];
    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {
        return TRUE;
    }
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(131);
        return FALSE;
    }
    GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, all_Equ_Logic_inf.Equ_Logic_state[CfgNo], FirstRun);

    return TRUE;
}


// 填装置告警状态, CfgNo告警状态有改变时调用
// 源函数：void Sf61850AlmTest_Form(uint8 CpuNo,uint8 CfgNo, uint8 u8Val)
int8 GoosePub_Equ_Alm_From(uint32 CfgNo, uint32 FirstRun)
{
    GOOSEPUB_DATA_CFG_STRUCT *pGsPubData;
    uint32                    TempMapNum;

/*
    if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME / 2)
    {
        return FALSE;
    }
*/

    pGsPubData = &GoosePub_Equ_Gen_Alm_Cfg[CfgNo];
    TempMapNum = pGsPubData->GsPubMapNum;
    if (TempMapNum == 0)
    {
        return TRUE;
    }
    if (TempMapNum > MAX_GS_PUB_MAP_NUM)
    {
        input_GoosePub_Common_err_prog(131);
        return FALSE;
    }
    GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, DevAlmState[CfgNo], FirstRun);

    return TRUE;
}

#endif


//判断DIO插件已全部接收完毕
void judge_ALL_DIO_Rec_finish_1s(void)
{
uint32	loop_slot;
uint32	all_rec_flag;

	all_rec_flag = SWITCH_ON;

//判DI插件
	for(loop_slot=0;loop_slot<MAX_DICPU_NUM;loop_slot++)
	{
		if(Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag!=SWITCH_ON){
			continue;
		}
		if(all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_slot].rec_can_flag!=SWITCH_ON){
			all_rec_flag=0;
			return;
		}
	}

//判OP插件
	for(loop_slot=0;loop_slot<MAX_OPCPU_NUM;loop_slot++)
	{
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[loop_slot].cfg_flag!=SWITCH_ON){
			continue;
		}
		if(all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[loop_slot].rec_can_flag!=SWITCH_ON){
			all_rec_flag=0;
			return;
		}
	}
//判DO插件
	for(loop_slot=0;loop_slot<MAX_DOCPU_NUM;loop_slot++)
	{
		if(Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag!=SWITCH_ON){
			continue;
		}
		if(all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_slot].rec_can_flag!=SWITCH_ON){
			all_rec_flag=0;
			return;
		}
	}
//判AI插件
	for(loop_slot=0;loop_slot<MAX_AICPU_NUM;loop_slot++)
	{
		if(Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[loop_slot].cfg_flag!=SWITCH_ON){
			continue;
		}
		if(all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[loop_slot].rec_can_flag!=SWITCH_ON){
			all_rec_flag=0;
			return;
		}
	}

	if(all_rec_flag==SWITCH_ON){				//所有插件接收完毕
		tools_monitor_run_inf.rec_Can_all_DIO_slot=SWITCH_ON;					//已接收到所有DIO插件Can报文
	}
}
