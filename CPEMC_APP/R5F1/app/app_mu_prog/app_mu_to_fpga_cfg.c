#include <stdio.h>
#include <string.h>
#include "../app_common_prog/must_all_include.h"



#ifdef GETH_SV_PUB_FUNC_RUN
//获得FPGA的SVpub的对齐点数
void get_FPGA_SVPub_align_point_number(uint8 *p_max_delay_samp_point)
{
int32	max_delay_samp_point=0;
uint32	loop_chip;
#ifdef	FT3_SUB_FUNC_RUN
FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg;
int32	delay_point;
uint32	AD_samp_period_us=10;
#endif

#ifdef	AD_SAMP_FUNC_RUN
int32	temp_int32;
uint32	loop_road;
EACH_AD_SAMP_CONFIG_STRUCT	*p_each_AD_samp_config;


	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++)
	{
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++)
		{
			p_each_AD_samp_config = &all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_AD_samp_config->out_flag==SWITCH_ON)
			{
				temp_int32=p_each_AD_samp_config->FPGA_move_point_number;				
				if(temp_int32>max_delay_samp_point)
				{
					max_delay_samp_point=temp_int32 ;
				}				
			}
		}
	}
#endif

#ifdef	FT3_SUB_FUNC_RUN
	for(loop_chip=0;loop_chip<MAX_FT3_PORT_NUMBER;loop_chip++)
	{
		p_FT3Sub_samp_frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_chip];
		if(p_FT3Sub_samp_frame_cfg->cfgFlag!=SWITCH_ON)		//没有配置
		{
			continue;
		}
#ifndef WINNT
		AD_samp_period_us = 1000000/spi_init_param_shm.ad_samp_ratio;				//AD间隔
#endif
		delay_point=(p_FT3Sub_samp_frame_cfg->FT3_Sub_delay_us + AD_samp_period_us -1)/AD_samp_period_us;

		delay_point = delay_point -1;					//+1
		
		if(max_delay_samp_point<delay_point)
		{
			max_delay_samp_point=delay_point;
		}
	}	
#endif
	*p_max_delay_samp_point = (uint8) max_delay_samp_point;
}

