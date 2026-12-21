#ifndef __APP_MU_LIB_PROG_H_
#define __APP_MU_LIB_PROG_H_ 1

#define FPGA_FREQ_MHZ							125				// FPGA时钟  MHz


#define		PI							    3.1415926f

//刻度调整各阶段
//#define	MONITOR_SCALE_SAMP_STEP				0x20			//在采样阶段
#define	MONITOR_SCALE_CAL_STEP				0x21			//在计算阶段
#define	MONITOR_SCALE_UP_CFG_STEP			0x22			//在调取配置阶段
#define	MONITOR_SCALE_UP_PHASOR_REPORT_STEP	0x30			//在上送向量报文阶段

//发送时的数据品质位定义
#define	IEC61850_SV_QUITITY_INVALID			0x0001			//无效
#define	IEC61850_SV_QUITITY_CHECK			0x0800			//检修位
#define	IEC61850_SV_QUITITY_ALL_FAN			0xF7FE			//有定义位
#define	IEC61850_SV_QUITITY_ALL				0x0801			//无效和检修

// 来源种类
//A/D采集输入最大个数定义
#define	AD7606_CHIP_NUMBER						6				//AD 为6片
#define	AD7606_ROAD_NUMBER_EACHCHIP				8				//每片8个AD

#define PII_MAX_SVPUB_NUM                   1   // 最大SV发布个数


#define PII_MAX_SV_SUB_NUM                  1   // 最大SV订阅个数

//FT3订阅和发布
#ifdef	FT3_PUB_FUNC_RUN
#define PII_MAX_FT3_PUB_NUM                 MAX_FT3_PORT_NUMBER		// 最大FT3发布个数
#endif

#define PII_MAX_FT3_SUB_NUM                 MAX_FT3_PORT_NUMBER		// 最大FT3订阅个数

#define	MAX_FPGA_FT3_SUB_ROAD_NUMBER			4				//FPGA处理的FT3订阅最大通道数
#define	MAX_FT3_SUB_ROAD_NUMBER					16				//FT3订阅最大通道数
#define	MAX_FT3_PUB_ROAD_NUMBER					24				//FT3发布最大通道数

#define	MAX_GETH_PUB_ROAD_NUMBER				48				//千兆以太网发布最大通道数

// ######################################################################################
//间隔种类
//AC电压间隔组
#define	MAX_AC_U_GAP_GROUP_NUMBER				5				//AC电压间隔最大组数
#define	MAX_AC_U_GAP_ROAD_NUMBER				11				//AC电压间隔最大通道数
//AC电流间隔组
#define	MAX_AC_I_GAP_GROUP_NUMBER				8				//AC电流间隔最大组数
#define	MAX_AC_I_GAP_ROAD_NUMBER				11				//AC电流间隔最大通道数
//AC电压单独
#define	MAX_AC_U_SINGLE_GROUP_NUMBER			1				//AC电压单独最大组数
#define	MAX_AC_U_SINGLE_ROAD_NUMBER				33				//AC电压单独最大通道数
//AC电流单独
#define	MAX_AC_I_SINGLE_GROUP_NUMBER			1				//AC电流单独最大组数
#define	MAX_AC_I_SINGLE_ROAD_NUMBER				55				//AC电流单独最大通道数
//DC电压单独
#define	MAX_DC_U_SINGLE_GROUP_NUMBER			1				//DC电压单独最大组数
#define	MAX_DC_U_SINGLE_ROAD_NUMBER				80				//DC电压单独最大通道数
//DC电流单独
#define	MAX_DC_I_SINGLE_GROUP_NUMBER			1				//DC电流单独最大组数
#define	MAX_DC_I_SINGLE_ROAD_NUMBER				110				//DC电流单独最大通道数


//向量
typedef struct {
	float32		real;				//实部
	float32		Im;					//虚部
	float32		val;				//有效值
	float32		angle;				//角度
}REAL_IM_STRUCT;

typedef struct {
	int32		val;				//数据
	uint32		quility;			//品质
}REAL_SV_DATA_STRUCT;

// #################################################################
//不同时间断面的原始数据库
// ################################################################

#define	MAX_SAMP_BUFF_NUMBER			0xFF				//AD、FT3Sub、千兆以太网采样缓存区大小

//AD原始数据库
typedef struct {
	 uint32						rec_flag;															//接收标志
	 REAL_SV_DATA_STRUCT        SV_data[AD7606_CHIP_NUMBER][AD7606_ROAD_NUMBER_EACHCHIP];			// 缓存SV数据的内存地址 uint32数据+uint32品质
}EACH_TIME_SAMP_AD_DATA_LIB_STRUCT;

typedef struct {
	EACH_TIME_SAMP_AD_DATA_LIB_STRUCT		AD_sv_lib_data[MAX_SAMP_BUFF_NUMBER+1];
	int32       WrPtr;						// 写当前指针
}ALL_AD_SAMP_SRC_LIB_STRUCT;

