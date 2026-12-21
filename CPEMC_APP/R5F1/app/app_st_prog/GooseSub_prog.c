#include <stdio.h>
#include <string.h>
#include "../app_common_prog/must_all_include.h"

GOOSESUB_TESTUNSAME_STRUCT                GooseSub_testunsame;  // 检修不一致

#ifdef GOOSESUB_FUNC_RUN

ALL_RT_GOOSESUB_DATA_LIB_STRUCT           all_rt_GooseSub_data_lib;  // 实时数据区
ALL_RT_GOOSESUB_DATA_LIB_PARAM_BAK_STRUCT all_rt_GooseSub_data_lib_param_bak;
GOOSESUB_RECORD_INF_STRUCT GooseSub_record_inf;
ALL_GOOSESUB_STACK_STRUCT  all_GooseSub_stack;

GOOSESUB_DOUBLE_NET_STRUCT        goosesub_double_net;
tGooseSubCfg                      pii_gooseSub[PII_MAX_GOOSE_SUB_NUM];
tGOOSESUB_STSQ_STRUCT             gooseSub_stsq[PII_MAX_GOOSE_SUB_NUM];
GOOSESUB_ALL_ALM_INF_STRUCT       GooseSub_All_Alm_inf[PII_MAX_GOOSE_SUB_NUM];
GOOSESUB_DATASET_HIS_VALUE_STRUCT GooseSub_DataSet_His_Value[PII_MAX_GOOSE_SUB_NUM];
GOOSESUB_STORM_STRUCT             GooseSub_Storm[PII_MAX_GOOSE_SUB_NUM][2];

int8  pii_EthDecode_GooseSub(NET_RAW_PKG_INFO *pInfo);
void GooseSub_check_not_same_clear_DO_state_prog(uint16 GooseSub_ID);

void  pii_GooseSub_Com_Restore_Update(int GooseSub_ID, int Port_ID_2, tGooseSubCfg *p_cfg);
void  push_GooseSub_report(StruGsCmdRply *p_GsCmdRply, CCD_SARRD_STRUCT *p_ccd_sAddr, uint8 value);
void  pop_GooseSub_report(void);
int8  handle_GooseSub_DO_Bool(uint8                        tempbool,
                              tGooseDataSub               *pGooseDataSub,
                              GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                              StruRcvAsn1Val              *pRcvAsn1Val,
                              NET_RAW_PKG_INFO            *pInfo);
int8  handle_GooseSub_Virtual_DI_Boolean(uint8                        tempbool,
                                         tGooseDataSub               *pGooseDataSub,
                                         GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                                         StruRcvAsn1Val              *pRcvAsn1Val,
                                         NET_RAW_PKG_INFO            *pInfo);
int8  handle_GooseSub_Virtual_DI_DbPos(uint8                        tempbool,
                                       tGooseDataSub               *pGooseDataSub,
                                       GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                                       StruRcvAsn1Val              *pRcvAsn1Val,
                                       NET_RAW_PKG_INFO            *pInfo);
//chengenmin 2026-02-28
int8  handle_GooseSub_Virtual_AI_Float(float32                     tempfloat,
                                       tGooseDataSub               *pGooseDataSub,
                                       GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                                       StruRcvAsn1Val              *pRcvAsn1Val,
                                       NET_RAW_PKG_INFO            *pInfo);

// ##########################################################################################
//			GooseSub接收处理
// ##########################################################################################
// GooseSub解码主程序
bool pii_EthDecode_Go_main(NET_RAW_PKG_INFO *pInfo)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_common;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    uint16                              app_length;
    uint32                              alm_bit_map;
    uint8                               ret_val;
    uint16                              nEtherType;
#ifdef DO_SLOT_FUNC_RUN
    uint8 qidong_ret_val;
#endif

    p_each_comm_state_monitor_inf_common = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_common;

    if (watchdog_monitor.watchdog_start_flag == SWITCH_ON)
    {  // 等待看门狗重启时，
        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 201;
        return FALSE;
    }

    if (pInfo->Src_Port_ID > 2 * MAX_ETH_NETPORT_NUMBER)  // 以太网端口号出错
    {
        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 202;
        return FALSE;
    }
    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[(pInfo->Src_Port_ID >> 1)];

    //alm_bit_map = (1 << EQU_ALARM_ST_FILE_CCD_ERROR) | (1 << EQU_ALARM_ST_FILE_CFG_ERROR) | (1 << EQU_ALARM_ST_SETTING_ERR_ALM);
    //chengenmin 2025-11-07
    alm_bit_map = (1 << EQU_ALARM_ST_FILE_CCD_ERROR) | (1 << EQU_ALARM_ST_FILE_CFG_ERROR);

    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & alm_bit_map) != 0)
    {
        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;  // chengenmin 2025-09-28
        p_each_comm_state_monitor_inf_common->rec_err_locate = 3;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 3;
        return FALSE;
    }

    if ((tools_monitor_run_inf.base.Equ_alarm_state_flag & (1 << EQU_ALARM_CCD_NOT_SAME_ERROR)) != 0)
    {  // CCD的CRC文件与计算不一致

        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 4;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 4;
        return FALSE;
    }

#if ((defined DI_SLOT_FUNC_RUN) && (defined KAIPU_TEST_MODE))		//在开普测试下DI插件没有收到，不处理GooseSub
    if ((task_time.start_time <= 11) &&
        (ST_DIO_RT_data_lib.Received_check_Di_slot_Flag != SWITCH_ON))  // 检修的开入收到后，才允许收GooseSub
    {
        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 5;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 5;
        return FALSE;
    }
#endif

#ifdef	DO_SLOT_FUNC_RUN		
//DO的注册需要发送完，才能解析GooseSub
	if(DIO_task_time.DO_send_Register_flag!=SWITCH_ON)
	{
		p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 6;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 6;
	}
#endif

    nEtherType = pii_read16(((const uint8 *)(pInfo->pRawPkg) - 2));
    if (nEtherType == ETHTYPE_GOOSE)
    {
        app_length = pii_read16((const uint8 *)(pInfo->pRawPkg + 2));
        if (app_length <= pInfo->nLength)  // pInfo->nLength不对，比整个报文长度还大!
        {
            ret_val = pii_EthDecode_GooseSub(pInfo);  // GooseSub解析正确
#ifdef DO_SLOT_FUNC_RUN

            qidong_ret_val = pii_EthDecode_GooseSub_qidong(pInfo);  // GooseSub启动解析正确
            if ((ret_val == TRUE) && (qidong_ret_val == TRUE))
            {
                p_each_comm_state_monitor_inf_port->rec_socket_ok_number++;
            }
#else
            if (ret_val == TRUE)
            {
                p_each_comm_state_monitor_inf_port->rec_socket_ok_number++;
            }
#endif
        }
        else
        {
            p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_common->rec_err_locate = 7;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 7;
            return FALSE;
        }
    }
    else
    {
        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 8;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 8;
        return FALSE;
    }

    return TRUE;
}

// 判断dataset的实际个数是否正确
// ptGooseData_1--实际的GOOSE指针
// GooseSub_datasetSum--GooseSub中tag=8A后的数据集个数
// check_eth_length--GooseSub报文当前长度，检查的长度，返回最后的长度 check_eth_length
// eth_real_lengh--以太网实际长度
// p_GooseSubCfg--GOOSE的配置指针
//stNum_no_change_flag-St没有变化标志
int8 ST_judge_goose_datanum(const tAsn1Datan *ptGooseData,
                            uint32            Tag8A_datasetSum,
                            uint16           *p_check_eth_length,
                            uint16            eth_real_lengh,
                            tGooseSubCfg     *p_GooseSubCfg,
                            uint16            GooseSub_ID,
							uint32			  stNum_no_change_flag)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    const tAsn1Datan                   *pGooseData_tmp;
    tGooseDataSub                      *pGooseDataSub;
    const tAsn1Datan                   *pAsn1Data;
    const uint8                        *p;
    uint32                              nLoopCount, iniNum;
    uint32                              nLoop;
    uint16                              eth_length_tmp;
    uint32                              GooseSub_GcbChildCount;
    GOOSESUB_DATASET_HIS_VALUE_STRUCT  *p_GooseSub_Dataset_his_value;
//    uint32                              tag_valid_flag;
    uint32                              loop_seat;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[GooseSub_ID];
    pGooseData_tmp                = (const tAsn1Datan *)ptGooseData;
    eth_length_tmp                = *p_check_eth_length;  // GooseSub当前长度
    eth_length_tmp                = eth_length_tmp + 14;  // 源MAC(6)+目的MAC(6)+报文类型(2)=14Byte

    nLoopCount = p_GooseSubCfg->GcbChildCount + 2;  // 多出2个数据集

    pAsn1Data                                        = (const tAsn1Datan *)pGooseData_tmp;
    p                                                = (const uint8 *)pAsn1Data;
    GooseSub_GcbChildCount                           = 0;
    iniNum                                           = 0;
    pGooseDataSub                                    = &p_GooseSubCfg->SubData[iniNum];
    p_GooseSub_Dataset_his_value                     = &GooseSub_DataSet_His_Value[GooseSub_ID];
    p_GooseSub_Dataset_his_value->Compare_error_flag = 0;
	p_GooseSub_Dataset_his_value->Compare_error_rec_err_locate=0;

    for (nLoop = 0; nLoop < nLoopCount; nLoop++)
    {
        if (eth_length_tmp >= eth_real_lengh)
        {
            *p_check_eth_length = eth_length_tmp;
            break;  // 已到以太网的尾部
        }
    
        if (pGooseDataSub->GooseSub_cfg_flag != SWITCH_ON)			//该数据集没有配置
        {
			GooseSub_GcbChildCount++;  // GooseSub的有效点+1
            p += pAsn1Data->len + 2;  // 取报文下一个值
            eth_length_tmp += pAsn1Data->len + 2;
            pAsn1Data = (const tAsn1Datan *)p;
            continue;
        }
        if (pGooseDataSub->seat_id != GooseSub_GcbChildCount)
        {                                // 序号是否相等,该点不是订阅点
			GooseSub_GcbChildCount++;  // GooseSub的有效点+1
            p += pAsn1Data->len + 2;  // 取报文下一个值
            eth_length_tmp += pAsn1Data->len + 2;
            pAsn1Data = (const tAsn1Datan *)p;
            continue;
        }

//判断数据类型tag是否与CCD一致
		if (pGooseDataSub->GooseSub_sAddr.E_GoDataType == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)		//逻辑点
		{
			if(pAsn1Data->tag != GOOSE_TAG_BOOLEAN)			//接收不是bool量
			{
				p_each_comm_state_monitor_inf->rec_socket_err_number++;
				p_each_comm_state_monitor_inf->rec_err_locate = 207;
				return FALSE;
			}
		}
		else if (pGooseDataSub->GooseSub_sAddr.E_GoDataType == TP_DO_OUTPUT_E_DATA_TYPE)
		{  // 开出动作
			if (pAsn1Data->tag != GOOSE_TAG_BOOLEAN)
			{
				p_each_comm_state_monitor_inf->rec_socket_err_number++;
				p_each_comm_state_monitor_inf->rec_err_locate = 208;
				return FALSE;
			}
		}
		else if(pGooseDataSub->GooseSub_sAddr.E_GoDataType == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
		{  // 遥信双点数据类型
			if (pAsn1Data->tag != GOOSE_TAG_DBPOS)
			{
				p_each_comm_state_monitor_inf->rec_socket_err_number++;
				p_each_comm_state_monitor_inf->rec_err_locate = 209;
				return FALSE;
			}
		}

//检查数据是否有变化
		if(stNum_no_change_flag==SWITCH_ON){			//StNum没有变化标志
			if (pGooseDataSub->GooseSub_sAddr.E_GoDataType == TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
			{  // 逻辑单点
				if (pAsn1Data->tag == GOOSE_TAG_BOOLEAN)
				{  // Bool单点
					if (p_GooseSub_Dataset_his_value->data_value[GooseSub_GcbChildCount] != pAsn1Data->value.BoolVal)
					{                                                                  // 在更新数据库时刷新 data_value
						p_GooseSub_Dataset_his_value->Compare_error_flag = SWITCH_ON;  // 出错,为判心跳报文时再统计出错
						p_GooseSub_Dataset_his_value->Compare_error_rec_err_locate = 210;						
					}
				}

			}
			else if (pGooseDataSub->GooseSub_sAddr.E_GoDataType == TP_DO_OUTPUT_E_DATA_TYPE)
			{  // 开出动作
				if (pAsn1Data->tag == GOOSE_TAG_BOOLEAN)
				{  // Bool单点
					if (p_GooseSub_Dataset_his_value->data_value[GooseSub_GcbChildCount] != pAsn1Data->value.BoolVal)
					{                                                                  // 在更新数据库时刷新 data_value
						p_GooseSub_Dataset_his_value->Compare_error_flag = SWITCH_ON;  // 出错,为判心跳报文时再统计出错
						p_GooseSub_Dataset_his_value->Compare_error_rec_err_locate = 212;						
					}
				}

			}
			else if (pGooseDataSub->GooseSub_sAddr.E_GoDataType == TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
			{  // 遥信双点数据类型
				if (pAsn1Data->tag == GOOSE_TAG_DBPOS)
				{  // 双点
					if (p_GooseSub_Dataset_his_value->data_value[GooseSub_GcbChildCount] != pAsn1Data->value.data[1])
					{                                                                  // 在更新数据库时刷新 data_value
						p_GooseSub_Dataset_his_value->Compare_error_flag = SWITCH_ON;  // 出错,为判心跳报文时再统计出错
						p_GooseSub_Dataset_his_value->Compare_error_rec_err_locate = 214;						
					}
				}
			}
		}
       
		for (loop_seat = 0; loop_seat < 10; loop_seat++)			//考虑到1个订阅端子，对应多个短地址
		{
			iniNum++;
			if(iniNum>=PII_MAX_GOOSE_SUBDATA)
			{
				break;
			}
			pGooseDataSub = &p_GooseSubCfg->SubData[iniNum];
			
			if(pGooseDataSub->GooseSub_cfg_flag!=SWITCH_ON)
			{
			    break;
			}
			if (pGooseDataSub->seat_id != GooseSub_GcbChildCount)
			{
				break;
			}
		}
		GooseSub_GcbChildCount++;
        p += pAsn1Data->len + 2;  // 取报文下一个值
        eth_length_tmp += pAsn1Data->len + 2;
        pAsn1Data = (const tAsn1Datan *)p;
    }

    // 检查CCD数据集数与报文数据集个数是否相等
    if (GooseSub_GcbChildCount != p_GooseSubCfg->GcbChildCount)
    {
		p_each_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_comm_state_monitor_inf->rec_err_locate = 216;
        return FALSE;
    }
    // 检查接收报文数据集数Tag8A与实际报文中数据集总个数是否相等
    if (GooseSub_GcbChildCount != Tag8A_datasetSum)
    {                                                                  // 实际的数据集个数与Tag=8A的个数不一致
		p_each_comm_state_monitor_inf->rec_socket_err_number++;
		p_each_comm_state_monitor_inf->rec_err_locate = 217;
        return FALSE;
    }

    *p_check_eth_length = eth_length_tmp;
    return TRUE;
}

#ifdef	KAIPU_TEST_MODE
//判重启
//返回 TRUE--重启
int32 judge_restart_all(uint32 GooseSub_ID, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint32 stNum, uint32 sqNum, uint16 port_AB)
{
    GOOSESUB_DATASET_HIS_VALUE_STRUCT *p_GooseSub_Dataset_his_value;

    if ((stNum == 1) && ((sqNum == 0)||(sqNum == 1)))
    {  // 判断是否重启
	    p_Goosesub_stsq->judge_repeat_flag[port_AB] = SWITCH_ON;
        p_Goosesub_stsq->repeat_number[port_AB]     = 1;
		p_GooseSub_Dataset_his_value                     = &GooseSub_DataSet_His_Value[GooseSub_ID];
		p_GooseSub_Dataset_his_value->Compare_error_flag = 0;
    }
	return FALSE;
}
#else
// 返回 TRUE--重启
int32 judge_restart_all(uint32 GooseSub_ID, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint32 stNum, uint32 sqNum, uint16 port_AB)
{
    GOOSESUB_DATASET_HIS_VALUE_STRUCT *p_GooseSub_Dataset_his_value;
    int32                              nRet;

    nRet = FALSE;
    if ((stNum == 1) && (sqNum == 1))
    {  // 判断是否重启
        p_Goosesub_stsq->judge_repeat_flag[port_AB] = SWITCH_ON;
        p_Goosesub_stsq->repeat_number[port_AB]     = 1;
        nRet                                        = TRUE;
    }
    if (stNum < p_Goosesub_stsq->stNum_port_new[port_AB])
    {
        p_Goosesub_stsq->judge_repeat_flag[port_AB] = SWITCH_ON;
        p_Goosesub_stsq->repeat_number[port_AB]     = 1;
        nRet                                        = TRUE;
    }
    if ((stNum == p_Goosesub_stsq->stNum_port_new[port_AB]) && (sqNum < p_Goosesub_stsq->sqNum_port_new[port_AB]))
    {
        p_Goosesub_stsq->judge_repeat_flag[port_AB] = SWITCH_ON;
        p_Goosesub_stsq->repeat_number[port_AB]     = 1;
        nRet                                        = TRUE;
    }
    // St相等 Sq翻转 则清除标志
    if ((stNum == p_Goosesub_stsq->stNum_port_new[port_AB]) && ((p_Goosesub_stsq->sqNum_port_new[port_AB] == 0xffffffff) && (sqNum == 0x01)))
    {
        p_Goosesub_stsq->judge_repeat_flag[port_AB] = 0;
        p_Goosesub_stsq->repeat_number[port_AB]     = 0;
        nRet                                        = FALSE;
    }
    if (nRet)
    {  // 重启，清除数据集出错标志
        p_GooseSub_Dataset_his_value                     = &GooseSub_DataSet_His_Value[GooseSub_ID];
        p_GooseSub_Dataset_his_value->Compare_error_flag = 0;
    }
    return nRet;
}

#endif

// GooseSub重启双帧确认
void add_judge_repeat_GooseSub_delay_1ms(void)
{
    uint8 loop_i;

    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag == SWITCH_ON)
        {  // 需要双帧确认
            gooseSub_stsq[loop_i].judge_repeat_delay_10ms++;
            if (gooseSub_stsq[loop_i].judge_repeat_delay_10ms > 100)
            {
                gooseSub_stsq[loop_i].judge_repeat_delay_10ms = 100;
            }
        }
        else
        {
            gooseSub_stsq[loop_i].judge_repeat_delay_10ms = 10;
        }
    }
}

// 在重启情况下，双帧确认跳闸。
// 判断Goose订阅报文是否连续,与本网口的GooseSub比较
// 返回：TRUE--连续
uint8 judge_stsq_continue(uint32 tempSt, uint32 tempSq, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint8 port_AB)
{
    uint8 ret_val;

    ret_val = FALSE;
    if (tempSt == p_Goosesub_stsq->stNum_port_new[port_AB])
    {  // St相等 Sq +1
        if (tempSq == p_Goosesub_stsq->sqNum_port_new[port_AB] + 1)
        {
            ret_val = TRUE;
        }
        if ((tempSq == 1) && (p_Goosesub_stsq->sqNum_port_new[port_AB] == 0xffffffff))
        {  // Sq翻转
            ret_val = TRUE;
        }
    }
    if (tempSq == 0)
    {  // Sq=0 St+1
        if (tempSt == p_Goosesub_stsq->stNum_port_new[port_AB] + 1)
        {
            ret_val = TRUE;
        }
        if ((tempSt == 1) && (p_Goosesub_stsq->stNum_port_new[port_AB] == 0xffffffff))
        {  // St翻转
            ret_val = TRUE;
        }
    }

    return ret_val;
}

// 判断双GOOSE网是否要入库
// 返回：TRUE--需填数据库
uint8 judge_double_net_goose_lib(uint32 GooseSub_ID, uint32 tempSt, uint32 tempSq, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint8 port_AB)
{
#ifdef	KAIPU_TEST_MODE
    GOOSESUB_DATASET_HIS_VALUE_STRUCT *p_GooseSub_Dataset_his_value;
#endif

    EACH_GOOSESUB_ALM_INF_STRUCT       *p_GooseSub_DataSet_Alm_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint8                               nRet;
    uint8                               nRet_temp;
    uint32                              max_tempSt;
    uint32                              max_tempSq;
	uint32								restart_flag;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[GooseSub_ID];
    p_GooseSub_DataSet_Alm_inf    = &GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_DataSet_alm_inf;

    nRet      = FALSE;
    nRet_temp = FALSE;



    if (tempSt > p_Goosesub_stsq->StNum)
    {  // stNum大于上一帧
        nRet = TRUE;
    }

    if ((tempSt == 1) && (p_Goosesub_stsq->StNum == 0xFFFFFFFF))
    {  // stNum大于上一帧,且反转
        nRet = TRUE;
    }

	if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag == SWITCH_ON)		//需要双帧确认
	{
		// 判重启标志是否竖起,判断是否连续
		if ((p_Goosesub_stsq->judge_repeat_flag[port_AB] == SWITCH_ON) && (p_Goosesub_stsq->repeat_number[port_AB] == 1))
		{
			if (judge_stsq_continue(tempSt, tempSq, p_Goosesub_stsq, port_AB) == TRUE)
			{                                                  // 判断连续
				p_Goosesub_stsq->judge_repeat_delay_10ms = 0;  // 清重启延时
				nRet                                     = TRUE;
			}
		}
	}


    p_Goosesub_stsq->judge_repeat_flag[port_AB] = 0;
    p_Goosesub_stsq->repeat_number[port_AB]     = 0;

    if (tempSt != p_Goosesub_stsq->StNum)
    {
        p_GooseSub_DataSet_Alm_inf->dataset_check_flag = 0;  // St有变化或Sq比以前小就不判
    }
    if (tempSq < p_Goosesub_stsq->sqNum_port_new[port_AB])
    {
        if ((tempSq != 1) || (p_Goosesub_stsq->sqNum_port_new[port_AB] != 0xffffffff))
        {
            p_GooseSub_DataSet_Alm_inf->dataset_check_flag = 0;  // St有变化或Sq比以前小就不判
        }
    }

#ifdef	KAIPU_TEST_MODE
	if ((tempSt == 1) && ((tempSq ==0)||(tempSq ==1)))
    {			
		restart_flag=SWITCH_ON;
		if(p_Goosesub_stsq->last_port_AB==0x10)			//上次为A网
		{
			if(((p_Goosesub_stsq->stNum_port_new[0]==1)&&((p_Goosesub_stsq->sqNum_port_new[0]==0)||(p_Goosesub_stsq->sqNum_port_new[0]==1))))		//连续2帧st=1，sq=1
			{
				restart_flag=0;
			}
		}
		else if(p_Goosesub_stsq->last_port_AB==0x11)			//上次为B网
		{
			if(((p_Goosesub_stsq->stNum_port_new[1]==1)&&((p_Goosesub_stsq->sqNum_port_new[1]==0)||(p_Goosesub_stsq->sqNum_port_new[1]==1))))		//连续2帧st=1，sq=1
			{
				restart_flag=0;
			}
		}
		if(port_AB==0)
		{
			p_Goosesub_stsq->last_port_AB=0x10;
		}
		else
		{
			p_Goosesub_stsq->last_port_AB=0x11;
		}
 
		if(restart_flag == SWITCH_ON)				//判为重启
		{
			p_Goosesub_stsq->stNum_port_new[0]=tempSt;
			p_Goosesub_stsq->sqNum_port_new[0]=tempSq;
			p_Goosesub_stsq->stNum_port_new[1]=tempSt;
			p_Goosesub_stsq->sqNum_port_new[1]=tempSq;
			p_Goosesub_stsq->StNum = tempSt;
			p_Goosesub_stsq->SqNum = tempSq;
			return TRUE;
		}	
		p_Goosesub_stsq->stNum_port_new[port_AB]=tempSt;			//不是重启，则更新当前端口和总的St、Sq
		p_Goosesub_stsq->sqNum_port_new[port_AB]=tempSq;
		p_Goosesub_stsq->StNum = tempSt;
		p_Goosesub_stsq->SqNum = tempSq;		

		return nRet;
    }
