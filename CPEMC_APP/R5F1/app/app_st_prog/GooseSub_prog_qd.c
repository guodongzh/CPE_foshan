#include <stdio.h>
#include <string.h>
#include "../app_common_prog/must_all_include.h"

#if ((defined GOOSESUB_FUNC_RUN) && (defined DO_SLOT_FUNC_RUN))

GOOSESUB_STORM_STRUCT      g_GooseSub_Strom_qd[PII_MAX_GOOSE_SUB_NUM][2];
tGOOSESUB_STSQ_STRUCT      gooseSub_stsq_qd[PII_MAX_GOOSE_SUB_NUM];
tGooseSubCfg               pii_gooseSub_qd[PII_MAX_GOOSE_SUB_NUM];
GOOSESUB_TESTUNSAME_STRUCT GooseSub_testunsame_qd;  // 检修不一致

ALL_RT_GOOSESUB_DATA_LIB_STRUCT_QD all_rt_GooseSub_data_lib_qd;  // 实时数据区 以前的 all_rt_goose_data_lib_qd

int16 IsGooseSub_Strom_qd(uint16 AppidIndex, uint16 EthNo);
void  refresh_check_unsame_state_qd(uint16 GooseSub_ID);
int8  handle_GooseSub_Bool_qd(uint8 tempbool, tGooseDataSub *pGooseDataSub, GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf);

void init_GooseSub_qd_param_prog(void)
{
    memset((char *)&pii_gooseSub_qd, 0, sizeof(pii_gooseSub_qd));
    memset((char *)&GooseSub_testunsame_qd, 0, sizeof(GooseSub_testunsame_qd));
    memset((char *)&all_rt_GooseSub_data_lib_qd, 0, sizeof(all_rt_GooseSub_data_lib_qd));
    memset((char *)&gooseSub_stsq_qd, 0, sizeof(gooseSub_stsq_qd));
    memset((char *)&g_GooseSub_Strom_qd, 0, sizeof(g_GooseSub_Strom_qd));
}

void init_GooseSub_qd_prog(void)
{
    uint32 loop_i;

    memcpy((char *)&pii_gooseSub_qd[0], (char *)&pii_gooseSub, sizeof(pii_gooseSub_qd));  // 将GooseSub的配置拷贝到pii_gooseSub_qd
    memcpy((char *)&gooseSub_stsq_qd[0], (char *)&gooseSub_stsq, sizeof(gooseSub_stsq));  // 将GooseSub的配置拷贝到pii_gooseSub_qd

    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        gooseSub_stsq_qd[loop_i].StNum = 0;  // Goose订阅的St，Sq
        gooseSub_stsq_qd[loop_i].SqNum = 0;
    }
}

// 判断dataset的实际个数是否正确
// ptGooseData_1--实际的GOOSE指针
// GooseSub_datasetSum--GooseSub中tag=8A后的数据集个数
// check_eth_length--GooseSub报文当前长度，检查的长度，返回最后的长度 check_eth_length
// eth_real_lengh--以太网实际长度
// p_GooseSubCfg--GOOSE的配置指针
//stNum_no_change_flag-St没有变化标志
int8 ST_judge_goose_datanum_qd(const tAsn1Datan *ptGooseData,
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

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[GooseSub_ID];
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

// ###################################################################################
//		启动程序 St、Sq 逻辑逻辑判断程序区
// ###################################################################################
#ifdef	KAIPU_TEST_MODE
// 返回 TRUE--重启
int32 judge_restart_all_qd(tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint32 stNum, uint32 sqNum, uint16 port_AB)
{

    if ((stNum == 1) && ((sqNum == 0)||(sqNum == 1)))
    {  // 判断是否重启
        p_Goosesub_stsq->judge_repeat_flag[port_AB] = SWITCH_ON;
        p_Goosesub_stsq->repeat_number[port_AB]     = 1;
    }

	return FALSE;

}
#else

// 返回 TRUE--重启
int32 judge_restart_all_qd(tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint32 stNum, uint32 sqNum, uint16 port_AB)
{
    int32 nRet;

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

    return nRet;
}
#endif
// GooseSub重启双帧确认
void add_judge_repeat_GooseSub_delay_qd_1ms(void)
{
    uint8 loop_i;

    for (loop_i = 0; loop_i < PII_MAX_GOOSE_SUB_NUM; loop_i++)
    {
        if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag == SWITCH_ON)
        {  // 需要双帧确认
            gooseSub_stsq_qd[loop_i].judge_repeat_delay_10ms++;
            if (gooseSub_stsq_qd[loop_i].judge_repeat_delay_10ms > 100)
            {
                gooseSub_stsq_qd[loop_i].judge_repeat_delay_10ms = 100;
            }
        }
        else
        {
            gooseSub_stsq_qd[loop_i].judge_repeat_delay_10ms = 10;
        }
    }
}

// 在重启情况下，双帧确认跳闸。
// 判断Goose订阅报文是否连续,与本网口的GooseSub比较
// 返回：TRUE--连续
uint8 judge_stsq_continue_qd(uint32 tempSt, uint32 tempSq, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint8 port_AB)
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
uint8 judge_double_net_goose_lib_qd(uint32 GooseSub_ID, uint32 tempSt, uint32 tempSq, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint8 port_AB)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint8                               nRet;
    uint8                               nRet_temp;
    uint32                              max_tempSt;
    uint32                              max_tempSq;
	uint32								restart_flag;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[GooseSub_ID];
    nRet                          = FALSE;
    nRet_temp                     = FALSE;

    if (tempSt > p_Goosesub_stsq->StNum)
    {  // stNum大于上一帧
        nRet = TRUE;
    }
	
	if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag == SWITCH_ON)		//需要双帧确认
	{
		// 判重启标志是否竖起,判断是否连续
		if ((p_Goosesub_stsq->judge_repeat_flag[port_AB] == SWITCH_ON) && (p_Goosesub_stsq->repeat_number[port_AB] == 1))
		{
			if (judge_stsq_continue_qd(tempSt, tempSq, p_Goosesub_stsq, port_AB) == TRUE)
			{                                                  // 判断连续
				p_Goosesub_stsq->judge_repeat_delay_10ms = 0;  // 清重启延时
				nRet                                     = TRUE;
			}
		}
	}

    p_Goosesub_stsq->judge_repeat_flag[port_AB] = 0;
    p_Goosesub_stsq->repeat_number[port_AB]     = 0;

#ifdef	KAIPU_TEST_MODE
    if ((tempSt == 1) && ((tempSq == 1)||(tempSq ==0)))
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
		if(restart_flag == SWITCH_ON)
		{
			nRet= TRUE;
		}	
		
		if(port_AB==0)
		{
			p_Goosesub_stsq->last_port_AB=0x10;
		}
		else
		{
			p_Goosesub_stsq->last_port_AB=0x11;
		}

        p_Goosesub_stsq->stNum_port_new[0]=tempSt;
        p_Goosesub_stsq->sqNum_port_new[0]=tempSq;
        p_Goosesub_stsq->stNum_port_new[1]=tempSt;
        p_Goosesub_stsq->sqNum_port_new[1]=tempSq;
        p_Goosesub_stsq->StNum = tempSt;
        p_Goosesub_stsq->SqNum = tempSq;
		return nRet;
    }
