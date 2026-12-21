#ifndef __TIME_MANAGE_H__INCLUDE__
#define __TIME_MANAGE_H__INCLUDE__

//B码状态位
#define  TIME_MANAGE_IRIG_B_NO_SIGNAL		0 		///< 无信号, 约50ms无脉冲置位;捕获到脉冲立即清除
#define  TIME_MANAGE_IRIG_B_ERR_CODEELE		1		///< 校验错-码元错, 码元序列错置位;解完前75个连续码元(如果有校验还要校验正确)清除
#define  TIME_MANAGE_IRIG_B_ERR_CHECKSUM	2		///< 校验错-校验和错, 有校验且校验和错误时置位;下一秒校验和正确时清除
#define  TIME_MANAGE_IRIG_B_ERR_LEAPSEC		3 		///< 校验错-闰秒标志非法, 检测到非法闰秒标志时置位;下一秒无非法闰秒则清除
#define  TIME_MANAGE_IRIG_B_ERR_TQ			4	    ///< 时间质量无效, 当时间质量为 大于4us 时置位;小于4us时清除

#define  TIME_MANAGE_IRIG_B_LOSS_SEVICE		5		//< 时间服务状态。置1表示同步异常;0表示正常同步中
#define  TIME_MANAGE_IRIG_B_ERR_JUMP_1S		6		///< 时间跳变 当年，月、日、时、分、秒跳变大于+-1秒时置1;与本机时间恢复一致时清0;时间管理退出时清0。
#define  TIME_MANAGE_IRIG_B_ERR_JUMP_3600S	7		///< 时间跳变3600秒。


#define		REC_IRIGB_ERR_NUMBER_3S			3		//B码接收出错次数

typedef struct
{ 
	uint32	irigb_err_number[8];
	uint32	once_rec_Irigb_flag;				//曾经已收到过B码标志
	uint32	m_SrcErrJump_1s;					//有源时 IRIGB跳变+-1秒标志
	uint32	m_SrcErrJump_1s_number;				//有源时 IRIGB跳变+-1秒次数

	uint32	m_SrcErrJump_3600s;					//无源到有源，时间跳变3600秒

	CLK_TIME_EDGE	time_manage_PPSEdge;		//时间管理信息
	uint32			samp_cnt_ID_ack;			//采样CNT序号确认值
	uint32			m_SyncState;				//对时状态
	uint32			irigb_src_state;			//B码对时状态
	uint32			follow_continue_time;		//同步持续时间
	uint32			lost_continue_time;			//失步连续时间
	uint32			jump_1s_number;				//跳变1秒
	uint32			jump_3600s_number;			//跳变3600秒
	uint32			jump_1s_3600s_number;		//跳变1或3600秒
}TIME_MANAGE_IRIGB_INF_STRUCT;

extern TIME_MANAGE_IRIGB_INF_STRUCT	time_manage_irigb_inf;

void time_manage_init(void);
void time_manage_synctime_sync_statemachine(void);
void time_manage_synctime_time_run_hard_int(void);
void time_manage_logic_run_1s(void);

#endif	