#else
	
    if (p_Goosesub_stsq->judge_repeat_delay_10ms >= 10)
    {
		restart_flag=0;
		if ((tempSt == 1) && (tempSq == 1))			//当前为重启报文
		{
			if((port_AB==0)&&(p_Goosesub_stsq->last_port_AB==0x11))			//本次为A网，上次收到B网
			{
				if((p_Goosesub_stsq->stNum_port_new[0]!= 1)||(p_Goosesub_stsq->sqNum_port_new[0]!=1))			//A网上次不是重启
				{
					if((p_Goosesub_stsq->stNum_port_new[1] == 1)&&(p_Goosesub_stsq->sqNum_port_new[1]==1))		//上次B网为重启
					{
						restart_flag=SWITCH_ON;
					}
				}
			}
			if((port_AB==1)&&(p_Goosesub_stsq->last_port_AB==0x10))			//本次为B网，上次收到A网
			{
				if((p_Goosesub_stsq->stNum_port_new[1] != 1)||(p_Goosesub_stsq->sqNum_port_new[1]!=1))		//上次B网不是重启
				{
					if((p_Goosesub_stsq->stNum_port_new[0] == 1)&&(p_Goosesub_stsq->sqNum_port_new[0]==1))		//上次A网为重启
					{
						restart_flag=SWITCH_ON;
					}
				}
			}
			if(port_AB==0)
			{
				p_Goosesub_stsq->last_port_AB=0x10;
			}
			else
			{
				p_Goosesub_stsq->last_port_AB=0x11;
			}

			if(restart_flag!=SWITCH_ON)				//上帧不是重启帧，本帧判为重启
			{				
				p_Goosesub_stsq->stNum_port_new[0]=tempSt;
				p_Goosesub_stsq->sqNum_port_new[0]=tempSq;
				p_Goosesub_stsq->stNum_port_new[1]=tempSt;
				p_Goosesub_stsq->sqNum_port_new[1]=tempSq;
				p_Goosesub_stsq->StNum = tempSt;
				p_Goosesub_stsq->SqNum = tempSq;
				return TRUE;
			}
			p_Goosesub_stsq->stNum_port_new[port_AB]=tempSt;			//不是重启，则更新当前端口和总的St、Sq
			p_Goosesub_stsq->sqNum_port_new[port_AB]=tempSq;
			p_Goosesub_stsq->StNum = tempSt;
			p_Goosesub_stsq->SqNum = tempSq;		
			return nRet;
		}
	}

#endif	

	if (tempSt < p_Goosesub_stsq->StNum)
	{  // stNum小于上一帧
		if (p_Goosesub_stsq->judge_repeat_delay_10ms >= 10)
		{
			nRet_temp = judge_restart_all(GooseSub_ID, p_Goosesub_stsq, tempSt, tempSq, port_AB);
			if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag != SWITCH_ON)
			{  // 不需要双帧确认
				nRet = nRet_temp;
			}
		}
		if (tempSt <= p_Goosesub_stsq->stNum_port_new[port_AB])
		{
			p_GooseSub_DataSet_Alm_inf->dataset_check_flag = 0;  // 晚到了，不是重启
		}
	}

	if (tempSt == p_Goosesub_stsq->StNum)
	{  // stNum等于上一帧
		if (tempSq < p_Goosesub_stsq->SqNum)
		{  // sqNum是否小于上一帧
			if (p_Goosesub_stsq->judge_repeat_delay_10ms >= 10)
			{
				nRet_temp = judge_restart_all(GooseSub_ID, p_Goosesub_stsq, tempSt, tempSq, port_AB);
				if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag != SWITCH_ON)
				{  // 不需要双帧确认
					nRet = nRet_temp;
				}
			}
		}
	}

	if(port_AB==0)
	{
		p_Goosesub_stsq->last_port_AB=0x10;
	}
	else
	{
		p_Goosesub_stsq->last_port_AB=0x11;
	}

    if (tempSt == 0)
    {  // stNum=0非法
        nRet = FALSE;
    }
#ifdef KAIPU_TEST_MODE
	p_GooseSub_Dataset_his_value = &GooseSub_DataSet_His_Value[GooseSub_ID];
    if ((nRet == FALSE) && (p_GooseSub_Dataset_his_value->Compare_error_flag == SWITCH_ON))
    {  // 数据不更新时，但数据有变化 不更新st、sq
        if (p_Goosesub_stsq->judge_repeat_flag[port_AB] != SWITCH_ON)
        {
            return nRet;
        }
    }
#endif
    p_Goosesub_stsq->stNum_port_new[port_AB] = tempSt;
    p_Goosesub_stsq->sqNum_port_new[port_AB] = tempSq;


    // A网断链 B网正常
    if ((p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] == TRUE) &&
        (p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] != TRUE))
    {
        gooseSub_stsq[GooseSub_ID].stNum_port_new[0] = tempSt;  // B网赋给A网
        gooseSub_stsq[GooseSub_ID].sqNum_port_new[0] = tempSq;
    }
    // A网正常 B网断链
    else if ((p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] != TRUE) &&
             (p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] == TRUE))
    {
        gooseSub_stsq[GooseSub_ID].stNum_port_new[1] = tempSt;  // A网赋给B网
        gooseSub_stsq[GooseSub_ID].sqNum_port_new[1] = tempSq;
    }

    max_tempSt = p_Goosesub_stsq->stNum_port_new[0];
    max_tempSq = p_Goosesub_stsq->sqNum_port_new[0];

    if (max_tempSt < p_Goosesub_stsq->stNum_port_new[1])
    {
        max_tempSt             = p_Goosesub_stsq->stNum_port_new[1];
        max_tempSq             = p_Goosesub_stsq->sqNum_port_new[1];
        p_Goosesub_stsq->StNum = max_tempSt;
        p_Goosesub_stsq->SqNum = max_tempSq;
        return nRet;
    }

    // st翻转
    if ((max_tempSt >= 0xfffffff0) && (p_Goosesub_stsq->stNum_port_new[1] <= 10))
    {
        max_tempSt             = p_Goosesub_stsq->stNum_port_new[1];
        max_tempSq             = p_Goosesub_stsq->sqNum_port_new[1];
        p_Goosesub_stsq->StNum = max_tempSt;
        p_Goosesub_stsq->SqNum = max_tempSq;
        return nRet;
    }

    if (max_tempSt == p_Goosesub_stsq->stNum_port_new[1])
    {
        if (max_tempSq < p_Goosesub_stsq->sqNum_port_new[1])
        {
            max_tempSq = p_Goosesub_stsq->sqNum_port_new[1];
        }
        // sq翻转
        if ((max_tempSq >= 0xfffffff0) && (p_Goosesub_stsq->sqNum_port_new[1] <= 10))
        {
            max_tempSq = p_Goosesub_stsq->sqNum_port_new[1];
        }
        p_Goosesub_stsq->StNum = max_tempSt;
        p_Goosesub_stsq->SqNum = max_tempSq;
        return nRet;
    }

    p_Goosesub_stsq->StNum = max_tempSt;
    p_Goosesub_stsq->SqNum = max_tempSq;
    return nRet;
}

// 判断单GOOSE网是否要入库
// 返回：TRUE--需填数据库
uint8 judge_single_net_goose_lib(uint32 GooseSub_ID, uint32 tempSt, uint32 tempSq, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint8 port_AB)
{
#ifdef KAIPU_TEST_MODE
    GOOSESUB_DATASET_HIS_VALUE_STRUCT *p_GooseSub_DataSet_His_Value;
#endif

    uint8	nRet;
#ifdef  KAIPU_TEST_MODE
	uint8	restart_flag=0;
#endif

    nRet = (uint8)GooseSub_ID;  // 废语句，为了删除告警
    nRet = FALSE;
#ifdef	KAIPU_TEST_MODE	
    if((tempSt == 1)&&((tempSq == 0)||(tempSq == 1)))
    {  // 装置复位
		restart_flag=SWITCH_ON;
		if((p_Goosesub_stsq->stNum_port_new[port_AB] == 1)&&((p_Goosesub_stsq->sqNum_port_new[port_AB]==0)||(p_Goosesub_stsq->sqNum_port_new[port_AB]==1)))
		{
			restart_flag=0;
		}
		if(restart_flag==SWITCH_ON)
		{
			nRet = TRUE;
		}
    }
#else
    if ((tempSt == 1) && (tempSq == 1))
    {  // 装置复位
        nRet = TRUE;
    }
#endif	
    if (p_Goosesub_stsq->StNum != tempSt)
    {  // stNum不等于上一帧
        nRet = TRUE;
    }
    else
    {  // stNum等于上一帧
        if (tempSq > p_Goosesub_stsq->SqNum)
        {  // sqNum大于上一帧
            nRet = FALSE;
        }
        else
        {
            if ((p_Goosesub_stsq->SqNum == 0xffffffff) && (tempSq <= 1))
            {  // sqNum反转，扔掉
                nRet = FALSE;
            }
            else
            {
                nRet = TRUE;
            }
        }
    }
	if(port_AB==0)
	{
		p_Goosesub_stsq->last_port_AB=0x10;
	}
	else
	{
		p_Goosesub_stsq->last_port_AB=0x11;
	}
    if (tempSt == 0)
    {  // stNum=0非法
        nRet = FALSE;
    }
#ifdef KAIPU_TEST_MODE

	p_GooseSub_DataSet_His_Value = &GooseSub_DataSet_His_Value[GooseSub_ID];
    if ((nRet == FALSE) && (p_GooseSub_DataSet_His_Value->Compare_error_flag == SWITCH_ON))
    {  // 数据不更新时，但数据有变化 不更新st、sq
        return nRet;
    }
#endif
    p_Goosesub_stsq->StNum                   = tempSt;
    p_Goosesub_stsq->SqNum                   = tempSq;
    p_Goosesub_stsq->stNum_port_new[port_AB] = tempSt;
    p_Goosesub_stsq->sqNum_port_new[port_AB] = tempSq;
    return nRet;
}


// 判断ST、SQ的单双网逻辑
// 输入： i--订阅的序号 ，cfg--该订阅的配置，tempSt-当前报文的St tempSq--当前报文的Sq
//        net_port_2-双网的网口号，tNetNo--实际网口序号
uint8 judge_stsq_logic(uint32                 GooseSub_ID,
                       uint32                 tempSt,
                       uint32                 tempSq,
                       tGooseSubCfg          *Goosesub_cfg,
                       tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq,
                       uint8                  net_port_2,
                       uint8                  tNetNo)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint8                               ret_val = FALSE;
    EACH_GOOSESUB_ALM_INF_STRUCT       *p_GooseSub_Alm_inf_st_sq;
    EACH_GOOSESUB_ALM_INF_STRUCT       *p_GooseSub_Alm_inf_st;
	uint32							   st_sq_single_logic_flag;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[GooseSub_ID];
    // 判定是否长期异常告警 St、Sq是否相等
    // 判定St相等，Sq一直比该网口最新的小或相等
    p_GooseSub_Alm_inf_st_sq = &GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_St_Sq_Alm_inf;
    p_GooseSub_Alm_inf_st    = &GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_St_Alm_inf;
    if ((tempSt == p_Goosesub_stsq->stNum_port_new[net_port_2]) && (tempSq <= p_Goosesub_stsq->sqNum_port_new[net_port_2]))
    {
        p_GooseSub_Alm_inf_st_sq->err_number[net_port_2]++;
        if (p_GooseSub_Alm_inf_st_sq->err_number[net_port_2] >= 10)
        {
            p_GooseSub_Alm_inf_st_sq->err_number[net_port_2]      = 20;
            p_GooseSub_Alm_inf_st_sq->alm_flag_new[net_port_2]    = SWITCH_ON;  // 置告警状态
            p_each_comm_state_monitor_inf->rec_err_locate = 220;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_GooseSub_Alm_inf_st_sq->alm_no_err_time[net_port_2] = 0;  // 清无出错告警延时
        }
    }
    else
    {
        p_GooseSub_Alm_inf_st_sq->err_number[net_port_2] = 0;
    }

    // 判定是否长期异常告警 St是否相等，判断St是否连续变化，则告警
    if (tempSt != p_Goosesub_stsq->StNum)
    {
        p_GooseSub_Alm_inf_st->err_number[net_port_2]++;
        if (p_GooseSub_Alm_inf_st->err_number[net_port_2] >= 10)
        {  // 连续10次
            p_GooseSub_Alm_inf_st->err_number[net_port_2]         = 20;
            p_GooseSub_Alm_inf_st->alm_flag_new[net_port_2]       = SWITCH_ON;
            p_GooseSub_Alm_inf_st->alm_no_err_time[net_port_2]    = 0;  // 清无出错告警延时
  //          p_each_comm_state_monitor_inf->rec_err_locate = 221;
  //          p_each_comm_state_monitor_inf->rec_socket_err_number++;			
        }
    }
    else
    {
        p_GooseSub_Alm_inf_st->err_number[net_port_2] = 0;
    }

    // 判St、Sq逻辑
    if (0 == p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[net_port_2])
    {  // GOOSE断链后，接收第一帧
        ret_val                                                                 = TRUE;
        p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[net_port_2] = SWITCH_ON;  // 置数据有效标志
        if (p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid_All == 0)
        {  // 2网均断链
            p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid_All = SWITCH_ON;
            p_Goosesub_stsq->StNum                                          = tempSt;
            p_Goosesub_stsq->SqNum                                          = tempSq;
            p_Goosesub_stsq->stNum_port_new[0]                              = tempSt;
            p_Goosesub_stsq->sqNum_port_new[0]                              = tempSq;
            p_Goosesub_stsq->stNum_port_new[1]                              = tempSt;
            p_Goosesub_stsq->sqNum_port_new[1]                              = tempSq;
			if(net_port_2==0)
			{
				p_Goosesub_stsq->last_port_AB								=0x10;			//A网
			}
			else
			{
				p_Goosesub_stsq->last_port_AB								=0x11;			//B网
			}
            return ret_val;
        }
    }
	if(equ_func_define.GooseSub_break_st_sq_double_logic_flag!=SWITCH_ON)			//GoSub断链检修不一致风暴stsq按双网逻辑功能不投
	{
	//在双网下，如有1个网断链，则另一个网，按单网逻辑处理
		st_sq_single_logic_flag=0;
		if(Goosesub_cfg->Goosesub_net.Goose_Double_mode != GOOSESUB_DOUBLE_NET)		//在单网状态下
		{
	// B网没投 为单网
			st_sq_single_logic_flag=SWITCH_ON;
		}
		else				//双网状态下
		{
			if(net_port_2==0)
			{
				 if((p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[1] == 0)&&( gooseSub_stsq[GooseSub_ID].TTLtime[1]!=0))  // 另一个网断链
				 {
					st_sq_single_logic_flag=SWITCH_ON;
				 }
				 if(GooseSub_Storm[GooseSub_ID][1].Net_Stream_Storm_flag == SWITCH_ON)		//在风暴状态下
				 {
					st_sq_single_logic_flag=SWITCH_ON;
				 }
				 if(GooseSub_testunsame.check_unsame_flag[GooseSub_ID][1] == SWITCH_ON)		//在检修不一致下
				 {
					st_sq_single_logic_flag=SWITCH_ON;
				 }
			}
			else if(net_port_2==1)
			{
				 if((p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[0] == 0)&&( gooseSub_stsq[GooseSub_ID].TTLtime[0]!=0))  // 另一个网断链
				 {
					st_sq_single_logic_flag=SWITCH_ON;
				 }
				 if(GooseSub_Storm[GooseSub_ID][0].Net_Stream_Storm_flag == SWITCH_ON)		//在风暴状态下
				 {
					st_sq_single_logic_flag=SWITCH_ON;
				 }
				 if(GooseSub_testunsame.check_unsame_flag[GooseSub_ID][0] == SWITCH_ON)		//在检修不一致下
				 {
					st_sq_single_logic_flag=SWITCH_ON;
				 }
			}		
		}

		if(st_sq_single_logic_flag==SWITCH_ON)
		{

			ret_val = judge_single_net_goose_lib(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);
		}
		else
		{
			ret_val = judge_double_net_goose_lib(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);

		}
	}
	else
	{
		// 判断单网或双网
		if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
		{  // B网投入 为双网
			ret_val = judge_double_net_goose_lib(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);
		}
		else
		{  // B网没投 为单网
			ret_val = judge_single_net_goose_lib(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);
		}
	}
    return ret_val;
}

// 判断检修不一致的第一帧是否接收
// 返回TRUE --接收Goose
int8 judge_testunsame(uint32                 GooseSub_ID,
                      uint32                 tempSt,
                      uint32                 tempSq,
                      tGooseSubCfg          *Goosesub_cfg,
                      tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq,
                      uint8                  net_port_2)
{
    int8 ret_val = FALSE;

    if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // B网投入 为双网
        if (GooseSub_testunsame.check_unsame_flag[GooseSub_ID][net_port_2] == 0)
        {  // 检修一致
            if ((tempSt != p_Goosesub_stsq->StNum) || (tempSq != p_Goosesub_stsq->SqNum))
            {  // 当St、Sq和总的St、Sq不相等强收
                ret_val = TRUE;
            }
        }
    }
    else
    {  // 单网
        if (GooseSub_testunsame.check_unsame_flag[GooseSub_ID][0] == 0)
        {  // 检修一致
            ret_val = TRUE;
        }
    }
    return ret_val;
}

// Goose报文解析--控制出口继电器
int8 pii_EthDecode_GooseSub(NET_RAW_PKG_INFO *pInfo)
{
    const uint8           *p;
    const uint8           *apdu;
    int32                  tempappid;
    uint32                 length = 0;
    uint32                 temptestmode, testmode;
    uint32                 tempSt, tempSq;
    uint32                 Tag8A_datasetSum;
    uint32                 tempSt_old, tempSq_old;
    uint32                 loop_GooseSub;
    uint32                 loop_dataset;
    uint32                 loop_seat;
    uint8                  tempbool;
#ifdef RELAY_MMS_FUNC_RUN
    uint32                 temp_DbPos_32;
    float32                tempfloat;      //chengenmin 2026-02-28
#endif
    uint8                  PortNo;
    uint32                 GooseSub_temptttl;
    int                    decode    = FALSE;
    int                    MacAdrErr = FALSE;
    const tAsn1Datan      *pCmd;
    const uint8           *pGooseData = NULL;  // GOOSE订阅数据指针，包括0xab
    tGooseSubCfg          *p_GooseSub_cfg;
    tGOOSESUB_STSQ_STRUCT *p_GooseSub_stsq;
    uint8                  m;
    uint16                 FrameLenCntTmp;
    uint8                  Port_ID_2;  // 以太网端口序号 0或 1， 单网为0
    uint8                  temp_port_ID;
    // uint32	rec_report_ok_number_b = 0;
    uint32                              apdu_len, data_len;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_common;
    uint32                              confVer;
    EACH_GOOSESUB_ALM_INF_STRUCT       *p_GooseSub_DataSet_Alm_inf;
    StruRcvAsn1Val                     *pRcvAsn1Val;
    tGooseDataSub                      *pGooseDataSub;
    uint32                              iniNum;
    GOOSESUB_DATASET_INF_STRUCT         GooseSub_dataset_inf;
    uint16                              refresh_data_flag;
    uint32                              Decode_GooseSub_error_ID;
    EACH_GOOSESUB_ALM_INF_STRUCT       *p_GooseSub_Alm_inf;
    GOOSESUB_DATASET_HIS_VALUE_STRUCT  *p_GooseSub_DataSet_His_Value;
	uint32	find_Appid_flag;
	uint32	stNum_no_change_flag;

    apdu_len = 0;
    data_len = 0;


    PortNo = (pInfo->Src_Port_ID >> 1);  // 网口序号从0开始，每个网口占2bit

    p                                  = (const uint8 *)pInfo->pRawPkg;
    temp_port_ID                       = 0;
    apdu                               = p;
    tempappid                          = pii_read16(p);  // 获的Goose的APPID
    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[PortNo];
	p_each_comm_state_monitor_inf_common = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_common;
    all_GooseSub_stack.TimeConvertFlag = FALSE;  // 每次收到GooseSub，只记录最新的时间戳
    all_GooseSub_stack.stack_ID        = 0;      // 清报文堆栈个数
    Decode_GooseSub_error_ID           = 0;
	find_Appid_flag =0;


	if(pInfo->PortType!=OUTSIDE_HECTO_METH_TYPE)				//端口类型不是外网
	{
		p_each_comm_state_monitor_inf_common->rec_err_locate = 9;
		p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
		p_each_comm_state_monitor_inf_port->rec_err_locate = 9;
		p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
		return FALSE;
	}

    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)  // 一条Goose报文，可以多个订阅
    {
        MacAdrErr      = FALSE;
        FrameLenCntTmp = 0;

        p_GooseSub_cfg                = &pii_gooseSub[loop_GooseSub];
        p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_GooseSub];
        if (SWITCH_ON != p_GooseSub_cfg->cfgFlag)
        {
            p_each_comm_state_monitor_inf_common->rec_err_locate = 10;
            p_each_comm_state_monitor_inf_common->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 10;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }

        if (tempappid != p_GooseSub_cfg->appid)
        {  // APPID不等
            continue;
        }
		find_Appid_flag =SWITCH_ON;				//APPID已找到
        p_GooseSub_DataSet_Alm_inf = &GooseSub_All_Alm_inf[loop_GooseSub].GooseSub_DataSet_alm_inf;
        p_GooseSub_stsq            = &gooseSub_stsq[loop_GooseSub];

        p_GooseSub_DataSet_His_Value = &GooseSub_DataSet_His_Value[loop_GooseSub];


        for (m = 0; m < 6; m++)
        {  // 判断MAC地址是否相等
            if (pInfo->dstMac[m] != p_GooseSub_cfg->DstMac[m])
            {
                MacAdrErr = TRUE;
                break;
            }
        }
        if (MacAdrErr == TRUE)
        {  // MAC地址不等
            Decode_GooseSub_error_ID                      = 11;
            p_each_comm_state_monitor_inf->rec_err_locate = 11;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 11;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }
        all_ccd_GooseSub_inf.GooseSub_inf[loop_GooseSub].rec_gooseSub_flag = SWITCH_ON;  // 置该GooseSub接收标志

        // 判断端口是否正确
        if (((1 + PortNo) != p_GooseSub_cfg->Goosesub_net.GcbVport_A) &&
            (((1 + PortNo) != p_GooseSub_cfg->Goosesub_net.GcbVport_B) || (GOOSESUB_DOUBLE_NET != p_GooseSub_cfg->Goosesub_net.Goose_Double_mode)))
        {
            Decode_GooseSub_error_ID                      = 12;
            p_each_comm_state_monitor_inf->rec_err_locate = 12;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 12;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }

        if ((PortNo + 1) == p_GooseSub_cfg->Goosesub_net.GcbVport_B)
        {
            Port_ID_2 = 1;
        }
        else
        {
            Port_ID_2 = 0;
        }
        p_each_comm_state_monitor_inf->port_ID = PortNo + 1;  // 填写接收网络端口序号 从1开始
        // 网络风暴

        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 为双网
            if (((1 + PortNo) == p_GooseSub_cfg->Goosesub_net.GcbVport_A) || ((1 + PortNo) == p_GooseSub_cfg->Goosesub_net.GcbVport_B))
            {  // A网口或B网口				
                if (Judge_GooseSub_Storm(pInfo,loop_GooseSub, Port_ID_2) == TRUE)
                {  // 有网络风暴
                    Decode_GooseSub_error_ID                      = 13;
                    p_each_comm_state_monitor_inf->rec_net_storm_number++;
                    p_each_comm_state_monitor_inf_port->rec_net_storm_number++;

					p_each_comm_state_monitor_inf_port->rec_err_locate = 13;
					p_each_comm_state_monitor_inf_port->rec_socket_err_number++;

					pii_GooseSub_Com_Restore_Update(loop_GooseSub, Port_ID_2, p_GooseSub_cfg);  //放置风暴时报断链告警 i--Goose订阅号 GooseSub断链恢复,填入第一个网口来统计
                    break;  // 抗风暴时用 有风暴则退出，防止双网情况下，A网打风暴，B网跳闸
                }
            }
        }
        else
        {  // 单网也判风暴 ，如为风暴清St=0 Sq=0
            if (Judge_GooseSub_Storm(pInfo,loop_GooseSub, Port_ID_2) == TRUE)
            {
                Decode_GooseSub_error_ID                      = 14;
                p_each_comm_state_monitor_inf->rec_net_storm_number++;
                p_each_comm_state_monitor_inf_port->rec_net_storm_number++;
				
				p_each_comm_state_monitor_inf_port->rec_err_locate = 14;
				p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
				pii_GooseSub_Com_Restore_Update(loop_GooseSub, Port_ID_2, p_GooseSub_cfg);  //放置风暴时报断链告警 i--Goose订阅号 GooseSub断链恢复,填入第一个网口来统计
                break;  // 抗风暴时用 有风暴则退出，防止双网情况下，A网打风暴，B网跳闸
            }
        }

        p = apdu + 8;
        FrameLenCntTmp += 8;
        pCmd = (const tAsn1Datan *)p;
        // ********************************************************** PDU
        if (pCmd->tag != 0x61)
        {
            Decode_GooseSub_error_ID                      = 15;
            p_each_comm_state_monitor_inf->rec_err_locate = 15;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 15;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        asn1_buff2Length(FrameLenCntTmp, p, apdu_len);
        if (apdu_len == 0)
        {
            Decode_GooseSub_error_ID                      = 16;
            p_each_comm_state_monitor_inf->rec_err_locate = 16;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 16;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;

            break;
        }

        // ********************************************************** gocbRef
        pCmd = (const tAsn1Datan *)p;

        if (pCmd->tag != 0x80)
        {
            Decode_GooseSub_error_ID                      = 17;
            p_each_comm_state_monitor_inf->rec_err_locate = 17;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 17;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }

        if (0 != asn1_compareAsn1Key(pCmd, p_GooseSub_cfg->gocbRef))
        {
            Decode_GooseSub_error_ID                      = 18;
            p_each_comm_state_monitor_inf->rec_err_locate = 18;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 18;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }
        if ((uint8)p_GooseSub_cfg->gocbRef[0] > 127)
        {  // 多了转移码
            p += (uint8)p_GooseSub_cfg->gocbRef[0] + 3;
            FrameLenCntTmp += (uint8)p_GooseSub_cfg->gocbRef[0] + 3;
        }
        else
        {
            p += pCmd->len + 2;
            FrameLenCntTmp += pCmd->len + 2;
        }

        // ********************************************************** TTL --
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x81)
        {
            Decode_GooseSub_error_ID                      = 19;
            p_each_comm_state_monitor_inf->rec_err_locate = 19;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 19;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                Decode_GooseSub_error_ID                      = 20;
                p_each_comm_state_monitor_inf->rec_err_locate = 20;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 20;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                break;
            }
        }
        asn1_readIntn(&GooseSub_temptttl, pCmd);  // 获取生存时间
        if (GooseSub_temptttl > 0x0fffffff)       // 最大生存时间3600s
        {
            GooseSub_temptttl = 0x0fffffff;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {
            if (PortNo < 2)
            {  // 如为A网和B网的网口，则单独置生存时间
                p_GooseSub_stsq->TTLtime[PortNo]     = GooseSub_temptttl;
                p_GooseSub_stsq->TTLtime_bak[PortNo] = p_GooseSub_stsq->TTLtime[PortNo];
            }
            else if ((PortNo + 1) == goosesub_double_net.net_a)
            {
                p_GooseSub_stsq->TTLtime[0]     = GooseSub_temptttl;
                p_GooseSub_stsq->TTLtime_bak[0] = p_GooseSub_stsq->TTLtime[0];
            }
            else if ((PortNo + 1) == goosesub_double_net.net_b)
            {
                p_GooseSub_stsq->TTLtime[1]     = GooseSub_temptttl;
                p_GooseSub_stsq->TTLtime_bak[1] = p_GooseSub_stsq->TTLtime[1];
            }
        }
        else
        {
            p_GooseSub_stsq->TTLtime[0]     = GooseSub_temptttl;
            p_GooseSub_stsq->TTLtime[1]     = GooseSub_temptttl;
            p_GooseSub_stsq->TTLtime_bak[0] = p_GooseSub_stsq->TTLtime[0];
            p_GooseSub_stsq->TTLtime_bak[1] = p_GooseSub_stsq->TTLtime[1];
        }

        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** DataRef
        pCmd = (const tAsn1Datan *)p;

        if (pCmd->tag != 0x82)
        {
            Decode_GooseSub_error_ID                      = 21;
            p_each_comm_state_monitor_inf->rec_err_locate = 21;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 21;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }

        if (0 != asn1_compareAsn1Key(pCmd, p_GooseSub_cfg->DatSet))
        {
            Decode_GooseSub_error_ID                      = 22;
            p_each_comm_state_monitor_inf->rec_err_locate = 22;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 22;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;  // del for fengbao filter  2013-05-23
        }
        if ((uint8)p_GooseSub_cfg->DatSet[0] > 127)
        {  // 多了转移码
            p += (uint8)p_GooseSub_cfg->DatSet[0] + 3;
            FrameLenCntTmp += (uint8)p_GooseSub_cfg->DatSet[0] + 3;
        }
        else
        {
            p += pCmd->len + 2;
            FrameLenCntTmp += pCmd->len + 2;
        }

        // ********************************************************** GoID
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x83)
        {
            Decode_GooseSub_error_ID                      = 23;
            p_each_comm_state_monitor_inf->rec_err_locate = 23;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 23;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }

        if (0 != asn1_compareAsn1Key(pCmd, p_GooseSub_cfg->GoID))
        {
            Decode_GooseSub_error_ID                      = 24;
            p_each_comm_state_monitor_inf->rec_err_locate = 24;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 24;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;  // del for fengbao filter  2013-05-23
        }
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** EventTime --
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x84)
        {
            Decode_GooseSub_error_ID                      = 25;
            p_each_comm_state_monitor_inf->rec_err_locate = 25;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 25;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        asn1_readUtcTime(&all_GooseSub_stack.GooseSub_utc, (const tAsn1Datan *)p);  // 读时间戳
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** St
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x85)
        {
            Decode_GooseSub_error_ID                      = 26;
            p_each_comm_state_monitor_inf->rec_err_locate = 26;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 26;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                Decode_GooseSub_error_ID                      = 27;
                p_each_comm_state_monitor_inf->rec_err_locate = 27;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 27;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                break;
            }
        }
        asn1_readIntn(&tempSt, pCmd);
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** Sq
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x86)
        {
            Decode_GooseSub_error_ID                      = 28;
            p_each_comm_state_monitor_inf->rec_err_locate = 28;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 28;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                Decode_GooseSub_error_ID                      = 29;
                p_each_comm_state_monitor_inf->rec_err_locate = 29;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 29;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                break;
            }
        }

        asn1_readIntn(&tempSq, pCmd);
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** Test 检修
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x87)
        {
            Decode_GooseSub_error_ID                      = 30;
            p_each_comm_state_monitor_inf->rec_err_locate = 30;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 30;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        asn1_readIntn(&testmode, pCmd);
        if (testmode == 0)
        {  // 检修 非零 即 1
            temptestmode = 0;
        }
        else
        {
            temptestmode = SWITCH_ON;
        }
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;
#ifdef RELAY_MMS_FUNC_RUN
        //chengenmin 2025-12-25
        if (MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_GooseSub*8 +1].val != temptestmode)
        {
            MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_GooseSub*8 +1].val = temptestmode;      //检修 虚DI
            Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag = SWITCH_ON;
        }
