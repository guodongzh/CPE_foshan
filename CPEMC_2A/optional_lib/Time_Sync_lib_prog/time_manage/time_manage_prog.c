#include "../time_all_include.h"

#ifdef TIME_MANAGE_FUNC

TIME_MANAGE_IRIGB_INF_STRUCT	time_manage_irigb_inf;

int32 synctime_edge_diff(const CLK_TIME_EDGE* pEdge1, const CLK_TIME_EDGE* pEdge2);
int8 cmp_synctime_edge_equ(const CLK_TIME_EDGE* pEdge1, const CLK_TIME_EDGE* pEdge2);

void time_manage_init(void)
{
	memset((char *)&time_manage_irigb_inf,0,sizeof(time_manage_irigb_inf));
	time_manage_irigb_inf.lost_continue_time=50;
	time_manage_irigb_inf.time_manage_PPSEdge.nUTC=Clk_Time_Edge.nUT;
	Clk_Time_Edge.time_manage_nUTC=Clk_Time_Edge.nUT;			//对时源SOC时标
}


void time_manage_logic_run_1s(void)
{

//无信号, 约50ms无脉冲置位;捕获到脉冲立即清除
	if ((Irigb_Decoder_lib.nErrorState & IRIG_B_NO_SIGNAL)!=0)	
	{
		time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_NO_SIGNAL]++;
		if(time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_NO_SIGNAL]>REC_IRIGB_ERR_NUMBER_3S)
		{
			Clk_Time_Edge.time_manage_rec_irigb_inf  |= (1<<TIME_MANAGE_IRIG_B_NO_SIGNAL);
		}
	}
	else
	{
		time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_NO_SIGNAL]=0;
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_NO_SIGNAL);
	}
///< 校验错-码元错, 码元序列错置位;解完前75个连续码元(如果有校验还要校验正确)清除
	if ((Irigb_Decoder_lib.nErrorState & IRIG_B_ERR_CODEELE)!=0)	
	{
		time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_ERR_CODEELE]++;
		if(time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_ERR_CODEELE]>REC_IRIGB_ERR_NUMBER_3S)
		{
			Clk_Time_Edge.time_manage_rec_irigb_inf  |= (1<<TIME_MANAGE_IRIG_B_ERR_CODEELE);
		}
	}
	else
	{
		time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_ERR_CODEELE]=0;
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_ERR_CODEELE);
	}
///< 校验错-校验和错, 有校验且校验和错误时置位;下一秒校验和正确时清除
	if ((Irigb_Decoder_lib.nErrorState & IRIG_B_ERR_CHECKSUM)!=0)	
	{
		time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_ERR_CHECKSUM]++;
		if(time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_ERR_CHECKSUM]>REC_IRIGB_ERR_NUMBER_3S)
		{
			Clk_Time_Edge.time_manage_rec_irigb_inf  |= (1<<TIME_MANAGE_IRIG_B_ERR_CHECKSUM);
		}
	}
	else
	{
		time_manage_irigb_inf.irigb_err_number[TIME_MANAGE_IRIG_B_ERR_CHECKSUM]=0;
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_ERR_CHECKSUM);
	}

//校验错-闰秒标志非法, 检测到非法闰秒标志时置位;下一秒无非法闰秒则清除
	if((Irigb_Decoder_lib.nErrorState & IRIG_B_ERR_LEAPSEC)!=0)
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf  |= (1<<TIME_MANAGE_IRIG_B_ERR_LEAPSEC);
	}
	else
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_ERR_LEAPSEC);
	}

//时间品质>4
	if (Irigb_Decoder_lib.timeQuality > 4)	
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf  |= (1<<TIME_MANAGE_IRIG_B_ERR_TQ);
	}
	else
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_ERR_TQ);
	}

//置跳变标志
	if (time_manage_irigb_inf.m_SrcErrJump_1s == SWITCH_ON)
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf |= (1<<TIME_MANAGE_IRIG_B_ERR_JUMP_1S);
	}
	else
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_ERR_JUMP_1S);
	}

	if (time_manage_irigb_inf.m_SrcErrJump_3600s == SWITCH_ON)
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf |= (1<<TIME_MANAGE_IRIG_B_ERR_JUMP_3600S);
	}
	else
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf  &= ~(1<<TIME_MANAGE_IRIG_B_ERR_JUMP_3600S);
	}