#else
   if (p_Goosesub_stsq->judge_repeat_delay_10ms >= 10)
    {
		restart_flag=0;
		if ((tempSt == 1) && (tempSq == 1))
		{
			if((port_AB==0)&&(p_Goosesub_stsq->last_port_AB==0x11))			//本次为A网，上次收到B网
			{
				if((p_Goosesub_stsq->stNum_port_new[1] == 1)&&(p_Goosesub_stsq->sqNum_port_new[1]==1))		//上次B网为重启
				{
					restart_flag=SWITCH_ON;
				}
			}
			if((port_AB==1)&&(p_Goosesub_stsq->last_port_AB==0x10))			//本次为B网，上次收到A网
			{
				if((p_Goosesub_stsq->stNum_port_new[0] == 1)&&(p_Goosesub_stsq->sqNum_port_new[0]==1))		//上次A网为重启
				{
					restart_flag=SWITCH_ON;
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

			if(restart_flag!=SWITCH_ON)				//上帧不是重启帧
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
            nRet_temp = judge_restart_all_qd(p_Goosesub_stsq, tempSt, tempSq, port_AB);
            if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag != SWITCH_ON)
            {  // 不需要双帧确认
                nRet = nRet_temp;
            }
        }
    }

    if (tempSt == p_Goosesub_stsq->StNum)
    {  // stNum等于上一帧
        if (tempSq < p_Goosesub_stsq->SqNum)
        {  // sqNum是否小于上一帧
            if (p_Goosesub_stsq->judge_repeat_delay_10ms >= 10)
            {
                nRet_temp = judge_restart_all_qd(p_Goosesub_stsq, tempSt, tempSq, port_AB);
                if (equ_func_define.ST_GooseSub_reset_Double_OK_run_flag != SWITCH_ON)
                {  // 不需要双帧确认
                    nRet = nRet_temp;
                }
            }
        }
    }

    if (tempSt == 0)
    {  // stNum=0非法
        nRet = FALSE;
    }

    p_Goosesub_stsq->stNum_port_new[port_AB] = tempSt;
    p_Goosesub_stsq->sqNum_port_new[port_AB] = tempSq;
	if(port_AB==0)
	{
		p_Goosesub_stsq->last_port_AB=0x10;				//A网
	}
	else
	{
		p_Goosesub_stsq->last_port_AB=0x11;				//B网
	}

    // A网断链 B网正常
    if ((p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] == SWITCH_ON) &&
        (p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] != SWITCH_ON))
    {
        gooseSub_stsq_qd[GooseSub_ID].stNum_port_new[0] = tempSt;  // B网赋给A网
        gooseSub_stsq_qd[GooseSub_ID].sqNum_port_new[0] = tempSq;
    }
    // A网正常 B网断链
    else if ((p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] != SWITCH_ON) &&
             (p_each_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] == SWITCH_ON))
    {
        gooseSub_stsq_qd[GooseSub_ID].stNum_port_new[1] = tempSt;  // A网赋给B网
        gooseSub_stsq_qd[GooseSub_ID].sqNum_port_new[1] = tempSq;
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
uint8 judge_single_net_goose_lib_qd(uint32 GooseSub_ID, uint32 tempSt, uint32 tempSq, tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq, uint8 port_AB)
{
#ifdef	KAIPU_TEST_MODE
    GOOSESUB_DATASET_HIS_VALUE_STRUCT *p_GooseSub_DataSet_His_Value_qd;
#endif

    uint8 nRet;
#ifdef  KAIPU_TEST_MODE
	uint8	restart_flag=0;
#endif

    nRet = (uint8)GooseSub_ID;  // 废语句，为了删除告警
    nRet = FALSE;
#ifdef	KAIPU_TEST_MODE	
    if ((tempSt == 1) && ((tempSq == 0)||(tempSq == 1)))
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
		p_Goosesub_stsq->last_port_AB=0x10;				//A网
	}
	else
	{
		p_Goosesub_stsq->last_port_AB=0x11;				//B网
	}

    if (tempSt == 0)
    {  // stNum=0非法
        nRet = FALSE;
    }
#ifdef KAIPU_TEST_MODE
	p_GooseSub_DataSet_His_Value_qd = &GooseSub_DataSet_His_Value[GooseSub_ID];
    if ((nRet == FALSE) && (p_GooseSub_DataSet_His_Value_qd->Compare_error_flag == SWITCH_ON))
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

// 启动侧"St/Sq长期异常(重复报文,Sq不增长)"连续计数
// 独立于标准的 GooseSub_All_Alm_inf[].GooseSub_St_Sq_Alm_inf.err_number,避免标准与启动互相干扰
static uint32 qd_st_sq_err_number[PII_MAX_GOOSE_SUB_NUM][2] = {0};

// 判断ST、SQ的单双网逻辑
// 输入： i--订阅的序号 ，cfg--该订阅的配置，tempSt-当前报文的St tempSq--当前报文的Sq
//        net_port_2-双网的网口号，tNetNo--实际网口序号
uint8 judge_stsq_logic_qd(uint32                 GooseSub_ID,
                          uint32                 tempSt,
                          uint32                 tempSq,
                          tGooseSubCfg          *Goosesub_cfg,
                          tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq,
                          uint8                  net_port_2)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    uint8                               ret_val = FALSE;
	uint32							   st_sq_single_logic_flag;

    p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[GooseSub_ID];

    // 判定是否长期异常告警：St相等，且Sq一直比该网口最新的小或相等(重复报文,Sq不增长)
    // 与标准 judge_stsq_logic 中 rec_err_locate=220 的检测保持一致(启动侧原缺失,导致启动接收错误/出错定位统计不到)
    if ((tempSt == p_Goosesub_stsq->stNum_port_new[net_port_2]) &&
        (tempSq <= p_Goosesub_stsq->sqNum_port_new[net_port_2]))
    {
        qd_st_sq_err_number[GooseSub_ID][net_port_2]++;
        if (qd_st_sq_err_number[GooseSub_ID][net_port_2] >= 10)
        {  // 连续10次
            qd_st_sq_err_number[GooseSub_ID][net_port_2]  = 20;  // 封顶,防溢出;之后每帧仍计一次错误(与标准一致)
            p_each_comm_state_monitor_inf->rec_err_locate = 220;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
        }
    }
    else
    {
        qd_st_sq_err_number[GooseSub_ID][net_port_2] = 0;
    }

    // 判St、Sq逻辑
    if (SWITCH_ON != p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[net_port_2])
    {  // GOOSE断链后，接收第一帧
        ret_val                                                                 = TRUE;
        p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[net_port_2] = SWITCH_ON;
        if (p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid_All != SWITCH_ON)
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
				 if((p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[1] == 0)&&(gooseSub_stsq[GooseSub_ID].TTLtime[1]!=0))  // 另一个网断链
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
				 if((p_each_comm_state_monitor_inf->each_port_comm_inf.DataValid[0] == 0)&&(gooseSub_stsq[GooseSub_ID].TTLtime[0]!=0))   // 另一个网断链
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

			ret_val = judge_single_net_goose_lib_qd(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);
		}
		else
		{
			ret_val = judge_double_net_goose_lib_qd(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);

		}
	}
	else
	{
		// 判断单网或双网
		if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
		{  // B网投入 为双网
			ret_val = judge_double_net_goose_lib_qd(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);
		}
		else
		{  // B网没投 为单网
			ret_val = judge_single_net_goose_lib_qd(GooseSub_ID, tempSt, tempSq, p_Goosesub_stsq, net_port_2);
		}
	}
    return ret_val;
}

// ########################################################################################
// 判断检修不一致的第一帧是否接收
// 返回TRUE --接收Goose
// #############################################################################################
int8 judge_testunsame_qd(uint32                 GooseSub_ID,
                         uint32                 tempSt,
                         uint32                 tempSq,
                         tGooseSubCfg          *Goosesub_cfg,
                         tGOOSESUB_STSQ_STRUCT *p_Goosesub_stsq,
                         uint8                  net_port_2)
{
    int8 ret_val = FALSE;

    if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // B网投入 为双网
        if (GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][net_port_2] == 0)
        {  // 检修一致
            if ((tempSt != p_Goosesub_stsq->StNum) || (tempSq != p_Goosesub_stsq->SqNum))
            {  // 当St、Sq和总的St、Sq不相等强收
                ret_val = TRUE;
            }
        }
    }
    else
    {  // 单网
        if (GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][0] == 0)
        {  // 检修一致
            ret_val = TRUE;
        }
    }
    return ret_val;
}