#endif

        // ********************************************************** CfRv -- 版本号
        pCmd = (const tAsn1Datan *)p;

        if (pCmd->tag != 0x88)
        {
            Decode_GooseSub_error_ID                      = 31;
            p_each_comm_state_monitor_inf->rec_err_locate = 31;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 31;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                Decode_GooseSub_error_ID                      = 32;
                p_each_comm_state_monitor_inf->rec_err_locate = 32;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 32;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                break;
            }
        }
        asn1_readIntn(&confVer, pCmd);
        if (p_GooseSub_cfg->confVer != confVer)  // 版本号不等
        {
            Decode_GooseSub_error_ID                      = 33;
            p_each_comm_state_monitor_inf->rec_err_locate = 33;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 33;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** NdsCom --
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x89)
        {
            Decode_GooseSub_error_ID                      = 34;
            p_each_comm_state_monitor_inf->rec_err_locate = 34;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 34;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }

        asn1_readBooln(tempbool, pCmd);  // 2013-05-06
        if (0 != tempbool)
        {
            Decode_GooseSub_error_ID                      = 35;
            p_each_comm_state_monitor_inf->rec_err_locate = 35;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 35;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ******************************************************** Num 数据集个数
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x8a)
        {
            Decode_GooseSub_error_ID                      = 36;
            p_each_comm_state_monitor_inf->rec_err_locate = 36;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 36;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                Decode_GooseSub_error_ID                      = 37;
                p_each_comm_state_monitor_inf->rec_err_locate = 37;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 37;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                break;
            }
        }
        // 读报文数据集个数
        asn1_readIntn(&Tag8A_datasetSum, pCmd);

        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // 标记订阅数据指针，包括0XAB
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->len & 0x80)
        {
            pGooseData = (const uint8 *)(p + ((pCmd->len) & 0x7f) + 2);
            FrameLenCntTmp += ((pCmd->len) & 0x7f) + 2;
        }
        else
        {
            pGooseData = (const uint8 *)(p + 2);
            FrameLenCntTmp += 2;
        }

        // 判断实际的dataset个数是否正确
        length = pInfo->nLength;
		stNum_no_change_flag=0;
		if((tempSt==p_GooseSub_stsq->StNum)&&(tempSq>p_GooseSub_stsq->SqNum)){		//无变位时才判断
			stNum_no_change_flag=SWITCH_ON;
		}
		if (ST_judge_goose_datanum(
				(const tAsn1Datan *)pGooseData, Tag8A_datasetSum, (uint16 *)&FrameLenCntTmp, length, p_GooseSub_cfg, loop_GooseSub,stNum_no_change_flag) == FALSE)
		{
			Decode_GooseSub_error_ID = 39;
			p_each_comm_state_monitor_inf_port->rec_err_locate = 39;
			p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
			break;
		}

        // ##############################################################################################
        //			GooseSub   解析完毕
        // ################################################################################
        // 判检修不一致 到检修一致 第一帧接受
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 该订阅为同源双网
            temp_port_ID = Port_ID_2;
        }
        else
        {
            temp_port_ID = 0;
        }

        if (0 == GooseSub_temptttl)  // 生存时间=0 告警
        {
            p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[temp_port_ID]        = SWITCH_ON;  // 置通讯出错告警
            p_each_comm_state_monitor_inf->each_port_comm_inf.TTLtime_0_flag[temp_port_ID] = SWITCH_ON;  // 置生存时间=0标志
        }
        else
        {
            p_each_comm_state_monitor_inf->each_port_comm_inf.TTLtime_0_flag[temp_port_ID] = 0;  // 清生存时间=0标志
        }

        GooseSub_testunsame.goose_TestValid_double[loop_GooseSub][temp_port_ID] = temptestmode;
        p_GooseSub_Alm_inf                                                      = &GooseSub_All_Alm_inf[loop_GooseSub].GooseSub_test_unsame_alm_inf;
        if (equ_func_define.GooseSub_Check_not_same_only_flag == SWITCH_ON)					//7 检修不一致逻辑:发布方检修+装置不检修 用于保护装置的检修不一致逻辑
        {
            if ((temptestmode == SWITCH_ON) && (GooseSub_testunsame.Equ_TestEna != SWITCH_ON))
            {  // 对方检修，本装置没有检修，才置检修不一致
                p_GooseSub_Alm_inf->alm_flag_new[temp_port_ID]    = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_no_err_time[temp_port_ID] = 0;  // 清无出错计时
                if (GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] != SWITCH_ON)
                {
                    GooseSub_testunsame.GooseSub_unsame_ChgDef = SWITCH_ON;
                }
                GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] = SWITCH_ON;
            }
            else
            {  // 检修一致
                if ((GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON) ||
                    (GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON))
                {                                                                                 // 历史检修是否不一致
                    GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID]      = 0;  // 清检修不一致标志
                    GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] = 0;
                    //						GooseSub_testunsame.Equ_TestEna_double[loop_GooseSub] =
                    //GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][0] | GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][1];
                    if (judge_testunsame(loop_GooseSub, tempSt, tempSq, p_GooseSub_cfg, p_GooseSub_stsq, temp_port_ID) == TRUE)
                    {  // 判断第一帧检修不一致
                        decode = TRUE;
                    }
                }
            }
        }
        else
        {
            if (((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == SWITCH_ON)) ||
                ((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode != SWITCH_ON)))
            {
                p_GooseSub_Alm_inf->alm_flag_new[temp_port_ID]    = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_no_err_time[temp_port_ID] = 0;  // 清无出错计时
                if (GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] != SWITCH_ON)
                {
					GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] = SWITCH_ON;  // 置检修不一致标志
                    GooseSub_testunsame.GooseSub_unsame_ChgDef = SWITCH_ON;
					if(equ_func_define.GooseSub_Check_not_same_clear_DO_state_flag==SWITCH_ON)			// 10 Goose检修不一致清经启动DO插件的状态投入
					{
						if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)					//如为双网，判检修不一致
						{
							if((GooseSub_testunsame.check_unsame_flag[loop_GooseSub][0]== SWITCH_ON)&&(GooseSub_testunsame.check_unsame_flag[loop_GooseSub][1]== SWITCH_ON))
							{
								 GooseSub_check_not_same_clear_DO_state_prog(loop_GooseSub);
							}
						}
						else					//为单网
						{
								GooseSub_check_not_same_clear_DO_state_prog(loop_GooseSub);
						}
					}

                }
            }
            else
            {  // 检修一致
                if ((GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON) ||
                    (GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON))
                {                                                                                 // 历史检修是否不一致
                    GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID]      = 0;  // 清检修不一致标志
                    GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] = 0;
                    //						GooseSub_testunsame.Equ_TestEna_double[GooseSub_ID] =
                    //GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][0] | GooseSub_testunsame.check_Equ_TestEna_flag[loop_GooseSub][1];
                    if (judge_testunsame(loop_GooseSub, tempSt, tempSq, p_GooseSub_cfg, p_GooseSub_stsq, temp_port_ID) == TRUE)
                    {  // 判断第一帧检修不一致
                        decode = TRUE;
                    }
                }
            }
        }
        if (GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] == 0)
        {  //
            p_GooseSub_DataSet_Alm_inf->dataset_check_flag = SWITCH_ON;
        }
        else
        {  // 检修不一致时，不判数据集状态
            p_GooseSub_DataSet_Alm_inf->dataset_check_flag = 0;
        }

        pii_GooseSub_Com_Restore_Update(loop_GooseSub, Port_ID_2, p_GooseSub_cfg);  // i--Goose订阅号 GooseSub断链恢复,填入第一个网口来统计

        // ########################################   St Sq Logic
        tempSt_old = p_GooseSub_stsq->StNum;  // 获取上次的St、Sq
        tempSq_old = p_GooseSub_stsq->SqNum;

        if ((judge_stsq_logic(loop_GooseSub, tempSt, tempSq, p_GooseSub_cfg, p_GooseSub_stsq, temp_port_ID, PortNo) == TRUE) &&
            (GooseSub_testunsame.check_unsame_flag[loop_GooseSub][temp_port_ID] == 0))
        {  // ST,SQ满足条件 置TRUE

            decode = TRUE;  // ST,SQ满足条件且检修一致
        }

        if (p_each_comm_state_monitor_inf->GooseSub_First_rec_Flag != SWITCH_ON)  // 该GOOSE订阅第一次接收到
        {
            p_each_comm_state_monitor_inf->GooseSub_First_rec_Flag = SWITCH_ON;
            decode                                                 = TRUE;
        }
        p_each_comm_state_monitor_inf->rec_socket_ok_number++;  // 心跳报文个数


        Decode_GooseSub_error_ID = 0;  // 清解码出错标志
        if (FALSE == decode)           // 2013-05-06 add NdsComFlag=TRUE
        {
            if (p_GooseSub_DataSet_Alm_inf->dataset_check_flag == SWITCH_ON)			//检修一致才判数据集状态
            {  // 检查数据集状态是否一致
                if (p_GooseSub_DataSet_His_Value->Compare_error_flag == SWITCH_ON)
                {                                                        // 数据值出错
                    Decode_GooseSub_error_ID                      = 49;  // 清解码出错标志
                    p_each_comm_state_monitor_inf->rec_err_locate = p_GooseSub_DataSet_His_Value->Compare_error_rec_err_locate;
                    p_each_comm_state_monitor_inf->rec_socket_err_number++;
                    p_each_comm_state_monitor_inf_port->rec_err_locate = 49;
                    p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                    p_GooseSub_DataSet_Alm_inf->alm_flag_new[temp_port_ID]    = SWITCH_ON;  // 置数据集出错标志
                    p_GooseSub_DataSet_Alm_inf->alm_no_err_time[temp_port_ID] = 0;          // 清无出错计数
                    if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
                    {  // 为双网
                        if (PortNo < 2)
                        {  // 恢复以前的生存时间
                            p_GooseSub_stsq->TTLtime[PortNo] = p_GooseSub_stsq->TTLtime_bak[PortNo];
                        }
                        else if ((PortNo + 1) == goosesub_double_net.net_a)
                        {
                            p_GooseSub_stsq->TTLtime[0] = p_GooseSub_stsq->TTLtime_bak[0];
                        }
                        else if ((PortNo + 1) == goosesub_double_net.net_b)
                        {
                            p_GooseSub_stsq->TTLtime[1] = p_GooseSub_stsq->TTLtime_bak[1];
                        }
                    }
                    else
                    {  // 单网
                        if (PortNo < 2)
                        {  // 恢复以前的生存时间
                            p_GooseSub_stsq->TTLtime[PortNo] = p_GooseSub_stsq->TTLtime_bak[PortNo];
                        }
                        else
                        {
                            p_GooseSub_stsq->TTLtime[0] = p_GooseSub_stsq->TTLtime_bak[0];
                            p_GooseSub_stsq->TTLtime[1] = p_GooseSub_stsq->TTLtime_bak[1];
                        }
                    }
                }
            }
            return TRUE;
        }

        // ********************************************************** Data
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag == 0xab)
        {
            asn1_buff2Length(FrameLenCntTmp, p, data_len);  // skip TL head
            if (data_len == 0)
            {
                Decode_GooseSub_error_ID                      = 50;  // 解码出错标志
                p_each_comm_state_monitor_inf->rec_err_locate = 50;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 50;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                break;
            }
        }
        else
        {
            Decode_GooseSub_error_ID                      = 51;
            p_each_comm_state_monitor_inf->rec_err_locate = 51;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 51;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }

        // #########################################################################
        p_each_comm_state_monitor_inf->rec_state_change_number++;
        iniNum = 0;
        // 解析Goose数据集
        for (loop_dataset = 0; loop_dataset < Tag8A_datasetSum; loop_dataset++)
        {
            if (iniNum >= p_GooseSub_cfg->ChildCount)
            {  // Goose订阅个数到了,INC iniNum
                break;
            }
            pCmd = (const tAsn1Datan *)p;
            for (loop_seat = 0; loop_seat < 10; loop_seat++)
            {
                if (iniNum >= p_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了,INC iniNum
                    break;
                }
                pGooseDataSub = &p_GooseSub_cfg->SubData[iniNum];  // Goose订阅的配置
                if (pGooseDataSub->GooseSub_cfg_flag != SWITCH_ON)
                {  // 没有配置
                    p_each_comm_state_monitor_inf->rec_err_locate = 52;
                    p_each_comm_state_monitor_inf->rec_socket_err_number++;
                    p_each_comm_state_monitor_inf_port->rec_err_locate = 52;
                    p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                    break;
                }

                if (pGooseDataSub->seat_id != (int32)loop_dataset)
                {  // 不是CCD模型文件该数据集序号，取下一个GooseSub数据集
                    break;
                }
                pRcvAsn1Val = &GooseSub_record_inf.g_RcvAsn1Val[loop_GooseSub][iniNum];  // Goose 变位录波缓存区

                if (pCmd->tag == GOOSE_TAG_BOOLEAN)
                {                                   // int8 单点
                    refresh_data_flag = SWITCH_ON;  // 判断数据类型是否正确

                    asn1_readBooln(tempbool, pCmd);

                    p_GooseSub_DataSet_His_Value->data_value[loop_dataset] = tempbool;  // 刷新判数据集的数据不一致的库
                    if (0 == tempbool)
                    {  // 非0 即 1
                        tempbool = SWITCH_OFF;
                    }
                    else
                    {
                        tempbool = SWITCH_ON;
                    }

#ifdef	KAIPU_TEST_MODE
					if(equ_func_define.Time_manage_run_flag==SWITCH_ON)		//时间管理功能投入
					{
						if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type == TIME_MANAGE_INF_A_TYPE)		//对时管理
						{
							if (((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode == 1)) ||
								((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == 0)))			//检修一致
							{
								handle_GooseSub_Time_Manage_Bool(tempbool, PortNo,pGooseDataSub, pInfo);
							}
							break;
						}
					}
#endif
                    if ((pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != DO_SLOT_A_TYPE) &&
                        (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE))
                    {  // 不是单点出错
                        p_each_comm_state_monitor_inf->rec_err_locate = 53;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 53;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }

                    // 检修不一致
                    if (((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode == 0)) ||
                        ((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == 1)))
                    {
                        p_each_comm_state_monitor_inf->rec_err_locate = 54;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 54;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }

                    GooseSub_dataset_inf.GooseSub_ID = loop_GooseSub;
                    GooseSub_dataset_inf.tempSt      = tempSt;
                    GooseSub_dataset_inf.tempSq      = tempSq;
                    GooseSub_dataset_inf.tempSt_old  = tempSt_old;
                    GooseSub_dataset_inf.tempSq_old  = tempSq_old;

                    GooseSub_dataset_inf.Dataset_ID        = loop_dataset;
                    GooseSub_dataset_inf.Rec_Eth_Port_ID   = PortNo;
                    GooseSub_dataset_inf.GooseSub_Appid    = tempappid;
                    GooseSub_dataset_inf.GooseSub_ID       = p_GooseSub_cfg->GooseSub_ID;
                    GooseSub_dataset_inf.temptestmode      = temptestmode;  // GooseSub检修状态
                    GooseSub_dataset_inf.refresh_data_flag = refresh_data_flag;
#ifdef DO_SLOT_FUNC_RUN
                    if ((pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type == DO_SLOT_A_TYPE) &&
                        (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_DO_OUTPUT_E_DATA_TYPE))
                    {  // 不是继电器输出
                        p_each_comm_state_monitor_inf->rec_err_locate = 55;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 55;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag                      = 0;
                        GooseSub_dataset_inf.refresh_data_flag = 0;
                    }
                    handle_GooseSub_DO_Bool(tempbool, pGooseDataSub, &GooseSub_dataset_inf, pRcvAsn1Val, pInfo);
#endif
#ifdef RELAY_MMS_FUNC_RUN
                    handle_GooseSub_Virtual_DI_Boolean(tempbool, pGooseDataSub, &GooseSub_dataset_inf, pRcvAsn1Val, pInfo);
#endif
                }
#ifdef RELAY_MMS_FUNC_RUN
                else if (pCmd->tag == GOOSE_TAG_DBPOS)
                {                                   // int8 双点
                    refresh_data_flag = SWITCH_ON;  // 判断数据类型是否正确
                    if (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_YAOXIN_DOUBLE_STATE_E_DATA_TYPE)
                    {  // 不是双点出错
                        p_each_comm_state_monitor_inf->rec_err_locate = 56;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 56;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }

                    // 检修不一致
                    if (((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode == 0)) ||
                        ((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == 1)))
                    {
                        p_each_comm_state_monitor_inf->rec_err_locate = 57;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 57;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }
                    asn1_readIntn(&temp_DbPos_32, pCmd);

                    p_GooseSub_DataSet_His_Value->data_value[loop_dataset] = temp_DbPos_32;           // 刷新判数据集的数据不一致的库

                    //chengenmin 2026-02-26
                    //tempbool                                               = (tempbool >> 6) & 0x03;  // 取高2位
                    tempbool                                               = (temp_DbPos_32 >> 6) & 0x03;  // 取高2位

                    GooseSub_dataset_inf.GooseSub_ID = loop_GooseSub;
                    GooseSub_dataset_inf.tempSt      = tempSt;
                    GooseSub_dataset_inf.tempSq      = tempSq;
                    GooseSub_dataset_inf.tempSt_old  = tempSt_old;
                    GooseSub_dataset_inf.tempSq_old  = tempSq_old;

                    GooseSub_dataset_inf.Dataset_ID        = loop_dataset;
                    GooseSub_dataset_inf.Rec_Eth_Port_ID   = PortNo;
                    GooseSub_dataset_inf.GooseSub_Appid    = tempappid;
                    GooseSub_dataset_inf.GooseSub_ID       = p_GooseSub_cfg->GooseSub_ID;
                    GooseSub_dataset_inf.temptestmode      = temptestmode;  // GooseSub检修状态
                    GooseSub_dataset_inf.refresh_data_flag = refresh_data_flag;


                    handle_GooseSub_Virtual_DI_DbPos(tempbool, pGooseDataSub, &GooseSub_dataset_inf, pRcvAsn1Val, pInfo);

                }

                //chengenmin 2026-02-28
                else if (pCmd->tag == GOOSE_TAG_FLOAT32)
                {                                   // FLOAT32
                    refresh_data_flag = SWITCH_ON;  // 判断数据类型是否正确
                    if (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_FLOAT32_TYPE_E_DATA_TYPE)
                    {  // 不是双点出错
                        p_each_comm_state_monitor_inf->rec_err_locate = 59;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 59;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }

                    // 检修不一致
                    if (((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode == 0)) ||
                        ((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == 1)))
                    {
                        p_each_comm_state_monitor_inf->rec_err_locate = 53;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 53;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }
                    asn1_readIntn(&temp_DbPos_32, pCmd);

                    p_GooseSub_DataSet_His_Value->data_value[loop_dataset] = temp_DbPos_32;           // 刷新判数据集的数据不一致的库

                    //chengenmin 2026-02-26
                    //tempbool                                               = (tempbool >> 6) & 0x03;  // 取高2位
					tempfloat                                               = *((float32*)&temp_DbPos_32);
                    GooseSub_dataset_inf.GooseSub_ID = loop_GooseSub;
                    GooseSub_dataset_inf.tempSt      = tempSt;
                    GooseSub_dataset_inf.tempSq      = tempSq;
                    GooseSub_dataset_inf.tempSt_old  = tempSt_old;
                    GooseSub_dataset_inf.tempSq_old  = tempSq_old;

                    GooseSub_dataset_inf.Dataset_ID        = loop_dataset;
                    GooseSub_dataset_inf.Rec_Eth_Port_ID   = PortNo;
                    GooseSub_dataset_inf.GooseSub_Appid    = tempappid;
                    GooseSub_dataset_inf.GooseSub_ID       = p_GooseSub_cfg->GooseSub_ID;
                    GooseSub_dataset_inf.temptestmode      = temptestmode;  // GooseSub检修状态
                    GooseSub_dataset_inf.refresh_data_flag = refresh_data_flag;

                    handle_GooseSub_Virtual_AI_Float(tempfloat, pGooseDataSub, &GooseSub_dataset_inf, pRcvAsn1Val, pInfo);
                }
#endif
                else
                {  // 类型出错
                    p_each_comm_state_monitor_inf->rec_err_locate = 58;
                    p_each_comm_state_monitor_inf->rec_socket_err_number++;
                    p_each_comm_state_monitor_inf_port->rec_err_locate = 58;
                    p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                }

                if (iniNum >= p_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了,INC iniNum
                    break;
                }
                else
                {
                    iniNum++;
                }
            }
            if (iniNum >= p_GooseSub_cfg->ChildCount)
            {  // Goose订阅个数到了,INC iniNum
                break;
            }
            p += pCmd->len + 2;
        }

