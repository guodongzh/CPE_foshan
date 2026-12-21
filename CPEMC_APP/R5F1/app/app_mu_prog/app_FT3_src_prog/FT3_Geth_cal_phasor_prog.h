#ifndef __FT3_GETH_CAl_PHASOR_PROG_H_
#define __FT3_GETH_CAl_PHASOR_PROG_H_ 1


#define	MONITOR_GETH_VAL_DONE			0x10			//千兆网实时值监视
#define	MONITOR_FT3_VAL_DONE			0x20			//FT3网监视

//监控FT3调整采样过程的命令
#define	FT3_DOWN_MONITOR_ASK_CFG_CODE					0x41			//FT3调取配置命令
#define	FT3_DOWN_MONITOR_RE_IM_CODE						0x51			//FT3发送向量命令
#define	GETH_DOWN_MONITOR_RE_IM_CODE					0x61			//千兆以太网发送向量命令


typedef struct
{
	uint32		road_property;				//通道属性
	uint32		road_name_code;				//通道名称
	uint32		send_flag;					//发送标志
	uint32		Invalid_flag;					//有效标志
	float32		input_rated_code;				//输入额定码值
	float32		output_rated_value;				//输出额定值
}EACH_MONITOR_ROAD_CFG_STRUCT;

typedef struct
{
	uint32		road_number;				//通道个数
	uint32		port_ID;					//端口序号
	uint32		SFP_type;					//SFP类型
	uint32		comm_state;					//通讯状态
	EACH_MONITOR_ROAD_CFG_STRUCT		road_cfg[MAX_GETH_PUB_ROAD_NUMBER];
}ALL_MONITOR_GETH_FT3_ROAD_CFG_STRUCT;

//千兆以太网、FT3的采样值,
typedef struct
{
	uint32								monitor_samp_done_flag;										//监控显示
	uint32								monitor_samp_done_step;										//现在所处的阶段
}ALL_MONITOR_GETH_FT3_SAMP_VAL_STRUCT;


typedef struct
{
	REAL_IM_STRUCT		phasor[MAX_GETH_PUB_ROAD_NUMBER];
	float32				code_average_val[MAX_GETH_PUB_ROAD_NUMBER];		//均值码值

}GETH_MONITOR_PAHSOR_STRUCT;

typedef struct
{
	REAL_IM_STRUCT		rec_phasor_code[MAX_FT3_SUB_ROAD_NUMBER];		//向量码值
	REAL_IM_STRUCT		first_val_phasor[MAX_FT3_SUB_ROAD_NUMBER];		//一次向量值
	float32				code_average_val[MAX_FT3_SUB_ROAD_NUMBER];		//均值码值
	uint32				Invalid;							//无效标志
}FT3_MONITOR_PHASOR_STRUCT;

//各通道有效值
typedef struct
{
		
	GETH_MONITOR_PAHSOR_STRUCT		Geth_monitor_phasor;
	FT3_MONITOR_PHASOR_STRUCT		FT3Sub_src_monitor_phasor[MAX_FT3_PORT_NUMBER];
}ALL_MONITOR_GETH_FT3_PHASOR_VAL_STRUCT;

extern ALL_MONITOR_GETH_FT3_SAMP_VAL_STRUCT		all_monitor_Geth_FT3_samp_val;
extern ALL_MONITOR_GETH_FT3_PHASOR_VAL_STRUCT	all_monitor_Geth_FT3_phasor_val;
extern ALL_MONITOR_GETH_FT3_ROAD_CFG_STRUCT		all_monitor_Geth_Ft3_road_cfg;

void	FT3_Geth_monitor_samp_soft_int_prog(void);
void	FT3_monitor_samp_start(uint32 FT3_Port_ID);
int32	cal_Geth_monitor_phasor_prog(void);
void	input_monitor_Geth_cfg_prog(void);
int32	cal_FT3Sub_monitor_phasor_prog(void);

int32	mu_rec_tools_FT3Sub_RT_monitor_main(uint8 *pMsg);
int8	input_monitor_FT3Sub_Re_Im_prog(uint8 *p_buff, uint32 *p_report_len);
int8	input_monitor_FT3_cfg_prog(uint8 *p_buff, uint32 *p_report_len);

#endif
