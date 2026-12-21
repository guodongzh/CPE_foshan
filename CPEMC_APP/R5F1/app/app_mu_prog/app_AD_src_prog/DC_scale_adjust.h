#ifndef __DC_SCALE_ADJUST_H_
#define __DC_SCALE_ADJUST_H_ 1


//4V--10000

#define		DC_MIN_RATED_1V_CODE				3000.0f							//1/2V刻度系数的最小值0.457V
#define		DC_MAX_RATED_1V_CODE				10000.0f						//1/2V刻度系数的最大值1.52V
#define		DC_MIN_RATED_4V_CODE				22000.0f						//4/8V刻度系数的最小值3.35V
#define		DC_MAX_RATED_4V_CODE				30000.0f						//4/8V刻度系数的最大值4.57V

//监控直流量采样过程的命令
#define	DC_DOWN_MONITOR_HAND_AUTO_ASK_0_5V_CFG_CODE					0x01			//调取0~5V通道配置命令
#define	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE1_CODE			0x10			//调取0~5V施加值1命令
#define	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN1_CODE			0x11			//调取0~5V采样码值1命令
#define	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_RT_VALUE2_CODE			0x12			//调取0~5V施加值2命令
#define	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_BIAOBIAN2_CODE			0x13			//调取0~5V采样码值2命令
#define	DC_DOWN_MONITOR_HAND_ASK_0_5V_SCALE_FIRST_RATED_VALUE		0x30			//调取0~5V额定一次值
#define	DC_DOWN_MONITOR_AUTO_0_5V_ASK_RT_VALUE_CODE					0x02			//调取0~5V通道实时码值和调整值命令
#define	DC_DOWN_MONITOR_AUTO_0_5V_1V_SCALE_BIAOBIAN_CODE			0x10			//0_5V通道1V校标变命令
#define	DC_DOWN_MONITOR_AUTO_0_5V_4V_SCALE_BIAOBIAN_CODE			0x11			//0_5V通道4V校标变命令

//4~20mA
#define	DC_DOWN_MONITOR_HAND_AUTO_ASK_4_20MA_CFG_CODE					0x02			//调取0~5V通道配置命令
#define	DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE1_CODE			0x20			//调取0~5V施加值1命令
#define	DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_BIAOBIAN1_CODE			0x21			//调取0~5V采样码值1命令
#define	DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_RT_VALUE2_CODE			0x22			//调取0~5V施加值2命令
#define	DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_BIAOBIAN2_CODE			0x23			//调取0~5V采样码值2命令
#define	DC_DOWN_MONITOR_HAND_ASK_4_20MA_SCALE_FIRST_RATED_VALUE			0x31			//调取0~5V额定一次值



//信号幅值类型
#define	DC_0_5V_1V_VALUE_TYPE					1				//DC0~5V的1V值
#define	DC_0_5V_4V_VALUE_TYPE					4				//DC0~5V的4V值

int32 mu_rec_tools_Hand_Set_DC_Scale_main(uint8 *pMsg);
int32 mu_rec_tools_Auto_Set_DC_Scale_main(uint8 *pMsg);
int8	hand_auto_DC_scale_input_road_inf(uint8 *p_buff, uint32 *p_report_len);
int8	auto_DC_scale_input_RT_Value(uint8 *p_buff, uint32 *p_report_len);
void auto_DC_scale_deal_biaobian_result(uint8 *p_buff, uint32 *p_report_len,uint32 biaobian_flag);
void hand_DC_adj_scale_prog(uint8 *pMsg,uint32 scale_type);
int8	hand_DC_0_5V_scale_value_input_report(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type);
int8	hand_DC_4_20mA_scale_value_input_report(uint8 *p_buff, uint32 *p_report_len,uint32 scale_type);

#endif