//初始化配置AD和FT3Sub的FPGA重采样参数
void init_spi_fpga_resamp_prog(spi_mu_resamp_cfg_t *p_spi_mu_resamp_cfg)
{
uint32	send_road_flag[64];
#ifdef	AD_SAMP_FUNC_RUN
	ad_diff_param_t				*p_AD_diff_param;
	EACH_AD_SAMP_CONFIG_STRUCT	*p_each_AD_samp_config;
	uint16	temp_uint16;
#endif
#ifdef	FT3_SUB_FUNC_RUN
	uint32	send_FT3_socket_flag[MAX_FT3_PORT_NUMBER];
	EACH_FT3_SAMP_FRAME_CFG_STRUCT	*p_each_FT3Sub_samp_frame_cfg;
	uint8	temp_uint8;
#endif

uint32	loop_chip;
uint32	loop_road;
uint32	bit_map;
uint32	temp_uint32;
uint32	chip_ID;
uint32	road_ID;
uint8	max_delay_samp_point;


	memset(p_spi_mu_resamp_cfg, 0, sizeof(spi_mu_resamp_cfg_t));

//填写AD重采样通道,FT3重采样通道，计算插值使用，现在FPGA暂时没有使用
	memset(&send_road_flag[0],0,sizeof(send_road_flag));



//对齐延时点数
	get_FPGA_SVPub_align_point_number(&max_delay_samp_point);
    p_spi_mu_resamp_cfg->delay.bits.re_samp_p_dly = max_delay_samp_point;

//重采样延迟,单位8ns
	p_spi_mu_resamp_cfg->delay.bits.re_samp_t_dly=0;			//

#ifdef	AD_SAMP_FUNC_RUN
	for(loop_chip=0;loop_chip<AD7606_CHIP_NUMBER;loop_chip++)
	{
		for(loop_road=0;loop_road<AD7606_ROAD_NUMBER_EACHCHIP;loop_road++)
		{
			p_each_AD_samp_config = &all_Src_SV_cfg.AD_SvFrameCfg[loop_chip].AD_samp_peizhi[loop_road];
			if(p_each_AD_samp_config->out_flag==SWITCH_ON)
			{
				send_road_flag[(loop_chip * AD7606_ROAD_NUMBER_EACHCHIP) + loop_road]=SWITCH_ON;		//置输出标志
			}
		}
	}

	bit_map = 1;
	temp_uint16 =0;
	for(loop_road=0;loop_road<16;loop_road++)
	{
		if(send_road_flag[loop_road]==SWITCH_ON)
		{
			temp_uint16 |= bit_map;
		}
		bit_map = bit_map * 2;
	}

	bit_map = 1;
	temp_uint32 =0;
	for(loop_road=16;loop_road<48;loop_road++)
	{
		if(send_road_flag[loop_road]==SWITCH_ON)
		{
			temp_uint32 |= bit_map;
		}
		bit_map = bit_map * 2;
	}
	p_spi_mu_resamp_cfg->ad_send_flag1	= temp_uint16;
	p_spi_mu_resamp_cfg->ad_send_flag2  = temp_uint32;


//填写AD的插值系数
	for(loop_road=0;loop_road<48;loop_road++)
	{
		if(send_road_flag[loop_road]==SWITCH_ON)
		{
			p_AD_diff_param=&p_spi_mu_resamp_cfg->ad_param[loop_road];
			chip_ID=loop_road / AD7606_ROAD_NUMBER_EACHCHIP;
			road_ID=loop_road % AD7606_ROAD_NUMBER_EACHCHIP;
			p_each_AD_samp_config = &all_Src_SV_cfg.AD_SvFrameCfg[chip_ID].AD_samp_peizhi[road_ID];

			p_AD_diff_param->k0_fix=p_each_AD_samp_config->FPGA_coeff1;			//扩大4096倍
			p_AD_diff_param->k1_fix=p_each_AD_samp_config->FPGA_coeff2;			//扩大4096倍
                        // @wenjunf 20260414: 已修正配置接口结构体定义
			p_AD_diff_param->zofs_sdly.bits.samptdly = (p_each_AD_samp_config->FPGA_move_point_number & 0xf);		//移点个数,为有符号数
			p_AD_diff_param->zofs_sdly.bits.zeroffset=p_each_AD_samp_config->FPGA_zero_code;		//采样码零漂
		}
	}
#endif

//填写FT3的配置
#ifdef	FT3_SUB_FUNC_RUN
	memset(&send_road_flag[0],0,sizeof(send_road_flag));
	memset(&send_FT3_socket_flag[0],0,sizeof(send_FT3_socket_flag));
//考虑到每路FT3接4个采样通道
	for(loop_chip=0;loop_chip<MAX_FT3_PORT_NUMBER;loop_chip++)
	{
		if(all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_chip].cfgFlag!=SWITCH_ON)		//没有配置
		{
			continue;
		}
		send_FT3_socket_flag[loop_chip] = SWITCH_ON;				//置该报文输出标志		
		temp_uint8=0;
		bit_map =1;
		for(loop_road=0;loop_road<MAX_FPGA_FT3_SUB_ROAD_NUMBER;loop_road++)
		{
			p_each_FT3Sub_samp_frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_chip].FT3_Sub_samp_peizhi[loop_road];
			if(p_each_FT3Sub_samp_frame_cfg->out_flag==SWITCH_ON)
			{
				send_road_flag[(loop_chip * MAX_FPGA_FT3_SUB_ROAD_NUMBER) + loop_road]=SWITCH_ON;		//置输出标志
			}
			if(p_each_FT3Sub_samp_frame_cfg->samp_config_flag==SWITCH_ON)
			{
				temp_uint8 |=bit_map;
			}
			bit_map = bit_map *2;
		}
		all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_chip].Ft3_Sub_Valid_road_Mask=temp_uint8;
	}