// Goose报文解析--控制出口继电器
int8 pii_EthDecode_GooseSub_qidong(NET_RAW_PKG_INFO *pInfo)
{
    const uint8                        *p;
    const uint8                        *apdu;
    int                                 tempappid;
    uint32                              length = 0;
    uint32                              temptestmode, testmode;
    uint32                              tempSt, tempSq, Tag8A_datasetSum;
    uint32                              loop_GooseSub;
    uint32                              loop_dataset;
    uint32                              loop_seat;
    uint8                               tempbool;
    uint8                               PortNo;
    uint32                              GooseSub_temptttl;
    int                                 decode    = FALSE;
    int                                 MacAdrErr = FALSE;
    const tAsn1Datan                   *pCmd;
    const uint8                        *pGooseData_qd = NULL;  // GOOSE订阅数据指针，包括0xab
    tGooseSubCfg                       *p_qd_GooseSub_cfg;
    tGOOSESUB_STSQ_STRUCT              *p_qd_GooseSub_stsq;
    uint8                               m;
    uint8                               Port_ID_2;  // 以太网端口序号 0或 1， 单网为0
    uint8                               temp_port_ID;
    uint32                              apdu_len, data_len;
    uint16                              refresh_data_flag;
    tGooseDataSub                      *pGooseDataSub;
    uint32                              iniNum;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    uint32                              confVer;
    GOOSESUB_DATASET_INF_STRUCT         GooseSub_dataset_inf;
    EACH_GOOSESUB_ALM_INF_STRUCT       *p_GooseSub_Alm_inf_qd;
    uint16                              FrameLenCntTmp;
	GOOSESUB_DATASET_HIS_VALUE_STRUCT	*p_GooseSub_DataSet_His_Value_qd;
	uint32								stNum_no_change_flag;


    apdu_len = 0;
    data_len = 0;

    PortNo = (pInfo->Src_Port_ID >> 1);  // 网口序号从0开始，每个网口占2bit

    p = (const uint8 *)pInfo->pRawPkg;

    apdu                               = p;
    tempappid                          = pii_read16_qd(p);  // 获的Goose的APPID
    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[PortNo];
    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)  // 一条Goose报文，可以多个订阅
    {
        MacAdrErr      = FALSE;
        FrameLenCntTmp = 0;

        p_qd_GooseSub_cfg  = &pii_gooseSub_qd[loop_GooseSub];
        p_qd_GooseSub_stsq = &gooseSub_stsq_qd[loop_GooseSub];

        if (tempappid != p_qd_GooseSub_cfg->appid)
        {  // APPID不等
            continue;
        }
        p_each_comm_state_monitor_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_GooseSub];


		if(pInfo->PortType!=OUTSIDE_HECTO_METH_TYPE)				//端口类型不是外网
		{
			p_each_comm_state_monitor_inf->rec_err_locate = 8;
			p_each_comm_state_monitor_inf->rec_socket_err_number++;
			return FALSE;
		}

        for (m = 0; m < 6; m++)
        {  // 判断MAC地址是否相等
            if (pInfo->dstMac[m] != p_qd_GooseSub_cfg->DstMac[m])
            {
                MacAdrErr = TRUE;
                break;
            }
        }
        if (MacAdrErr == TRUE)
        {  // MAC地址不等
            p_each_comm_state_monitor_inf->rec_err_locate = 10;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 10;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }
        if (SWITCH_ON != p_qd_GooseSub_cfg->cfgFlag)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 11;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 11;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }
        // 判断端口是否正确
        if (((1 + PortNo) != p_qd_GooseSub_cfg->Goosesub_net.GcbVport_A) &&
            (((1 + PortNo) != p_qd_GooseSub_cfg->Goosesub_net.GcbVport_B) || (GOOSESUB_DOUBLE_NET != p_qd_GooseSub_cfg->Goosesub_net.Goose_Double_mode)))
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 12;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 12;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }

        if ((PortNo + 1) == p_qd_GooseSub_cfg->Goosesub_net.GcbVport_B)
        {
            Port_ID_2 = 1;
        }
        else
        {
            Port_ID_2 = 0;
        }
        // 网络风暴
        if (p_qd_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 为双网
            if (((1 + PortNo) == p_qd_GooseSub_cfg->Goosesub_net.GcbVport_A) || ((1 + PortNo) == p_qd_GooseSub_cfg->Goosesub_net.GcbVport_B))
            {  // A网口或B网口
				if(Judge_GooseSub_Storm_qd(pInfo,loop_GooseSub, Port_ID_2) == TRUE)
                {  // 有网络风暴

                    p_each_comm_state_monitor_inf->rec_net_storm_number++;
                    p_each_comm_state_monitor_inf_port->rec_net_storm_number++;

					p_each_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[Port_ID_2] = 0;

                    return FALSE;  // 抗风暴时用 有风暴则退出，防止双网情况下，A网打风暴，B网跳闸
                }
            }
        }
        else
        {  // 单网也判风暴 ，如为风暴清St=0 Sq=0
            if (Judge_GooseSub_Storm_qd(pInfo,loop_GooseSub, Port_ID_2) == TRUE)
            {
                p_each_comm_state_monitor_inf->rec_net_storm_number++;
                p_each_comm_state_monitor_inf_port->rec_net_storm_number++;
				p_each_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 0;
                return FALSE;
            }
        }

        p = apdu + 8;
        FrameLenCntTmp += 8;
        pCmd = (const tAsn1Datan *)p;
        // ********************************************************** PDU
        if (pCmd->tag != 0x61)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 15;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 15;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        asn1_buff2Length(FrameLenCntTmp, p, apdu_len);
        if (apdu_len == 0)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 16;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 16;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        // ********************************************************** gocbRef
        pCmd = (const tAsn1Datan *)p;

        if (pCmd->tag != 0x80)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 17;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 17;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        if (0 != asn1_compareAsn1Key_qd(pCmd, p_qd_GooseSub_cfg->gocbRef))
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 18;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 18;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;
        }
        if ((uint8)p_qd_GooseSub_cfg->gocbRef[0] > 127)
        {  // 多了转移码
            p += (uint8)p_qd_GooseSub_cfg->gocbRef[0] + 3;
            FrameLenCntTmp += (uint8)p_qd_GooseSub_cfg->gocbRef[0] + 3;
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
            p_each_comm_state_monitor_inf->rec_err_locate = 19;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 19;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit_qd(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                p_each_comm_state_monitor_inf->rec_err_locate = 20;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 20;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                return FALSE;
            }
        }
        asn1_readIntn_qd(&GooseSub_temptttl, pCmd);  // 获取生存时间
        if (GooseSub_temptttl > 0x0fffffff)          // 最大生存时间3600s
        {
            GooseSub_temptttl = 0x0fffffff;
        }
        if (p_qd_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {
            if (PortNo < 2)
            {  // 如为A网和B网的网口，则单独置生存时间
                p_qd_GooseSub_stsq->TTLtime[PortNo]     = GooseSub_temptttl;
                p_qd_GooseSub_stsq->TTLtime_bak[PortNo] = p_qd_GooseSub_stsq->TTLtime[PortNo];
            }
            else if ((PortNo + 1) == goosesub_double_net.net_a)
            {
                p_qd_GooseSub_stsq->TTLtime[0]     = GooseSub_temptttl;
                p_qd_GooseSub_stsq->TTLtime_bak[0] = p_qd_GooseSub_stsq->TTLtime[0];
            }
            else if ((PortNo + 1) == goosesub_double_net.net_b)
            {
                p_qd_GooseSub_stsq->TTLtime[1]     = GooseSub_temptttl;
                p_qd_GooseSub_stsq->TTLtime_bak[1] = p_qd_GooseSub_stsq->TTLtime[1];
            }
        }
        else
        {
            p_qd_GooseSub_stsq->TTLtime[0]     = GooseSub_temptttl;
            p_qd_GooseSub_stsq->TTLtime[1]     = GooseSub_temptttl;
            p_qd_GooseSub_stsq->TTLtime_bak[0] = p_qd_GooseSub_stsq->TTLtime[0];
            p_qd_GooseSub_stsq->TTLtime_bak[1] = p_qd_GooseSub_stsq->TTLtime[1];
        }

        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** DataRef
        pCmd = (const tAsn1Datan *)p;

        if (pCmd->tag != 0x82)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 21;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 21;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        if (0 != asn1_compareAsn1Key_qd(pCmd, p_qd_GooseSub_cfg->DatSet))
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 22;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 22;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            continue;  // del for fengbao filter  2013-05-23
        }
        if ((uint8)p_qd_GooseSub_cfg->DatSet[0] > 127)
        {  // 多了转移码
            p += (uint8)p_qd_GooseSub_cfg->DatSet[0] + 3;
            FrameLenCntTmp += (uint8)p_qd_GooseSub_cfg->DatSet[0] + 3;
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
            p_each_comm_state_monitor_inf->rec_err_locate = 23;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 23;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        if (0 != asn1_compareAsn1Key_qd(pCmd, p_qd_GooseSub_cfg->GoID))
        {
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
            p_each_comm_state_monitor_inf->rec_err_locate = 25;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 25;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** St
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x85)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 26;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 26;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit_qd(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                p_each_comm_state_monitor_inf->rec_err_locate = 27;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 27;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                return FALSE;
            }
        }
        asn1_readIntn_qd(&tempSt, pCmd);
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** Sq
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x86)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 28;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 28;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit_qd(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                p_each_comm_state_monitor_inf->rec_err_locate = 29;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 29;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                return FALSE;
            }
        }

        asn1_readIntn_qd(&tempSq, pCmd);
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** Test 检修
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x87)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 30;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 30;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        asn1_readIntn_qd(&testmode, pCmd);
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

        // ********************************************************** CfRv -- 版本号
        pCmd = (const tAsn1Datan *)p;

        if (pCmd->tag != 0x88)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 31;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 31;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit_qd(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                p_each_comm_state_monitor_inf->rec_err_locate = 32;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 32;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                return FALSE;
            }
        }
        asn1_readIntn_qd(&confVer, pCmd);
        if (p_qd_GooseSub_cfg->confVer != confVer)  // 版本号不等
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 33;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 33;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ********************************************************** NdsCom --
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x89)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 34;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 34;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        asn1_readBooln(tempbool, pCmd);
        if (0 != tempbool)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 35;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 35;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // ******************************************************** Num 数据集个数
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->tag != 0x8a)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 36;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 36;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (equ_func_define.St_Sq_Normal_flag == SWITCH_ON)
        {  // 功能投入
            if (asn1_judge_high_bit_qd(pCmd) == FALSE)
            {  // 判断St最高位是否为 1--如为1出错
                p_each_comm_state_monitor_inf->rec_err_locate = 37;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 37;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                return FALSE;
            }
        }
        // 读报文数据集个数
        asn1_readIntn_qd(&Tag8A_datasetSum, pCmd);

        p += pCmd->len + 2;
        FrameLenCntTmp += pCmd->len + 2;

        // 标记订阅数据指针，包括0XAB
        pCmd = (const tAsn1Datan *)p;
        if (pCmd->len & 0x80)
        {
            pGooseData_qd = (const uint8 *)(p + ((pCmd->len) & 0x7f) + 2);
            FrameLenCntTmp += ((pCmd->len) & 0x7f) + 2;
        }
        else
        {
            pGooseData_qd = (const uint8 *)(p + 2);
            FrameLenCntTmp += 2;
        }

        // 判断实际的dataset个数是否正确
        length = pInfo->nLength;
		
		stNum_no_change_flag=0;
		if((tempSt==p_qd_GooseSub_stsq->StNum)&&(tempSq>p_qd_GooseSub_stsq->SqNum)){		//无变位时才判断
			stNum_no_change_flag=SWITCH_ON;
		}

        if (ST_judge_goose_datanum_qd(
                (const tAsn1Datan *)pGooseData_qd, Tag8A_datasetSum, (uint16 *)&FrameLenCntTmp, length, p_qd_GooseSub_cfg, loop_GooseSub,stNum_no_change_flag) == FALSE)
        {
            p_each_comm_state_monitor_inf_port->rec_err_locate = 39;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            break;
        }

        // ##############################################################################################
        //			GooseSub   解析完毕
        // ################################################################################
        // 判检修不一致 到检修一致 第一帧接受
        if (p_qd_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
        {  // 该订阅为同源双网
            temp_port_ID = Port_ID_2;
        }
        else
        {
            temp_port_ID = 0;
        }
        GooseSub_testunsame_qd.goose_TestValid_double[loop_GooseSub][temp_port_ID] = temptestmode;
        p_GooseSub_Alm_inf_qd = &GooseSub_All_Alm_inf[loop_GooseSub].qd_GooseSub_test_unsame_alm_inf;
        if (equ_func_define.GooseSub_Check_not_same_only_flag == SWITCH_ON)
        {
            if ((temptestmode == SWITCH_ON) && (GooseSub_testunsame.Equ_TestEna != SWITCH_ON))
            {  // 对方检修，本装置没有检修，才置检修不一致
                p_GooseSub_Alm_inf_qd->alm_flag_new[temp_port_ID]    = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_no_err_time[temp_port_ID] = 0;
                if (GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] != SWITCH_ON)
                {
                    GooseSub_testunsame_qd.GooseSub_unsame_ChgDef = SWITCH_ON;
                }
                GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] = SWITCH_ON;
            }
            else
            {  // 检修一致
                if ((GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON) ||
                    (GooseSub_testunsame_qd.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON))
                {                                                                                    // 历史检修是否不一致
                    GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID]      = 0;  // 清检修不一致标志
                    GooseSub_testunsame_qd.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] = 0;
                    if (judge_testunsame_qd(loop_GooseSub, tempSt, tempSq, p_qd_GooseSub_cfg, p_qd_GooseSub_stsq, temp_port_ID) == TRUE)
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
            {  // Equ_TestEna--为开入检修压板
                p_GooseSub_Alm_inf_qd->alm_flag_new[temp_port_ID]    = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_no_err_time[temp_port_ID] = 0;
                if (GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] != SWITCH_ON)
                {
                    GooseSub_testunsame_qd.GooseSub_unsame_ChgDef = SWITCH_ON;
                }
                GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] = SWITCH_ON;  // 置检修不一致标志
            }
            else
            {  // 检修一致
                if ((GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON) ||
                    (GooseSub_testunsame_qd.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] == SWITCH_ON))
                {                                                                                    // 历史检修是否不一致
                    GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID]      = 0;  // 清检修不一致标志
                    GooseSub_testunsame_qd.check_Equ_TestEna_flag[loop_GooseSub][temp_port_ID] = 0;
                    if (judge_testunsame_qd(loop_GooseSub, tempSt, tempSq, p_qd_GooseSub_cfg, p_qd_GooseSub_stsq, temp_port_ID) == TRUE)
                    {  // 判断检修不一致的第一帧是否接收
                        decode = TRUE;
                    }
                }
            }
        }