//置服务异常
	if (sync_logic_inf.m_SyncState == eSCHS_Follow)			//在跟随状态
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf &= ~(1<<TIME_MANAGE_IRIG_B_LOSS_SEVICE);
	}
	else
	{
		Clk_Time_Edge.time_manage_rec_irigb_inf |= (1<<TIME_MANAGE_IRIG_B_LOSS_SEVICE);
	}

}

//1个硬中断执行一次
void time_manage_synctime_time_run_hard_int(void)
{
static uint32	pre_nFrc=0;								//预秒等分，当秒沿为1时，设置nFrc


	time_manage_irigb_inf.time_manage_PPSEdge.nLeapSecond=Clk_Time_Edge.nLeapSecond;

	pre_nFrc++;
	if(pre_nFrc>=Irigb_setting.r_IRQFreq){		//预秒等分
		pre_nFrc=0;
	}

	time_manage_irigb_inf.time_manage_PPSEdge.nFrc++;								//本地中断次数+1
	if (time_manage_irigb_inf.time_manage_PPSEdge.nFrc >= Irigb_setting.r_IRQFreq){		//秒沿时刻 r_IRQFreq=5000 1秒的中断个数, 秒沿时刻				
		time_manage_irigb_inf.time_manage_PPSEdge.nFrc = 0;										//中断计数清0
	}

	// 查询本地FPGA的PPS输出秒沿 是否有新秒沿到来
	if(Locate_out_pps_inf.samp_cnt_ID_new!=time_manage_irigb_inf.samp_cnt_ID_ack)			//采样计数序号变化
	{
		time_manage_irigb_inf.samp_cnt_ID_ack=Locate_out_pps_inf.samp_cnt_ID_new;
		if(time_manage_irigb_inf.samp_cnt_ID_ack==0){				//秒沿时刻,AD采样序号
			if(pre_nFrc==0){					//已确认秒沿
				time_manage_irigb_inf.time_manage_PPSEdge.nFrc=0;						//收到本地秒沿后，由于要给其它Core，需提前3个采样脉冲计数值
			}			
			pre_nFrc=0;
		}
		else if(time_manage_irigb_inf.samp_cnt_ID_ack <20)				//不是采用序号为0，但在1~19之间
		{
			pre_nFrc=0;			
		}		
	}

	if(time_manage_irigb_inf.time_manage_PPSEdge.nFrc == 0)					//整秒时刻
	{
		utc_plus_plus(&time_manage_irigb_inf.time_manage_PPSEdge.nUTC, &time_manage_irigb_inf.time_manage_PPSEdge.nLeapSecond);		//UTC时间+1,考虑到润秒		
		time_manage_irigb_inf.time_manage_PPSEdge.nHwClkTag = time_manage_irigb_inf.time_manage_PPSEdge.nHwClkTag + Clk_Time_Edge.nHwClkPeriod;
	}

	Clk_Time_Edge.time_manage_nUTC = time_manage_irigb_inf.time_manage_PPSEdge.nUTC;
}


