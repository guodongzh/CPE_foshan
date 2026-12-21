#ifndef __AD_SAMP_PROG_H_
#define __AD_SAMP_PROG_H_ 1

#define ADX_CHANL_NUM        (48U)

bool handle_AD_samp_report_prog_5000(uint8 *p_car_ad);
typedef bool (*callback_recvfrom_ad)(uint8 *p_car_ad);
int32 ad_rxfifo_to_app(callback_recvfrom_ad pCallback);
void judge_AD_Err_Alm_prog_100ms(void);

#endif