#ifdef RELAY_MMS_FUNC_RUN
        //chengenmin 2025-12-25
        if (MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_GooseSub*8].val == SWITCH_ON)
        {
            MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_GooseSub*8].val = 0;      //无效 虚DI
            Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag = SWITCH_ON;
        }
#endif
    }
#ifdef DO_SLOT_FUNC_RUN
    // 填写GooseSub点的返校
    if (all_GooseSub_stack.stack_ID != 0)
    {
        pop_GooseSub_report();
    }
#endif

	if(find_Appid_flag !=SWITCH_ON){				//APPID没有找到
        p_each_comm_state_monitor_inf_port->rec_err_locate = 59;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_common->rec_err_locate = 59;
        p_each_comm_state_monitor_inf_common->rec_socket_err_number++;	
	}

    if (loop_GooseSub >= all_ccd_GooseSub_inf.GooseSub_number)
    {
        return FALSE;
    }
    if (temp_port_ID > 1)
    {  // 网口序号
        return FALSE;
    }

    p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_GooseSub].GooseSub_RcvCfg_err_inf;  // 配置文件
    if (Decode_GooseSub_error_ID == 0)
    {                                                      // 解析报文正确
        p_GooseSub_Alm_inf->err_number[temp_port_ID] = 0;  // 出错次数
        p_GooseSub_Alm_inf->err_ID[temp_port_ID]     = 0;
        return TRUE;
    }
    p_GooseSub_Alm_inf->err_number[temp_port_ID]++;
    if (p_GooseSub_Alm_inf->err_number[temp_port_ID] > 3)
    {
        p_GooseSub_Alm_inf->err_number[temp_port_ID]      = 4;
        p_GooseSub_Alm_inf->alm_flag_new[temp_port_ID]    = SWITCH_ON;                 // 置配置文件出错标志
        p_GooseSub_Alm_inf->alm_no_err_time[temp_port_ID] = 0;                         // 清无错计数
        p_GooseSub_Alm_inf->err_ID[temp_port_ID]          = Decode_GooseSub_error_ID;  // 出错序号
    }



    return FALSE;
}

#ifdef DO_SLOT_FUNC_RUN
int8 handle_GooseSub_DO_Bool(uint8                        tempbool,
                             tGooseDataSub               *pGooseDataSub,
                             GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                             StruRcvAsn1Val              *pRcvAsn1Val,
                             NET_RAW_PKG_INFO            *pInfo)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    GOOSESUB_DO_DATA_STRUCT             *p_GooseSub_do_data;
	EACH_DO_GOOSESUB_APPID_STRUCT		*p_each_DO_GooseSub_appid;
    uint32                              st_no_change_flag;
    StruTime                            ram_soe_time;
    GOOSESUB_SOE_RECORD_STRUCT          ram_soe_record;
    uint8                               tempbool_old = 0;

    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[p_GooseSub_dataset_inf->Rec_Eth_Port_ID];
    p_each_comm_state_monitor_inf      = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[p_GooseSub_dataset_inf->GooseSub_ID];
    // DO插件
    if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type == DO_SLOT_A_TYPE)
    {
        if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DO_OUTPUT_D_MEMBER)
        {  // 调用GOOSE出口处理
            p_each_comm_state_monitor_inf->rec_err_locate = 80;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 80;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].cfg_flag != SWITCH_ON)
        {  // 该开出插件没有定义
            p_each_comm_state_monitor_inf->rec_err_locate = 81;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 81;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        p_GooseSub_do_data = &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
                                                                             [pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
		p_each_DO_GooseSub_appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
																			 [pGooseDataSub->GooseSub_sAddr.C_Road_ID]; 
        if (p_GooseSub_dataset_inf->refresh_data_flag != SWITCH_ON)  // 由于检修不一致、数据类型不正确 数据不刷新
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 82;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 82;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].qd_flag == SWITCH_ON)
            {                                                                             // 经启动的DO插件，检修不一致时，置无效
                p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]          = 0;  // 置数据无效
                p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal = 0;  // 置数据初始状态
				p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[p_GooseSub_dataset_inf->GooseSub_ID]=0;		
            }
            return FALSE;
        }
        st_no_change_flag = SWITCH_ON;
        if (p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no] != SWITCH_ON)
        {
            st_no_change_flag = 0;
        }
        tempbool_old = p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal;
        if (tempbool_old != tempbool)
        {
            st_no_change_flag = 0;
        }

        // 检修一致
        if ((p_GooseSub_dataset_inf->refresh_data_flag == SWITCH_ON) && (st_no_change_flag == 0))  // 数据需要刷新
        {
            operate_relay.operate_delay_5s      = 0;
            operate_relay.GooseSub_operate_flag = SWITCH_ON;

            if (all_GooseSub_stack.TimeConvertFlag == FALSE)
            {  // 每次GooseSub解析一次后，只一次时间戳
                all_GooseSub_stack.TimeConvertFlag = TRUE;
                GetRtTimeSocUtcTime(&all_GooseSub_stack.GooseSub_locate_utc);
            }

            all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
            p_GooseSub_do_data->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
            p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]                                 = SWITCH_ON;  // 置数据有效
            p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal                        = tempbool;   // 填实时数据Bool To Double
            p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].change_flag                        = SWITCH_ON;
			if(tempbool==SWITCH_ON)			//置位时，置APPID
			{
				p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[p_GooseSub_dataset_inf->GooseSub_ID]=p_GooseSub_dataset_inf->GooseSub_Appid;	
			}
			else							//断开时，清APPID
			{
				p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[p_GooseSub_dataset_inf->GooseSub_ID]=0;
			}
//填写SOE和录波信息			
			if(!((tempbool==SWITCH_OFF)&&(tempbool_old==0)))				//由于初始化值为0，0即为SWITCH_OFF,状态一致，不填SOE报文   
			{	
				// 填启动库
				// 以下用于Goose录波	，即发送Goose动作的返回GoosePub
				// 目前只记录开出节点的GOOSE变位  用于Goose 变位录波
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].soc_time   = all_GooseSub_stack.GooseSub_locate_utc.utc_secs;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].uSec_100   = all_GooseSub_stack.GooseSub_locate_utc.uSec_100;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].st_Num     = p_GooseSub_dataset_inf->tempSt;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].sq_Num     = p_GooseSub_dataset_inf->tempSq;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].st_Num_old = p_GooseSub_dataset_inf->tempSt_old;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].sq_Num_old = p_GooseSub_dataset_inf->tempSq_old;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].gcbId      = p_GooseSub_dataset_inf->GooseSub_ID;  // Goose订阅的序号
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].DataSet_ID =
					p_GooseSub_dataset_inf->Dataset_ID + 1;  // GooseSub中的数据集点号
				if (tempbool == SWITCH_ON)
				{
					GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_new = 1;  // 订阅的实时值
				}
				else
				{
					GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_new = 0;
				}
				if (tempbool_old == SWITCH_ON)
				{
					GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_old = 1;  // 订阅的以前实时值
				}
				else
				{
					GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_old = 0;
				}
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ethPort = p_GooseSub_dataset_inf->Rec_Eth_Port_ID + 1;  // 网口序号
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].appId   = p_GooseSub_dataset_inf->GooseSub_Appid;   // APPID
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.A_Func_Slot_Type =
					pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.B_Slot_ID    = pGooseDataSub->GooseSub_sAddr.B_Slot_ID;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.C_Road_ID    = pGooseDataSub->GooseSub_sAddr.C_Road_ID;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.D_member_ID  = pGooseDataSub->GooseSub_sAddr.D_member_ID;
				GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.E_GoDataType = pGooseDataSub->GooseSub_sAddr.E_GoDataType;
				push_GooseSub_report(
					&GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID], &pGooseDataSub->GooseSub_sAddr, tempbool);  // 压栈

				// 填写non ram 的SOE
				ram_soe_record.soe_type    = GOOSESUB_SOE_RECORD_TYPE;                     // SOE类型
				ram_soe_record.net_ID      = p_GooseSub_dataset_inf->Rec_Eth_Port_ID + 1;  // 网口号
				ram_soe_record.sub_ID      = p_GooseSub_dataset_inf->GooseSub_ID + 1;      // 订阅序号
//短地址
				memcpy((int8 *)&ram_soe_record.ccd_sAddr,(int8 *)&pGooseDataSub->GooseSub_sAddr,sizeof(ram_soe_record.ccd_sAddr));
				ram_soe_record.appid       = p_GooseSub_dataset_inf->GooseSub_Appid;
				ram_soe_record.sub_data_ID = p_GooseSub_dataset_inf->Dataset_ID + 1;  // 订阅的数据序号
				ram_soe_record.data_old    = pRcvAsn1Val->StVal;                      // 以前的数据
				ram_soe_record.data_new    = tempbool;                                // 新的数据
				ram_soe_record.st_Num      = p_GooseSub_dataset_inf->tempSt;          // 当前st_Num
				ram_soe_record.sq_Num      = p_GooseSub_dataset_inf->tempSq;          // 当前sq_Num
				ram_soe_record.st_Num_old  = p_GooseSub_dataset_inf->tempSt_old;      // 当前st_Num
				ram_soe_record.sq_Num_old  = p_GooseSub_dataset_inf->tempSq_old;

				GooseSub_UtcTime_To_StruTime(&all_GooseSub_stack.GooseSub_locate_utc, &ram_soe_time);  // UTC时间转换年月日时分秒毫秒
				non_init_ram_soe_record((uint8 *)&ram_soe_record, &ram_soe_time);             // SOE在ram中录波

			}
            pRcvAsn1Val->StVal = tempbool;  // 填写录波的实时值
        }
        return TRUE;
    }

  
    // 虚拟公用开出，如GooseSub的复归命令，只有一个插件，成员类型为VAL_D_MEMBER
    if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type == VIRTUAL_DO_SLOT_COMMON_A_TYPE)
    {
        if (pGooseDataSub->GooseSub_sAddr.D_member_ID != VAL_D_MEMBER)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 86;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 86;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        if (p_GooseSub_dataset_inf->refresh_data_flag != SWITCH_ON)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 83;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 83;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        // 数据需要刷新
        if (pGooseDataSub->GooseSub_sAddr.B_Slot_ID != 0)       //第1个插件
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 84;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 84;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        p_GooseSub_do_data =
            &all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅虚拟开出实时数据区

        all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_Datachg_flag      = SWITCH_ON;
        p_GooseSub_do_data->recBufferChg                                    = SWITCH_ON;  // 状态改变标志
        p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]          = SWITCH_ON;  // 置数据有效
        p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal = tempbool;   // 填实时数据Bool To Double
        p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].change_flag = SWITCH_ON;
        return TRUE;
    }

    return TRUE;
}

// #############################################################################
//	GooseSub异常清经启动开出的状态
// #############################################################################
// Goose检修不一致清该Goose订阅的开出，如是时间戳置本CPU的时间
// 输入为GooseSub_ID订阅序号
void GooseSub_check_not_same_clear_DO_state_prog(uint16 GooseSub_ID)
{
    tGooseSubCfg              *p_GooseSub_cfg;
    tGooseDataSub             *pGooseDataSub;
    StruRcvAsn1Val            *pRcvAsn1Val;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data_qd;
	EACH_DO_GOOSESUB_APPID_STRUCT		*p_each_DO_GooseSub_appid;
    StruTime                   ram_soe_time;
    GOOSESUB_SOE_RECORD_STRUCT ram_soe_record;
    uint16                     loop_j;
    uint32                     iniNum;

    iniNum                      = 0;
    all_GooseSub_stack.stack_ID = 0;
    GetRtTimeSocUtcTime(&all_GooseSub_stack.GooseSub_locate_utc);
    p_GooseSub_cfg = &pii_gooseSub[GooseSub_ID];
    // #########################################################################
    // 解析Goose数据集
    for (loop_j = 0; loop_j < p_GooseSub_cfg->GcbChildCount; loop_j++)
    {

        pRcvAsn1Val   = &GooseSub_record_inf.g_RcvAsn1Val[GooseSub_ID][iniNum];  // Goose 变位录波缓存区
        pGooseDataSub = &p_GooseSub_cfg->SubData[iniNum];                        // Goose订阅的配置

        if (pGooseDataSub->seat_id == loop_j)
        {
            if ((Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].cfg_flag != SWITCH_ON)||(Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].qd_flag != SWITCH_ON))
            {  // 没有配置或不经启动的DO插件，检修不一致时，保持现状
                if (iniNum >= p_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了
                    break;
                }
                else
                {
                    iniNum++;
                }
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DO_OUTPUT_D_MEMBER)
            {  // 不是主控CPU控制DO输出
                if (iniNum >= p_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了
                    break;
                }
                else
                {
                    iniNum++;
                }
				continue;
            }

            operate_relay.operate_delay_5s         = 0;
            operate_relay.operate_qd_delay_5s      = 0;
            operate_relay.GooseSub_operate_flag    = SWITCH_ON;
            operate_relay.GooseSub_operate_qd_flag = SWITCH_ON;
            // 调用GOOSE出口处理
            //  cfg_no取值范围到256，直接使用
            p_GooseSub_do_data =
                &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
                                                                [pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
            p_GooseSub_do_data_qd =
                &all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
                                                                   [pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
			p_each_DO_GooseSub_appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
																			 [pGooseDataSub->GooseSub_sAddr.C_Road_ID]; 

            all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
            p_GooseSub_do_data->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
            p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]                                 = 0;          // 置数据有效
            p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal                        = 0;          // 填实时数据Bool To Double
            p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].change_flag                        = SWITCH_ON;
			p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[GooseSub_ID]								= 0;

			// 填启动库
            all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
            p_GooseSub_do_data_qd->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
            p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no]                                 = 0;          // 置数据有效
            p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal                        = 0;          // 填实时数据Bool To Double

            // 以下用于Goose录波 ，即发送Goose动作的返回GoosePub
            // 目前只记录开出节点的GOOSE变位  用于Goose 变位录波
            if (pRcvAsn1Val->StVal == SWITCH_ON)
            {  // Goose变位，录波
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].soc_time               = all_GooseSub_stack.GooseSub_locate_utc.utc_secs;
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].uSec_100               = all_GooseSub_stack.GooseSub_locate_utc.uSec_100;
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].gcbId                  = p_GooseSub_cfg->GooseSub_ID;  // Goose订阅的序号
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].DataSet_ID             = loop_j + 1;                       // GooseSub中的数据集点号
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].stVal_new              = 0;                            // 订阅的实时值
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].stVal_old              = 1;
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].ethPort                = 0xfe;						// 检修不一致清开出状态的网口序号,
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].appId                  = p_GooseSub_cfg->appid;		// APPID
                memcpy((int8*)&GooseSub_record_inf.GsCmdRply[GooseSub_ID].ccd_sAddr,(int8*)&pGooseDataSub->GooseSub_sAddr,sizeof(pGooseDataSub->GooseSub_sAddr));
                push_GooseSub_report(&GooseSub_record_inf.GsCmdRply[GooseSub_ID], &pGooseDataSub->GooseSub_sAddr, 0);  // 压栈

                // 填写non ram 的SOE
                ram_soe_record.soe_type    = GOOSESUB_SOE_RECORD_TYPE;                   // SOE类型
                ram_soe_record.net_ID      = 0xff;                                       // 网口号
                ram_soe_record.sub_ID      = p_GooseSub_cfg->GooseSub_ID + 1;            // 订阅序号
 //短地址
				memcpy((int8 *)&ram_soe_record.ccd_sAddr,(int8 *)&pGooseDataSub->GooseSub_sAddr,sizeof(ram_soe_record.ccd_sAddr));
               
				ram_soe_record.appid       = p_GooseSub_cfg->appid;
                ram_soe_record.sub_data_ID = loop_j + 1;          // 订阅的数据序号
                ram_soe_record.data_old    = pRcvAsn1Val->StVal;  // 以前的数据
                ram_soe_record.data_new    = 0;                   // 新的数据
                ram_soe_record.st_Num      = 0;
                ram_soe_record.sq_Num      = 0;
                ram_soe_record.st_Num_old  = 0;
                ram_soe_record.sq_Num_old  = 0;
                GooseSub_UtcTime_To_StruTime(&all_GooseSub_stack.GooseSub_locate_utc, &ram_soe_time);  // UTC时间转换年月日时分秒毫秒
                non_init_ram_soe_record((uint8 *)&ram_soe_record, &ram_soe_time);             // SOE在ram中录波
               
				pRcvAsn1Val->StVal = 0;                                                       // 填写录波的实时值
            }
        }
        if (iniNum >= p_GooseSub_cfg->ChildCount)
        {  // Goose订阅个数到了
            break;
        }
        else
        {
            iniNum++;
        }
    }
 
    if (all_GooseSub_stack.stack_ID != 0)
    {
        pop_GooseSub_report();
    }
}

// Goose断链清该Goose订阅的开出，如是时间戳置本CPU的时间
// 输入为Goose订阅序号
void GooseSub_break_clear_DO_state_prog(uint16 GooseSub_ID)
{
    tGooseSubCfg              *p_GooseSub_cfg;
    tGooseDataSub             *pGooseDataSub;
    StruRcvAsn1Val            *pRcvAsn1Val;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data_qd;
	EACH_DO_GOOSESUB_APPID_STRUCT		*p_each_DO_GooseSub_appid;
    StruTime                   ram_soe_time;
    GOOSESUB_SOE_RECORD_STRUCT ram_soe_record;
    uint16                     loop_j;
    uint32                     iniNum;

    iniNum                      = 0;
    all_GooseSub_stack.stack_ID = 0;
    GetRtTimeSocUtcTime(&all_GooseSub_stack.GooseSub_locate_utc);
    p_GooseSub_cfg = &pii_gooseSub[GooseSub_ID];
    // #########################################################################
    // 解析Goose数据集
    for (loop_j = 0; loop_j < p_GooseSub_cfg->GcbChildCount; loop_j++)
    {

        pRcvAsn1Val   = &GooseSub_record_inf.g_RcvAsn1Val[GooseSub_ID][iniNum];  // Goose 变位录波缓存区
        pGooseDataSub = &p_GooseSub_cfg->SubData[iniNum];                        // Goose订阅的配置

        if (pGooseDataSub->seat_id == loop_j)
        {
            if ((Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].cfg_flag != SWITCH_ON)||(Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].qd_flag != SWITCH_ON))
            {  // 没有配置或不经启动的DO插件，断链时，保持现状
                if (iniNum >= p_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了
                    break;
                }
                else
                {
                    iniNum++;
                }
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DO_OUTPUT_D_MEMBER)
            {  // 不是主控CPU控制DO输出
                if (iniNum >= p_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了
                    break;
                }
                else
                {
                    iniNum++;
                }
				continue;
            }

            operate_relay.operate_delay_5s         = 0;
            operate_relay.operate_qd_delay_5s      = 0;
            operate_relay.GooseSub_operate_flag    = SWITCH_ON;
            operate_relay.GooseSub_operate_qd_flag = SWITCH_ON;
            // 调用GOOSE出口处理
            //  cfg_no取值范围到256，直接使用
            p_GooseSub_do_data =
                &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
                                                                [pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
            p_GooseSub_do_data_qd =
                &all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
                                                                   [pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
			
			p_each_DO_GooseSub_appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
																			 [pGooseDataSub->GooseSub_sAddr.C_Road_ID]; 
			p_each_DO_GooseSub_appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
																			 [pGooseDataSub->GooseSub_sAddr.C_Road_ID]; 


            all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
            p_GooseSub_do_data->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
            p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]                                 = 0;          // 置数据有效
            p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal                        = 0;          // 填实时数据Bool To Double
            p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].change_flag                        = SWITCH_ON;
			p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[GooseSub_ID]								=0;
           
			// 填启动库
            all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
            p_GooseSub_do_data_qd->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
            p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no]                                 = 0;          // 置数据有效
            p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal                        = 0;          // 填实时数据Bool To Double

            // 以下用于Goose录波 ，即发送Goose动作的返回GoosePub
            // 目前只记录开出节点的GOOSE变位  用于Goose 变位录波
            if (pRcvAsn1Val->StVal == SWITCH_ON)
            {  // Goose变位，录波
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].soc_time               = all_GooseSub_stack.GooseSub_locate_utc.utc_secs;
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].uSec_100               = all_GooseSub_stack.GooseSub_locate_utc.uSec_100;
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].gcbId                  = p_GooseSub_cfg->GooseSub_ID;  // Goose订阅的序号
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].DataSet_ID             = loop_j + 1;                       // GooseSub中的数据集点号
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].stVal_new              = 0;                            // 订阅的实时值
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].stVal_old              = 1;
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].ethPort                = 0xff;						// 断链清开出状态的网口序号,
                GooseSub_record_inf.GsCmdRply[GooseSub_ID].appId                  = p_GooseSub_cfg->appid;		// APPID
                memcpy((int8*)&GooseSub_record_inf.GsCmdRply[GooseSub_ID].ccd_sAddr,(int8*)&pGooseDataSub->GooseSub_sAddr,sizeof(pGooseDataSub->GooseSub_sAddr));
                push_GooseSub_report(&GooseSub_record_inf.GsCmdRply[GooseSub_ID], &pGooseDataSub->GooseSub_sAddr, 0);  // 压栈

                // 填写non ram 的SOE
                ram_soe_record.soe_type    = GOOSESUB_SOE_RECORD_TYPE;                   // SOE类型
                ram_soe_record.net_ID      = 0xff;                                       // 网口号
                ram_soe_record.sub_ID      = p_GooseSub_cfg->GooseSub_ID + 1;            // 订阅序号
 //短地址
				memcpy((int8 *)&ram_soe_record.ccd_sAddr,(int8 *)&pGooseDataSub->GooseSub_sAddr,sizeof(ram_soe_record.ccd_sAddr));
               
				ram_soe_record.appid       = p_GooseSub_cfg->appid;
                ram_soe_record.sub_data_ID = loop_j + 1;          // 订阅的数据序号
                ram_soe_record.data_old    = pRcvAsn1Val->StVal;  // 以前的数据
                ram_soe_record.data_new    = 0;                   // 新的数据
                ram_soe_record.st_Num      = 0;
                ram_soe_record.sq_Num      = 0;
                ram_soe_record.st_Num_old  = 0;
                ram_soe_record.sq_Num_old  = 0;
                GooseSub_UtcTime_To_StruTime(&all_GooseSub_stack.GooseSub_locate_utc, &ram_soe_time);  // UTC时间转换年月日时分秒毫秒
                non_init_ram_soe_record((uint8 *)&ram_soe_record, &ram_soe_time);             // SOE在ram中录波
               
				pRcvAsn1Val->StVal = 0;                                                       // 填写录波的实时值
            }
        }
        if (iniNum >= p_GooseSub_cfg->ChildCount)
        {  // Goose订阅个数到了
            break;
        }
        else
        {
            iniNum++;
        }
    }
    // 填写GooseSub点的返校
    if (all_GooseSub_stack.stack_ID != 0)
    {
        pop_GooseSub_report();
    }
}
#endif

#ifdef RELAY_MMS_FUNC_RUN