//清IdleCnt断链计数器
	   if (p_qd_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
		{  // 该订阅为同源双网
			p_each_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[Port_ID_2] = 0;
		}
		else
		{
			p_each_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 0;
		}


        // ########################################   St Sq Logic
        if ((judge_stsq_logic_qd(loop_GooseSub, tempSt, tempSq, p_qd_GooseSub_cfg, p_qd_GooseSub_stsq, temp_port_ID) == TRUE) &&
            (GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] == 0))
        {  // ST,SQ满足条件 置TRUE
            decode = TRUE;
        }

        if (p_each_comm_state_monitor_inf->GooseSub_First_rec_Flag != SWITCH_ON)  // 该GOOSE订阅第一次接收到
        {
            p_each_comm_state_monitor_inf->GooseSub_First_rec_Flag = SWITCH_ON;
            decode                                                 = TRUE;
        }
        p_each_comm_state_monitor_inf->rec_socket_ok_number++;

        if (FALSE == decode)  // 2013-05-06 add NdsComFlag=TRUE
        {
			if (GooseSub_testunsame_qd.check_unsame_flag[loop_GooseSub][temp_port_ID] == 0)		//检修一致才判数据集状态
            { 
				p_GooseSub_DataSet_His_Value_qd = &GooseSub_DataSet_His_Value[loop_GooseSub];
                if (p_GooseSub_DataSet_His_Value_qd->Compare_error_flag == SWITCH_ON)
                {                                                        // 数据值出错
                    p_each_comm_state_monitor_inf->rec_err_locate = p_GooseSub_DataSet_His_Value_qd->Compare_error_rec_err_locate;
                    p_each_comm_state_monitor_inf->rec_socket_err_number++;
                    p_each_comm_state_monitor_inf_port->rec_err_locate = 49;
                    p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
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
                p_each_comm_state_monitor_inf->rec_err_locate = 40;
                p_each_comm_state_monitor_inf->rec_socket_err_number++;
                p_each_comm_state_monitor_inf_port->rec_err_locate = 40;
                p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                return FALSE;
            }
        }
        else
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 41;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 41;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        p_each_comm_state_monitor_inf->rec_state_change_number++;
        p_each_comm_state_monitor_inf_port->rec_state_change_number++;

        // #########################################################################
        iniNum = 0;
        // 解析Goose数据集
        for (loop_dataset = 0; loop_dataset < Tag8A_datasetSum; loop_dataset++)
        {
            if (iniNum >= p_qd_GooseSub_cfg->ChildCount)
            {  // Goose订阅个数到了,INC iniNum
                break;
            }
            pCmd = (const tAsn1Datan *)p;
            for (loop_seat = 0; loop_seat < 10; loop_seat++)
            {
                if (iniNum >= p_qd_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了,INC iniNum
                    break;
                }
                pGooseDataSub = &p_qd_GooseSub_cfg->SubData[iniNum];  // Goose订阅的配置
                if (pGooseDataSub->GooseSub_cfg_flag != SWITCH_ON)
                {  // 没有配置
                    p_each_comm_state_monitor_inf->rec_err_locate = 43;
                    p_each_comm_state_monitor_inf->rec_socket_err_number++;
                    p_each_comm_state_monitor_inf_port->rec_err_locate = 43;
                    p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                    break;
                }
                if (pGooseDataSub->seat_id != (int32)loop_dataset)
                {  // GooseSub的模型序号 !=GooseSub数据集序号
                    break;
                }

                if (pCmd->tag == GOOSE_TAG_BOOLEAN)
                {                                   // bool 单点
                    refresh_data_flag = SWITCH_ON;  // 判断数据类型是否正确
                    if ((pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_YAOXIN_LOGIC_BIT_E_DATA_TYPE) &&
                        (pGooseDataSub->GooseSub_sAddr.E_GoDataType != TP_DO_OUTPUT_E_DATA_TYPE))
                    {  // 不是单点出错
                        p_each_comm_state_monitor_inf->rec_err_locate = 44;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 44;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }

                    // 检修不一致
                    if (((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode != SWITCH_ON)) ||
                        ((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == SWITCH_ON)))
                    {
                        p_each_comm_state_monitor_inf->rec_err_locate = 45;
                        p_each_comm_state_monitor_inf->rec_socket_err_number++;
                        p_each_comm_state_monitor_inf_port->rec_err_locate = 45;
                        p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
                        refresh_data_flag = 0;
                    }

                    asn1_readBooln(tempbool, pCmd);
                    if (0 == tempbool)  // 非0 即 1
                    {
                        tempbool = SWITCH_OFF;
                    }
                    else
                    {
                        tempbool = SWITCH_ON;
                    }

                    GooseSub_dataset_inf.GooseSub_ID = loop_GooseSub;

                    GooseSub_dataset_inf.Dataset_ID        = loop_dataset;
                    GooseSub_dataset_inf.Rec_Eth_Port_ID   = PortNo;
                    GooseSub_dataset_inf.GooseSub_Appid    = tempappid;
                    GooseSub_dataset_inf.GooseSub_ID       = p_qd_GooseSub_cfg->GooseSub_ID;
                    GooseSub_dataset_inf.temptestmode      = temptestmode;  // GooseSub检修状态
                    GooseSub_dataset_inf.refresh_data_flag = refresh_data_flag;
                    handle_GooseSub_Bool_qd(tempbool, pGooseDataSub, &GooseSub_dataset_inf);
                }
                // INC iniNum
                if (iniNum >= p_qd_GooseSub_cfg->ChildCount)
                {  // Goose订阅个数到了
                    break;
                }
                else
                {
                    iniNum++;
                }
            }
            if (iniNum >= p_qd_GooseSub_cfg->ChildCount)
            {  // Goose订阅个数到了
                break;
            }
            p += pCmd->len + 2;
        }
    }

    return TRUE;
}

