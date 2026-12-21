#ifndef __AC_SCALE_ADJUST_H_
#define __AC_SCALE_ADJUST_H_ 1


#define		MAX_ZERO_VALUE					50.0f						//零漂最大值
#define		AC_MIN_RATED_CODE				200.0f						//刻度系数的最小值
#define		MAX_ANGLE_VALUE					3.0f						//最大调整角度

//监控交流量调整采样过程的命令
#define	AC_DOWN_MONITOR_HAND_AUTO_ASK_CFG_CODE					0x01			//调取配置命令
#define	AC_DOWN_MONITOR_AUTO_SCALE_RE_IM_CODE					0x10			//发送向量命令
#define	AC_DOWN_MONITOR_AUTO_SCALE_BIAOBIAN_CODE				0x11			//自动校标变命令
#define	AC_DOWN_MONITOR_AUTO_SCALE_PHASE_CODE					0x12			//自动校相位命令
#define	AC_DOWN_MONITOR_AUTO_SCALE_ZERO_CODE					0x13			//自动校零漂命令

#define	AC_DOWN_MONITOR_HAND_SCALE_ASK_ZERO						0x20			//调取零漂值
#define	AC_DOWN_MONITOR_HAND_SCALE_ASK_KEDU						0x21			//调取刻度值
#define	AC_DOWN_MONITOR_HAND_SCALE_ASK_ANGLE					0x22			//调取角度值
#define	AC_DOWN_MONITOR_HAND_SCALE_ASK_FIRST_RATED_VALUE		0x23			//调取额定一次值



//交流信号类型
#define	AC_ZERO_SCALE_TYPE					0x10			//交流零漂
#define	AC_RATED_CODE_SCALE_TYPE			0x11			//交流额定码值
#define	AC_ANGLE_SCALE_TYPE					0x12			//交流角度
#define	AC_RATED_FIRST_VALUE_TYPE			0x13			//交流一次额定值



//监控自动和手动调整刻度和零漂结构
typedef struct
{

	uint32	monitor_scale_code;					//刻度命令
	uint32	monitor_scale_done_step;				//刻度执行阶段

}MONITOR_SCALE_STRUCT;


extern	MONITOR_SCALE_STRUCT	monitor_hand_scale;
extern	MONITOR_SCALE_STRUCT	monitor_auto_scale;

void create_sin_cos_tab(void);
int32 mu_rec_tools_Auto_Set_AC_Scale_main(uint8 *pMsg);
int32 mu_rec_tools_Hand_Set_AC_Scale_main(uint8 *pMsg);

int8	hand_auto_AC_scale_input_road_inf(uint8 *p_buff, uint32 *p_report_len);
int8	auto_AC_scale_input_Re_Im(uint8 *p_buff, uint32 *p_report_len);
void	auto_AC_scale_deal_result(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type);
void	auto_AC_scale_deal_phase_result(uint8 *p_buff, uint32 *p_report_len);
void	auto_AC_scale_cal_monitor_Re_Im(void);
void	input_AC_auto_scale_road_inf(uint8 *p_buff);

int8	hand_AC_scale_input_report(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type);
int8	write_biaobian_to_flash(uint32	*p_location);
void  adjust_angle(float32 re_before,float32 Im_before,float32 angle,float32 *re_after,float32 *Im_after);

#endif