//FT3输入原始数据库,存1个时间断面
typedef struct {
	 uint32						rec_flag;														//接收标志
	 uint32						Invalid_flag;													//数据无效标志
	 uint32						rec_Timestamp;													//FT3Sub接收时间戳
	 REAL_SV_DATA_STRUCT        SV_data[MAX_FT3_SUB_ROAD_NUMBER];								// 缓存SV数据的内存地址 uint32数据+uint32品质
}EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT;

typedef struct {
	 uint32						rec_report_number;												//连续接收报文次数
	 uint32						Logic_Name_ID;													//逻辑设备名
	 uint32						rec_rated_delay_us;												//接收额定延时
	 uint32						Road_num;														//通道个数
	 uint32						FT3Sub_wr_p;					//各串口FT3写指针
	 uint32					    FT3Sub_rec_samp_state;			//FT3接收采样状态
	 uint32						FT3Sub_rec_Equ_logic_ID;			//FT3接收设备序号
	 EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT		each_time_FT3_Sub_sv_lib_data[MAX_SAMP_BUFF_NUMBER+1];
	
}EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT;

typedef struct {
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT		FT3_Sub_sv_lib_data[MAX_FT3_PORT_NUMBER];
}ALL_FT3_SUB_SAMP_SRC_LIB_STRUCT;


typedef struct{
	uint32					 rec_flag;								//接收标志
	uint32					 Invalid_flag[4];						//无效标志
	uint32					 samp_cnt;								//发送CNT	
	uint32					 Alm_State;								//千兆以太网告警标志
	REAL_SV_DATA_STRUCT		 SV_data[MAX_GETH_PUB_ROAD_NUMBER];		//数据+品质
}EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT;

typedef struct {
	uint8					 Geth_SVPub_test_state;					//千兆SVPub检修状态		
	uint32					 Geth_Port_ID;							//千兆网口序号
	uint16					 Appid;									//设备号
	uint32					 Geth_send_TimeStamp;					//千兆网发送的时间戳
	uint32					 PPS_TimeStamp;							//PPS的时间戳		

	uint16					 T_Delay_Rated_us;						//报文额定延时
	uint16					 StNum;
	uint16					 SqNum;

	EACH_TIME_GETH_PUB_SAMP_SRC_LIB_STRUCT			each_time_Geth_Pub_sv_lib_data[MAX_SAMP_BUFF_NUMBER+1];
	uint32											Geth_Pub_wr_p;										//写指针
	uint32											Geth_Pub_clear_p;									//清指针
}ALL_GETH_PUB_SAMP_SRC_LIB_STRUCT;

typedef struct {
	ALL_AD_SAMP_SRC_LIB_STRUCT					all_AD_samp_src_lib;				//AD采样原始数据库
	ALL_FT3_SUB_SAMP_SRC_LIB_STRUCT				all_FT3_Sub_samp_src_lib;			//FT3Sub输入原始数据库	
	ALL_GETH_PUB_SAMP_SRC_LIB_STRUCT			all_Geth_Pub_samp_src_lib;			//千兆网输入原始数据库
}ALL_SV_SAMP_SRC_LIB_STRUCT;

// ##################################################################################
//信号来源定义
#define			SV_AD_FLAG					0x10			//AD采样
#define			SV_FT3_SUB_FLAG				0x20			//电子式互感器FT3SUb
#define			SV_FT3_PUB_FLAG				0x30			//电子式互感器FT3Pub


//信号属性
#define	AC_VOLTAGE_TYPE						0x01		//交流电压
#define	AC_CURRENT_TYPE						0x02		//交流电流
#define	DC_0_5V_VOLTAGE_TYPE				0x08		//0~5V直流电压
#define	DC_0_5V_CURRENT_TYPE				0x09		//0~5V直流电流
//#define	DC_4_20mA_VOLTAGE_TYPE				0x0A		//4~20mA直流电压
//#define	DC_4_20mA_CURRENT_TYPE				0x0B		//4~20mA直流电流
#define	T_DELAY_TYPE						0x0F		//延时通道


