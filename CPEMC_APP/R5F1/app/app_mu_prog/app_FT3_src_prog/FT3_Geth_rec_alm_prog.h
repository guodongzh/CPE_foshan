#ifndef __FT3_GETH_REC_ALM_PROG_H_
#define __FT3_GETH_REC_ALM_PROG_H_ 1


// ########################################################################
//			FT3Sub告警结构区域
// ########################################################################

typedef enum
{
    EACH_FT3SUB_ALL_ALM	   = 0,                 //1 FT3Sub模块告警总
    EACH_FT3SUB_BREAK_ALM   ,					//2 FT3Sub断链标志
	EACH_FT3SUB_REPORT_ERR	,					//3 FT3Sub报文异常

    FT3SUB_ALM_COUNT
} FT3SUB_ALM_ENUM;

#if ((defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))

typedef struct
{
	uint32	rec_err_number;			//	接收出错次数
    uint32  alm_err_delay_time;		//  告警延时
} EACH_FT3SUB_ALM_INF_STRUCT;

// FT3Sub告警状态
typedef struct
{
    uint32							FT3Sub_Alm_Flag[FT3SUB_ALM_COUNT];         // FT3Sub告警
    uint32							FT3Sub_Alm_Change_Flag[FT3SUB_ALM_COUNT];  // FT3Sub告警变化标志
	EACH_FT3SUB_ALM_INF_STRUCT		FT3Sub_Alm_Inf[FT3SUB_ALM_COUNT];			//FT3Sub告警信息
} FT3SUB_ALM_STATE_STRUCT;

// FT3Sub告警状态
typedef struct
{
    uint32							Geth_SVPub_Alm_Flag;         // GethPub告警
    uint32							Geth_SVPub_Alm_Change_Flag;  // GethPub告警变化标志
	EACH_FT3SUB_ALM_INF_STRUCT		Geth_SVPub_Alm_Inf;			//GethPub告警信息
} GETH_SVPUB_ALM_STATE_STRUCT;

extern FT3SUB_ALM_STATE_STRUCT	   All_FT3Sub_Alm_state[MAX_FT3_PORT_NUMBER];		 // FT3Sub告警状态

void init_FT3Sub_GethSVPub_alm_state(void);
void judge_FT3Sub_Alm_main_prog_100ms(void);

void judge_Geth_SVPub_Alm_prog_100ms(void);
void judge_SVPub_no_Sync_alm_100ms(void);
#endif

#endif