// 解析虚拟AI
int8 handle_GooseSub_Virtual_AI_Float(float32                        tempfloat,
                                        tGooseDataSub               *pGooseDataSub,
                                        GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                                        StruRcvAsn1Val              *pRcvAsn1Val,
                                        NET_RAW_PKG_INFO            *pInfo)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
 //   EACH_SLOT_VIRTUAL_CFG_STRUCT       *p_Slot_Virtual_cfg;
    MMS_LIB_FLOAT_STRUCT                *p_GooseSub_virtaul_AI_data;
    uint32                              st_no_change_flag;

 
	p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[p_GooseSub_dataset_inf->Rec_Eth_Port_ID];
    p_each_comm_state_monitor_inf      = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[p_GooseSub_dataset_inf->GooseSub_ID];

    if ((pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != VIRTUAL_AI_SLOT_A_TYPE) && (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != VIRTUAL_OPTICAL_POWER_INF_A_TYPE))   //chengenmin 2026-03-11
    {
        p_each_comm_state_monitor_inf->rec_err_locate = 93;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 193;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    if (pGooseDataSub->GooseSub_sAddr.D_member_ID != SEND_OPTICAL_POWER_VAL_D_MEMBER && pGooseDataSub->GooseSub_sAddr.D_member_ID != REC_OPTICAL_POWER_VAL_D_MEMBER)
    {  // 遥信单点
        p_each_comm_state_monitor_inf->rec_err_locate = 94;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 194;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    p_GooseSub_virtaul_AI_data =
        &MMS_RT_data_lib.Virtual_GooseSub_AI_Value[0][pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
    //p_Slot_Virtual_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Boolean_cfg[0];

    if (p_GooseSub_dataset_inf->refresh_data_flag != SWITCH_ON)  // 由于检修不一致、数据类型不正确 数据不刷新
    {
        p_each_comm_state_monitor_inf->rec_err_locate = 82;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 182;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    if (p_GooseSub_dataset_inf->temptestmode == SWITCH_ON)
    {  // 在检修模式下
        p_GooseSub_virtaul_AI_data->q |= ST_RT_DI_QUILITY_TEST;
        p_GooseSub_virtaul_AI_data->q &= ~(ST_RT_DI_QUILITY_DBPOS | ST_RT_DI_QUILITY_VALID);  // 单位置,有效状态
    }
    else
    {
        p_GooseSub_virtaul_AI_data->q &= ~(ST_RT_DI_QUILITY_TEST | ST_RT_DI_QUILITY_DBPOS | ST_RT_DI_QUILITY_VALID);  // 单位置,有效状态
    }

    st_no_change_flag = SWITCH_ON;

    if (p_GooseSub_virtaul_AI_data->val != tempfloat)
    {
        st_no_change_flag = 0;
    }

    // 检修一致
    if ((p_GooseSub_dataset_inf->refresh_data_flag == SWITCH_ON) && (st_no_change_flag == 0))  // 数据需要刷新
    {

        if (all_GooseSub_stack.TimeConvertFlag == FALSE)
        {  // 每次GooseSub解析一次后，只一次时间戳
            all_GooseSub_stack.TimeConvertFlag = TRUE;
            GetRtTimeSocUtcTime(&all_GooseSub_stack.GooseSub_locate_utc);
        }
       // if (p_Slot_Virtual_cfg->Virtual_DI_DO_Road[pGooseDataSub->GooseSub_sAddr.C_Road_ID].relay_mms_cfg_flag == SWITCH_ON)
        {                                                                     // Relay和MMS有订阅
            Relay_mms_run_inf.change_send_Relay_mms_Analog_Sub_flag = SWITCH_ON;  // MMS订阅虚拟遥测有变化
        }
        p_GooseSub_virtaul_AI_data->val = tempfloat;

    }
    return TRUE;
}

// 解析虚拟单遥信
int8 handle_GooseSub_Virtual_DI_Boolean(uint8                        tempbool,
                                        tGooseDataSub               *pGooseDataSub,
                                        GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                                        StruRcvAsn1Val              *pRcvAsn1Val,
                                        NET_RAW_PKG_INFO            *pInfo)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    EACH_SLOT_VIRTUAL_CFG_STRUCT       *p_Slot_Virtual_cfg;
    EACH_MMS_LIB_STRUCT                *p_GooseSub_virtaul_DI_data;
    uint32                              st_no_change_flag;
 //   StruTime                            ram_soe_time;
 //   GOOSESUB_SOE_RECORD_STRUCT          ram_soe_record;
    uint8                               tempbool_old = 0;

    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[p_GooseSub_dataset_inf->Rec_Eth_Port_ID];
    p_each_comm_state_monitor_inf      = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[p_GooseSub_dataset_inf->GooseSub_ID];

    if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != VIRTUAL_DI_SLOT_BOOLEAN_A_TYPE)
    {
        p_each_comm_state_monitor_inf->rec_err_locate = 90;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 90;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    if (pGooseDataSub->GooseSub_sAddr.D_member_ID != VAL_D_MEMBER)
    {  // 遥信单点
        p_each_comm_state_monitor_inf->rec_err_locate = 91;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 91;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    p_GooseSub_virtaul_DI_data =
        &MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][MAX_GOOSE_SUB_NUMBER*8 + pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
    p_Slot_Virtual_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Boolean_cfg[0];

    if (p_GooseSub_dataset_inf->refresh_data_flag != SWITCH_ON)  // 由于检修不一致、数据类型不正确 数据不刷新
    {
        p_each_comm_state_monitor_inf->rec_err_locate = 92;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 92;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    if (p_GooseSub_dataset_inf->temptestmode == SWITCH_ON)
    {  // 在检修模式下
        p_GooseSub_virtaul_DI_data->q |= ST_RT_DI_QUILITY_TEST;
        p_GooseSub_virtaul_DI_data->q &= ~(ST_RT_DI_QUILITY_DBPOS | ST_RT_DI_QUILITY_VALID);  // 单位置,有效状态
    }
    else
    {
        p_GooseSub_virtaul_DI_data->q &= ~(ST_RT_DI_QUILITY_TEST | ST_RT_DI_QUILITY_DBPOS | ST_RT_DI_QUILITY_VALID);  // 单位置,有效状态
    }

    st_no_change_flag = SWITCH_ON;

    if (p_GooseSub_virtaul_DI_data->val != tempbool)
    {
        st_no_change_flag = 0;
    }

    // 检修一致
    if ((p_GooseSub_dataset_inf->refresh_data_flag == SWITCH_ON) && (st_no_change_flag == 0))  // 数据需要刷新
    {

        if (all_GooseSub_stack.TimeConvertFlag == FALSE)
        {  // 每次GooseSub解析一次后，只一次时间戳
            all_GooseSub_stack.TimeConvertFlag = TRUE;
            GetRtTimeSocUtcTime(&all_GooseSub_stack.GooseSub_locate_utc);
        }
        //chengenmin 2026-03-06
        //if (p_Slot_Virtual_cfg->Virtual_DI_DO_Road[pGooseDataSub->GooseSub_sAddr.C_Road_ID].relay_mms_cfg_flag == SWITCH_ON)
        {                                                                     // Relay和MMS有订阅
            Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag = SWITCH_ON;  // MMS订阅虚拟遥信有变化
        }
        p_GooseSub_virtaul_DI_data->val = tempbool;

        // 填启动库
        // 以下用于Goose录波	，即发送Goose动作的返回GoosePub
        // 目前只记录开出节点的GOOSE变位  用于Goose 变位录波
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].soc_time   = all_GooseSub_stack.GooseSub_locate_utc.utc_secs;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].uSec_100   = all_GooseSub_stack.GooseSub_locate_utc.uSec_100;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].st_Num     = p_GooseSub_dataset_inf->tempSt;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].sq_Num     = p_GooseSub_dataset_inf->tempSq;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].st_Num_old = p_GooseSub_dataset_inf->tempSt_old;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].sq_Num_old = p_GooseSub_dataset_inf->tempSq_old;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].gcbId      = p_GooseSub_dataset_inf->GooseSub_ID;  // Goose订阅的序号
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].DataSet_ID = p_GooseSub_dataset_inf->Dataset_ID + 1;  // GooseSub中的数据集点号
        if (tempbool == SWITCH_ON)
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_new = 1;  // 订阅的实时值
        }
        else
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_new = 0;  // 订阅的实时值
        }
        if (tempbool_old == SWITCH_ON)
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_old = 1;  // 订阅的以前实时值
        }
        else
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_old = 0;
        }
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ethPort = p_GooseSub_dataset_inf->Rec_Eth_Port_ID;  // 网口序号
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].appId   = p_GooseSub_dataset_inf->GooseSub_Appid;   // APPID
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.A_Func_Slot_Type = pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.B_Slot_ID        = pGooseDataSub->GooseSub_sAddr.B_Slot_ID;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.C_Road_ID        = pGooseDataSub->GooseSub_sAddr.C_Road_ID;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.D_member_ID      = pGooseDataSub->GooseSub_sAddr.D_member_ID;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.E_GoDataType     = pGooseDataSub->GooseSub_sAddr.E_GoDataType;

        push_GooseSub_report(&GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID], &pGooseDataSub->GooseSub_sAddr, tempbool);  // 压栈

        pRcvAsn1Val->StVal = tempbool;  // 填写录波的实时值
    }
    return TRUE;
}

// 解析虚拟双遥信
int8 handle_GooseSub_Virtual_DI_DbPos(uint8                        tempbool,
                                      tGooseDataSub               *pGooseDataSub,
                                      GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf,
                                      StruRcvAsn1Val              *pRcvAsn1Val,
                                      NET_RAW_PKG_INFO            *pInfo)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    EACH_SLOT_VIRTUAL_CFG_STRUCT       *p_Slot_Virtual_cfg;
    EACH_MMS_LIB_STRUCT                *p_GooseSub_virtaul_DI_data;
    uint32                              st_no_change_flag;
//    StruTime                            ram_soe_time;
//    GOOSESUB_SOE_RECORD_STRUCT          ram_soe_record;
    uint8                               tempbool_old = 0;

    //chengenmin 2026-02-26
    //双点状态转单点状态
    uint8                               tempOpen, tempClose;
    EACH_MMS_LIB_STRUCT                *p_GooseSub_virtaul_DI_data1;

    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[p_GooseSub_dataset_inf->Rec_Eth_Port_ID];
    p_each_comm_state_monitor_inf      = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[p_GooseSub_dataset_inf->GooseSub_ID];

    if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != VIRTUAL_DI_SLOT_DBPOS_A_TYPE)
    {
        p_each_comm_state_monitor_inf->rec_err_locate = 100;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 100;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DOUBLE_YX_ALL_D_MEMBER)
    {  // 遥信双点
        p_each_comm_state_monitor_inf->rec_err_locate = 101;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 101;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    //chengenmin 2026-02-26
    //双点遥信分拆转存到单点遥信
    //p_GooseSub_virtaul_DI_data =
    //    &MMS_RT_data_lib.Virtual_GooseSub_DI_Dbpos_State[0][pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区

    p_GooseSub_virtaul_DI_data =
            &MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][MAX_GOOSE_SUB_NUMBER*8 + pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区
    p_GooseSub_virtaul_DI_data1 =
            &MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][MAX_GOOSE_SUB_NUMBER*8 + pGooseDataSub->GooseSub_sAddr.C_Road_ID+1];  // Goose订阅开出实时数据区

    p_Slot_Virtual_cfg = &Relay_mms_cfg.Virtual_GooseSub_DI_Slot_Dbpos_cfg[0];

    if (p_GooseSub_dataset_inf->refresh_data_flag != SWITCH_ON)  // 由于检修不一致、数据类型不正确 数据不刷新
    {
        p_each_comm_state_monitor_inf->rec_err_locate = 102;
        p_each_comm_state_monitor_inf->rec_socket_err_number++;
        p_each_comm_state_monitor_inf_port->rec_err_locate = 102;
        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
        return FALSE;
    }

    if (p_GooseSub_dataset_inf->temptestmode == SWITCH_ON)
    {  // 在检修模式下
        p_GooseSub_virtaul_DI_data->q |= ST_RT_DI_QUILITY_TEST | ST_RT_DI_QUILITY_DBPOS;
        p_GooseSub_virtaul_DI_data->q &= ~ST_RT_DI_QUILITY_VALID;  // 单位置,有效状态
    }
    else
    {
        p_GooseSub_virtaul_DI_data->q |= ST_RT_DI_QUILITY_DBPOS;                             // 双位置
        p_GooseSub_virtaul_DI_data->q &= ~(ST_RT_DI_QUILITY_TEST | ST_RT_DI_QUILITY_VALID);  // 非检修,有效状态
    }

    st_no_change_flag = SWITCH_ON;

    //chengenmin 2026-02-26
    /*
    if (p_GooseSub_virtaul_DI_data->val != tempbool)
    {
        st_no_change_flag = 0;
    }
    */
    if (0 == (tempbool & 0x01))
    {  // 非0 即 1
        tempOpen = SWITCH_OFF;
    }
    else
    {
        tempOpen = SWITCH_ON;
    }
    if (0 == (tempbool & 0x02))
    {  // 非0 即 1
        tempClose = SWITCH_OFF;
    }
    else
    {
        tempClose = SWITCH_ON;
    }

    if (p_GooseSub_virtaul_DI_data->val != tempOpen || p_GooseSub_virtaul_DI_data1->val != tempClose)
    {
        st_no_change_flag = 0;
    }

    // 检修一致
    if ((p_GooseSub_dataset_inf->refresh_data_flag == SWITCH_ON) && (st_no_change_flag == 0))  // 数据需要刷新
    {

        if (all_GooseSub_stack.TimeConvertFlag == FALSE)
        {  // 每次GooseSub解析一次后，只一次时间戳
            all_GooseSub_stack.TimeConvertFlag = TRUE;
            GetRtTimeSocUtcTime(&all_GooseSub_stack.GooseSub_locate_utc);
        }

       // if (p_Slot_Virtual_cfg->Virtual_DI_DO_Road[pGooseDataSub->GooseSub_sAddr.C_Road_ID].relay_mms_cfg_flag == SWITCH_ON)
        {                                                                     // Relay和MMS有订阅
            Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag = SWITCH_ON;  // MMS订阅虚拟遥信有变化
        }
        //chengenmin 2026-02-26
        //p_GooseSub_virtaul_DI_data->val = tempbool;
        p_GooseSub_virtaul_DI_data->val = tempOpen;
        p_GooseSub_virtaul_DI_data1->val = tempClose;

        // 填启动库
        // 以下用于Goose录波	，即发送Goose动作的返回GoosePub
        // 目前只记录开出节点的GOOSE变位  用于Goose 变位录波
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].soc_time   = all_GooseSub_stack.GooseSub_locate_utc.utc_secs;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].uSec_100   = all_GooseSub_stack.GooseSub_locate_utc.uSec_100;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].st_Num     = p_GooseSub_dataset_inf->tempSt;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].sq_Num     = p_GooseSub_dataset_inf->tempSq;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].st_Num_old = p_GooseSub_dataset_inf->tempSt_old;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].sq_Num_old = p_GooseSub_dataset_inf->tempSq_old;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].gcbId      = p_GooseSub_dataset_inf->GooseSub_ID;  // Goose订阅的序号
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].DataSet_ID = p_GooseSub_dataset_inf->Dataset_ID + 1;  // GooseSub中的数据集点号
        if (tempbool == SWITCH_ON)
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_new = 1;  // 订阅的实时值
        }
        else
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_new = 0;
        }
        if (tempbool_old == SWITCH_ON)
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_old = 1;  // 订阅的以前实时值
        }
        else
        {
            GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].stVal_old = 0;
        }
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ethPort = p_GooseSub_dataset_inf->Rec_Eth_Port_ID;  // 网口序号
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].appId   = p_GooseSub_dataset_inf->GooseSub_Appid;   // APPID
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.A_Func_Slot_Type = pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.B_Slot_ID        = pGooseDataSub->GooseSub_sAddr.B_Slot_ID;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.C_Road_ID        = pGooseDataSub->GooseSub_sAddr.C_Road_ID;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.D_member_ID      = pGooseDataSub->GooseSub_sAddr.D_member_ID;
        GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID].ccd_sAddr.E_GoDataType     = pGooseDataSub->GooseSub_sAddr.E_GoDataType;
        push_GooseSub_report(&GooseSub_record_inf.GsCmdRply[p_GooseSub_dataset_inf->GooseSub_ID], &pGooseDataSub->GooseSub_sAddr, tempbool);  // 压栈

        pRcvAsn1Val->StVal = tempbool;  // 填写录波的实时值
    }
    return TRUE;
}

#endif

// GooseSub断链后设置St、Sq的值
// GooseSub_ID-- GooseSub的序号
// Port_ID -- 网口序号
void GooseSub_break_set_St_Sq(uint32 GooseSub_ID, uint32 Port_ID)
{
    tGooseSubCfg              *p_GooseSub_cfg;
    tGOOSESUB_STSQ_STRUCT     *p_GooseSub_stsq;
    EACH_ETH_PORT_COMM_INF_STRUCT *p_GooseSub_Port_comm_inf;

    p_GooseSub_cfg           = &pii_gooseSub[GooseSub_ID];
    p_GooseSub_stsq          = &gooseSub_stsq[GooseSub_ID];
    p_GooseSub_Port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[GooseSub_ID].each_port_comm_inf;

    if (GooseSub_testunsame.goose_TestValid_double[GooseSub_ID][Port_ID] == SWITCH_ON)
    {                                                                           // GooseSub接收的检修状态
        GooseSub_testunsame.Goose_Test_Flag[GooseSub_ID][Port_ID] = SWITCH_ON;  // 置断链时的检修状态
    }
    else
    {
        GooseSub_testunsame.Goose_Test_Flag[GooseSub_ID][Port_ID] = 0;
    }

    if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // 双网
        // 2个网均断链
        if ((p_GooseSub_Port_comm_inf->CommErr[0] == SWITCH_ON) && (p_GooseSub_Port_comm_inf->CommErr[1] == SWITCH_ON))
        {
            p_GooseSub_stsq->SqNum             = 0;  // 全清0
            p_GooseSub_stsq->StNum             = 0;
            p_GooseSub_stsq->stNum_port_new[0] = 0;
            p_GooseSub_stsq->sqNum_port_new[0] = 0;
            p_GooseSub_stsq->stNum_port_new[1] = 0;
            p_GooseSub_stsq->sqNum_port_new[1] = 0;
#ifdef DO_SLOT_FUNC_RUN
            if (equ_func_define.GooseSub_break_clear_DO_state_flag == SWITCH_ON)
            {  // GOOSE断链收回开出状态
                GooseSub_break_clear_DO_state_prog(GooseSub_ID);
            }
#endif
        }
        // A网断链 B网正常
        else if ((p_GooseSub_Port_comm_inf->CommErr[0] == SWITCH_ON) && (p_GooseSub_Port_comm_inf->CommErr[1] != SWITCH_ON))
        {
            p_GooseSub_stsq->stNum_port_new[0] = p_GooseSub_stsq->stNum_port_new[1];  // B网赋给A网
            p_GooseSub_stsq->sqNum_port_new[0] = p_GooseSub_stsq->sqNum_port_new[1];
            p_GooseSub_stsq->StNum             = p_GooseSub_stsq->stNum_port_new[1];  // 全清0
            p_GooseSub_stsq->SqNum             = p_GooseSub_stsq->sqNum_port_new[1];
        }
        // A网正常 B网断链
        else if ((p_GooseSub_Port_comm_inf->CommErr[0] != SWITCH_ON) && (p_GooseSub_Port_comm_inf->CommErr[1] == SWITCH_ON))
        {
            p_GooseSub_stsq->stNum_port_new[1] = p_GooseSub_stsq->stNum_port_new[0];  // A网赋给B网
            p_GooseSub_stsq->sqNum_port_new[1] = p_GooseSub_stsq->sqNum_port_new[0];
            p_GooseSub_stsq->StNum             = p_GooseSub_stsq->stNum_port_new[0];  // 全清0
            p_GooseSub_stsq->SqNum             = p_GooseSub_stsq->sqNum_port_new[0];
        }
    }
    else
    {                                                  // 单网
        p_GooseSub_stsq->SqNum                   = 0;  // 用于判GOOSE重启,将断链的st、Sq清0
        p_GooseSub_stsq->StNum                   = 0;
        p_GooseSub_stsq->stNum_port_new[Port_ID] = 0;
        p_GooseSub_stsq->sqNum_port_new[Port_ID] = 0;
#ifdef DO_SLOT_FUNC_RUN
        if (equ_func_define.GooseSub_break_clear_DO_state_flag == SWITCH_ON)
        {                                                     // GOOSE断链收回开出状态
            GooseSub_break_clear_DO_state_prog(GooseSub_ID);  // GooseSub断链清开出状态
        }
#endif
    }
}

// GooseSub断链计数，IdleCnt++ in ms int
// 1ms调用一次
// 源程序：void pii_GosComCnt(void)
void pii_GooseSub_Break_Cnt_1ms_int(void)
{
    uint32                     loop_GooseSub;
    uint32                     loop_port;
    uint32                     portnum_ID_2;
    tGooseSubCfg              *p_Goosesub_cfg;
    tGOOSESUB_STSQ_STRUCT     *p_GooseSub_stsq;
    EACH_ETH_PORT_COMM_INF_STRUCT *p_each_eth_port_comm_inf;
#ifdef DO_SLOT_FUNC_RUN
    EACH_ETH_PORT_COMM_INF_STRUCT *p_each_eth_port_comm_inf_qd;
#endif

    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)
    {
        p_Goosesub_cfg = &pii_gooseSub[loop_GooseSub];
        if (p_Goosesub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }

        p_GooseSub_stsq = &gooseSub_stsq[loop_GooseSub];

        if (p_Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {
            portnum_ID_2 = 2;  // 同源双网两个网口
        }
        else
        {
            portnum_ID_2 = 1;  // 单网仅一个网口
        }

        p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_GooseSub].each_port_comm_inf;

        for (loop_port = 0; loop_port < portnum_ID_2; loop_port++)
        {
            if (p_each_eth_port_comm_inf->IdleCnt[loop_port] <= p_GooseSub_stsq->TTLtime[loop_port] * 2)
            {  // cfg->maxDelay若等于5000，则小于5s
                if (p_each_eth_port_comm_inf->storm_Flag[loop_port] != SWITCH_ON)
                {  // 有风暴标志，IdleCnt维持以前的值
                   // //风暴标志没有树立
                    p_each_eth_port_comm_inf->IdleCnt[loop_port] += 1;
                }
            }
            else
            {
                if (p_GooseSub_stsq->TTLtime[loop_port] >= 10000)
                {
                    p_each_eth_port_comm_inf->IdleCnt[loop_port] = p_GooseSub_stsq->TTLtime[loop_port] * 2 + 2;
                }
                else
                {
                    p_each_eth_port_comm_inf->IdleCnt[loop_port] = 20000;
                }
                if ((p_each_eth_port_comm_inf->DataValid[loop_port] == SWITCH_ON)&&(p_each_eth_port_comm_inf->CommErr[loop_port] == SWITCH_ON))                
				{                                                        // 一前没有断链，即数据有效
                    p_each_eth_port_comm_inf->DataValid[loop_port] = 0;      // 将GooseSub数据置无效
                    GooseSub_break_set_St_Sq(loop_GooseSub, loop_port);		 // 清该网口的St、Sq
                }
            }
#ifdef DO_SLOT_FUNC_RUN
            // 启动和出口分开处理
            p_each_eth_port_comm_inf_qd = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_GooseSub].each_port_comm_inf;

            if (p_each_eth_port_comm_inf_qd->IdleCnt[loop_port] <= p_GooseSub_stsq->TTLtime[loop_port] * 2)  // cfg->maxDelay若等于5000，则小于5s
            {
                if (p_each_eth_port_comm_inf_qd->storm_Flag[loop_port] != SWITCH_ON)
                {  // 有风暴标志，IdleCnt维持以前的值
                   // //风暴标志没有树立
                    p_each_eth_port_comm_inf_qd->IdleCnt[loop_port] += 1;
                }
            }
            else
            {
                if (p_GooseSub_stsq->TTLtime[loop_port] >= 10000)
                {
                    p_each_eth_port_comm_inf_qd->IdleCnt[loop_port] = p_GooseSub_stsq->TTLtime[loop_port] * 2 + 2;
                }
                else
                {
                    p_each_eth_port_comm_inf_qd->IdleCnt[loop_port] = 20000;
                }
                if ((p_each_eth_port_comm_inf_qd->DataValid[loop_port] == SWITCH_ON)&&(p_each_eth_port_comm_inf->CommErr[loop_port]==SWITCH_ON))
                {                                                           // 一前没有断链，即数据有效
                    p_each_eth_port_comm_inf_qd->DataValid[loop_port] = 0;      // 将GooseSub数据置无效
                    GooseSub_break_set_St_Sq_qd(loop_GooseSub, loop_port);  // 清该网口的St、Sq
                }
            }
#endif
        }
        if ((p_each_eth_port_comm_inf->DataValid[0] == 0) && (p_each_eth_port_comm_inf->DataValid[1] == 0))
        {
            p_each_eth_port_comm_inf->DataValid_All = 0;  // 2个均为FALSE则断链，收到GooseSub报文后才置有效标志
        }
