#ifndef __GETH_REC_REPORT_PROG_H_
#define __GETH_REC_REPORT_PROG_H_ 1

#define	CTRL_NET_LAN_INT32_TAG			0xA1			//有符号整数Tag
#define	CTRL_NET_LAN_Float_TAG			0xA2			//浮点数Tag

//千兆告警位定义
#define	GETH_REPORT_ALARM_TEST_BIT			0x01			//检修位
#define	GETH_REPORT_ALARM_SYNC_BIT			0x02			//同步位
#define	GETH_REPORT_ALARM_AD_ERR_BIT		0x04			//AD故障位
#define	GETH_REPORT_ALARM_FT3SUB_ERR_BIT		0x10			//FT3Sub断链总位

#pragma pack(push, 1)

typedef struct
{
	uint16	App_Head;				//0564H
	uint16	App_Len;				//长度
	uint8	App_Frame_Type;			//应用报文帧类型
	uint8	Tag_Number;				//区域个数
	uint16	T_Dly_Rated;			//额定延时时间us
	uint16	StNum;
	uint16	SqNum;
	uint32	Samp_Cnt;				//采样序号
	uint32	Alm_State;				//告警状态
}CTRL_LAN_NET_HEAD_INF_STRUCT;

//有符号32位整数
typedef struct
{
	uint8	YC_Tag;					//标志
	uint8	YC_Data_Num;			//遥测量数据个数
	uint16	start_Index;			//起始序号
	uint32	Channel_Valid_flag[4];	//通道有效标志
	int32	Value[128];				//遥测量数据
}CTRL_LAN_NET_YC_DATA_STRUCT;

//控制Lan网报文格式
typedef struct
{
	uint8	Dest_Mac[6];
	uint8	Src_Mac[6];
	uint16	Eth_Type;			//以太网报文类型
	uint16	Appid;				//设备号·		
	uint16	Eth_len;			//以太网长度
	uint16	Ver;				//版本号
	uint8	eth_bak1[12];		//备用
	
	CTRL_LAN_NET_HEAD_INF_STRUCT	Ctrl_Lan_Net_Head_inf;			//控制Lan网报文头
	uint8						Tag_Flag;					//Tag号

}ALL_CTRL_LAN_NET_REPORT_STRUCT;

typedef struct
{
	uint32	Geth_valid_flag[4];
	uint32	first_run_flag;				//首次运行标志
}REC_GETH_REPORT_INF_STRUCT;

#pragma pack(pop)

bool app_recvfrom_geth(uint8_t *p_car_geth);
void input_FPGA_Equ_test_state(uint8  test_state);
void Geth_SVPub_task_1s(void);

#endif