int8 handle_GooseSub_Bool_qd(uint8 tempbool, tGooseDataSub *pGooseDataSub, GOOSESUB_DATASET_INF_STRUCT *p_GooseSub_dataset_inf)
{
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf;
    EACH_ETH_COMM_STATE_MONITOR_INF_STRUCT *p_each_comm_state_monitor_inf_port;
    GOOSESUB_DO_DATA_STRUCT            *p_GooseSub_do_data_qd;
    uint32                              st_no_change_flag;

    p_each_comm_state_monitor_inf_port = &all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[p_GooseSub_dataset_inf->Rec_Eth_Port_ID];
    p_each_comm_state_monitor_inf      = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[p_GooseSub_dataset_inf->GooseSub_ID];

    if (pGooseDataSub->GooseSub_sAddr.A_Func_Slot_Type == DO_SLOT_A_TYPE)
    {  // DO插件
        if (pGooseDataSub->GooseSub_sAddr.D_member_ID != DO_OUTPUT_D_MEMBER)
        {  // 调用GOOSE出口处理
            p_each_comm_state_monitor_inf->rec_err_locate = 61;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 61;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].cfg_flag != SWITCH_ON)
        {  // 该开出插件没有定义
            p_each_comm_state_monitor_inf->rec_err_locate = 62;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 62;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            return FALSE;
        }

        p_GooseSub_do_data_qd =
            &all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[pGooseDataSub->GooseSub_sAddr.B_Slot_ID]
                                                               [pGooseDataSub->GooseSub_sAddr.C_Road_ID];  // Goose订阅开出实时数据区

        // 检修不一致 数据不刷新
        if (p_GooseSub_dataset_inf->refresh_data_flag != SWITCH_ON)
        {
            p_each_comm_state_monitor_inf->rec_err_locate = 63;
            p_each_comm_state_monitor_inf->rec_socket_err_number++;
            p_each_comm_state_monitor_inf_port->rec_err_locate = 63;
            p_each_comm_state_monitor_inf_port->rec_socket_err_number++;
            if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[pGooseDataSub->GooseSub_sAddr.B_Slot_ID].qd_flag == SWITCH_ON)
            {                                                                                // 经启动的DO插件，检修不一致时，置无效
                p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no]          = 0;  // 置数据无效
                p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal = 0;  // 置数据初始状态
            }
            return FALSE;
        }

        st_no_change_flag = SWITCH_ON;  // 状态和有效标志位是否有改变
        if (p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal != tempbool)
        {
            st_no_change_flag = 0;
        }
        if (p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no] != SWITCH_ON)
        {
            st_no_change_flag = 0;
        }
        // 检修一致
        if ((p_GooseSub_dataset_inf->refresh_data_flag == SWITCH_ON) && (st_no_change_flag == 0))  // 数据需要刷新
        {
            operate_relay.operate_qd_delay_5s      = 0;
            operate_relay.GooseSub_operate_qd_flag = SWITCH_ON;
            // 填启动库
            all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[pGooseDataSub->GooseSub_sAddr.B_Slot_ID] = SWITCH_ON;
            p_GooseSub_do_data_qd->recBufferChg                                                           = SWITCH_ON;  // 状态改变标志
            p_GooseSub_do_data_qd->recValueValid[pGooseDataSub->merge_no]                                 = SWITCH_ON;  // 置数据有效
            p_GooseSub_do_data_qd->recDataBuf[pGooseDataSub->merge_no].value.StVal                        = tempbool;   // 填实时数据Bool To Double
        }
    }


    return TRUE;
}


// GooseSub断链后设置St、Sq的值
// GooseSub_ID-- GooseSub的序号
// Port_ID -- 网口序号
void GooseSub_break_set_St_Sq_qd(uint32 GooseSub_ID, uint32 Port_ID)
{
    tGooseSubCfg              *p_GooseSub_cfg;
    tGOOSESUB_STSQ_STRUCT     *p_GooseSub_stsq_qd;
    EACH_ETH_PORT_COMM_INF_STRUCT *p_GooseSub_Port_comm_inf_qd;

    p_GooseSub_cfg              = &pii_gooseSub[GooseSub_ID];
    p_GooseSub_stsq_qd          = &gooseSub_stsq_qd[GooseSub_ID];
    p_GooseSub_Port_comm_inf_qd = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[GooseSub_ID].each_port_comm_inf;

    if (GooseSub_testunsame_qd.goose_TestValid_double[GooseSub_ID][Port_ID] == SWITCH_ON)
    {                                                                              // GooseSub接收的检修状态
        GooseSub_testunsame_qd.Goose_Test_Flag[GooseSub_ID][Port_ID] = SWITCH_ON;  // 置断链时的检修状态
    }
    else
    {
        GooseSub_testunsame_qd.Goose_Test_Flag[GooseSub_ID][Port_ID] = 0;
    }

    if (p_GooseSub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // 双网
        // 2个网均断链
        if ((p_GooseSub_Port_comm_inf_qd->CommErr[0] == SWITCH_ON) && (p_GooseSub_Port_comm_inf_qd->CommErr[1] == SWITCH_ON))
        {
            p_GooseSub_stsq_qd->SqNum             = 0;  // 全清0
            p_GooseSub_stsq_qd->StNum             = 0;
            p_GooseSub_stsq_qd->stNum_port_new[0] = 0;
            p_GooseSub_stsq_qd->sqNum_port_new[0] = 0;
            p_GooseSub_stsq_qd->stNum_port_new[1] = 0;
            p_GooseSub_stsq_qd->sqNum_port_new[1] = 0;
        }
        // A网断链 B网正常
        else if ((p_GooseSub_Port_comm_inf_qd->CommErr[0] == SWITCH_ON) && (p_GooseSub_Port_comm_inf_qd->CommErr[1] != SWITCH_ON))
        {
            p_GooseSub_stsq_qd->stNum_port_new[0] = p_GooseSub_stsq_qd->stNum_port_new[1];  // B网赋给A网
            p_GooseSub_stsq_qd->sqNum_port_new[0] = p_GooseSub_stsq_qd->sqNum_port_new[1];
            p_GooseSub_stsq_qd->StNum             = p_GooseSub_stsq_qd->stNum_port_new[1];  // 全清0
            p_GooseSub_stsq_qd->SqNum             = p_GooseSub_stsq_qd->sqNum_port_new[1];
        }
        // A网正常 B网断链
        else if ((p_GooseSub_Port_comm_inf_qd->CommErr[0] != SWITCH_ON) && (p_GooseSub_Port_comm_inf_qd->CommErr[1] == SWITCH_ON))
        {
            p_GooseSub_stsq_qd->stNum_port_new[1] = p_GooseSub_stsq_qd->stNum_port_new[0];  // A网赋给B网
            p_GooseSub_stsq_qd->sqNum_port_new[1] = p_GooseSub_stsq_qd->sqNum_port_new[0];
            p_GooseSub_stsq_qd->StNum             = p_GooseSub_stsq_qd->stNum_port_new[0];  // 全清0
            p_GooseSub_stsq_qd->SqNum             = p_GooseSub_stsq_qd->sqNum_port_new[0];
        }
    }
    else
    {                                                     // 单网
        p_GooseSub_stsq_qd->SqNum                   = 0;  // 用于判GOOSE重启,将断链的st、Sq清0
        p_GooseSub_stsq_qd->StNum                   = 0;
        p_GooseSub_stsq_qd->stNum_port_new[Port_ID] = 0;
        p_GooseSub_stsq_qd->sqNum_port_new[Port_ID] = 0;
    }
}