#ifdef DO_SLOT_FUNC_RUN
        p_each_eth_port_comm_inf_qd = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_GooseSub].each_port_comm_inf;

        if ((p_each_eth_port_comm_inf_qd->DataValid[0] == 0) && (p_each_eth_port_comm_inf_qd->DataValid[1] == 0))
        {
            p_each_eth_port_comm_inf_qd->DataValid_All = 0;  // 2个均为FALSE则断链，收到GooseSub报文后才置有效标志
        }
#endif
    }
}

void push_GooseSub_report(StruGsCmdRply *p_GsCmdRply, CCD_SARRD_STRUCT *p_ccd_sAddr, uint8 value)
{

    EACH_STACK_STRUCT *p_stack;

    p_stack = &all_GooseSub_stack.stack_buff[all_GooseSub_stack.stack_ID];
    memcpy((char *)&p_stack->GsCmdRply.ccd_sAddr, (char *)p_ccd_sAddr, sizeof(CCD_SARRD_STRUCT));
    p_stack->current_value = value;
    memcpy(&p_stack->GsCmdRply, p_GsCmdRply, sizeof(StruGsCmdRply));

    all_GooseSub_stack.stack_ID++;
    if (all_GooseSub_stack.stack_ID >= GOOSESUB_STACK_NUMBER)
    {
        all_GooseSub_stack.stack_ID = GOOSESUB_STACK_NUMBER - 1;
    }
}

// 多个订阅对一个开出查找合适的UTC
void choice_soe_utc_many_sub(UTC_TIME *p_TempUtcTime)
{
/*
    // GoosePub发布的时间戳
    if (((all_GooseSub_stack.GooseSub_utc.qflags & 0x60) == 0x00) && ((all_GooseSub_stack.GooseSub_utc.qflags & 0x1f) <= 10))
    {  // GoosePub发布的时间戳
        memcpy(p_TempUtcTime, &all_GooseSub_stack.GooseSub_utc, sizeof(UTC_TIME));
        return;
    }
*/
//都取本地时间
    memcpy(p_TempUtcTime, &all_GooseSub_stack.GooseSub_locate_utc, sizeof(UTC_TIME));
}

#ifdef DO_SLOT_FUNC_RUN
void pop_GooseSub_report(void)
{
    uint16                   loop_i;
    uint16                   loop_k;
    UTC_TIME                 GooseSub_utc;  // 本地时间戳
    EACH_STACK_STRUCT       *p_stack;
    GOOSESUB_DO_DATA_STRUCT *p_GooseSub_do_data;
    uint8                    slot_ID;
    uint8                    cfg_no;
    uint8                    StVal;
    UTC_TIME                 utc_time;

    if (all_GooseSub_stack.stack_ID == 0)
    {
        return;
    }
    // GooseSub的录波报文处理
    for (loop_i = 0; loop_i < all_GooseSub_stack.stack_ID; loop_i++)
    {
        p_stack = &all_GooseSub_stack.stack_buff[loop_i];
        choice_soe_utc_many_sub(&GooseSub_utc);  // 选取时间戳

		p_stack->GsCmdRply.soc_time = GooseSub_utc.utc_secs;
        p_stack->GsCmdRply.uSec_100 = GooseSub_utc.uSec_100;  

		utc_time.utc_secs = GooseSub_utc.utc_secs;
        utc_time.uSec_100 = GooseSub_utc.uSec_100;

		input_GooseSub_cmd_SOE_inf_prog(&p_stack->GsCmdRply);

        slot_ID            = p_stack->GsCmdRply.ccd_sAddr.B_Slot_ID;  // 插件序号
        cfg_no             = p_stack->GsCmdRply.ccd_sAddr.C_Road_ID;  // 板内序号
        p_GooseSub_do_data = &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[slot_ID][cfg_no];

        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[slot_ID].qd_flag != SWITCH_ON)
        {  // 经启动的开出发送GoosePub报文
            continue;
        }
        // 取或的关系
        StVal = 0;
        for (loop_k = 0; loop_k < p_GooseSub_do_data->mapValueNum; loop_k++)
        {
            if (0 == p_GooseSub_do_data->recValueValid[loop_k])
            {  // 为无效状态，则不判
                continue;
            }
            if (p_GooseSub_do_data->recDataBuf[loop_k].value.StVal == SWITCH_ON)
            {  // 有一个动作则动作
                StVal = SWITCH_ON;
                break;
            }
        }
#ifdef GOOSEPUB_FUNC_RUN
        GoosePub_DO_Ret_From(utc_time, slot_ID, cfg_no, MAIN_CTRL_DO_GOOSESUB_STATE, StVal, 0);  // GooseSub开出变位返校序号
#endif
    }
}
#endif

#ifdef DO_SLOT_FUNC_RUN
// 判断GooseSub转开出插件的是否有更新的状态，如有向开出插件发送开出报文
void pii_DoCmdfillCanBuf_int(void)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT  each_Dio_control_can_socket;
    static uint8                        rptBufF6[MAX_DO_GROUP_CAN_RPT];
    static uint8                        rptBufF7[MAX_DO_GROUP_CAN_RPT];
    uint32                              loop_slot;
    uint32                              loop_road;
    uint32                              loop_group;
    uint32                              loop_map;
    uint32                              temp1, seq, seat;
    GOOSESUB_DO_DATA_STRUCT            *p;
    SLOT_SOE_RECORD_STRUCT              ram_soe_record;
    StruTime                            ram_soe_time;
    UTC_TIME                            locate_utc;  // 本地时间戳
    DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report_buff;

    // 判断开出插件是否开出是否有变位
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {

        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }

        if (all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[loop_slot] != SWITCH_ON)  // 以太网解码引入的变化标志/
        {
            continue;
        }

        tools_monitor_run_inf.base.St_test_inf[TEST_ST_RUN_GOOSESUB_DO_CHANGE_NUMBER]++;  // GooseSub转开出变位次数
        for (loop_group = 0; loop_group < MAX_DO_GROUP_CAN_RPT; loop_group++)
        {
            rptBufF6[loop_group] = 0;  // F6/F7报文发送的是命令不是状态，故缓冲区可以清零，E1报文是状态
            rptBufF7[loop_group] = 0;  // F6/F7报文发送的是命令不是状态，故缓冲区可以清零，E1报文是状态
        }

        for (loop_road = 0; loop_road < MAX_DO_NUM_IN_BOARD; loop_road++)
        {

            p = &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[loop_slot][loop_road];
            if (p->recBufferChg != SWITCH_ON)
            {  // 该通道状态没有发生变化
                continue;
            }
            temp1 = 0;  // 01 = FALSE, 10 = TRUE

            for (loop_map = 0; loop_map < p->mapValueNum; loop_map++)
            {  // 各订阅报文的状态取或的关系
                if ((p->recDataBuf[loop_map].value.StVal != SWITCH_ON) && (p->recDataBuf[loop_map].value.StVal != SWITCH_OFF))
                {
                    p->recValueValid[loop_map] = 0;
                }
                if (p->recDataBuf[loop_map].change_flag == SWITCH_ON)
                {                                             // 只判数据改变的点
                    p->recDataBuf[loop_map].change_flag = 0;  // 清点改变标志
                    if (0 != p->recValueValid[loop_map])
                    {  // 为有效状态
                        if (p->recDataBuf[loop_map].value.StVal == SWITCH_ON)
                        {  // 只要有1个动作，则动作
                            temp1 = SWITCH_ON;
                            break;
                        }
                    }
                }
            }

            if (temp1 != SWITCH_ON)
            {  // 没有跳闸，则判断收回
                temp1 = SWITCH_OFF;
                for (loop_map = 0; loop_map < p->mapValueNum; loop_map++)
                {
                    if (0 != p->recValueValid[loop_map])
                    {  // 为有效状态
                        if (p->recDataBuf[loop_map].value.StVal == SWITCH_ON)
                        {  // 只要有1个动作，则动作
                            temp1 = 0;
                            break;
                        }
                    }
                }
            }

            if (temp1 == 0)
            {  // 没有变化
                continue;
            }

            // 填写non_RAM_soe报文
            if ((temp1 == SWITCH_ON) || ((temp1 == SWITCH_OFF) && (p->recValueBak != temp1)))
            {  // 动作出口, 当前变位后本点的总状态是否变化

                ram_soe_record.soe_type  = DO_OUTPUT_SOE_RECORD_TYPE;  // SOE类型
                ram_soe_record.slot_type = DO_SLOT_A_TYPE;             // 插件类型
                ram_soe_record.slot_ID   = loop_slot + 1;              // 插件序号
                ram_soe_record.can_ID    = loop_slot + 1;              // CAN地址
                ram_soe_record.bak       = 0;
                ram_soe_record.data_ID   = loop_road + 1;   // 数据序号
                ram_soe_record.data_old  = p->recValueBak;  // 以前的数据
                ram_soe_record.data_new  = temp1;           // 新的数据
                locate_utc.utc_secs      = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
                locate_utc.uSec_100      = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
                GooseSub_UtcTime_To_StruTime(&locate_utc, &ram_soe_time);
                non_init_ram_soe_record((uint8 *)&ram_soe_record, &ram_soe_time);  // SOE在ram中录波

                seq  = loop_road / MAX_NUM_IN_F6F7;  // valid: 0 1 2 3 4 < MAX_DO_GROUP_CAN_RPT
                seat = loop_road % MAX_NUM_IN_F6F7;  // valid: 0-7
                switch (p->D_member_ID)
                {
                case DO_OUTPUT_D_MEMBER:
                    if (temp1 == SWITCH_ON)
                    {                                // 动作
                        rptBufF6[seq] |= 1 << seat;  // on
                    }
                    if ((temp1 == SWITCH_OFF) && (p->recValueBak != temp1))
                    {                                // 无效或FALSE均收回，全部按照命令报文处理，无位置报文
                        rptBufF7[seq] |= 1 << seat;  // off
                    }
                    break;

                default:
                    break;
                }
                p->recValueBak = temp1;
            }
            p->recBufferChg = 0;
        }

        for (loop_group = 0; loop_group < MAX_DO_GROUP_CAN_RPT; loop_group++)
        {  // 没有循环发送的需求，且不考虑双位置驱动2个信号的情况
            if (rptBufF6[loop_group])
            {
                p_DO_can_control_queue_report_buff                = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
                each_Dio_control_can_socket.socket_len            = 6;
                p_DO_can_control_queue_report_buff->DO_report_len = 4;
                p_DO_can_control_queue_report_buff->Report_type   = CAN_CODE_INT_DO_REC_OUT_CLOSE;
                p_DO_can_control_queue_report_buff->DO_slot_ID    = loop_slot;
                p_DO_can_control_queue_report_buff->DO_Group_ID   = loop_group;
                p_DO_can_control_queue_report_buff->DO_state      = rptBufF6[loop_group];
                p_DO_can_control_queue_report_buff->sum =
                    sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report_buff->DO_report_len + 1);
                push_GooseSub_send_DIO_control_can_socket_queue(&each_Dio_control_can_socket);
            }
            if (rptBufF7[loop_group])
            {
                p_DO_can_control_queue_report_buff                = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
                each_Dio_control_can_socket.socket_len            = 6;
                p_DO_can_control_queue_report_buff->DO_report_len = 4;
                p_DO_can_control_queue_report_buff->Report_type   = CAN_CODE_INT_DO_REC_OUT_OPEN;
                p_DO_can_control_queue_report_buff->DO_slot_ID    = loop_slot;
                p_DO_can_control_queue_report_buff->DO_Group_ID   = loop_group;
                p_DO_can_control_queue_report_buff->DO_state      = rptBufF7[loop_group];
                p_DO_can_control_queue_report_buff->sum =
                    sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report_buff->DO_report_len + 1);
                push_GooseSub_send_DIO_control_can_socket_queue(&each_Dio_control_can_socket);
            }
        }

        all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[loop_slot] = 0;
    }
}

int8 check_GooseSub_queue_report_ok(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT each_Dio_control_can_socket)
{
    DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report;
    uint8                               cal_sum;

    p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
    if (p_DO_can_control_queue_report->DO_report_len != 4)
    {
        return FALSE;
    }
    if ((p_DO_can_control_queue_report->Report_type != CAN_CODE_INT_DO_REC_OUT_CLOSE) &&
        (p_DO_can_control_queue_report->Report_type != CAN_CODE_INT_DO_REC_OUT_OPEN))
    {
        return FALSE;
    }
    cal_sum = sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report->DO_report_len + 1);
    if (p_DO_can_control_queue_report->sum != cal_sum)
    {
        return FALSE;
    }
    return TRUE;
}

//  开出逻辑处理，向CAN网发送开出命令，及启动命令
void CSDdoQProcess(void)
{
    uint32                              j, dataCome;
    uint8                               tempDoState, tempDoStateLast, temp, tempData;
    uint32                              doChgState[MAX_OR_SEQ_NUM][2];  // tempFrame[1] and tempFrame[2]
    uint8                               DoBrdNo[3];
    uint8                               F6F7Grp;
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT  each_Dio_control_can_socket;
    DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report;
    uint8                               Do_Group_ID;  // 组号
    uint32                              loop_src;
    uint32                              loop_road;
    uint8                               SrcCanID;
    uint8                               DestCanID;
    uint32                              slot_ID;
    UTC_TIME                            GooseSub_utc;

    dataCome = 0;
    F6F7Grp  = 0;

    for (loop_src = 0; loop_src < MAX_OR_SEQ_NUM; loop_src++)
    {
        doChgState[loop_src][0] = SWITCH_OFF;
        doChgState[loop_src][1] = SWITCH_OFF;
        DoBrdNo[loop_src]       = 0;
    }
    choice_soe_utc_many_sub(&GooseSub_utc);  // 选取时间戳

    // GOOSE报文控制命令
    if (pop_GooseSub_send_DIO_control_can_socket_queue(INT_1MS_TASK, &each_Dio_control_can_socket) == TRUE)
    {
        if (check_GooseSub_queue_report_ok(each_Dio_control_can_socket) == TRUE)
        {  // 检查报文正确性
            p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
            DoBrdNo[ETH_OR_SEQ] =
                p_DO_can_control_queue_report->DO_slot_ID;                                    // 插件序号从0开始							//插件序号
            Do_Group_ID = p_DO_can_control_queue_report->DO_Group_ID;                         // 组号从0开始
            if (CAN_CODE_INT_DO_REC_OUT_CLOSE == p_DO_can_control_queue_report->Report_type)  // 报文类型0x01 合
            {
                ST_DIO_RT_data_lib.doStateCSD[ETH_OR_SEQ][DoBrdNo[ETH_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_bak.doStateCSD[ETH_OR_SEQ][DoBrdNo[ETH_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
            }
            if (CAN_CODE_INT_DO_REC_OUT_OPEN == p_DO_can_control_queue_report->Report_type)  // Type 0x02		分
            {
                ST_DIO_RT_data_lib.doStateCSD[ETH_OR_SEQ][DoBrdNo[ETH_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_bak.doStateCSD[ETH_OR_SEQ][DoBrdNo[ETH_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
            }
            doChgState[ETH_OR_SEQ][0] = DoBrdNo[ETH_OR_SEQ];  // 插件序号从0开始
            doChgState[ETH_OR_SEQ][1] = Do_Group_ID;          // 组号，从0开始
            slot_ID                   = DoBrdNo[ETH_OR_SEQ];
            dataCome                  = SWITCH_ON;  // 有新报文标志
        }
    }

    // 工具传动
    if (pop_Tools_send_DIO_control_can_socket_queue(INT_1MS_TASK, &each_Dio_control_can_socket) == TRUE)
    {
        if (check_GooseSub_queue_report_ok(each_Dio_control_can_socket) == TRUE)
        {  // 检查报文正确性
            p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
            DoBrdNo[TOOL_OR_SEQ] =
                p_DO_can_control_queue_report->DO_slot_ID;  // 从0开始									//插件序号
            Do_Group_ID = p_DO_can_control_queue_report->DO_Group_ID;
            if (CAN_CODE_INT_DO_REC_OUT_CLOSE == p_DO_can_control_queue_report->Report_type)  // 报文类型0x01 合
            {
                ST_DIO_RT_data_lib.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_bak.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
            }
            if (CAN_CODE_INT_DO_REC_OUT_OPEN == p_DO_can_control_queue_report->Report_type)  // Type 0x02		分
            {
                // chengenmin 2025-10-20
                ST_DIO_RT_data_lib.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_bak.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
            }
            doChgState[TOOL_OR_SEQ][0] = DoBrdNo[TOOL_OR_SEQ];  // 插件序号，从0开始
            doChgState[TOOL_OR_SEQ][1] = Do_Group_ID;           // 组号，从0开始
            slot_ID                    = DoBrdNo[TOOL_OR_SEQ];  // 插件序号
            dataCome                   = SWITCH_ON;             // 有新报文标志
        }
    }
#ifdef	OP_SLOT_FUNC_RUN
//逻辑出口
    if (pop_Logic_send_DIO_control_can_socket_queue(INT_1MS_TASK, &each_Dio_control_can_socket) == TRUE)
    {
        if (check_GooseSub_queue_report_ok(each_Dio_control_can_socket) == TRUE)
        {  // 检查报文正确性
            p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
            DoBrdNo[LOGIC_OR_SEQ] =
                p_DO_can_control_queue_report->DO_slot_ID;  // 从0开始									//插件序号
            Do_Group_ID = p_DO_can_control_queue_report->DO_Group_ID;
            if (CAN_CODE_INT_DO_REC_OUT_CLOSE == p_DO_can_control_queue_report->Report_type)  // 报文类型0x01 合
            {
                ST_DIO_RT_data_lib.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_bak.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
            }
            if (CAN_CODE_INT_DO_REC_OUT_OPEN == p_DO_can_control_queue_report->Report_type)  // Type 0x02		分
            {
                // chengenmin 2025-10-20
                ST_DIO_RT_data_lib.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_bak.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
            }
            doChgState[LOGIC_OR_SEQ][0] = DoBrdNo[LOGIC_OR_SEQ];  // 插件序号，从0开始
            doChgState[LOGIC_OR_SEQ][1] = Do_Group_ID;           // 组号，从0开始
            slot_ID                    = DoBrdNo[LOGIC_OR_SEQ];  // 插件序号
            dataCome                   = SWITCH_ON;             // 有新报文标志
        }
    }
#endif
    //	 或逻辑驱动继电器，每次只读取各队列的一个命令
    if (dataCome != SWITCH_ON)
    {  // 是否有新报文
        return;
    }
    for (loop_src = 0; loop_src < MAX_OR_SEQ_NUM; loop_src++)  // 扫描所有队列输入
    {
        if ((doChgState[loop_src][0] < MAX_DOCPU_NUM) && (doChgState[loop_src][1] < 2))
        {  // 只要有任一CPU序号和组号不为SWITCH_OFF，表示本队列有新F6F7报文
            tempDoState = 0;
            for (j = 0; j < MAX_OR_SEQ_NUM; j++)
            {  // 每个队列新输入都要或上此前所有队列输入
                tempDoState |=
                    ST_DIO_RT_data_lib.doStateCSD[j][doChgState[loop_src][0]][doChgState[loop_src][1]];  // tempDoState记录当前所有命令运算后的命令结果
            }
            tempDoStateLast = ST_DIO_RT_data_lib.total_doStateCSD[doChgState[loop_src][0]][doChgState[loop_src][1]];  // 历史总状态

            if (tempDoState != tempDoStateLast)  // 对比记忆
            {
                temp = tempDoStateLast & tempDoState;
                if (tempDoState > temp)
                {
                    tempData = tempDoState - temp;  // tempData用于比较跳闸命令变化
                    if (0 == doChgState[loop_src][1])
                    {  // 为第1组开出
                        for (loop_road = 0; loop_road < 8; loop_road++)
                        {
                            if (tempData & (1 << loop_road))
                            {  // 跳闸命令转化为跳闸矩阵
#ifdef MMI_SLOT_FUNC_RUN
                                GooseSubCmd_Led_State[doChgState[loop_src][0]][loop_road] = SWITCH_ON;
#endif
#ifdef	GOOSEPUB_FUNC_RUN
                                GoosePub_DO_Ret_From(GooseSub_utc, slot_ID, loop_road, MAIN_CTRL_DO_OUTPUT_STATE, SWITCH_ON, 0);
#endif
                                F6F7Grp = 1;
                            }
                        }
                    }

                    if (1 == doChgState[loop_src][1])
                    {  // 为第2组开出
                        for (loop_road = 0; loop_road < MAX_DO_NUM_IN_BOARD - 8; loop_road++)
                        {
                            if (tempData & (1 << loop_road))
                            {  // 跳闸命令转化为跳闸矩阵
#ifdef MMI_SLOT_FUNC_RUN
                                GooseSubCmd_Led_State[doChgState[loop_src][0]][loop_road + 8] = SWITCH_ON;
#endif
#ifdef	GOOSEPUB_FUNC_RUN
                                GoosePub_DO_Ret_From(GooseSub_utc, slot_ID, loop_road + 8, MAIN_CTRL_DO_OUTPUT_STATE, SWITCH_ON, 0);
#endif
                                F6F7Grp = 2;
                            }
                        }
                    }
#ifdef	DO_SLOT_FUNC_RUN
                    F6F7Seq[doChgState[loop_src][0]]++;  // 序号
                    if (F6F7Seq[doChgState[loop_src][0]] >= 255)
                    {
                        F6F7Seq[doChgState[loop_src][0]] = 2;
                    }

                    SrcCanID  = ST_MAIN_CTRL_CORE1_CAN_ID;
                    DestCanID = doChgState[loop_src][0] + DO_BASE_CAN_ID;
                    Send_Do_Start(F6F7Seq[doChgState[loop_src][0]], F6F7Grp, tempData, SrcCanID, DestCanID);
                    Mctrl_Send_Do_soe(F6F7Grp, tempDoState, tempDoStateLast, DestCanID, SWITCH_ON);
#endif
                }

                if (tempDoStateLast > temp)  // 判跳闸收回
                {
                    tempData = tempDoStateLast - temp;
                    if (0 == doChgState[loop_src][1])
                    {  // 为第1组开出
                        for (loop_road = 0; loop_road < 8; loop_road++)
                        {  // 点跳合闸灯
                            if (tempData & (1 << loop_road))
                            {
#ifdef MMI_SLOT_FUNC_RUN
                                GooseSubCmd_Led_State[doChgState[loop_src][0]][loop_road] = 0;
#endif

#ifdef	GOOSEPUB_FUNC_RUN
                                GoosePub_DO_Ret_From(GooseSub_utc, slot_ID, loop_road, MAIN_CTRL_DO_OUTPUT_STATE, SWITCH_OFF, 0);
#endif
                                F6F7Grp = 1;
                            }
                        }
                    }
                    if (1 == doChgState[loop_src][1])
                    {  // 为第2组开出
                        for (loop_road = 0; loop_road < MAX_DO_NUM_IN_BOARD - 8; loop_road++)
                        {
                            if (tempData & (1 << loop_road))
                            {  // 跳闸命令转化为跳闸矩阵
#ifdef MMI_SLOT_FUNC_RUN
                                GooseSubCmd_Led_State[doChgState[loop_src][0]][loop_road + 8] = 0;
#endif
#ifdef	GOOSEPUB_FUNC_RUN
                                GoosePub_DO_Ret_From(GooseSub_utc, slot_ID, loop_road + 8, MAIN_CTRL_DO_OUTPUT_STATE, SWITCH_OFF, 0);
#endif
                                F6F7Grp = 2;
                            }
                        }
                    }
#ifdef	DO_SLOT_FUNC_RUN
                    if (0 != tempData)
                    {
                        F6F7Seq[doChgState[loop_src][0]]++;
                        if (F6F7Seq[doChgState[loop_src][0]] >= 255)
                        {
                            F6F7Seq[doChgState[loop_src][0]] = 2;
                        }
                        SrcCanID  = ST_MAIN_CTRL_CORE1_CAN_ID;
                        DestCanID = doChgState[loop_src][0] + DO_BASE_CAN_ID;
                        Send_Do_Reset(F6F7Seq[doChgState[loop_src][0]], F6F7Grp, tempData, SrcCanID, DestCanID);
                        Mctrl_Send_Do_soe(F6F7Grp, tempDoState, tempDoStateLast, DestCanID, SWITCH_OFF);
                    }
#endif
                }
                ST_DIO_RT_data_lib.total_doStateCSD[doChgState[loop_src][0]][doChgState[loop_src][1]]     = tempDoState;  // Refresh Last
                ST_DIO_RT_data_lib_bak.total_doStateCSD[doChgState[loop_src][0]][doChgState[loop_src][1]] = tempDoState;  // Refresh Last
            }
        }
    }
}

#endif

#ifdef	CPU_PLATFORM_TI6442	
// 判断GooseSub虚拟遥信是否变位
void pii_Virtual_Do_Comm_CanBuf(void)
{
    uint32                   loop_road;
    uint32                   loop_map;
    uint32                   temp1;
    GOOSESUB_DO_DATA_STRUCT *p_GooseSub_DO_Data;

    // 判断虚拟开出插件是否开出是否有变位
    if (all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_Datachg_flag != SWITCH_ON)  // 以太网解码引入的变化标志/
    {
        return;
    }

    tools_monitor_run_inf.base.St_test_inf[TEST_ST_RUN_GOOSESUB_DO_CHANGE_NUMBER]++;  // GooseSub转开出变位次数

    for (loop_road = 0; loop_road < MAX_DO_NUM_IN_BOARD; loop_road++)
    {
        p_GooseSub_DO_Data = &all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_dataBuffer[loop_road];
        if (p_GooseSub_DO_Data->recBufferChg != SWITCH_ON)
        {  // 该通道状态没有发生变化
            continue;
        }
        temp1 = 0;

        for (loop_map = 0; loop_map < p_GooseSub_DO_Data->mapValueNum; loop_map++)
        {  // 各订阅报文的状态取或的关系
            if ((p_GooseSub_DO_Data->recDataBuf[loop_map].value.StVal != SWITCH_ON) &&
                (p_GooseSub_DO_Data->recDataBuf[loop_map].value.StVal != SWITCH_OFF))
            {
                p_GooseSub_DO_Data->recValueValid[loop_map] = 0;
            }
            if (p_GooseSub_DO_Data->recDataBuf[loop_map].change_flag == SWITCH_ON)
            {                                                              // 只判数据改变的点
                p_GooseSub_DO_Data->recDataBuf[loop_map].change_flag = 0;  // 清点改变标志
                if (0 != p_GooseSub_DO_Data->recValueValid[loop_map])
                {  // 为有效状态
                    if (p_GooseSub_DO_Data->recDataBuf[loop_map].value.StVal == SWITCH_ON)
                    {  
                        temp1 = SWITCH_ON;				//有动作
                        break;
                    }
                }
            }
        }

        if (temp1 != SWITCH_ON)						//没有动作的点，则收回
        { 
            temp1 = SWITCH_OFF;
            for (loop_map = 0; loop_map < p_GooseSub_DO_Data->mapValueNum; loop_map++)
            {
                if (0 != p_GooseSub_DO_Data->recValueValid[loop_map])
                {												// 为有效状态
                    if (p_GooseSub_DO_Data->recDataBuf[loop_map].value.StVal == SWITCH_ON)
                    {										// 只要有1个动作，则动作
                        temp1 = 0;
                        break;
                    }
                }
            }
        }

        if (temp1 == 0)
        {  // 没有变化
            continue;
        }

        if (p_GooseSub_DO_Data->recValueBak != temp1)		//发生变化，且为高电平才复位
        {  
			if(loop_road == 0)			//远方复归
			{
				if(temp1 == SWITCH_ON)
				{														// 第0点为GooseSub复归装置GooseSub订阅点               
					all_resetcmd_flag.g_u8RstFlag_Mst[GOOSESUB_RST] = SWITCH_ON;			//置复位标志                
					if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_GOOSESUB_RST]!=SWITCH_ON)
					{
						if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]!=SWITCH_ON)
						{
							all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_ALL_RST]=SWITCH_ON;
							all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_ALL_RST]=SWITCH_ON;			//状态改变
						}
						all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_GOOSESUB_RST]=SWITCH_ON;
						all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_GOOSESUB_RST]=SWITCH_ON;
					}
				}
				else
				{
					if(all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_GOOSESUB_RST]!=0)
					{
						all_Equ_Logic_inf.Equ_Logic_state[EQU_LOGIC_GOOSESUB_RST]=0;
						all_Equ_Logic_inf.Equ_Logic_statechg[EQU_LOGIC_GOOSESUB_RST]=SWITCH_ON;
						all_Equ_Logic_inf.Equ_Rst_set_flag=SWITCH_ON;
						all_Equ_Logic_inf.Equ_Rst_Logic_clear_delay_100ms=0;				//10秒后清复归标志
					}
				}
			}
        }
		
        p_GooseSub_DO_Data->recBufferChg = 0;
        p_GooseSub_DO_Data->recValueBak  = temp1;
    }

    all_rt_GooseSub_data_lib.GooseSub_Comm_Virtual_Do_Datachg_flag = 0;
}
#endif