void time_manage_synctime_sync_statemachine(void)
{
	int32	nUtcDiff;
	uint32	refresh_PPSEdge_flag;
	uint32  temp_uint32;
	

	Clk_Time_Edge.time_manage_nUTC = time_manage_irigb_inf.time_manage_PPSEdge.nUTC;


	if(Irigb_shake_inf.i_SrcAlive  != TRUE)				//无源
	{
		time_manage_irigb_inf.irigb_src_state=0;
	}

	switch (sync_logic_inf.m_SyncState)
	{
	case eSCHS_Lose:
		time_manage_irigb_inf.m_SrcErrJump_1s = 0;
		time_manage_irigb_inf.m_SrcErrJump_1s_number=0;
		time_manage_irigb_inf.follow_continue_time=0;
		time_manage_irigb_inf.lost_continue_time++;
		if(time_manage_irigb_inf.lost_continue_time<12)
		{
			time_manage_irigb_inf.time_manage_PPSEdge.nFrc=Clk_Time_Edge.nFrc;
			break;
		}

		refresh_PPSEdge_flag =0;

		if(time_manage_irigb_inf.once_rec_Irigb_flag!=SWITCH_ON)			//从来没有收到B码
		{
			refresh_PPSEdge_flag = SWITCH_ON;
		}
		if((time_manage_irigb_inf.m_SrcErrJump_3600s == 0)&&(Irigb_shake_inf.i_SrcAlive  == FALSE))		//误差小于3600秒，且无源
		{
			refresh_PPSEdge_flag = SWITCH_ON;
		}	
		if(refresh_PPSEdge_flag==SWITCH_ON)
		{
			time_manage_irigb_inf.time_manage_PPSEdge=Clk_Time_Edge;  //对时管理状态=实时状态				
		}		
		else 
		{
			time_manage_irigb_inf.time_manage_PPSEdge.nFrc=Clk_Time_Edge.nFrc;
		}
		time_manage_irigb_inf.m_SyncState=sync_logic_inf.m_SyncState;
		break;
	case eSCHS_Keeping:
		time_manage_irigb_inf.follow_continue_time=0;
		time_manage_irigb_inf.lost_continue_time=0;
		time_manage_irigb_inf.m_SyncState=sync_logic_inf.m_SyncState;
		time_manage_irigb_inf.time_manage_PPSEdge.nFrc=Clk_Time_Edge.nFrc;		
		break;

	case eSCHS_Follow:	
		time_manage_irigb_inf.lost_continue_time=0;
		time_manage_irigb_inf.follow_continue_time++;
		if((time_manage_irigb_inf.follow_continue_time<6)||((Clk_Time_Edge.nTimeState & SYNCLK_FPGA_SYNC_FOLLOW_MASK)==0))		// FPGA没有同步标志
		{
			time_manage_irigb_inf.time_manage_PPSEdge.nFrc=Clk_Time_Edge.nFrc;
			break;
		}
		if(((time_manage_irigb_inf.m_SyncState==eSCHS_Lose)||(time_manage_irigb_inf.m_SyncState==eSCHS_Keeping))&&(time_manage_irigb_inf.irigb_src_state!=SWITCH_ON))		//上次为失步状态且无源
		{
			if(time_manage_irigb_inf.once_rec_Irigb_flag==SWITCH_ON)
			{
				nUtcDiff = synctime_edge_diff(&(time_manage_irigb_inf.time_manage_PPSEdge), &Clk_Time_Edge);
				if (abs(nUtcDiff) <= 3600)
				{
					time_manage_irigb_inf.time_manage_PPSEdge=Clk_Time_Edge;  //对时管理状态=实时状态
					time_manage_irigb_inf.m_SrcErrJump_3600s = 0;
					
				}
				else
				{
					time_manage_irigb_inf.m_SrcErrJump_3600s = SWITCH_ON;
					time_manage_irigb_inf.jump_3600s_number++;
				}
			}
			else					//上电第一次收到B码
			{
				time_manage_irigb_inf.time_manage_PPSEdge=Clk_Time_Edge;  //对时管理状态=实时状态
			}
		}
		else if ((Irigb_shake_inf.i_SrcAlive  == TRUE)&&(time_manage_irigb_inf.m_SrcErrJump_3600s == 0))	//有源,且误差小于3600
		{			
			if (cmp_synctime_edge_equ(&(time_manage_irigb_inf.time_manage_PPSEdge), &Clk_Time_Edge) != TRUE)	// 跳变大于1s的跳变	
			{							

				time_manage_irigb_inf.jump_1s_number++;
				time_manage_irigb_inf.m_SrcErrJump_1s_number++;
				if(time_manage_irigb_inf.m_SrcErrJump_1s_number>=3)
				{
					time_manage_irigb_inf.m_SrcErrJump_1s = SWITCH_ON;
				}
				else
				{
					break;
				}
			}
			else
			{
				time_manage_irigb_inf.time_manage_PPSEdge=Clk_Time_Edge;  //对时管理状态=实时状态				
				time_manage_irigb_inf.m_SrcErrJump_1s =0;
				time_manage_irigb_inf.m_SrcErrJump_1s_number=0;
			}
		}
		time_manage_irigb_inf.once_rec_Irigb_flag=SWITCH_ON;			//已收到B码标志
		time_manage_irigb_inf.irigb_src_state=SWITCH_ON;		//置有源
		time_manage_irigb_inf.m_SyncState=sync_logic_inf.m_SyncState;
		if((time_manage_irigb_inf.m_SrcErrJump_3600s == 0)&&(time_manage_irigb_inf.m_SrcErrJump_1s == 0))		//误差<3600秒，且无跳变
		{
			time_manage_irigb_inf.time_manage_PPSEdge.nFrc=Clk_Time_Edge.nFrc;
		}
		else
		{
			time_manage_irigb_inf.jump_1s_3600s_number++;
			
		}
		break;

	default:
		time_manage_irigb_inf.follow_continue_time=0;
		time_manage_irigb_inf.lost_continue_time=0;
		break;
	}
	temp_uint32 = (time_manage_irigb_inf.jump_1s_3600s_number % 1000);
	temp_uint32 = temp_uint32 * 1000 +(time_manage_irigb_inf.jump_3600s_number % 1000);
	temp_uint32= temp_uint32 * 1000 + time_manage_irigb_inf.jump_1s_number;

	Clk_Time_Edge.Core0_test_inf =temp_uint32;
}

