#ifndef _TIME_MANAGE_FUNC_
#define _TIME_MANAGE_FUNC_		1

//调试工具监视信息
#define	MONITOR_TIME_MANAGE_REC_SOE_UTC					0			//接收时间管理SOE的SOC
#define	MONITOR_TIME_MANAGE_REC_SOE_1US					1			//接收时间管理SOE的us数
#define	MONITOR_TIME_MANAGE_SEND_SOE_UTC				2			//发送时间管理SOE的SOC
#define	MONITOR_TIME_MANAGE_SEND_SOE_1US				3			//发送时间管理SOE的us数
#define	MONITOR_TIME_MANAGE_IRIGB_SOC					4			//B码的SOC时间
#define	MONITOR_TIME_MANAGE_SOC							5			//时间管理的SOC时间
#define	MONITOR_TIME_MANAGE_GOOSESUB_CHANGE_NUMBER		6			//时间管理GooseSub变位次数
#define	MONITOR_TIME_MANAGE_CORE0_STATE					7			//时间管理的Core0状态,1~5-源 2-服务 3-跳变
#define	MONITOR_TIME_MANAGE_GOOSE_STATE					8			//时间管理Goose状态,1~2-接发SOE 3-源 4-服务 5-跳变 6-接收
#define MONITOR_TIME_MANAGE_CORE0_TEST_INF				9			//时间管理Core0调试信息		


//B码状态位
//B码状态位
#define  TIME_MANAGE_IRIG_B_NO_SIGNAL		0 		///< 无信号, 约50ms无脉冲置位;捕获到脉冲立即清除
#define  TIME_MANAGE_IRIG_B_ERR_CODEELE		1		///< 校验错-码元错, 码元序列错置位;解完前75个连续码元(如果有校验还要校验正确)清除
#define  TIME_MANAGE_IRIG_B_ERR_CHECKSUM	2		///< 校验错-校验和错, 有校验且校验和错误时置位;下一秒校验和正确时清除
#define  TIME_MANAGE_IRIG_B_ERR_LEAPSEC		3 		///< 校验错-闰秒标志非法, 检测到非法闰秒标志时置位;下一秒无非法闰秒则清除
#define  TIME_MANAGE_IRIG_B_ERR_TQ			4	    ///< 时间质量无效, 当时间质量为 大于4us 时置位;小于4us时清除

#define  TIME_MANAGE_IRIG_B_LOSS_SEVICE		5		//< 时间服务状态。置1表示同步异常;0表示正常同步中
#define  TIME_MANAGE_IRIG_B_ERR_JUMP_1S		6		///< 时间跳变 当年，月、日、时、分、秒跳变大于+-1秒时置1;与本机时间恢复一致时清0;时间管理退出时清0。
#define  TIME_MANAGE_IRIG_B_ERR_JUMP_3600S	7		///< 时间跳变3600秒。



//GooseSub的点号
#define	TIME_MANAGE_GOOSESUB_INPUT		0			//时间管理输入

//GoosePub的点号
typedef enum
{
		TIME_MANAGE_GOOSEPUB_REC_SOE =	0,			//0-时间管理接收SOE
		TIME_MANAGE_GOOSEPUB_SEND_SOE	,			//1-时间管理发送SOE
		TIME_MANAGE_SRC_ERR				,			//2-外部时钟源信号错误 对时源异常-1，正常-0
		TIME_MANAGE_SERVICE_ERR			,			//3-对时服务错误，同步异常-1 同步-0
		TIME_MANAGE_PPS_JUMP_FLAG		,			//4-跳秒标志     跳变-1 正常--0
		TIME_MANAGE_GOOSESUB_STATE		,			//5-对时管理GooseSub状态
		MAX_TIME_MANAGE_NUMBER			,			//6-对时管理最大数量
}GOOSEPUB_TIME_MANAGE_INF_ENUM;


//对时的状态
typedef struct  
{
	uint32			Core0_Rec_irigb_state;
	uint32			Time_manage_Goose_state[MAX_TIME_MANAGE_NUMBER];		//对时管理Goose状态
	uint32			Rec_TimeSoc;                                             //接收时间SOC
	int32			Rec_Timeus;				//接收时间us

	uint32			Send_TimeSoc;			//发送时间
	int32			Send_Timeus;

	uint32			monitor_time_manage_inf[10];							//同步时间管理监视信息			

}GOOSE_TIME_MANAGE_INF_STRUCT;


extern GOOSE_TIME_MANAGE_INF_STRUCT			Goose_Time_manage_inf;

void Time_Manage_init(void);
int8 GoosePub_data_config_Time_Manage(tGooseDataPub *pGooseDataPub, uint32 GoosePub_ID, uint32 dataset_ID);
void GoosePub_Time_Manage_Init(uint8 stVal, UTC_TIME *RtUtcTime, uint8 UsedVal);
int8 GoosePub_TimeManager_bool_time_From(uint32 sel_soc, uint32 sel_100us, uint32 road_ID, uint32 FirstBrdRun);
int8 GoosePub_TimeManager_bool_From(uint32 road_ID, uint32 FirstBrdRun);
void Time_Manage_GooseSub(uint32 eth_time_stamp);
void time_manage_1s_task(void);
void handle_GooseSub_Time_Manage_Bool(uint8 tempbool, uint32 PortNo,tGooseDataSub *pGooseDataSub, NET_RAW_PKG_INFO *pInfo);
void time_manage_1s_task(void);
#endif