// GooseSub断链恢复,收到Goose帧后 恢复
//	GooseSub_ID:	订阅 的数据集序号；
//	goose_id：   GooseSub 在INI的序号
void pii_GooseSub_Com_Restore_Update(int GooseSub_ID, int Port_ID_2, tGooseSubCfg *p_cfg)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[GooseSub_ID];

    if (p_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // 该订阅为同源双网
        p_each_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[Port_ID_2] = 0;
    }
    else
    {
        p_each_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 0;
    }
}
// ##############################################################################################################
//			GooseSub告警程序区
// ##############################################################################################################
// 判断GooseSub数据集是否出错
void GooseSub_dataSet_Alm_prog(void)
{
    tGooseSubCfg                 *p_GooseSub_cfg;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Alm_inf;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    uint32                        loop_Goose;
    uint32                        loop_net;
    uint8                         alm_flag, vport;
    uint32                        life_time_ms;
    uint32                        GooseSub_Net_number;

    // 检查GooseSub数据集是否一致
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_DataSet_alm_inf;
        p_GooseSub_stsq    = &gooseSub_stsq[loop_Goose];
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {  // 考虑双网
            if (loop_net == 0)
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_A;
            }
            else
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_B;
            }
            life_time_ms = 2 * p_GooseSub_stsq->TTLtime[loop_net];
            if (life_time_ms < 20000)
            {
                life_time_ms = 20000;
            }
            life_time_ms = life_time_ms / 1000;
            p_GooseSub_Alm_inf->alm_no_err_time[loop_net]++;
            if (p_GooseSub_Alm_inf->alm_no_err_time[loop_net] > life_time_ms)
            {  // 20秒没有告警
                p_GooseSub_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
                if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
                {
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_REC_DATA_ERR_ALM, vport, 0);  // 填写告警报文
                }
                p_GooseSub_Alm_inf->alm_flag_new[loop_net] = 0;  // 清告警
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = 0;
            }
            if ((p_GooseSub_Alm_inf->alm_flag_new[loop_net] == SWITCH_ON) && (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == 0))
            {
                pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_REC_DATA_ERR_ALM, vport, 1);  // 填写告警报文
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = SWITCH_ON;
            }
        }
    }
    alm_flag = 0;
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_DataSet_alm_inf;

        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
            {
                alm_flag = SWITCH_ON;
                break;
            }
            if (alm_flag == SWITCH_ON)
            {
                break;
            }
        }
    }
    if (alm_flag == SWITCH_ON)
    {
        if (DevAlmState[COM_GOOSESUB_REC_DATA_ERR_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_GOOSESUB_REC_DATA_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_GOOSESUB_REC_DATA_ERR_ALM] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState[COM_GOOSESUB_REC_DATA_ERR_ALM] != 0)
        {
            DevAlmState[COM_GOOSESUB_REC_DATA_ERR_ALM]    = 0;
            DevAlmStateChg[COM_GOOSESUB_REC_DATA_ERR_ALM] = SWITCH_ON;
        }
    }
}

// 判定GooseSub的St、Sq异常
void GooseSub_st_sq_Alm_prog(void)
{
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_St_Sq_Alm_inf;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_St_Alm_inf;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    tGooseSubCfg                 *p_GooseSub_cfg;
    uint32                        loop_Goose;
    uint32                        loop_net;
    uint8                         alm_flag, vport;
    uint32                        life_time_ms;
    uint32                        GooseSub_Net_number;

    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_St_Sq_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_St_Sq_Alm_inf;
        p_GooseSub_St_Alm_inf    = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_St_Alm_inf;
        p_GooseSub_stsq          = &gooseSub_stsq[loop_Goose];
        alm_flag                 = 0;  // 告警标志
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            p_GooseSub_St_Sq_Alm_inf->alm_no_err_time[loop_net]++;
            p_GooseSub_St_Alm_inf->alm_no_err_time[loop_net]++;
            if (loop_net == 0)
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_A;
            }
            else
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_B;
            }
            life_time_ms = 2 * p_GooseSub_stsq->TTLtime[loop_net];
            if (life_time_ms < 20000)
            {
                life_time_ms = 20000;
            }
            life_time_ms = life_time_ms / 1000;
            if (p_GooseSub_St_Sq_Alm_inf->alm_no_err_time[loop_net] > life_time_ms)
            {  // 20秒没有告警
                p_GooseSub_St_Sq_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
                p_GooseSub_St_Sq_Alm_inf->alm_flag_new[loop_net]    = 0;  // 清告警标志
            }
            else
            {
                alm_flag = SWITCH_ON;
            }

            if (p_GooseSub_St_Alm_inf->alm_no_err_time[loop_net] > life_time_ms)
            {  // 20秒没有告警
                p_GooseSub_St_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
                p_GooseSub_St_Alm_inf->alm_flag_new[loop_net]    = 0;  // 清告警标志
            }
            else
            {
                alm_flag = SWITCH_ON;
            }

            if (alm_flag == SWITCH_ON)
            {  // 现在总的有告警
                if (p_GooseSub_St_Sq_Alm_inf->alm_flag_old[loop_net] == 0)
                {                                                                                         // 总告警状态以前没有告警，现在有告警
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM, vport , 1);  // 填写告警报文
                }
                p_GooseSub_St_Sq_Alm_inf->alm_flag_old[loop_net] = SWITCH_ON;
            }
            else
            {  // 现在总的无告警
                if (p_GooseSub_St_Sq_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
                {                                                                                         // 总告警状态以前有告警，现在没有告警
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM, vport , 0);  // 填写告警报文
                }
                p_GooseSub_St_Sq_Alm_inf->alm_flag_old[loop_net] = 0;
            }
        }
    }

    alm_flag = 0;  // 置告警监视标志
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_St_Sq_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_St_Sq_Alm_inf;
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_GooseSub_St_Sq_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
            {
                alm_flag = SWITCH_ON;
                break;
            }
            if (alm_flag == SWITCH_ON)
            {
                break;
            }
        }
    }

    if (alm_flag == SWITCH_ON)
    {
        if (DevAlmState[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM] != 0)
        {
            DevAlmState[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM]    = 0;
            DevAlmStateChg[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM] = SWITCH_ON;
        }
    }
}

// 判断GooseSub网络风暴
void GooseSub_net_storm_Alm_prog(void)
{
    tGooseSubCfg                 *p_GooseSub_cfg;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Alm_inf;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    uint32                        loop_Goose;
    uint32                        loop_net;
    uint8                         alm_flag, vport;
    uint32                        life_time_ms;
    uint32                        GooseSub_Net_number;

    // 检查GooseSub数据集是否一致
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_Net_Storm_Alm_inf;
        p_GooseSub_stsq    = &gooseSub_stsq[loop_Goose];
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {  // 考虑双网
            if (loop_net == 0)
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_A;
            }
            else
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_B;
            }
            life_time_ms = 2 * p_GooseSub_stsq->TTLtime[loop_net];
            if (life_time_ms < 20000)
            {
                life_time_ms = 20000;
            }
            life_time_ms = life_time_ms / 1000;
            p_GooseSub_Alm_inf->alm_no_err_time[loop_net]++;
            if (p_GooseSub_Alm_inf->alm_no_err_time[loop_net] > life_time_ms)
            {  // 20秒没有告警
                p_GooseSub_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
                if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
                {
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_NET_STORM_ALM, vport, 0);  // 填写告警报文
                }
                p_GooseSub_Alm_inf->alm_flag_new[loop_net] = 0;  // 清告警
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = 0;
            }
            if ((p_GooseSub_Alm_inf->alm_flag_new[loop_net] == SWITCH_ON) && (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == 0))
            {
                pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_NET_STORM_ALM, vport, 1);  // 填写告警报文
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = SWITCH_ON;
            }
        }
    }
    alm_flag = 0;
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_Net_Storm_Alm_inf;
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
            {
                alm_flag = SWITCH_ON;
                break;
            }
            if (alm_flag == SWITCH_ON)
            {
                break;
            }
        }
    }
    if (alm_flag == SWITCH_ON)								//已有网络风暴
    {
		
		tools_monitor_run_inf.base.st_alarm_state_flag |= (1<<ST_RUN_ALARM_GOOSESUB_NET_STORM_ALM);	//置风暴告警标志
        if (DevAlmState[COM_GOOSESUB_NET_STORM_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_GOOSESUB_NET_STORM_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_GOOSESUB_NET_STORM_ALM] = SWITCH_ON;
        }
    }
    else
    {
		tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1<<ST_RUN_ALARM_GOOSESUB_NET_STORM_ALM);		//清风暴告警标志
        if (DevAlmState[COM_GOOSESUB_NET_STORM_ALM] != 0)
        {
            DevAlmState[COM_GOOSESUB_NET_STORM_ALM]    = 0;
            DevAlmStateChg[COM_GOOSESUB_NET_STORM_ALM] = SWITCH_ON;
        }
    }
}

// GooseSub接收配置错
void GooseSub_RcvCfgErr_Alm_prog(void)
{
    tGooseSubCfg                 *p_GooseSub_cfg;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Alm_inf;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    uint32                        loop_Goose;
    uint32                        loop_net;
    uint8                         alm_flag, vport;
    uint32                        life_time_ms;
    uint32                        GooseSub_Net_number;

    // 检查GooseSub数据集是否一致
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }
        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_RcvCfg_err_inf;
        p_GooseSub_stsq    = &gooseSub_stsq[loop_Goose];
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {  // 考虑双网
            if (loop_net == 0)
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_A;
            }
            else
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_B;
            }
            life_time_ms = 2 * p_GooseSub_stsq->TTLtime[loop_net];
            if (life_time_ms < 20000)
            {
                life_time_ms = 20000;
            }
            life_time_ms = life_time_ms / 1000;
            p_GooseSub_Alm_inf->alm_no_err_time[loop_net]++;
            if (p_GooseSub_Alm_inf->alm_no_err_time[loop_net] > life_time_ms)
            {  // 20秒没有告警
                p_GooseSub_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
                if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
                {
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_RCVCFG_ERR_ALM, vport, 0);  // 填写告警报文
                }
                p_GooseSub_Alm_inf->alm_flag_new[loop_net] = 0;  // 清告警
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = 0;
            }
            if ((p_GooseSub_Alm_inf->alm_flag_new[loop_net] == SWITCH_ON) && (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == 0))
            {
                pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_RCVCFG_ERR_ALM, vport, 1);  // 填写告警报文
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = SWITCH_ON;
            }
        }
    }
    alm_flag = 0;
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }

        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_RcvCfg_err_inf;
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
            {
                alm_flag = SWITCH_ON;
                break;
            }
        }
        if (alm_flag == SWITCH_ON)
        {
            break;
        }
    }
    if (alm_flag == SWITCH_ON)
    {
        if (DevAlmState[COM_GOOSESUB_RCVCFG_ERR_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_GOOSESUB_RCVCFG_ERR_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_GOOSESUB_RCVCFG_ERR_ALM] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState[COM_GOOSESUB_RCVCFG_ERR_ALM] != 0)
        {
            DevAlmState[COM_GOOSESUB_RCVCFG_ERR_ALM]    = 0;
            DevAlmStateChg[COM_GOOSESUB_RCVCFG_ERR_ALM] = SWITCH_ON;
        }
    }
}

// GooseSub接收检修不一致告警
void GooseSub_Test_unsame_Alm_prog_1s(void)
{
    tGooseSubCfg                 *p_GooseSub_cfg;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Test_unsame_Alm_inf;
    EACH_ETH_PORT_COMM_INF_STRUCT    *p_each_eth_port_comm_inf;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    uint32                        loop_Goose;
    uint32                        loop_net;
    uint8                         alm_flag, vport;
    uint32                        life_time_s;
    uint32                        GooseSub_Net_number;

    // 检查GooseSub检修不一致
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }

        p_GooseSub_Test_unsame_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_test_unsame_alm_inf;
        p_GooseSub_stsq                = &gooseSub_stsq[loop_Goose];
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {  // 考虑双网
            life_time_s = 2 * p_GooseSub_stsq->TTLtime[loop_net];
            if (life_time_s < 20000)
            {
                life_time_s = 20000;
            }
            life_time_s = life_time_s / 1000;
            if (equ_func_define.GooseSub_break_clear_Check_not_same_flag != SWITCH_ON)
            {  // 如没有投入GooseSub断链清检修不一致标志
                // 则GooseSub断链后保持现状,不再判检修不一致
                p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_Goose].each_port_comm_inf;
                if (p_each_eth_port_comm_inf->CommErr[loop_net] == SWITCH_ON)
                {  // GooseSub断链
                    continue;
                }
            }
            else
            {  // 否则断链后清检修不一致
                p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_Goose].each_port_comm_inf;
                if (p_each_eth_port_comm_inf->CommErr[loop_net] == SWITCH_ON)
                {  // GooseSub断链
                    p_GooseSub_Test_unsame_Alm_inf->alm_flag_new[loop_net]    = 0;
                    p_GooseSub_Test_unsame_Alm_inf->alm_no_err_time[loop_net] = life_time_s + 2;
                }
            }
            if (loop_net == 0)
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_A;
            }
            else
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_B;
            }
            p_GooseSub_Test_unsame_Alm_inf->alm_no_err_time[loop_net]++;

            if (p_GooseSub_Test_unsame_Alm_inf->alm_no_err_time[loop_net] > life_time_s)
            {  // 20秒没有告警
                p_GooseSub_Test_unsame_Alm_inf->alm_no_err_time[loop_net] = life_time_s + 2;
                if (p_GooseSub_Test_unsame_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
                {
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_TEST_UNSAME_ALM, vport, 0);  // 填写告警报文
                }
                p_GooseSub_Test_unsame_Alm_inf->alm_flag_new[loop_net] = 0;  // 清告警
                p_GooseSub_Test_unsame_Alm_inf->alm_flag_old[loop_net] = 0;
            }
            if ((p_GooseSub_Test_unsame_Alm_inf->alm_flag_new[loop_net] == SWITCH_ON) &&
                (p_GooseSub_Test_unsame_Alm_inf->alm_flag_old[loop_net] == 0))
            {
                pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_TEST_UNSAME_ALM, vport, 1);  // 填写告警报文
                p_GooseSub_Test_unsame_Alm_inf->alm_flag_old[loop_net] = SWITCH_ON;
            }
        }
    }
    alm_flag = 0;
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }

        p_GooseSub_Test_unsame_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].GooseSub_test_unsame_alm_inf;
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_GooseSub_Test_unsame_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
            {
                alm_flag = SWITCH_ON;
                break;
            }
            if (alm_flag == SWITCH_ON)
            {
                break;
            }
        }
    }
    if (alm_flag == SWITCH_ON)
    {
        if (DevAlmState[COM_GOOSESUB_TEST_UNSAME_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_GOOSESUB_TEST_UNSAME_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_GOOSESUB_TEST_UNSAME_ALM] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState[COM_GOOSESUB_TEST_UNSAME_ALM] != 0)
        {
            DevAlmState[COM_GOOSESUB_TEST_UNSAME_ALM]    = 0;
            DevAlmStateChg[COM_GOOSESUB_TEST_UNSAME_ALM] = SWITCH_ON;
        }
    }

    // 检修不一致
    alm_flag = 0;
    if (DevAlmState[COM_GOOSESUB_TEST_UNSAME_ALM] == SWITCH_ON)
    {  // 检修不一致
        alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_QD_GOOSESUB_TEST_UNSAME_ALM] == SWITCH_ON)
    {  // 检修不一致
        alm_flag = SWITCH_ON;
    }

    if (alm_flag == SWITCH_ON)
    {  // GooseSub检修不一致告警
		if(DevAlmState[RUN_TEST_UNSAME_ALL_ALM]!=SWITCH_ON){				//检修不一致总
			DevAlmState[RUN_TEST_UNSAME_ALL_ALM]=SWITCH_ON;
			DevAlmStateChg[RUN_TEST_UNSAME_ALL_ALM]=SWITCH_ON;
		}	
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_GOOSESUB_TEST_UNSAME_ALM);
    }
    else
    {
		if(DevAlmState[RUN_TEST_UNSAME_ALL_ALM]!=0){				//检修不一致总
			DevAlmState[RUN_TEST_UNSAME_ALL_ALM]=0;
			DevAlmStateChg[RUN_TEST_UNSAME_ALL_ALM]=SWITCH_ON;
		}
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_GOOSESUB_TEST_UNSAME_ALM);
    }
}

// GooseSub断链告警
void GooseSub_Break_Alm_prog_100ms(void)
{
    EACH_ETH_PORT_COMM_INF_STRUCT *p_each_eth_port_comm_inf;
    tGOOSESUB_STSQ_STRUCT     *p_GooseSub_stsq;
    tGooseSubCfg              *p_GooseSub_cfg;
    uint32                     loop_Goose;
    uint32                     loop_net;
    uint8                      vport;
    uint32                     GooseSub_Net_number;
    uint32                     GooseSub_alm_flag;
    uint32                     GoosePub_alm_flag;
    INPUT_ALM_REPORT_INF_STRUCT   Alm_Report_inf;
    int8                       param[50];
	uint32						alm_flag;

	EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_Goose_comm_state_monitor_inf;

    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {
            continue;
        }
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }

        p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_Goose].each_port_comm_inf;
        p_GooseSub_stsq      = &gooseSub_stsq[loop_Goose];

        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {  // 考虑双网
            if (loop_net == 0)
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_A;
            }
            else
            {
                vport = p_GooseSub_cfg->Goosesub_net.GcbVport_B;
            }
            // 断链或生存时间=0
            if ((p_each_eth_port_comm_inf->IdleCnt[loop_net] > p_GooseSub_stsq->TTLtime[loop_net] * 2) ||
                (p_each_eth_port_comm_inf->TTLtime_0_flag[loop_net] == SWITCH_ON))
            {  // 断链
                if (p_each_eth_port_comm_inf->CommErr[loop_net] != SWITCH_ON)
                {  // 以前没有断链
                    p_each_eth_port_comm_inf->CommErr[loop_net] = SWITCH_ON;
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_ALL_BREAK_ALM, vport, 1);  // 填写告警报文
                }
            }
            else
            {  // 没有断链
                if (p_each_eth_port_comm_inf->CommErr[loop_net] == SWITCH_ON)
                {  // 以前断链
                    p_each_eth_port_comm_inf->CommErr[loop_net] = 0;
                    pii_GooseSubWarnInf(loop_Goose, COM_GOOSESUB_ALL_BREAK_ALM, vport, 0);  // 填写告警报文
                }
            }
#ifdef RELAY_MMS_FUNC_RUN
            //chengenmin 2025-12-25
            //断链 虚DI
            if (MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_Goose*8 +2+loop_net].val != p_each_eth_port_comm_inf->CommErr[loop_net])
            {
                MMS_RT_data_lib.Virtual_GooseSub_DI_Boolean_State[0][loop_Goose*8 +2+loop_net].val = p_each_eth_port_comm_inf->CommErr[loop_net];
                Relay_mms_run_inf.change_send_Relay_mms_DI_Sub_flag = SWITCH_ON;
            }
#endif
        }
    }
    // 判GooseSub断链
    GooseSub_alm_flag = 0;
    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_SINGLE_NET)
        {  // 为单网
            GooseSub_Net_number = 1;
        }
        else
        {
            GooseSub_Net_number = 2;
        }

        p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_Goose].each_port_comm_inf;

        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_each_eth_port_comm_inf->CommErr[loop_net] == SWITCH_ON)
            {
                GooseSub_alm_flag = SWITCH_ON;
                break;
            }
            if (GooseSub_alm_flag == SWITCH_ON)
            {
                break;
            }
        }
    }
    if (GooseSub_alm_flag == SWITCH_ON)
    {

        if (DevAlmState[COM_GOOSESUB_ALL_BREAK_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_GOOSESUB_ALL_BREAK_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_GOOSESUB_ALL_BREAK_ALM] = SWITCH_ON;
        }
    }
    else
    {

        if (DevAlmState[COM_GOOSESUB_ALL_BREAK_ALM] != 0)
        {
            DevAlmState[COM_GOOSESUB_ALL_BREAK_ALM]    = 0;
            DevAlmStateChg[COM_GOOSESUB_ALL_BREAK_ALM] = SWITCH_ON;
        }
    }

    // 判断GooseSub断链
    GooseSub_alm_flag = 0;
    if (DevAlmState[COM_GOOSESUB_ALL_BREAK_ALM] == SWITCH_ON)
    {  // GooseSub断链
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_QD_GOOSESUB_BREAK_ALM] == SWITCH_ON)
    {  // GOOSESUB启动断链
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (GooseSub_alm_flag == SWITCH_ON)
    {
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_GOOSESUB_BREAK_ALM);
    }
    else
    {
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_GOOSESUB_BREAK_ALM);
    }
