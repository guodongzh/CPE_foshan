#ifndef __APP_SVPUB_SEND_H_
#define __APP_SVPUB_SEND_H_ 1

#define	SV_SRC_DATA_LIB_CLEAR_REC_FLAG_DELAY_POINT			5	//清原始数据库接收标志延时点数


//千兆以太网规约状态定义
#define	GETH_PUB_ALM_STATE_CHECK_BIT					0x01		//检修
#define	GETH_PUB_ALM_STATE_SYNC_BIT						0x02		//同步
#define	GETH_PUB_ALM_STATE_AD_ERR_BIT					0x04		//AD故障

// ################################################################################
//			SVPub发送缓存区定义
// ################################################################################
#define	 GA_MAX_ETHFRAME_LEN   					 1560	// 以太网最大帧长


typedef struct
{
	uint16			 frame_flag;				//已配置标志
	uint16			 send_flag;					//发送标志
	uint32			 eth_send_mask;					//以太网发送屏蔽位
	uint8			 mac_dest_addr[6];				//MAC目的地址
	uint16			 eth_type;						//以太网类型
	TCI_STRUCT       tci;
	uint16			 apduLength;		//以太网包长byte, 字节个数,从APPID以后开始
	uint8 			 apdu[GA_MAX_ETHFRAME_LEN];		//报文区
} IEC61850_Frame_STRUCT;

typedef struct
{	
	IEC61850_Frame_STRUCT     	each_iec61850_sv_send[PII_MAX_SVPUB_NUM];
}IEC61850_SV_SEND_STRUCT;

//同步发送标志
typedef struct
{
	uint16	sync_flag;							//发送同步标志
	int16	sv_send_cnt;						//SV发送的CNT
	uint16	cmp_cnt_expect;						//判断跳变的CNT

	uint32  slave_sync_flag;					//从DSP读到的同步标志
	uint32  slave_sync_flag_bak;				//从DSP读到的同步标志备份
	uint32	not_sync_cnt;						//外部没有同步时的CNT
	uint32	sync_2_nosync_delay;					//同步到失步延时
	uint16	sync_delay;							//同步延时s

	uint32	send_cnt_err_not_sync_delay;			//有1点大于8000，延时2.5秒后再置同步

	uint32	SV_92_Cnt0_send_TimeStamp;							//SV9_2 CNT=0发送时间戳
	uint32	PPS_TimeStamp;										//PPS的时间戳	

}SEND_ADJ_CNT_STRUCT;



extern SEND_ADJ_CNT_STRUCT			send_adj_cnt;
extern IEC61850_SV_SEND_STRUCT		all_send_IEC92_buff;

void	input_all_samp_out_RT_lib_main();
void	input_SVPub_realdata(void);

#endif
