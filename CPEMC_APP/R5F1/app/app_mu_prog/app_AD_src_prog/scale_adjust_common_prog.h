#ifndef __SCALE_ADJUST_COMMON_PROG_H_
#define __SCALE_ADJUST_COMMON_PROG_H_ 1



// ############################################################################
//					刻度存盘结构体
// ###########################################################################
typedef struct
{
//交流部分
	float32		rated_code;								//额定码值，
	float32		zero_code;								//零漂
	float32		revise_angle;							//角度校正,以°为单位
//直流部分
	float32		DC_samp_1V_code;						//直流1V对应的码值
	float32		DC_samp_4V_code;						//直流4V对应的码值
	float32		DC_samp_4mA_code;						//直流4mA对应的码值
	float32		DC_samp_16mA_code;						//直流16mA对应的码值
}EACH_BIAOBIAN_STRUCT;

typedef struct
{
	EACH_BIAOBIAN_STRUCT	biaobian[AD7606_ROAD_NUMBER_EACHCHIP];
}EACH_AD_COMM_BIAOBIAN_STRUCT;


typedef struct
{
	uint32							biaobian_flag;						//0x12345678
	EACH_AD_COMM_BIAOBIAN_STRUCT	AD_comm_biaobian[AD7606_CHIP_NUMBER];
	uint32							sum;								//校验和(包含biaobian_flag)
}ALL_SAVE_BIAOBIAN_STRUCT;


// ##########################################################################
//					有效值缓存区
// ##########################################################################



//有效值缓存区
typedef struct {
	REAL_IM_STRUCT	src_AD_value[AD7606_CHIP_NUMBER][AD7606_ROAD_NUMBER_EACHCHIP];			//调整前原始的AD采集向量
	
	REAL_IM_STRUCT	adj_AD_value[AD7606_CHIP_NUMBER][AD7606_ROAD_NUMBER_EACHCHIP];			//调整后的AD采集向量

	int32			src_AD_zero[AD7606_CHIP_NUMBER][AD7606_ROAD_NUMBER_EACHCHIP];			//调整前原始的AD采集零漂
}MONITOR_VAL_BUFF_STRUCT;

extern	MONITOR_VAL_BUFF_STRUCT			monitor_val_buff;
extern	ALL_SAVE_BIAOBIAN_STRUCT		all_save_biaobian;

void	init_biaobian_prog(void);

#endif