//SV配置信息
//各采样通道的配置
typedef struct {
	uint32			samp_config_flag;		//配置标志 SWITCH_ON
	uint32			out_flag;				//发送通道标志 SWITCH_ON--发送
	uint32			road_property;			//通道的性质
	uint32			road_name_code;			//通道名称
	float32			lsb_val;				//1个码值代表量 ，电流为mA,电压为10mV

	float32			first_rated_value;		//额定码值对应的一次额定值(电流为A,电压为V),对于直流为5V对应的一次值

	float32			rated_code;				//额定值对应的码值
	float32			zero_code;				//零漂码值
	float32		    revise_angle;			//角度校正,以0.01度为单位,正:滞后,负:超前

	float32			first_value_rated_coeff_K;			//交直流一次值系数 y=kx+b,y-对应于一次值（V，A）斜率K值
	float32			first_value_zero_coeff_b;			//交直流一次截距 y=kx+b,y-对应于一次值（V，A） 零漂b值

	float32			second_value_rated_coeff_K;		//直流二次值斜率
	float32			second_value_zero_coeff_b;		//直流二次值零漂

	float32			DC_samp_1V_code;						//1V对应的码值
	float32			DC_samp_4V_code;						//4V对应的码值

//Y=coeff1 * Y1 +Coeff2 *Y2,Y1-为当前采样点，Y2-早期采样点
	int32			FPGA_coeff1;							//FPGA的2点插值系数1(包含刻度系数)，系数扩大FPGA_SV_COEFF_ENLARGE_TIME倍，
	int32			FPGA_coeff2;							//FPGA的2点插值系数2(包含刻度系数)，系数扩大FPGA_SV_COEFF_ENLARGE_TIME倍，
	int32			FPGA_move_point_number;					//FPGA的移动点数，当角度大于10分后，通过移点实现
	int32			FPGA_zero_code;							//FPGA的零漂采样码值
}EACH_AD_SAMP_CONFIG_STRUCT;

typedef struct {
	uint32							cfgFlag;										// 配置标志
	EACH_AD_SAMP_CONFIG_STRUCT		AD_samp_peizhi[AD7606_ROAD_NUMBER_EACHCHIP];			//各采样通道配置，按最大的规约配置
} AD_SAMP_FRAME_CFG_STRUCT;

typedef struct {
	uint32			samp_config_flag;		//配置标志 SWITCH_ON
	uint32			out_flag;				//发送通道标志 SWITCH_ON--发送
	uint32			road_property;			//通道的性质
	uint32			road_name_code;			//通道名称
	float32			lsb_val;				//1个码值代表量 ，电流为mA,电压为10mV
	float32			first_rated_value;		//额定码值对应的一次额定值(电流为A,电压为V),对于直流为5V对应的一次值
	float32			rated_code;				//额定值对应的码值，
	int16			zero_code;				//零漂码值
	
	float32			kedu_coeff;				//刻度系数

	uint32			fpga_coeff;				//给FPGA的系数 扩大FPGA_SV_COEFF_ENLARGE_TIME
	int16			fpga_zero;				//给FPGA的零漂
	uint16			fpga_delay_clk;			//给FPGA的延时 125Mhzclk数 8ns

}EACH_FT3_SAMP_FRAME_CFG_STRUCT;

typedef struct {
	uint32							cfgFlag;										//配置标志
	uint32							FT3_Type;										//20H--为FT3Sub订阅端口，21H-FT3Pub端口
	uint32							FT3_Sub_Type_Lib_ID;								//FT3类型库序号，从1开始
	uint32							FT3_Sub_Appid;										//设备的APPID，如为0xFFFF,则不判别
	uint32           				FT3_Sub_road_Num;									//FT3通道个数
	uint32							FT3_Sub_delay_us;									//FT3报文延时us
	uint32							FT3_Sub_delay_FPGA_clk;								//FT3报文延时FPGA的CLK数
	uint32							FT3_Sub_Extract_point_number;							//抽取点数
	uint32							FT3_Sub_Level_Reserve_flag;							//FT3电平取反标志
	uint8							Ft3_Sub_Valid_road_Mask;							//FT3有效通道掩码							
	EACH_FT3_SAMP_FRAME_CFG_STRUCT		FT3_Sub_samp_peizhi[MAX_FT3_PUB_ROAD_NUMBER];			//各采样通道配置，按最大的规约配置
} FT3SUB_SAMP_FRAME_CFG_STRUCT;


//配置文件
typedef struct {	
	AD_SAMP_FRAME_CFG_STRUCT			AD_SvFrameCfg[AD7606_CHIP_NUMBER];					//各AD采集的配置
	FT3SUB_SAMP_FRAME_CFG_STRUCT		FT3_Sub_SvFrameCfg[MAX_FT3_PORT_NUMBER];			//FT3Sub采集配置

}ALL_SRC_SV_CFG_STRUCT;


//上送通道的属性
typedef struct
{
	uint32	sv_type;				//SV类型
	uint32	sv_ID;					//SV序号
	uint32	road_ID;				//通道号
}EACH_ROAD_CONFIG_STRUCT;

#define		MAX_AUTO_ROAD_NUMBER			48
typedef struct
{
	uint32						road_num;
	EACH_ROAD_CONFIG_STRUCT		road_cfg[MAX_AUTO_ROAD_NUMBER];
}ALL_BIAOBIAN_ROAD_CFG_STRUCT;


extern ALL_SRC_SV_CFG_STRUCT				all_Src_SV_cfg;
extern ALL_SV_SAMP_SRC_LIB_STRUCT			all_SV_samp_src_lib;

extern	ALL_BIAOBIAN_ROAD_CFG_STRUCT		all_biaobian_road_cfg;


#endif