//1个串口对应1bit
	bit_map = 1;
	temp_uint32 =0;
	for(loop_chip=0;loop_chip<PII_MAX_FT3_SUB_NUM;loop_chip++)
	{
		if(all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_chip].cfgFlag==SWITCH_ON)		//该FT3投入
		{		
			temp_uint32 |= bit_map;
		}
		bit_map = bit_map * 2;
	}
	p_spi_mu_resamp_cfg->ft3_send_flag1 =temp_uint32;
	p_spi_mu_resamp_cfg->ft3_send_flag2 =0;
	
	for(loop_chip=0;loop_chip<MAX_FT3_PORT_NUMBER;loop_chip++)
	{
		if(send_FT3_socket_flag[loop_chip]==SWITCH_ON)
		{
			p_spi_mu_resamp_cfg->ft3_param[loop_chip].tsmpdly0=all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_chip].FT3_Sub_delay_FPGA_clk;		//FT3报文延时FPGA的CLK数
		}
	}

//填写FT3的插值信息
	for(loop_road=0;loop_road<48;loop_road++)
	{
		if(send_road_flag[loop_road]==SWITCH_ON)
		{
			chip_ID=loop_road / MAX_FPGA_FT3_SUB_ROAD_NUMBER;
			road_ID=loop_road % MAX_FPGA_FT3_SUB_ROAD_NUMBER;
			p_each_FT3Sub_samp_frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[chip_ID].FT3_Sub_samp_peizhi[road_ID];

			p_spi_mu_resamp_cfg->ft3_param[chip_ID].ascale0[road_ID]=p_each_FT3Sub_samp_frame_cfg->fpga_coeff;		//刻度系数 扩大65536倍
			p_spi_mu_resamp_cfg->ft3_param[chip_ID].zeroffset_chn0[road_ID]=p_each_FT3Sub_samp_frame_cfg->fpga_zero;
		}
	}
#endif

}