// 判断GooseSub转开出插件的是否有更新的状态，如有向开出插件发送开出报文
void pii_DoCmdfillCanBuf_int_qd(void)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT  each_Dio_control_can_socket;
    DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report_buff;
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

    // 判断开出插件是否开出是否有变位
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有投运
            continue;
        }
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].qd_flag != SWITCH_ON)
        {  // 该插件不经启动
            continue;
        }

        if (all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[loop_slot] != SWITCH_ON)  // 以太网解码、压板切换引入的变化标志/
        {
            continue;
        }
        tools_monitor_run_inf.base.St_test_inf[TEST_ST_RUN_GOOSESUB_QD_DO_CHANGE_NUMBER]++;  // GooseSub转开出变位次数
        for (loop_group = 0; loop_group < MAX_DO_GROUP_CAN_RPT; loop_group++)
        {
            rptBufF6[loop_group] = 0;  // F6/F7报文发送的是命令不是状态，故缓冲区可以清零，E1报文是状态
            rptBufF7[loop_group] = 0;  // F6/F7报文发送的是命令不是状态，故缓冲区可以清零，E1报文是状态
        }
        for (loop_road = 0; loop_road < MAX_DO_NUM_IN_BOARD; loop_road++)
        {
            p = &all_rt_GooseSub_data_lib_qd.GooseSub_Do_dataBuffer[loop_slot][loop_road];
            if (p->recBufferChg != SWITCH_ON)
            {
                continue;
            }
            temp1 = 0;  // 01 = FALSE, 10 = TRUE

            for (loop_map = 0; loop_map < p->mapValueNum; loop_map++)  // 各订阅报文的状态取或的关系
            {
                if ((p->recDataBuf[loop_map].value.StVal != SWITCH_ON) && (p->recDataBuf[loop_map].value.StVal != SWITCH_OFF))
                {
                    p->recValueValid[loop_map] = 0;
                }
                if (0 != p->recValueValid[loop_map])  // test mode valid
                {
                    if (p->recDataBuf[loop_map].value.StVal == SWITCH_ON)
                    {
                        temp1 = SWITCH_ON;
                        break;
                    }
                }
            }

            // 填写non_RAM_soe报文
            ram_soe_record.soe_type  = DO_OUTPUT_SOE_QD_RECORD_TYPE;  // SOE类型
            ram_soe_record.slot_type = DO_SLOT_A_TYPE;                // 插件类型
            ram_soe_record.slot_ID   = loop_slot + 1;                     // 插件序号
            ram_soe_record.can_ID    = loop_slot + 1;                 // CAN地址
            ram_soe_record.bak       = 0;
            ram_soe_record.data_ID   = loop_road + 1;       // 数据序号
            ram_soe_record.data_old  = p->recValueBak;  // 以前的数据
            ram_soe_record.data_new  = temp1;           // 新的数据
            locate_utc.utc_secs      = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
            locate_utc.uSec_100      = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;
            GooseSub_UtcTime_To_StruTime(&locate_utc, &ram_soe_time);
            non_init_ram_soe_record((uint8 *)&ram_soe_record, &ram_soe_time);  // SOE在ram中录波

            if (p->recValueBak != temp1)  // 当前变位后本点的总状态是否变化
            {
                seq  = loop_road / MAX_NUM_IN_F6F7;  // valid: 0 1 2 3 4 < MAX_DO_GROUP_CAN_RPT
                seat = loop_road % MAX_NUM_IN_F6F7;  // valid: 0-7
                switch (p->D_member_ID)
                {
                case DO_OUTPUT_D_MEMBER:
					if (temp1 == SWITCH_ON)  // 10
                    {
                        rptBufF6[seq] |= 1 << seat;  // on
                    }
                    else  // 无效或FALSE均收回，全部按照命令报文处理，无位置报文
                    {
                        rptBufF7[seq] |= 1 << seat;  // off
                    }                   
                    break;

                default:
                    break;
                }
                p->recValueBak = temp1;
            }
            p->recBufferChg = 0;

            for (loop_group = 0; loop_group < MAX_DO_GROUP_CAN_RPT; loop_group++)  // 没有循环发送的需求，且不考虑双位置驱动2个信号的情况
            {
                if (rptBufF6[loop_group])
                {
                    p_DO_can_control_queue_report_buff     = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
                    each_Dio_control_can_socket.socket_len = 6;
                    p_DO_can_control_queue_report_buff->DO_report_len = 4;
                    p_DO_can_control_queue_report_buff->Report_type   = CAN_CODE_INT_DO_REC_OUT_CLOSE;
                    p_DO_can_control_queue_report_buff->DO_slot_ID    = loop_slot;
                    p_DO_can_control_queue_report_buff->DO_Group_ID   = loop_group;
                    p_DO_can_control_queue_report_buff->DO_state      = rptBufF6[loop_group];
                    p_DO_can_control_queue_report_buff->sum =
                        sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report_buff->DO_report_len + 1);
                    push_GooseSub_send_DIO_control_can_socket_queue_qd(&each_Dio_control_can_socket);
                }
                if (rptBufF7[loop_group])
                {
                    p_DO_can_control_queue_report_buff     = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
                    each_Dio_control_can_socket.socket_len = 6;
                    p_DO_can_control_queue_report_buff->DO_report_len = 4;
                    p_DO_can_control_queue_report_buff->Report_type   = CAN_CODE_INT_DO_REC_OUT_OPEN;
                    p_DO_can_control_queue_report_buff->DO_slot_ID    = loop_slot;
                    p_DO_can_control_queue_report_buff->DO_Group_ID   = loop_group;
                    p_DO_can_control_queue_report_buff->DO_state      = rptBufF7[loop_group];
                    p_DO_can_control_queue_report_buff->sum =
                        sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report_buff->DO_report_len + 1);
                    push_GooseSub_send_DIO_control_can_socket_queue_qd(&each_Dio_control_can_socket);
                }
            }
            all_rt_GooseSub_data_lib_qd.GooseSub_Do_Datachg_flag[loop_slot] = 0;
        }
    }
}

int8 check_GooseSub_queue_report_ok_qd(EACH_DIO_CONTROL_CAN_SOCKET_STRUCT each_Dio_control_can_socket)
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