#ifdef	GOOSEPUB_FUNC_RUN
//判断GoosePub出错次数是否发生变化
	if(all_ccd_GoosePub_inf.all_GoosePub_number>0)
	{
		alm_flag=0;
		tools_monitor_run_inf.GoosePub_Alm_delay_100ms++;
		p_Goose_comm_state_monitor_inf =&all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf_common;
		if(p_Goose_comm_state_monitor_inf->send_socket_err_number_old!=p_Goose_comm_state_monitor_inf->send_socket_err_number)
		{
			alm_flag = SWITCH_ON;
			p_Goose_comm_state_monitor_inf->send_socket_err_number_old=p_Goose_comm_state_monitor_inf->send_socket_err_number;
		}

		for(loop_Goose=0;loop_Goose<PII_MAX_GOOSE_PUB_NUM;loop_Goose++)
		{
			p_Goose_comm_state_monitor_inf =&all_comm_state_monitor_inf.GoosePub_comm_state_monitor_inf[loop_Goose];
			if(p_Goose_comm_state_monitor_inf->cfg_flag!=SWITCH_ON)
			{
				continue;
			}
			if(p_Goose_comm_state_monitor_inf->send_socket_err_number!=p_Goose_comm_state_monitor_inf->send_socket_err_number_old)
			{
				p_Goose_comm_state_monitor_inf->send_socket_err_number_old=p_Goose_comm_state_monitor_inf->send_socket_err_number;
				alm_flag = SWITCH_ON;
			}
		}

		if(alm_flag==SWITCH_ON)
		{
			tools_monitor_run_inf.GoosePub_Alm_delay_100ms=0;
			DevAlmState[COM_GOOSEPUB_ERR_NUMBER_ALM] = SWITCH_ON;
		}
		else			//连续10秒没有增加则清楚标志
		{
			if(tools_monitor_run_inf.GoosePub_Alm_delay_100ms>=110)		//11秒
			{
				tools_monitor_run_inf.GoosePub_Alm_delay_100ms=120;
				DevAlmState[COM_GOOSEPUB_ERR_NUMBER_ALM] =0;
			}
		}
	}
#endif

//判断GooseSub出错次数是否发生变化

	if(all_ccd_GooseSub_inf.GooseSub_number>0)					//订阅报文个数>0
	{
		alm_flag=0;
		tools_monitor_run_inf.GooseSub_Alm_delay_100ms++;
		p_Goose_comm_state_monitor_inf =&all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_common;
		if(p_Goose_comm_state_monitor_inf->rec_socket_err_number_old!=p_Goose_comm_state_monitor_inf->rec_socket_err_number)
		{
			alm_flag = SWITCH_ON;
			p_Goose_comm_state_monitor_inf->rec_socket_err_number_old=p_Goose_comm_state_monitor_inf->rec_socket_err_number;
		}

		for(loop_Goose=0;loop_Goose<PII_MAX_GOOSE_PUB_NUM;loop_Goose++)
		{
			p_Goose_comm_state_monitor_inf =&all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_Goose];

			if(p_Goose_comm_state_monitor_inf->cfg_flag!=SWITCH_ON)
			{
				continue;
			}
			if(p_Goose_comm_state_monitor_inf->rec_socket_err_number!=p_Goose_comm_state_monitor_inf->rec_socket_err_number_old)
			{
				p_Goose_comm_state_monitor_inf->rec_socket_err_number_old=p_Goose_comm_state_monitor_inf->rec_socket_err_number;
				alm_flag = SWITCH_ON;
			}
		}

		if(alm_flag==SWITCH_ON)
		{
			tools_monitor_run_inf.GooseSub_Alm_delay_100ms=0;
			DevAlmState[COM_GOOSESUB_ERR_NUMBER_ALM] = SWITCH_ON;
		}
		else			//连续10秒没有增加则清除标志
		{
			if(tools_monitor_run_inf.GooseSub_Alm_delay_100ms>=110)		//11秒
			{
				tools_monitor_run_inf.GooseSub_Alm_delay_100ms=120;
				DevAlmState[COM_GOOSESUB_ERR_NUMBER_ALM] =0;
			}
		}
	}
    // Goose告警总
    GooseSub_alm_flag = 0;
    GoosePub_alm_flag = 0;

    if (DevAlmState[COM_GOOSESUB_ALL_BREAK_ALM] == SWITCH_ON)
    {  // GooseSub断链
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_GOOSESUB_RCVCFG_ERR_ALM] == SWITCH_ON)
    {  // GooseSub接收配置异常
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_GOOSESUB_REC_DATA_ERR_ALM] == SWITCH_ON)
    {  // GooseSub接收数据出错
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_GOOSESUB_ST_SQ_LONG_TIME_ERR_ALM] == SWITCH_ON)
    {  // GooseSub的STSQ长期异常
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_GOOSESUB_NET_STORM_ALM] == SWITCH_ON)
    {  // GooseSub的网络风暴
        GooseSub_alm_flag = SWITCH_ON;
    }
    if (DevAlmState[COM_GOOSESUB_ERR_NUMBER_ALM] == SWITCH_ON)
    {  // GooseSub的出错次数发生变化
        GooseSub_alm_flag = SWITCH_ON;
    }

    if (DevAlmState[COM_GOOSEPUB_ERR_NUMBER_ALM] == SWITCH_ON)
    {
        GoosePub_alm_flag = SWITCH_ON;
    }

    if ((GooseSub_alm_flag == SWITCH_ON) || (GoosePub_alm_flag == SWITCH_ON))
    {
        if(SWITCH_ON != DevAlmState[RUN_GOOSE_ALL_ALM])
        {
            DevAlmState[RUN_GOOSE_ALL_ALM] = SWITCH_ON;
			DevAlmStateChg[RUN_GOOSE_ALL_ALM] = SWITCH_ON;

            Alm_Report_inf.Alm_ID          = RUN_GOOSE_ALL_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 1;                  // 告警状态
            sprintf(&param[0], "GOOSE总告警");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
        }

    }
    else
    {
        if(SWITCH_ON == DevAlmState[RUN_GOOSE_ALL_ALM])
        {
            DevAlmState[RUN_GOOSE_ALL_ALM] = 0;
			DevAlmStateChg[RUN_GOOSE_ALL_ALM] = SWITCH_ON;

            Alm_Report_inf.Alm_ID          = RUN_GOOSE_ALL_ALM;  // 告警序号
            Alm_Report_inf.Alm_new_state   = 0;                  // 告警状态
            sprintf(&param[0], "GOOSE总告警");
            Input_Alm_Report_Save_Flash(&Alm_Report_inf, &param[0]);
        }
    }

    if (GooseSub_alm_flag == SWITCH_ON)
    {
		if(DevAlmState[COM_GOOSESUB_ALL_ALM]!=SWITCH_ON){
			DevAlmState[COM_GOOSESUB_ALL_ALM]=SWITCH_ON;
			DevAlmStateChg[COM_GOOSESUB_ALL_ALM] = SWITCH_ON;
		}
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_GOOSESUB_ALM);
    }
    else
    {
		if(DevAlmState[COM_GOOSESUB_ALL_ALM]!=0){
			DevAlmState[COM_GOOSESUB_ALL_ALM]=0;
			DevAlmStateChg[COM_GOOSESUB_ALL_ALM] = SWITCH_ON;
		}
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_GOOSESUB_ALM);
    }

    if (GoosePub_alm_flag == SWITCH_ON)
    {  // GoosePub告警
        tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_GOOSEPUB_ALM);
    }
    else
    {
        tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_GOOSEPUB_ALM);
    }
}

// ######################################################################################
//			检修不一致程序区
// #######################################################################################
// 装置检修更新后，刷新检修不一致状态
void refresh_check_unsame_state(uint16 GooseSub_ID)
{
    uint32                        portnum;
    uint32                        loop_j;
    tGooseSubCfg                 *Goosesub_cfg;
    uint8                         temptestmode;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Alm_inf;

    Goosesub_cfg = &pii_gooseSub[GooseSub_ID];
    if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {
        portnum = 2;  // 同源双网两个网口
    }
    else
    {
        portnum = 1;  // 单网或异源双网 仅一个网口
    }

    p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[GooseSub_ID].GooseSub_test_unsame_alm_inf;

    for (loop_j = 0; loop_j < portnum; loop_j++)
    {
        temptestmode = GooseSub_testunsame.goose_TestValid_double[GooseSub_ID][loop_j];
        if (equ_func_define.GooseSub_Check_not_same_only_flag == SWITCH_ON)
        {
            if ((temptestmode == SWITCH_ON) && (GooseSub_testunsame.Equ_TestEna == 0))
            {  // 对方检修，本装置没有检修，才置检修不一致
                GooseSub_testunsame.check_unsame_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_flag_new[loop_j]                   = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_no_err_time[loop_j]                = 0;
            }
            else
            {
                GooseSub_testunsame.check_unsame_flag[GooseSub_ID][loop_j]      = 0;
                GooseSub_testunsame.check_Equ_TestEna_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_flag_new[loop_j]                        = 0;
                p_GooseSub_Alm_inf->alm_no_err_time[loop_j]                     = 30;  // 告警立即恢复
            }
        }
        else
        {
            if (((GooseSub_testunsame.Equ_TestEna == 0) && (temptestmode == SWITCH_ON)) ||
                ((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode == 0)))
            {
                GooseSub_testunsame.check_unsame_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_flag_new[loop_j]                   = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_no_err_time[loop_j]                = 0;
            }
            else
            {
                GooseSub_testunsame.check_unsame_flag[GooseSub_ID][loop_j]      = 0;
                GooseSub_testunsame.check_Equ_TestEna_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf->alm_flag_new[loop_j]                        = 0;
                p_GooseSub_Alm_inf->alm_no_err_time[loop_j]                     = 30;  // 告警立即恢复
            }
        }
    }
}

// 检修把手变化后处理程序
void Equ_TestEnaChgDef_prog(void)
{
    uint16 loop_GooseSub;

    // 检修压板变化
    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)
    {
        if (pii_gooseSub[loop_GooseSub].cfgFlag != SWITCH_ON)
        {  // 没有配置
            GooseSub_testunsame.check_unsame_flag[loop_GooseSub][0] = 0;
            GooseSub_testunsame.check_unsame_flag[loop_GooseSub][1] = 0;
            continue;
        }
        // 重新更新检修不一致状态
        refresh_check_unsame_state(loop_GooseSub);  // 刷新各GooseSub检修不一致状态
    }
}

// 获得检修不一致标志
// 输入：GooseSub_ID--GooseSub订阅号
// 返回：
// p_temptestmode--检修状态，  SWITCH_ON--检修
// p_check_unsame_flag --检修不一致状态 SWITCH_ON --检修不一致
void get_check_unsame_flag(uint16 GooseSub_ID, uint8 *p_temptestmode, uint8 *p_check_unsame_flag)
{
    tGooseSubCfg *p_Goosesub_cfg;

    p_Goosesub_cfg       = &pii_gooseSub[GooseSub_ID];
    *p_check_unsame_flag = 0;
    *p_temptestmode      = 0;

    if (p_Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // 为双网
        if ((GooseSub_testunsame.goose_TestValid_double[GooseSub_ID][0] == SWITCH_ON) ||
            (GooseSub_testunsame.goose_TestValid_double[GooseSub_ID][1] == SWITCH_ON))
        {
            *p_temptestmode = SWITCH_ON;
        }
        else
        {
            *p_temptestmode = 0;
        }
        if ((GooseSub_testunsame.check_unsame_flag[GooseSub_ID][0] == SWITCH_ON) ||
            (GooseSub_testunsame.check_unsame_flag[GooseSub_ID][1] == SWITCH_ON))
        {
            *p_check_unsame_flag = SWITCH_ON;
        }
        else
        {
            *p_check_unsame_flag = 0;
        }
    }
    else
    {  // 其它
        *p_temptestmode = GooseSub_testunsame.goose_TestValid_double[GooseSub_ID][0];

        *p_check_unsame_flag = GooseSub_testunsame.check_unsame_flag[GooseSub_ID][0];
    }
}

#ifdef DO_SLOT_FUNC_RUN
// GooseSub检修不一致时，置数据无效
void Goosesub_testunsame_set_invalid(void)
{
    uint32                     loop_Goose;
    uint32                     loop_dataset;
    tGooseSubCfg              *p_GooseSub_cfg;
    tGooseDataSub             *pGooseDataSub;
    uint8                      check_unsame_flag;
    uint8                      temptestmode;
    static uint8               GooseSub_testunsame_flag[PII_MAX_GOOSE_SUB_NUM] = {0};
    int                        GooseSub_CommErr                                = false;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data_qd;
    EACH_ETH_PORT_COMM_INF_STRUCT *p_GooseSub_port_comm_inf;
	EACH_DO_GOOSESUB_APPID_STRUCT		*p_each_DO_GooseSub_appid;

    if (GooseSub_testunsame.GooseSub_unsame_ChgDef != SWITCH_ON)
    {  // GooseSub检修不一致改变标志
        for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
        {
            p_GooseSub_cfg = &pii_gooseSub[loop_Goose];
            if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
            {  // 没有配置
                continue;
            }
            // 检修不一致和一致时，刷GooseSub的DO状态有效位
            get_check_unsame_flag(loop_Goose, &temptestmode, &check_unsame_flag);  // 获得检修和检修不一致状态
            GooseSub_testunsame_flag[loop_Goose] = check_unsame_flag;
        }
        return;
    }

    GooseSub_testunsame.GooseSub_unsame_ChgDef = 0;
    all_GooseSub_stack.stack_ID                = 0;  // 清报文堆栈个数

    for (loop_Goose = 0; loop_Goose < all_ccd_GooseSub_inf.GooseSub_number; loop_Goose++)
    {
        p_GooseSub_cfg   = &pii_gooseSub[loop_Goose];
        GooseSub_CommErr = FALSE;
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {  // 没有配置
            continue;
        }
        p_GooseSub_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_Goose].each_port_comm_inf;
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 同源双网
            if ((p_GooseSub_port_comm_inf->CommErr[0] == TRUE) && (p_GooseSub_port_comm_inf->CommErr[1] == TRUE))
            {  // GooseSub 2个均断链
                GooseSub_CommErr = TRUE;
            }
        }
        else
        {  // 非同源双网
            if (p_GooseSub_port_comm_inf->CommErr[0] == TRUE)
            {  // GooseSub 2个均断链
                GooseSub_CommErr = TRUE;
            }
        }
        // 检修不一致和一致时，刷GooseSub的DO状态有效位
        get_check_unsame_flag(loop_Goose, &temptestmode, &check_unsame_flag);  // 获得检修和检修不一致状态

        if ((GooseSub_testunsame_flag[loop_Goose] == check_unsame_flag) || (check_unsame_flag != SWITCH_ON))
        {  // 检修不一致状态没有改变,或GooseSub为检修一致
            GooseSub_testunsame_flag[loop_Goose] = check_unsame_flag;
            continue;
        }

        GooseSub_testunsame_flag[loop_Goose] = check_unsame_flag;
        for (loop_dataset = 0; loop_dataset < pii_gooseSub[loop_Goose].ChildCount; loop_dataset++)
        {
            // GOOSE出口状态
            pGooseDataSub = &p_GooseSub_cfg->SubData[loop_dataset];
            if (pGooseDataSub->GooseSub_cfg_flag != SWITCH_ON)
            {
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != DO_SLOT_A_TYPE)
            {  // 不是DO插件、
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DO_OUTPUT_D_MEMBER)
            {  // 不是继电器输出
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
            {  // 不是单点
                continue;
            }
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].qd_flag != SWITCH_ON)
            {  // DO继电器不经启动，则不置无效
                continue;
            }
            // 经启动的DO插件，检修不一致时，置无效
            p_GooseSub_do_data =
                &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID][pGooseDataSub->GooseSub_sAddr.C_Road_ID];
            p_GooseSub_do_data_qd =
                &all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID][pGooseDataSub->GooseSub_sAddr.C_Road_ID];

			p_each_DO_GooseSub_appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
																				[pGooseDataSub->GooseSub_sAddr.C_Road_ID]; 

            if ((check_unsame_flag == SWITCH_ON) || (GooseSub_CommErr == TRUE))
            {  // 检修不一致或断链时
                if (p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no] != 0)
                {  // 无效状态改变
                    operate_relay.operate_delay_5s                                                             = 0;
                    operate_relay.GooseSub_operate_flag                                                        = SWITCH_ON;
                    all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
                    p_GooseSub_do_data->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
                }
                if (p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no] != 0)
                {  // 无效状态改变
                    operate_relay.operate_qd_delay_5s                                                             = 0;
                    operate_relay.GooseSub_operate_qd_flag                                                        = SWITCH_ON;
                    all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
                    p_GooseSub_do_data_qd->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
                }

                if (p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal == SWITCH_ON)
                {
                    GooseSub_record_inf.GsCmdRply[loop_Goose].soc_time               = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
                    GooseSub_record_inf.GsCmdRply[loop_Goose].uSec_100               = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
                    GooseSub_record_inf.GsCmdRply[loop_Goose].stVal_new              = 0;  // 新值
                    GooseSub_record_inf.GsCmdRply[loop_Goose].stVal_old              = 1;  // 旧值
                    GooseSub_record_inf.GsCmdRply[loop_Goose].ccd_sAddr.A_Func_Slot_Type = pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type;
                    GooseSub_record_inf.GsCmdRply[loop_Goose].ccd_sAddr.B_Slot_ID        = pGooseDataSub->GooseSub_sAddr.B_Slot_ID;
                    GooseSub_record_inf.GsCmdRply[loop_Goose].ccd_sAddr.C_Road_ID        = pGooseDataSub->GooseSub_sAddr.C_Road_ID;
                    GooseSub_record_inf.GsCmdRply[loop_Goose].ccd_sAddr.D_member_ID      = pGooseDataSub->GooseSub_sAddr.D_member_ID;
                    GooseSub_record_inf.GsCmdRply[loop_Goose].ccd_sAddr.E_GoDataType     = pGooseDataSub->GooseSub_sAddr.E_GoDataType;
                    push_GooseSub_report(&GooseSub_record_inf.GsCmdRply[loop_Goose], &pGooseDataSub->GooseSub_sAddr, 0);  // 压栈
                }
                p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]             = 0;  // 置数据无效
                p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal    = 0;  // 置数据初始状态
				p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[loop_Goose]				=0;	 //APPID清0


                p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no]          = 0;  // 置数据无效
                p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal = 0;  // 置数据初始状态
            }
        }
        // 填写GooseSub点的返校
        if (all_GooseSub_stack.stack_ID != 0)
        {
            pop_GooseSub_report();
        }
    }
}
#endif


// 检修压板变位 处理
void Judge_Equ_TestEna_Change_1ms_int(void)
{
    uint32        loop_GooseSub;
    tGooseSubCfg *p_GooseSub_cfg;
    uint8         temptestmode;
    uint8         check_unsame_flag;

#ifdef DO_SLOT_FUNC_RUN
    EACH_ETH_PORT_COMM_INF_STRUCT *p_GooseSub_port_comm_inf;
    uint32                     GooseSub_Break_flag;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data;
    GOOSESUB_DO_DATA_STRUCT   *p_GooseSub_do_data_qd;
	EACH_DO_GOOSESUB_APPID_STRUCT		*p_each_DO_GooseSub_appid;
    uint32                     loop_DataSet;
    tGooseDataSub             *pGooseDataSub;

    if (GooseSub_testunsame.Equ_TestEnaChgDef != SWITCH_ON)
    {                                       // 装置检修压板没有发生变化，则退出
        Goosesub_testunsame_set_invalid();  // 判断检修不一致时，将数据品质只无效
        return;
    }
#else
    if (GooseSub_testunsame.Equ_TestEnaChgDef != SWITCH_ON)
    {  // 装置检修压板没有发生变化，则退出
        return;
    }
#endif

    // 检修压板变化
    Equ_TestEnaChgDef_prog();  // 当装置检修改变时，更新GooseSub检修不一致标志

#if ((defined GOOSESUB_FUNC_RUN) && (defined DO_SLOT_FUNC_RUN))
    Equ_TestEnaChgDef_qd_prog();  // 当装置检修改变时，更新启动的GooseSub检修不一致标志
#endif

    all_GooseSub_stack.stack_ID = 0;
    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)
    {
        p_GooseSub_cfg = &pii_gooseSub[loop_GooseSub];
        if (p_GooseSub_cfg->cfgFlag != SWITCH_ON)
        {  // 没有配置
            GooseSub_testunsame.check_unsame_flag[loop_GooseSub][0] = 0;
            GooseSub_testunsame.check_unsame_flag[loop_GooseSub][1] = 0;
            continue;
        }

        // 重新更新检修不一致状态
        refresh_check_unsame_state(loop_GooseSub);  // 刷新检修不一致状态
        // 检修不一致和一致时，刷GooseSub的DO状态有效位
        get_check_unsame_flag(loop_GooseSub, &temptestmode, &check_unsame_flag);  // 获得检修和检修不一致状态
#ifdef DO_SLOT_FUNC_RUN
        GooseSub_Break_flag      = 0;
        p_GooseSub_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf[loop_GooseSub].each_port_comm_inf;
        if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 同源双网
            if ((p_GooseSub_port_comm_inf->CommErr[0] == TRUE) && (p_GooseSub_port_comm_inf->CommErr[1] == TRUE))
            {  // GooseSub 2个均断链
                GooseSub_Break_flag = SWITCH_ON;
            }
        }
        else
        {  // 非同源双网
            if (p_GooseSub_port_comm_inf->CommErr[0] == TRUE)
            {  // GooseSub 2个均断链
                GooseSub_Break_flag = SWITCH_ON;
            }
        }
        for (loop_DataSet = 0; loop_DataSet < p_GooseSub_cfg->ChildCount; loop_DataSet++)
        {
            // GOOSE出口状态
            pGooseDataSub = &p_GooseSub_cfg->SubData[loop_DataSet];
            if (pGooseDataSub->GooseSub_cfg_flag != SWITCH_ON)
            {
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type != DO_SLOT_A_TYPE)
            {  // 不是DO插件、
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DO_OUTPUT_D_MEMBER)
            {  // 不是继电器输出
                continue;
            }
            if (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE)
            {  // 不是单点
                continue;
            }
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].qd_flag != SWITCH_ON)
            {  // DO继电器不经启动，则不置无效
                continue;
            }
            // 经启动的DO插件，检修不一致时，置无效
            p_GooseSub_do_data =
                &all_rt_GooseSub_data_lib.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID][pGooseDataSub->GooseSub_sAddr.C_Road_ID];
            p_GooseSub_do_data_qd =
                &all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID][pGooseDataSub->GooseSub_sAddr.C_Road_ID];
			p_each_DO_GooseSub_appid =&all_rt_GooseSub_data_lib.GooseSub_DO_appid[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
																			 [pGooseDataSub->GooseSub_sAddr.C_Road_ID]; 
			

            if ((check_unsame_flag == SWITCH_ON) || (GooseSub_Break_flag == SWITCH_ON))
            {  // 检修不一致或断链时
                if (p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no] != 0)
                {  // 无效状态改变
                    operate_relay.operate_delay_5s                                                             = 0;
                    operate_relay.GooseSub_operate_flag                                                        = SWITCH_ON;
                    all_rt_GooseSub_data_lib.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
                    p_GooseSub_do_data->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
                }
                if (p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no] != 0)
                {  // 无效状态改变
                    operate_relay.operate_qd_delay_5s                                                             = 0;
                    operate_relay.GooseSub_operate_qd_flag                                                        = SWITCH_ON;
                    all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
                    p_GooseSub_do_data_qd->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
                }

                if (p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal == SWITCH_ON)
                {
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].soc_time               = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].uSec_100               = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].stVal_new              = 0;  // 最新值
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].stVal_old              = 1;  // 最新值
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].ccd_sAddr.A_Func_Slot_Type = pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type;
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].ccd_sAddr.B_Slot_ID        = pGooseDataSub->GooseSub_sAddr.B_Slot_ID;
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].ccd_sAddr.C_Road_ID        = pGooseDataSub->GooseSub_sAddr.C_Road_ID;
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].ccd_sAddr.D_member_ID      = pGooseDataSub->GooseSub_sAddr.D_member_ID;
                    GooseSub_record_inf.GsCmdRply[loop_GooseSub].ccd_sAddr.E_GoDataType     = pGooseDataSub->GooseSub_sAddr.E_GoDataType;
                    push_GooseSub_report(&GooseSub_record_inf.GsCmdRply[loop_GooseSub], &pGooseDataSub->GooseSub_sAddr, 0);  // 压栈
                }

                p_GooseSub_do_data->recValueValid[pGooseDataSub->merge_no]             = 0;  // 置数据无效
                p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no]          = 0;  // 置数据无效
                p_GooseSub_do_data->recDataBuf[pGooseDataSub->merge_no].value.StVal    = 0;  // 置数据初始状态
                p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal = 0;  // 置数据初始状态

				p_each_DO_GooseSub_appid->DO_Set_GooseSub_appid[loop_GooseSub]			=0;	//清置位的GooseSub
            }
        }
#endif
    }
#ifdef DO_SLOT_FUNC_RUN
    // 填写GooseSub点的返校
    if (all_GooseSub_stack.stack_ID != 0)
    {
        pop_GooseSub_report();
    }
#endif
    GooseSub_testunsame.Equ_TestEnaChgDef = 0;  // 清检修状态改变标志
}

#endif