//配置千以太网兆口数据发送来源
void init_spi_fpga_send_port_prog(spi_mu_send_port_cfg_t *p_spi_mu_send_port_cfg)
{
mu_geth_tx_cfg_t	*p_mu_geth_tx_cfg;
CCD_SARRD_STRUCT	*p_all_SVPub_ccd_sAddr;
CCD_SARRD_STRUCT	*p_each_SVPub_ccd_sAddr;
EACH_SEND_IEC61850_92_CFG_STRUCT	*p_each_send_IEC61850_92_cfg;
sample_map_t	*p_sample_map;
uint32	SV_send_number;
uint32	loop_road;
uint32	send_flag;
int8   s1[32];
int8   s2[32];
int8   s3[32];
uint32	chip_ID;
uint32	road_ID;
uint32	GethPub_Port;
uint8	max_delay_samp_point;
uint32	AD_samp_period_us=10;
	
	memset(p_spi_mu_send_port_cfg, 0, sizeof(spi_mu_send_port_cfg_t));

//配置千兆发送通道
	p_each_send_IEC61850_92_cfg=&all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[0];
	p_all_SVPub_ccd_sAddr =&all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[0].SVPub_send_sAddr[0];
//发送通道个数
	SV_send_number =p_each_send_IEC61850_92_cfg->send_road_number;
//根据定值填写发送端口
	p_mu_geth_tx_cfg = &p_spi_mu_send_port_cfg->geth_tx_cfg;
	GethPub_Port=Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32;
	if(GethPub_Port & 0x01)
	{
		p_mu_geth_tx_cfg->div0.bits.Geth1TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[0];
	}
	if(GethPub_Port & 0x04)
	{
		p_mu_geth_tx_cfg->div0.bits.Geth2TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[1];
	}
	if(GethPub_Port & 0x10)
	{
		p_mu_geth_tx_cfg->div1.bits.Geth3TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[2];
	}
	if(GethPub_Port & 0x40)
	{
		p_mu_geth_tx_cfg->div1.bits.Geth4TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[3];;
	}

	if(GethPub_Port & 0x100)
	{
		p_mu_geth_tx_cfg->div2.bits.Geth5TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[4];
	}
	if(GethPub_Port & 0x400)
	{
		p_mu_geth_tx_cfg->div2.bits.Geth6TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[5];
	}
	if(GethPub_Port & 0x1000)
	{
		p_mu_geth_tx_cfg->div3.bits.Geth7TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[6];
	}
	if(GethPub_Port & 0x4000)
	{
		p_mu_geth_tx_cfg->div3.bits.Geth8TxDiv=all_ccd_SVPub_inf.Geth_SVPub_rated[7];
	}

	p_mu_geth_tx_cfg->TxC_HEffect = SV_send_number;				//千兆以太网发送通道个数

	p_mu_geth_tx_cfg->GethTxAppid = p_each_send_IEC61850_92_cfg->appid;			//APPID

	get_FPGA_SVPub_align_point_number(&max_delay_samp_point);					//最大对齐点数
#ifndef	WINNT	
	AD_samp_period_us = 1000000/spi_init_param_shm.ad_samp_ratio;				//AD间隔us
#endif

	p_mu_geth_tx_cfg->geth_point_delay.bits.GethTxDelay=(max_delay_samp_point +1)*AD_samp_period_us*10 + 166;		//AD转换+插值花费16.6us 以100ns为单位
	p_mu_geth_tx_cfg->geth_point_delay.bits.GethTxDelay = p_mu_geth_tx_cfg->geth_point_delay.bits.GethTxDelay /10;	//以1us为单位

	
	for(loop_road=0;loop_road<48;loop_road++)
	{
		p_sample_map=&p_spi_mu_send_port_cfg->geth_map[loop_road];
		p_sample_map->dev_idx   =0xFD;						//来源编号,0xFD为不发送通道
		p_sample_map->ch_idx    =0xFD;						//来源通道号,0xFD为不发送通道

	}

	for(loop_road=0;loop_road<SV_send_number;loop_road++)
	{
		p_each_SVPub_ccd_sAddr =&p_all_SVPub_ccd_sAddr[loop_road];
		p_sample_map=&p_spi_mu_send_port_cfg->geth_map[loop_road];
		send_flag =0;
//备用通道
		if((p_each_SVPub_ccd_sAddr->A_Func_Slot_Type==0xff)||(p_each_SVPub_ccd_sAddr->B_Slot_ID==0xff)||(p_each_SVPub_ccd_sAddr->C_Road_ID==0xff))				//判断是否为备用通道
		{
			p_sample_map->dev_idx   =0xfe;						//备用通道发送无效，类型=0xFE,
			p_sample_map->ch_idx  =	0xfe;						//通道序号=0xFE
			send_flag=SWITCH_ON;
		}

#ifdef	AD_SAMP_FUNC_RUN
		else if(p_each_SVPub_ccd_sAddr->A_Func_Slot_Type==AD_SAMP_A_TYPE)
		{
			chip_ID=p_each_SVPub_ccd_sAddr->B_Slot_ID;
			road_ID=p_each_SVPub_ccd_sAddr->C_Road_ID;
			p_sample_map->dev_idx  =	0xff;				//来源编号，0xFF表示AD采样
			p_sample_map->ch_idx   =	(chip_ID * AD7606_ROAD_NUMBER_EACHCHIP)	+ road_ID;						//来源通道号
			send_flag=SWITCH_ON;
		}
#endif

#ifdef	FT3_SUB_FUNC_RUN
		else if(p_each_SVPub_ccd_sAddr->A_Func_Slot_Type==FT3_SUB_SAMP_A_TYPE)
		{		//FT3输入
			chip_ID=p_each_SVPub_ccd_sAddr->B_Slot_ID;
			road_ID=p_each_SVPub_ccd_sAddr->C_Road_ID;
			if(road_ID>=4){
				sprintf(s1, "FT3 fpga port prog");
				sprintf(s2, "loop=%d",loop_road + 1);
				sprintf(s3, "road_ID=%d>=3 Over",road_ID);				
				input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
				road_ID = 2;
			}
			p_sample_map->dev_idx   =chip_ID;						//来源编号，从0开始
			p_sample_map->ch_idx  =	road_ID;						//来源通道号

			send_flag=SWITCH_ON;
		}
#endif

		if(send_flag==0){			//该通道，没有发送
            sprintf(s1, "fpga port prog");
            sprintf(s2, "loop=%d",loop_road + 1);
            sprintf(s3, "Geth not send");
            input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
		}
	}
}
#endif