// 开出逻辑处理，向CAN网发送开出命令，及启动命令
void CSDdoQProcess_int_qd(void)
{
    uint32                              j, dataCome;
    uint8                               tempDoState, tempDoStateLast, temp;
    uint32                              doChgState[MAX_OR_SEQ_NUM][2];  // tempFrame[1] and tempFrame[2]
    uint8                               DoBrdNo[3];
    uint16                              qd_Relay_state;
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT  each_Dio_control_can_socket;
    DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report;
    uint32                              loop_src;
    uint32                              loop_slot;
    uint32                              loop_group;
    uint8                               Do_Group_ID;
    uint32                              sel_soc;
    uint32                              sel_100us;
    uint32                              DI_slot_qd_relay_open_flag;

    dataCome = 0;
    // doStateCSD减少扫描次数
    for (loop_src = 0; loop_src < MAX_OR_SEQ_NUM; loop_src++)
    {
        doChgState[loop_src][0] = SWITCH_OFF;  // tempFrame[1] Des
        doChgState[loop_src][1] = SWITCH_OFF;  // tempFrame[1] GrpNo
        DoBrdNo[loop_src]       = 0;
    }

    // GOOSE报文控制命令
    if (pop_GooseSub_send_DIO_control_can_socket_queue_qd(INT_1MS_TASK, &each_Dio_control_can_socket) == TRUE)
    {
        if (check_GooseSub_queue_report_ok_qd(each_Dio_control_can_socket) == TRUE)
        {  // 检查报文正确性
            p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
            DoBrdNo[ETH_OR_SEQ]           = p_DO_can_control_queue_report->DO_slot_ID;        // 插件序号 从0开始
            Do_Group_ID                   = p_DO_can_control_queue_report->DO_Group_ID;       // 组号 从0开始
            if (CAN_CODE_INT_DO_REC_OUT_CLOSE == p_DO_can_control_queue_report->Report_type)  // 报文类型0x01 合
            {
                ST_DIO_RT_data_lib_qd.doStateCSD[ETH_OR_SEQ][DoBrdNo[0]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_qd_bak.doStateCSD[ETH_OR_SEQ][DoBrdNo[0]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
            }
            if (CAN_CODE_INT_DO_REC_OUT_OPEN == p_DO_can_control_queue_report->Report_type)  // Type 0xF7
            {
                ST_DIO_RT_data_lib_qd.doStateCSD[ETH_OR_SEQ][DoBrdNo[0]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_qd_bak.doStateCSD[ETH_OR_SEQ][DoBrdNo[0]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
            }
            doChgState[ETH_OR_SEQ][0] = DoBrdNo[0];   // 插件序号 从0开始
            doChgState[ETH_OR_SEQ][1] = Do_Group_ID;  // 组号 从0开始

            dataCome = SWITCH_ON;
        }
    }

    // 工具传动
    if (pop_Tools_send_DIO_control_can_socket_queue_qd(INT_1MS_TASK, &each_Dio_control_can_socket) == TRUE)
    {
        if (check_GooseSub_queue_report_ok_qd(each_Dio_control_can_socket) == TRUE)
        {  // 检查报文正确性
            p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
            DoBrdNo[TOOL_OR_SEQ]          = p_DO_can_control_queue_report->DO_slot_ID;   // 插件序号，从0开始是
            Do_Group_ID                   = p_DO_can_control_queue_report->DO_Group_ID;  // 组号，从0开始

            if (CAN_CODE_INT_DO_REC_OUT_CLOSE == p_DO_can_control_queue_report->Report_type)
            {  // 报文类型0x01 合
                ST_DIO_RT_data_lib_qd.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_qd_bak.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
            }
            if (CAN_CODE_INT_DO_REC_OUT_OPEN == p_DO_can_control_queue_report->Report_type)
            {  // Type 0xF7	分
                ST_DIO_RT_data_lib_qd.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_qd_bak.doStateCSD[TOOL_OR_SEQ][DoBrdNo[TOOL_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
            }
            doChgState[TOOL_OR_SEQ][0] = DoBrdNo[TOOL_OR_SEQ];  // 插件序号从0开始
            doChgState[TOOL_OR_SEQ][1] = Do_Group_ID;           // 组号从0开始
            dataCome                   = SWITCH_ON;
        }
    }

#ifdef	OP_SLOT_FUNC_RUN
//逻辑出口
    if (pop_Logic_send_DIO_control_can_socket_queue_qd(INT_1MS_TASK, &each_Dio_control_can_socket) == TRUE)
    {
        if (check_GooseSub_queue_report_ok_qd(each_Dio_control_can_socket) == TRUE)
        {  // 检查报文正确性
            p_DO_can_control_queue_report = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
            DoBrdNo[LOGIC_OR_SEQ] =
                p_DO_can_control_queue_report->DO_slot_ID;  // 从0开始									//插件序号
            Do_Group_ID = p_DO_can_control_queue_report->DO_Group_ID;
            if (CAN_CODE_INT_DO_REC_OUT_CLOSE == p_DO_can_control_queue_report->Report_type)  // 报文类型0x01 合
            {
                ST_DIO_RT_data_lib_qd.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_qd_bak.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] |= p_DO_can_control_queue_report->DO_state;
            }
            if (CAN_CODE_INT_DO_REC_OUT_OPEN == p_DO_can_control_queue_report->Report_type)  // Type 0x02		分
            {
                // chengenmin 2025-10-20
                ST_DIO_RT_data_lib_qd.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
                ST_DIO_RT_data_lib_qd_bak.doStateCSD[LOGIC_OR_SEQ][DoBrdNo[LOGIC_OR_SEQ]][Do_Group_ID] &= ~p_DO_can_control_queue_report->DO_state;
            }
            doChgState[LOGIC_OR_SEQ][0] = DoBrdNo[LOGIC_OR_SEQ];  // 插件序号，从0开始
            doChgState[LOGIC_OR_SEQ][1] = Do_Group_ID;           // 组号，从0开始
            dataCome                   = SWITCH_ON;             // 有新报文标志
        }
    }
#endif

    //	 或逻辑驱动继电器，每次只读取各队列的一个命令
    if (dataCome != SWITCH_ON)
    {
        return;
    }

    for (loop_src = 0; loop_src < MAX_OR_SEQ_NUM; loop_src++)
    {  // 扫描所有队列输入
        if ((doChgState[loop_src][0] < MAX_DOCPU_NUM) && (doChgState[loop_src][1] < 2))
        {  // 只要有任一CPU序号和组号不为SWITCH_OFF，表示本队列有新F6F7报文
            tempDoState = 0;
            for (j = 0; j < MAX_OR_SEQ_NUM; j++)
            {  // 每个队列新输入都要或上此前所有队列输入
                tempDoState |=
                    ST_DIO_RT_data_lib_qd
                        .doStateCSD[j][doChgState[loop_src][0]][doChgState[loop_src][1]];  // tempDoState记录当前所有命令运算后的命令结果，已更新
            }
            tempDoStateLast = ST_DIO_RT_data_lib_qd.total_doStateCSD[doChgState[loop_src][0]][doChgState[loop_src][1]];  // 历史状态，还没有更新

            if (tempDoState != tempDoStateLast)
            {  // 对比记忆
                temp                       = tempDoStateLast & tempDoState;
                DI_slot_qd_relay_open_flag = 0;
                if ((task_time.DI_slot_qd_relay_operate_1ms > 5000) && (all_DIO_comm_state_monitor_inf.qd_relay_state.DI_slot_qd_relay_state != SWITCH_ON))
                {
                    DI_slot_qd_relay_open_flag = SWITCH_ON;
                }
                if ((tempDoState > temp) && ((DI_slot_qd_relay_open_flag == SWITCH_ON) || (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state != SWITCH_ON)))
                {  // 当前变位状态由0->1,有启动，且启动继电器返校状态为分，
                    if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[doChgState[loop_src][0]].qd_flag == SWITCH_ON)
                    {  // 该DO插件经启动继电器, 排除GooseSub的复归
                        task_time.DI_slot_qd_relay_operate_1ms = 0;
                        if (tempDoState != 0)
                        {
                            QD_seq++;
                            if (QD_seq >= 255)
                            {
                                QD_seq = 2;
                            }
                            app_Switch_Start_Relay_qd(QD_seq, SWITCH_ON, ST_MAIN_CTRL_CORE1_CAN_ID, DI_BASE_CAN_ID);  // 合启动继电器
                            sel_soc   = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
                            sel_100us = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;  // 将CNT转换为100us
                            input_DI_qd_Slot_SOE_prog(
                                MCTRL_CAN_DI_QD_SOE_REPORT_TYPE, sel_soc, sel_100us, ST_MAIN_CTRL_CORE1_CAN_ID, 1, 0, SWITCH_ON);
                        }
                    }
                }

                ST_DIO_RT_data_lib_qd.total_doStateCSD[doChgState[loop_src][0]][doChgState[loop_src][1]]     = tempDoState;  // Refresh Last
                ST_DIO_RT_data_lib_qd_bak.total_doStateCSD[doChgState[loop_src][0]][doChgState[loop_src][1]] = tempDoState;  // Refresh Last
            }
        }
    }

    qd_Relay_state = 0;
    for (loop_slot = 0; loop_slot < MAX_DOCPU_NUM; loop_slot++)
    {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag != SWITCH_ON)
        {  // 该插件没有配置
            continue;
        }
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].qd_flag != SWITCH_ON)
        {  // 该插件不经启动
            continue;
        }
        for (loop_group = 0; loop_group < 2; loop_group++)
        {  // 按2组开出考虑
            if (ST_DIO_RT_data_lib_qd.total_doStateCSD[loop_slot][loop_group] != 0)
            {
                qd_Relay_state = SWITCH_ON;  // 有闭合的继电器
            }
        }
    }

    // 确保所有继电器收回才收回启动继电器（命令状态收回+延时/继电器回读状态为0）
    if ((qd_Relay_state == 0) && (ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state == SWITCH_ON))
    {  // 以前启动继电器为闭合
        // 启动继电器收回
        QD_seq++;
        if (QD_seq >= 255)
        {
            QD_seq = 1;
        }
        app_Switch_Start_Relay_qd(QD_seq, SWITCH_OFF, ST_MAIN_CTRL_CORE1_CAN_ID, DI_BASE_CAN_ID);  // 分启动继电器
        sel_soc   = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;
        sel_100us = gps_sync_inf.Irigb_Clk_Time_Edge.uSec_100_cnt;  // 将CNT转换为100us
        input_DI_qd_Slot_SOE_prog(MCTRL_CAN_DI_QD_SOE_REPORT_TYPE, sel_soc, sel_100us, ST_MAIN_CTRL_CORE1_CAN_ID, 0, 1, SWITCH_OFF);
    }
    ST_DIO_RT_data_lib_qd.cpu_qd_Relay_state = qd_Relay_state;
}


// #################################################################################
//		GooseSub告警程序区
// #################################################################################
// GooseSub接收检修不一致
void GooseSub_Test_unsame_Alm_prog_qd(void)
{
    tGooseSubCfg                 *p_GooseSub_cfg;
    EACH_ETH_PORT_COMM_INF_STRUCT    *p_each_eth_port_comm_inf_qd;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Alm_inf;
    tGOOSESUB_STSQ_STRUCT        *p_GooseSub_stsq;
    uint32                        loop_Goose;
    uint32                        loop_net;
    uint8                         alm_flag, vport;
    uint32                        life_time_ms;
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
        p_each_eth_port_comm_inf_qd = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_Goose].each_port_comm_inf;
        p_GooseSub_Alm_inf      = &GooseSub_All_Alm_inf[loop_Goose].qd_GooseSub_test_unsame_alm_inf;
        p_GooseSub_stsq         = &gooseSub_stsq_qd[loop_Goose];
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {  // 考虑双网
            life_time_ms = 2 * p_GooseSub_stsq->TTLtime[loop_net];
            if (life_time_ms < 20000)
            {
                life_time_ms = 20000;
            }
            life_time_ms = life_time_ms / 1000;
            if (equ_func_define.GooseSub_break_clear_Check_not_same_flag != SWITCH_ON)
            {  // 如没有投入GooseSub断链清检修不一致标志
                // 则GooseSub断链后保持现状,不再判检修不一致
                if (p_each_eth_port_comm_inf_qd->CommErr[loop_net] == SWITCH_ON)
                {  // GooseSub断链
                    continue;
                }
            }
            else
            {  // 否则断链后清检修不一致
                if (p_each_eth_port_comm_inf_qd->CommErr[loop_net] == SWITCH_ON)
                {  // GooseSub断链
                    p_GooseSub_Alm_inf->alm_flag_new[loop_net]    = 0;
                    p_GooseSub_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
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
            p_GooseSub_Alm_inf->alm_no_err_time[loop_net]++;
            if (p_GooseSub_Alm_inf->alm_no_err_time[loop_net] > life_time_ms)
            {  // 20秒没有告警
                p_GooseSub_Alm_inf->alm_no_err_time[loop_net] = life_time_ms + 2;
                if (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == SWITCH_ON)
                {
                    pii_GooseSubWarnInf(loop_Goose, COM_QD_GOOSESUB_TEST_UNSAME_ALM, vport, 0);  // 填写告警报文
                }
                p_GooseSub_Alm_inf->alm_flag_new[loop_net] = 0;  // 清告警
                p_GooseSub_Alm_inf->alm_flag_old[loop_net] = 0;
            }
            if ((p_GooseSub_Alm_inf->alm_flag_new[loop_net] == SWITCH_ON) && (p_GooseSub_Alm_inf->alm_flag_old[loop_net] == 0))
            {
                pii_GooseSubWarnInf(loop_Goose, COM_QD_GOOSESUB_TEST_UNSAME_ALM, vport, 1);  // 填写告警报文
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

        p_GooseSub_Alm_inf = &GooseSub_All_Alm_inf[loop_Goose].qd_GooseSub_test_unsame_alm_inf;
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
        if (DevAlmState[COM_QD_GOOSESUB_TEST_UNSAME_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_QD_GOOSESUB_TEST_UNSAME_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_QD_GOOSESUB_TEST_UNSAME_ALM] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState[COM_QD_GOOSESUB_TEST_UNSAME_ALM] != 0)
        {
            DevAlmState[COM_QD_GOOSESUB_TEST_UNSAME_ALM]    = 0;
            DevAlmStateChg[COM_QD_GOOSESUB_TEST_UNSAME_ALM] = SWITCH_ON;
        }
    }
}

// GooseSub断链
void GooseSub_Break_Alm_prog_qd(void)
{
    tGooseSubCfg              *p_GooseSub_cfg;
    EACH_ETH_PORT_COMM_INF_STRUCT *p_each_eth_port_comm_inf;
    tGOOSESUB_STSQ_STRUCT     *p_GooseSub_stsq;
    uint32                     loop_Goose;
    uint32                     loop_net;
    uint8                      alm_flag, vport;
    uint32                     GooseSub_Net_number;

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
        p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_Goose].each_port_comm_inf;
        p_GooseSub_stsq      = &gooseSub_stsq_qd[loop_Goose];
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
            if (p_each_eth_port_comm_inf->IdleCnt[loop_net] > p_GooseSub_stsq->TTLtime[loop_net] * 2)
            {  // 断链
                if (p_each_eth_port_comm_inf->CommErr[loop_net] != SWITCH_ON)
                {  // 以前没有断链
                    p_each_eth_port_comm_inf->CommErr[loop_net] = SWITCH_ON;
                    pii_GooseSubWarnInf(loop_Goose, COM_QD_GOOSESUB_BREAK_ALM, vport, 1);  // 填写告警报文
                }
            }
            else
            {  // 没有断链
                if (p_each_eth_port_comm_inf->CommErr[loop_net] == SWITCH_ON)
                {  // 以前断链
                    p_each_eth_port_comm_inf->CommErr[loop_net] = 0;
                    pii_GooseSubWarnInf(loop_Goose, COM_QD_GOOSESUB_BREAK_ALM, vport, 0);  // 填写告警报文
                }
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
        p_each_eth_port_comm_inf = &all_comm_state_monitor_inf.GooseSub_comm_state_monitor_inf_qd[loop_Goose].each_port_comm_inf;
        for (loop_net = 0; loop_net < GooseSub_Net_number; loop_net++)
        {
            if (p_each_eth_port_comm_inf->CommErr[loop_net] == SWITCH_ON)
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
        if (DevAlmState[COM_QD_GOOSESUB_BREAK_ALM] != SWITCH_ON)
        {
            DevAlmState[COM_QD_GOOSESUB_BREAK_ALM]    = SWITCH_ON;
            DevAlmStateChg[COM_QD_GOOSESUB_BREAK_ALM] = SWITCH_ON;
        }
    }
    else
    {
        if (DevAlmState[COM_QD_GOOSESUB_BREAK_ALM] != 0)
        {
            DevAlmState[COM_QD_GOOSESUB_BREAK_ALM]    = 0;
            DevAlmStateChg[COM_QD_GOOSESUB_BREAK_ALM] = SWITCH_ON;
        }
    }
}

// #####################################################################################
//		检修不一致程序区
// #####################################################################################

// 装置检修更新后，刷新检修不一致状态
void refresh_check_unsame_state_qd(uint16 GooseSub_ID)
{
    uint8                         portnum;
    uint8                         loop_j;
    tGooseSubCfg                 *Goosesub_cfg;
    uint8                         temptestmode;
    EACH_GOOSESUB_ALM_INF_STRUCT *p_GooseSub_Alm_inf_qd;

    Goosesub_cfg = &pii_gooseSub_qd[GooseSub_ID];
    if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {
        portnum = 2;  // 同源双网两个网口
    }
    else
    {
        portnum = 1;  // 单网或异源双网 仅一个网口
    }
    if (Goosesub_cfg->cfgFlag != SWITCH_ON)  // 没有订阅退出
    {
        GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][0] = 0;
        GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][1] = 0;
        return;
    }

    p_GooseSub_Alm_inf_qd = &GooseSub_All_Alm_inf[GooseSub_ID].qd_GooseSub_test_unsame_alm_inf;

    for (loop_j = 0; loop_j < portnum; loop_j++)
    {
        temptestmode = GooseSub_testunsame_qd.goose_TestValid_double[GooseSub_ID][loop_j];
        if (equ_func_define.GooseSub_Check_not_same_only_flag == SWITCH_ON)
        {
            if ((temptestmode == SWITCH_ON) && (GooseSub_testunsame.Equ_TestEna != SWITCH_ON))
            {  // 对方检修，本装置没有检修，才置检修不一致
                GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_flag_new[loop_j]                   = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_no_err_time[loop_j]                = 0;
            }
            else
            {
                GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][loop_j]      = 0;
                GooseSub_testunsame_qd.check_Equ_TestEna_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_flag_new[loop_j]                        = 0;
                p_GooseSub_Alm_inf_qd->alm_no_err_time[loop_j]                     = 30;
            }
        }
        else
        {
            if (((GooseSub_testunsame.Equ_TestEna != SWITCH_ON) && (temptestmode == SWITCH_ON)) ||
                ((GooseSub_testunsame.Equ_TestEna == SWITCH_ON) && (temptestmode == 0)))
            {
                GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_flag_new[loop_j]                   = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_no_err_time[loop_j]                = 0;
            }
            else
            {
                GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][loop_j]      = 0;
                GooseSub_testunsame_qd.check_Equ_TestEna_flag[GooseSub_ID][loop_j] = SWITCH_ON;
                p_GooseSub_Alm_inf_qd->alm_flag_new[loop_j]                        = 0;
                p_GooseSub_Alm_inf_qd->alm_no_err_time[loop_j]                     = 30;
            }
        }
    }
}