/// return pEdge1-pEdge2
int32 synctime_edge_diff(const CLK_TIME_EDGE* pEdge1, const CLK_TIME_EDGE* pEdge2)
{
	uint32 nUTC1, nUTC2;
	uint32  nLS1, nLS2;
	sint32 nDiffClk;
	uint32    nSeconds;
	uint32    nIndex;

	nUTC1 = pEdge1->nUTC;
	nLS1  = pEdge1->nLeapSecond;
	nUTC2 = pEdge2->nUTC;
	nLS2  = pEdge2->nLeapSecond;
	nDiffClk = pEdge1->nHwClkTag - pEdge2->nHwClkTag;
	nSeconds = 0;
	if (abs(nDiffClk) > (FPGA_CLK_1SEC / 2))
	{
		nSeconds = (abs(nDiffClk) + (FPGA_CLK_1SEC / 2)) / FPGA_CLK_1SEC;	//相差秒数
		if (nDiffClk > 0)
		{// 1>2
			for (nIndex = 0; nIndex < nSeconds; nIndex++)
				utc_plus_plus(&nUTC2, &nLS2);
		}
		else
		{// 1<2
			for (nIndex = 0; nIndex < nSeconds; nIndex++)
				utc_plus_plus(&nUTC1, &nLS1);
		}
	}
	return (int32)(nUTC1 - nUTC2);
}


/// return pEdge1-pEdge2
//比较2个秒是否相等
//返回：TRUE--相等，FALSE--不等
int8 cmp_synctime_edge_equ(const CLK_TIME_EDGE* pEdge1, const CLK_TIME_EDGE* pEdge2)
{
	uint32 nUTC1, nUTC2;
	uint32  nLS1, nLS2;
	sint32 nDiffClk;
	uint32    nSeconds;
	uint32    nIndex;

	nUTC1 = pEdge1->nUTC;
	nLS1  = pEdge1->nLeapSecond;
	nUTC2 = pEdge2->nUTC;
	nLS2  = pEdge2->nLeapSecond;
	if(nUTC1 ==	nUTC2)				//2个秒相等
	{
		return TRUE;
	}
	nDiffClk = pEdge1->nHwClkTag - pEdge2->nHwClkTag;
	nSeconds = 0;
	if (abs(nDiffClk) > (FPGA_CLK_1SEC / 2))
	{
		nSeconds = (abs(nDiffClk) + (FPGA_CLK_1SEC / 2)) / FPGA_CLK_1SEC;	//相差秒数
		if (nDiffClk > 0)
		{// 1>2
			for (nIndex = 0; nIndex < nSeconds; nIndex++)
				utc_plus_plus(&nUTC2, &nLS2);
		}
		else
		{// 1<2
			for (nIndex = 0; nIndex < nSeconds; nIndex++)
				utc_plus_plus(&nUTC1, &nLS1);
		}
	}
	if(nUTC1 ==	nUTC2)		//补偿秒沿后，2个秒相等
	{
		return TRUE;
	}
	return FALSE;			//不相等
}

#endif
