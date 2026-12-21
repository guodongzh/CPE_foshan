#ifndef __PII_CONFIG_SVPUB_INIT_H_
#define __PII_CONFIG_SVPUB_INIT_H_ 1


// ####################################################################
//							CCD的SVPUB结构定义区域
// ####################################################################
#define			MU_SV_LIB_XUHAO_NAME_NUMBER		20			//SV名称字符个数
#define			MAX_MU_OUTPUT_ROAD_NUMBER		60			//9-2 最大MU输出的通道数 最大60路
typedef struct
{
	uint32				cfg_flag;												//已配置标志
	uint8				svpub_name[MU_SV_LIB_XUHAO_NAME_NUMBER];				//SV发布名称
	CCD_SARRD_STRUCT	SVPub_ccd_sAddr;										//svpub的短地址
}CCD_SVPUB_DATA_NAME_STRUCT;


typedef struct
{
	uint8	cfgflag;											//已配置标志
	uint8	svID[IEC_61850_VISIBLE_STRING_MAX_LENGTH+5];
	uint8	Mac_addr[6];										//MAC地址
	uint8	port_number;
	uint8	net_port_ID[MAX_ETH_NETPORT_NUMBER];				//的网口序号
	uint8	net_cpu_slot[MAX_ETH_NETPORT_NUMBER];				//网口在CPU槽号（从开始）
	uint16	appid;
	uint32	ConfRev;
	uint16	ChildCount;								//GoosePub的成员个数
	uint16	Priority;								//优先级
	uint16	VlanID;
	CCD_SVPUB_DATA_NAME_STRUCT		SVPub_data_inf[MAX_MU_OUTPUT_ROAD_NUMBER];		//发布的各成员信息
}CCD_SVPUB_INF_STRUCT;

#define	MAX_GETH_PORT_NUMBER			8	

typedef struct
{
	uint8						SVPub_first_run_flag;						//第一次进入SVPub GOCBref
	uint32						SVPub_ccd_define_flag;						//SVPub在CCD定义标志，SWITCH_ON--已定义
	uint32						Geth_SVPub_rated[MAX_GETH_PORT_NUMBER];		//千兆网各端口发布速率 0-不发送，1-100K，2-50K，10-10K
	uint16						SVPub_number;								//SVPub个数
	CCD_SVPUB_INF_STRUCT		SVPub_inf[PII_MAX_SVPUB_NUM];				//GoosePub信息
}ALL_CCD_SVPUB_INF_STRUCT;


// #####################################################################
//				9-2发送的配置
// #####################################################################
typedef struct
{
	uint8  flg;//指示本字节是否有效
	int16 	 grt_127;//字节是否需要扩展，0x81 表示扩展，0x7e 表示不需要扩展
	uint16 len;//本标致需要的长度
}LOG_TAG;


typedef struct
{
	LOG_TAG log30_87;					//采样值序列标记 数据长度标志
	LOG_TAG log30_86;					//采样率
	LOG_TAG log30_85;					//采样同步 标记
	LOG_TAG log30_84;					//参考时间
	LOG_TAG log30_83;					//配置版本号 标记
	LOG_TAG log30_82;					//采样计数器 标记
	LOG_TAG log30_81;					//数据集 标记
	LOG_TAG log30_80;					//采样值控制块ID 标记
	LOG_TAG log30;						//ASDU 标记
	LOG_TAG log60_A2;					//ASDU序列 标记
	LOG_TAG log60_81;					//security 标记
	LOG_TAG log60_80;					//ASDU数目 标记
	LOG_TAG log60;						//APDU 标记
	LOG_TAG appid;						//appid长度
	uint16	Appid_len;					//到APPID的长度
	int32	ehter_len;					//以太网的长度
}IEC61850_92_LENLOG;


typedef struct tci
{
	uint32 		 vid:12;
	uint32 		 cfi:1;
	uint32		 userpri:3;	
	uint32		 vlan:16;
}TCI_STRUCT;


//偏移地址
typedef struct
{
	uint32 			samp_cnt;				//CNT
	uint32			iec92_address;			//9-2的
	uint32		    samp_syn;				//同步标志
	uint32		    samp_dat;				//数据
	uint32			samp_dat_address;		//数据区的绝对地址
}IEC6185092_LOG_ADDR;



//9-2输出配置
typedef struct  
{
	uint8						cfgFlag;						//已配置标志

	uint32						eth_send_mask;					//以太网发送屏蔽位
	
	uint8						g_DesMACAddr[6];				//目的地址
	uint8						g_SrcMACAddr[6];				//源地址
	uint32						Vlan_ID;						//虚拟局域网标识
	uint16						Priority;						//优先级
	uint32						appid;							//设备号
	uint32						ConfRev;						//版本号
	int8						svid[IEC_61850_VISIBLE_STRING_MAX_LENGTH+5];		//svid名称
	int32						send_delay_us;					//发送延时
	uint32						send_road_number;								//发送的通道数
	
	CCD_SARRD_STRUCT			SVPub_send_sAddr[MAX_MU_OUTPUT_ROAD_NUMBER];								//SV_Pub短地址
	IEC6185092_LOG_ADDR			iec_92_log_addr;								//IEC9-2 需填入量的偏移地址

}EACH_SEND_IEC61850_92_CFG_STRUCT;


typedef struct
{
	uint32								cfgFlag;							//初始化标志
	uint32								send_uniform_delay_point;			//以SYNC为单位(250us)。
	uint32								send_delay_us;						//以us为单位
	uint32								send_delay_Fpga_clk;				//以FPGA时钟为单位

	EACH_SEND_IEC61850_92_CFG_STRUCT	each_IEC61850_92_cfg[PII_MAX_SVPUB_NUM];						//SV发送配置
	uint32								send_uniform_delay_point_bak;					//以SYNC为单位(250us)。

}ALL_SEND_IEC61850_92_STRUCT;

extern ALL_SEND_IEC61850_92_STRUCT	all_send_IEC61850_92_cfg;
extern ALL_CCD_SVPUB_INF_STRUCT		all_ccd_SVPub_inf;

void init_Meth_monitor_92_SvPub_prog(void);
void init_Geth_SVPub_prog(void);

#endif