// 本装置检修状态改变
void Equ_TestEnaChgDef_qd_prog(void)
{
    uint16 loop_GooseSub;

    // 检修压板变化
    for (loop_GooseSub = 0; loop_GooseSub < all_ccd_GooseSub_inf.GooseSub_number; loop_GooseSub++)
    {
        if (pii_gooseSub_qd[loop_GooseSub].cfgFlag != SWITCH_ON)
        {  // 没有配置
            continue;
        }
        // 重新更新检修不一致状态
        refresh_check_unsame_state_qd(loop_GooseSub);  // 刷新各GooseSub检修不一致状态
    }
}

// 获得检修不一致标志
// 输入：GooseSub_ID--GooseSub订阅号
// 返回：
// temptestmode--检修状态，  SWITCH_ON--检修
// check_unsame_flag --检修不一致状态 SWITCH_ON --检修不一致
void get_check_unsame_flag_qd(uint16 GooseSub_ID, uint8 *p_temptestmode, uint8 *p_check_unsame_flag)
{
    tGooseSubCfg *Goosesub_cfg;

    Goosesub_cfg         = &pii_gooseSub_qd[GooseSub_ID];
    *p_check_unsame_flag = 0;
    *p_temptestmode      = 0;

    if (Goosesub_cfg->Goosesub_net.Goose_Double_mode == GOOSESUB_DOUBLE_NET)
    {  // 为双网
        if ((GooseSub_testunsame_qd.goose_TestValid_double[GooseSub_ID][0] == SWITCH_ON) ||
            (GooseSub_testunsame_qd.goose_TestValid_double[GooseSub_ID][1] == SWITCH_ON))
        {
            *p_temptestmode = SWITCH_ON;
        }
        else
        {
            *p_temptestmode = 0;
        }
        if ((GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][0] == SWITCH_ON) ||
            (GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][1] == SWITCH_ON))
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
        *p_temptestmode      = GooseSub_testunsame_qd.goose_TestValid_double[GooseSub_ID][0];
        *p_check_unsame_flag = GooseSub_testunsame_qd.check_unsame_flag[GooseSub_ID][0];
    }
}

#endif
