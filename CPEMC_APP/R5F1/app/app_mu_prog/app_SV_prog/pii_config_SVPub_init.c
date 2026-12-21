#include <stdio.h>
#include <string.h>
#include "../../app_common_prog/must_all_include.h"

#ifdef	GETH_SV_PUB_FUNC_RUN
ALL_CCD_SVPUB_INF_STRUCT		all_ccd_SVPub_inf;
ALL_SEND_IEC61850_92_STRUCT		all_send_IEC61850_92_cfg;
uint16 init_iec61850_SVPub_each_buff(uint8 sv_cfg_ID);
uint16 buid_92_log(IEC61850_92_LENLOG  *p_iec61850_92_lenlog,uint8 sv_send_ID);

void ccd_inf_2_send_IEC61850_92_cfg(void);
void create_sin_cos_tab(void);

//初始化千兆SVPub的发送点
void init_Geth_SVPub_prog(void)
{

	create_sin_cos_tab();												//计算cos和sin系数
	memset(&all_SV_samp_src_lib,0,sizeof(all_SV_samp_src_lib));


#ifdef	AD_SAMP_FUNC_RUN
	memset(&monitor_auto_scale,0,sizeof(monitor_auto_scale));
	init_biaobian_prog();
#endif

	if(all_ccd_SVPub_inf.SVPub_ccd_define_flag==SWITCH_ON){
		ccd_inf_2_send_IEC61850_92_cfg();
	}
}




//将CCD的配置信息填入到SEND_IEC61850_92_CFG_STRUCT结构体中
void ccd_inf_2_send_IEC61850_92_cfg(void)
{
EACH_SEND_IEC61850_92_CFG_STRUCT		*p_each_iec61850_92_cfg_dest;
CCD_SVPUB_INF_STRUCT			*p_ccd_svPub_inf_src;
#ifdef	FT3_SUB_FUNC_RUN
FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg;
uint32	max_delay_us;
#endif
char s1[32];
char s2[32];
char s3[32];
uint8	loop_i;
uint8	loop_sv_out;
uint16	len;
uint8	ret_val;
uint32	Bitmap;
CCD_SARRD_STRUCT	*p_ccd_sAddr;


	Bitmap = (1<<EQU_ALARM_ST_FILE_CCD_ERROR) | (1<<EQU_ALARM_CCD_NOT_SAME_ERROR) |(1<<EQU_ALARM_ST_FILE_CFG_ERROR);		//CFG出错、CCD出错、CCD的CRC与计算的CRC不一致
	if((tools_monitor_run_inf.base.Equ_alarm_state_flag & Bitmap)!=0){			//CCD或不一致时退出
		return;
	}
	if(all_ccd_SVPub_inf.SVPub_ccd_define_flag!=SWITCH_ON){					//SVPub没有定义
		return;
	}
#ifdef	FT3_SUB_FUNC_RUN
//查找最大延时
	max_delay_us=600;
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON){
		for(loop_i=0;loop_i<MAX_FT3_PORT_NUMBER;loop_i++)
		{
			p_FT3Sub_samp_frame_cfg = &all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_i];
			if(p_FT3Sub_samp_frame_cfg->cfgFlag!=SWITCH_ON)
			{
				continue;
			}
			if(p_FT3Sub_samp_frame_cfg->FT3_Sub_delay_us>max_delay_us)
			{
				max_delay_us = p_FT3Sub_samp_frame_cfg->FT3_Sub_delay_us;
			}
		}
	}
	all_send_IEC61850_92_cfg.send_uniform_delay_point = max_delay_us / HARD_INT_PERIOD_US ;	//转换为中断点号
#endif

	all_send_IEC61850_92_cfg.send_uniform_delay_point=2;				//延时0点  延时2点
	all_send_IEC61850_92_cfg.send_delay_us = (all_send_IEC61850_92_cfg.send_uniform_delay_point +1)* SVPUB_SAMP_POINT_US;
	
	all_send_IEC61850_92_cfg.send_uniform_delay_point_bak=all_send_IEC61850_92_cfg.send_uniform_delay_point;
	all_send_IEC61850_92_cfg.send_delay_Fpga_clk=all_send_IEC61850_92_cfg.send_delay_us * FPGA_FREQ_MHZ;
//设置发送端口
	//SV发送报文的信息
	for(loop_sv_out=0;loop_sv_out<all_ccd_SVPub_inf.SVPub_number;loop_sv_out++){
		p_each_iec61850_92_cfg_dest =&all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[loop_sv_out];
		p_ccd_svPub_inf_src =&all_ccd_SVPub_inf.SVPub_inf[loop_sv_out];
		if(p_ccd_svPub_inf_src->cfgflag!=SWITCH_ON){
			continue;
		}

	//发送延时
		p_each_iec61850_92_cfg_dest->send_delay_us =all_send_IEC61850_92_cfg.send_delay_us;

		p_each_iec61850_92_cfg_dest->appid=p_ccd_svPub_inf_src->appid;

		if(judge_APPID_valid(p_each_iec61850_92_cfg_dest->appid, 0)==FALSE){
			sprintf(s1, "input SVPub Road");
			sprintf(s2,"SVPUB_%d Invalid",loop_sv_out + 1);
			sprintf(s3,"Appid=%XH",p_each_iec61850_92_cfg_dest->appid);
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}

		p_each_iec61850_92_cfg_dest->ConfRev=p_ccd_svPub_inf_src->ConfRev;
		for(loop_i=0;loop_i<6;loop_i++){
			p_each_iec61850_92_cfg_dest->g_DesMACAddr[loop_i]=p_ccd_svPub_inf_src->Mac_addr[loop_i];
		}

		ret_val=judge_Mac_valid(&p_each_iec61850_92_cfg_dest->g_DesMACAddr[0],0);
		if(ret_val!=0){
			sprintf(s1, "input SVPub Road");
			sprintf(s2,"SVPUB_%d Error",loop_sv_out + 1);
			sprintf(s3,"Mac[%d]=%XH",ret_val-1,p_each_iec61850_92_cfg_dest->g_DesMACAddr[ret_val-1]);
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}

		p_each_iec61850_92_cfg_dest->Priority=p_ccd_svPub_inf_src->Priority;
		p_each_iec61850_92_cfg_dest->Vlan_ID=p_ccd_svPub_inf_src->VlanID;
		len=strlen((char *)&p_ccd_svPub_inf_src->svID[0]);
		if((len>IEC_61850_VISIBLE_STRING_MAX_LENGTH)||(len==0)){
			sprintf(s1, "input SVPub Road");
			sprintf(s2, "SVPub_%d len=%d",loop_sv_out+1,len);
			sprintf(s3,"SVID>129 or=0");
			input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
			return;
		}
		strncpy((char *)&p_each_iec61850_92_cfg_dest->svid[0],(char *)&p_ccd_svPub_inf_src->svID[0],IEC_61850_VISIBLE_STRING_MAX_LENGTH);

	//输出通道
		p_each_iec61850_92_cfg_dest->send_road_number=0;

	//检查输出配置是否正确
		for(loop_i=0;loop_i<p_ccd_svPub_inf_src->ChildCount;loop_i++){
			if(p_ccd_svPub_inf_src->SVPub_data_inf[loop_i].cfg_flag!=SWITCH_ON){
				sprintf(s1, "input SVPub Road");
				sprintf(s2, "SVPub_%d",loop_sv_out+1);
				sprintf(s3,"Saddr=%d No Cfg",loop_i + 1);
				input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
				return;
			}

			p_ccd_sAddr=&p_ccd_svPub_inf_src->SVPub_data_inf[loop_i].SVPub_ccd_sAddr;
			if(p_ccd_sAddr->A_Func_Slot_Type==T_DELAY_SAMP_A_TYPE){				//为延时通道
				continue;
			}
//判断是否为备用通道
			if((p_ccd_sAddr->A_Func_Slot_Type==0xff)&&(p_ccd_sAddr->B_Slot_ID==0xff)&&(p_ccd_sAddr->C_Road_ID==0xff))
			{
				memcpy(&p_each_iec61850_92_cfg_dest->SVPub_send_sAddr[p_each_iec61850_92_cfg_dest->send_road_number],(int8 *)p_ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
				p_each_iec61850_92_cfg_dest->send_road_number++;
				continue;
			}
			if((p_ccd_sAddr->A_Func_Slot_Type!=AD_SAMP_A_TYPE)&&(p_ccd_sAddr->A_Func_Slot_Type!=FT3_SUB_SAMP_A_TYPE)){
				sprintf(s1, "input SVPub Road");
				sprintf(s2, "SVPub%d_%d",loop_sv_out+1,loop_i+1);
				sprintf(s3,"Saddr_A=%d Err",p_ccd_sAddr->A_Func_Slot_Type);
				input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
				return;
			}
			if(p_ccd_sAddr->A_Func_Slot_Type==FT3_SUB_SAMP_A_TYPE)
			{
				if(all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].cfgFlag!=SWITCH_ON){
					sprintf(s1, "input SVPub Road");
					sprintf(s2, "SVPub%d_%d",loop_sv_out+1,loop_i+1);
					sprintf(s3,"FT3_ID=%d no cfg",p_ccd_sAddr->B_Slot_ID + 1);
					input_cfg_ini_err_ccd_sub(FILE_CCD_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8*)&s3[0],0,0,0);
					return;
				}
			}

			memcpy(&p_each_iec61850_92_cfg_dest->SVPub_send_sAddr[p_each_iec61850_92_cfg_dest->send_road_number],(int8 *)p_ccd_sAddr,sizeof(CCD_SARRD_STRUCT));
			if(p_ccd_sAddr->A_Func_Slot_Type==AD_SAMP_A_TYPE){			//为AD采样
				all_Src_SV_cfg.AD_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].AD_samp_peizhi[p_ccd_sAddr->C_Road_ID].out_flag=SWITCH_ON;			//置输出标志
			}
			else if(p_ccd_sAddr->A_Func_Slot_Type==FT3_SUB_SAMP_A_TYPE){			//为AD采样
				all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_ccd_sAddr->B_Slot_ID].FT3_Sub_samp_peizhi[p_ccd_sAddr->C_Road_ID].out_flag=SWITCH_ON;			//置输出标志
			}

			p_each_iec61850_92_cfg_dest->send_road_number++;
		}
		p_each_iec61850_92_cfg_dest->cfgFlag=SWITCH_ON;
	}
	all_send_IEC61850_92_cfg.cfgFlag=SWITCH_ON;

}

#endif

// ###################################################################
//		SV9-2发送报文初始化
// ####################################################################

#ifdef ETH_MONITOR_SV_PUB_FUNC_RUN
//初始化百兆SVPub的发送点
void init_Meth_monitor_92_SvPub_prog(void)
{
uint8 loop_i;

	memset((char *)&all_send_IEC92_buff,0,sizeof(all_send_IEC92_buff));
	memset((char *)&send_adj_cnt,0,sizeof(send_adj_cnt));
	if(all_send_IEC61850_92_cfg.cfgFlag !=SWITCH_ON) {				//配置文件没有配置
		return;
	}
	if(all_ccd_SVPub_inf.SVPub_ccd_define_flag!=SWITCH_ON)
	{
		return;
	}

	for(loop_i=0;loop_i<PII_MAX_SVPUB_NUM;loop_i++){
		if(all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[loop_i].cfgFlag!=SWITCH_ON){		//没有配置
			continue;
		}
//初始化IEC-9-2的缓存区
		init_iec61850_SVPub_each_buff(loop_i);							//扩展LE
		all_send_IEC92_buff.each_iec61850_sv_send[loop_i].frame_flag=SWITCH_ON;		//置可发送标志
	}
	
}


//创建9-2原始报文和动态数据的偏移地址
//参数：input：
//svout_ID --初始化SV的序号
uint16 init_iec61850_SVPub_each_buff(uint8 sv_cfg_ID)
{
IEC61850_Frame_STRUCT	*frame;
EACH_SEND_IEC61850_92_CFG_STRUCT	*p_each_send_IEC61850_92_cfg;
uint32 j;
uint32 iApdu;
uint32	*p_uint32;
IEC6185092_LOG_ADDR *pmodlogaddr;
IEC61850_92_LENLOG 			*plog;
IEC61850_92_LENLOG			iec_92_lenlog;								//IEC9-2 的说明

	p_each_send_IEC61850_92_cfg =&all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[sv_cfg_ID];
//偏移量
	pmodlogaddr=&p_each_send_IEC61850_92_cfg->iec_92_log_addr;
	pmodlogaddr->samp_cnt = 0;					//CNT
	pmodlogaddr->samp_dat = 0;					//数据
	pmodlogaddr->samp_syn = 0;					//同步标志


	plog =&iec_92_lenlog;
	buid_92_log(plog,sv_cfg_ID);
	frame =&all_send_IEC92_buff.each_iec61850_sv_send[sv_cfg_ID];
//填写以太网发送网口掩码
	frame->eth_send_mask = p_each_send_IEC61850_92_cfg->eth_send_mask;

//填MAC地址
	for(j=0;j<6;j++){
		frame->mac_dest_addr[j]=p_each_send_IEC61850_92_cfg->g_DesMACAddr[j];
	}

	frame->tci.userpri =p_each_send_IEC61850_92_cfg->Priority;
	frame->tci.cfi = 0;
	frame->tci.vlan=0x8100;					//填VLAN
	frame->tci.vid =p_each_send_IEC61850_92_cfg->Vlan_ID;

	iApdu=0;
	p_each_send_IEC61850_92_cfg->iec_92_log_addr.iec92_address=(uint32)&frame->apdu[0];
//填写APPID
	frame->apdu[iApdu++]=(p_each_send_IEC61850_92_cfg->appid>>8 & 0xff);
	frame->apdu[iApdu++]=(p_each_send_IEC61850_92_cfg->appid & 0xff);

//填写长度
	frame->apdu[iApdu++]=(plog->Appid_len>>8 & 0xff);
	frame->apdu[iApdu++]=(plog->Appid_len & 0xff);
	p_uint32 =(uint32*)&frame->apdu[iApdu];
	*p_uint32 =0;
	iApdu +=4;

//APDU 标记
	if (plog->log60.flg)
	{
		frame->apdu[iApdu ++] = 0x60;					// apdu
		if(plog->log60.grt_127 == 0x82){
			frame->apdu[iApdu ++] = plog->log60.grt_127;
			frame->apdu[iApdu ++] = (unsigned char)(plog->log60.len/0x100);
			frame->apdu[iApdu ++] = (unsigned char)(plog->log60.len & 0xff);
		}
		else{
			if (plog->log60.grt_127 == 0x81)
			{
				frame->apdu[iApdu ++] = plog->log60.grt_127;
			}
			frame->apdu[iApdu ++] = (uint8)plog->log60.len;
		}
	}
//ASDU数目 标记
	if (plog->log60_80.flg)
	{
		frame->apdu[iApdu ++] = 0x80;//ASDU的数目。
		frame->apdu[iApdu ++] =1;
		frame->apdu[iApdu ++] =1;
	}

//ASDU序列 标记
	if (plog->log60_A2.flg)
	{
		frame->apdu[iApdu ++] =0xA2;
		if (plog->log60_A2.grt_127 == 0x82)
		{
			frame->apdu[iApdu ++] = plog->log60_A2.grt_127;
			frame->apdu[iApdu ++] = (unsigned char)(plog->log60_A2.len/0x100);
			frame->apdu[iApdu ++] = (unsigned char)(plog->log60_A2.len & 0xff);
		}
		else{
			if (plog->log60_A2.grt_127 == 0x81)
			{
				frame->apdu[iApdu ++] = plog->log60_A2.grt_127;

			}
			frame->apdu[iApdu ++]  = (unsigned char)plog->log60_A2.len;
		}
	}
//ASDU 标记
	if (plog->log30.flg)
	{

		frame->apdu[iApdu ++] = 0x30;
		if(plog->log30.grt_127 == 0x82){
			frame->apdu[iApdu ++] = plog->log30.grt_127;
			frame->apdu[iApdu ++] = (unsigned char)(plog->log30.len/0x100);
			frame->apdu[iApdu ++] = (unsigned char)(plog->log30.len & 0xff);
		}
		else{
			if (plog->log30.grt_127 == 0x81)
			{
				frame->apdu[iApdu ++] = plog->log30.grt_127;
			}
			frame->apdu[iApdu ++] = plog->log30.len;
		}
	}
//填SVID
	if (plog->log30_80.flg)										//svid
	{
		frame->apdu[iApdu ++]  = 0x80;
		if (plog->log30_80.grt_127 == 0x81)						//转移码
		{
			frame->apdu[iApdu ++]  = plog->log30_80.grt_127;
		}
		frame->apdu[iApdu ++] = plog->log30_80.len;//名称字节长度。
		for(j=0;j<plog->log30_80.len;j++){
			frame->apdu[iApdu ++] =p_each_send_IEC61850_92_cfg->svid[j];
		}
	}
//0x81 数据集字节长度。
	if (plog->log30_81.flg)
	{
		frame->apdu[iApdu ++]  = 0x81;
		if (plog->log30_81.grt_127 == 0x81)
		{
			frame->apdu[iApdu ++]  = plog->log30_81.grt_127;
		}
		frame->apdu[iApdu ++]= plog->log30_81.len;
	}
//采样计数器
	if (plog->log30_82.flg)
	{
		frame->apdu[iApdu ++] = 0x82;
		if (plog->log30_82.grt_127 == 0x81)
		{
			frame->apdu[iApdu ++]  = plog->log30_82.grt_127;
		}
		frame->apdu[iApdu ++] = plog->log30_82.len;
		pmodlogaddr->samp_cnt = iApdu;					//保存偏移量
		frame->apdu[iApdu ++] =0;
		frame->apdu[iApdu ++] =0;
	}
//版本号
	if (plog->log30_83.flg)
	{
		frame->apdu[iApdu ++]  = 0x83;
		frame->apdu[iApdu ++] = 4;
		p_uint32 =(uint32*)&frame->apdu[iApdu];
		*p_uint32 =htonl_86(p_each_send_IEC61850_92_cfg->ConfRev);		//1;版本号
		iApdu +=4;
	}
//刷新时间
	if (plog->log30_84.flg)
	{
		frame->apdu[iApdu ++] = 0x84;
		frame->apdu[iApdu ++] = plog->log30_84.len;
		frame->apdu[iApdu ++] =0;
	}
//采样同步标志
	if (plog->log30_85.flg)
	{
		frame->apdu[iApdu ++] = 0x85;
		frame->apdu[iApdu ++] =1;
		pmodlogaddr->samp_syn = iApdu;
		frame->apdu[iApdu ++] =0;
	}
//填采样率
	if (plog->log30_86.flg)
	{
		frame->apdu[iApdu ++] = 0x86;
		frame->apdu[iApdu ++] = 2;			//填长度
		frame->apdu[iApdu ++] =	SAMP_RATED_DOT_1SEC /0x100;
		frame->apdu[iApdu ++] =	SAMP_RATED_DOT_1SEC & 0xff;
	}

	if (plog->log30_87.flg)
	{
		frame->apdu[iApdu ++]  = 0x87;
		if (plog->log30_87.grt_127 == 0x82)
		{
			frame->apdu[iApdu ++]  = plog->log30_87.grt_127;
			frame->apdu[iApdu ++]  = (plog->log30_87.len>>8)& 0xff;
			frame->apdu[iApdu ++]  = plog->log30_87.len & 0xff;
		}
		else {
			if (plog->log30_87.grt_127 == 0x81){
			frame->apdu[iApdu ++]  = plog->log30_87.grt_127;
			}
			frame->apdu[iApdu ++]  = plog->log30_87.len;
		}
	}

//第1通道填写延时
	p_uint32 = (uint32*)&frame->apdu[iApdu];
	*p_uint32 =htonl_86(p_each_send_IEC61850_92_cfg->send_delay_us);						//填延时通道
	p_uint32 ++;
	*p_uint32 = 0;
	iApdu +=8;								//第一通道为延时,发送的数据量+8

	pmodlogaddr->samp_dat = iApdu;						//记录动态更新数据的地址
	pmodlogaddr->samp_dat_address=iApdu+pmodlogaddr->iec92_address;
//以太网长度
	for(j=0;j<p_each_send_IEC61850_92_cfg->send_road_number;j++){
		p_uint32 =(uint32*)&frame->apdu[iApdu];
		*p_uint32 =(j+1)*0x11111111;
		p_uint32++;
		*p_uint32 = 0;
		iApdu +=8;
	}
	 frame->apduLength=plog->Appid_len;
	 return(plog->Appid_len);
}


//函数功能为：得到9-2动态分配空间各种命令字大小
//今后在flash配置中体现。
//计算9-2 30标记尺寸。
unsigned short add_92_log30(IEC61850_92_LENLOG *sum)
{
	unsigned short val = 0;

	val += ((sum->log30_87.flg == 1)?(sum->log30_87.len + 2):(0));
	if(sum->log30_87.grt_127 == 0x81){
		val +=1;
	}
	if(sum->log30_87.grt_127 == 0x82){
		val +=2;
	}
	if(sum->log30_86.flg == 1){
		val += sum->log30_86.len + 2;
		val += ((sum->log30_86.grt_127 == 0x81)?(1):(0));
	}
	if(sum->log30_85.flg == 1){
		val += sum->log30_85.len + 2;
		val += ((sum->log30_85.grt_127 == 0x81)?(1):(0));
	}
	if(sum->log30_84.flg == 1){
		val += sum->log30_84.len + 2;
		val += ((sum->log30_84.grt_127 == 0x81)?(1):(0));
	}
	if(sum->log30_83.flg == 1){
		val += sum->log30_83.len + 2;
		val += ((sum->log30_83.grt_127 == 0x81)?(1):(0));
	}
	if(sum->log30_82.flg == 1){
		val += sum->log30_82.len + 2;
		val += ((sum->log30_82.grt_127 == 0x81)?(1):(0));
	}
	if(sum->log30_81.flg == 1){
		val += sum->log30_81.len + 2;
		val += ((sum->log30_81.grt_127 == 0x81)?(1):(0));
	}
	if(sum->log30_80.flg == 1){
		val += sum->log30_80.len + 2;
		val += ((sum->log30_80.grt_127 == 0x81)?(1):(0));
	}
	return val;
}

//功能：创建9-2协议的LOG
//参数：	input：
//		sum----------61850 9-2协议的LOG，
//		eth_ID ------网口序号
//		type --------组建9-2类型，9-2le，标准9-2.
uint16 buid_92_log(IEC61850_92_LENLOG  *p_iec61850_92_lenlog,uint8 sv_send_ID)
{
uint32 sumlen,tmpval;
EACH_SEND_IEC61850_92_CFG_STRUCT	*p_each_send_IEC61850_92_cfg;
uint32	i;


	p_each_send_IEC61850_92_cfg =&all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[sv_send_ID];
	tmpval = 8 *p_each_send_IEC61850_92_cfg->send_road_number  ;  	     //0x87 通道数量*每个通道的字节数（9-2为8个字节）

	if(p_each_send_IEC61850_92_cfg->send_delay_us>0){
		tmpval=tmpval+8;								//第一通道为延时,发送的数据量+8
	}

//数据缓存区长度
	p_iec61850_92_lenlog->log30_87.flg = 1;
	if(tmpval>=0x100){
		p_iec61850_92_lenlog->log30_87.grt_127=0x82;
	}
	else{
		p_iec61850_92_lenlog->log30_87.grt_127 = ((p_iec61850_92_lenlog->log30_87.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	}
	p_iec61850_92_lenlog->log30_87.len = (unsigned short)tmpval;

	tmpval = 2;										//0x86 采样率
	p_iec61850_92_lenlog->log30_86.flg = 0;
	p_iec61850_92_lenlog->log30_86.grt_127 = ((p_iec61850_92_lenlog->log30_86.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_86.len = (unsigned short)tmpval;

	tmpval = 1;										//0x85 采样同步字节数
	p_iec61850_92_lenlog->log30_85.flg = 1;
	p_iec61850_92_lenlog->log30_85.grt_127 = ((p_iec61850_92_lenlog->log30_85.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_85.len = (unsigned short)tmpval;

	tmpval = 4;									//0x84 参考时间
	p_iec61850_92_lenlog->log30_84.flg = 0;
	p_iec61850_92_lenlog->log30_84.grt_127 = ((p_iec61850_92_lenlog->log30_84.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_84.len = (unsigned short)tmpval;

	tmpval = 4;								//0x83 配置版本号长度。
	p_iec61850_92_lenlog->log30_83.flg = 1;
	p_iec61850_92_lenlog->log30_83.grt_127 =((p_iec61850_92_lenlog->log30_83.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_83.len = (unsigned short)tmpval;

	tmpval = 2;								//0x82 采样计数器字节长度。
	p_iec61850_92_lenlog->log30_82.flg = 1;
	p_iec61850_92_lenlog->log30_82.grt_127 =((p_iec61850_92_lenlog->log30_82.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_82.len = (unsigned short)tmpval;

	tmpval = 1;								//0x81 数据集字节长度。
	p_iec61850_92_lenlog->log30_81.flg = 0;
	p_iec61850_92_lenlog->log30_81.grt_127 =((p_iec61850_92_lenlog->log30_81.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_81.len = (unsigned short)tmpval;

	tmpval = 0 ;							//0x80 获得svid长度。
	for(i=0;i<IEC_61850_VISIBLE_STRING_MAX_LENGTH;i++){
		if(p_each_send_IEC61850_92_cfg->svid[i]==0) break;
		tmpval++;
	}
	p_iec61850_92_lenlog->log30_80.flg = 1;
	p_iec61850_92_lenlog->log30_80.grt_127 =((p_iec61850_92_lenlog->log30_80.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log30_80.len = (uint16)tmpval;

	tmpval = add_92_log30(p_iec61850_92_lenlog);									//0x30 ASDU长度,加2表示属性字节数。
	p_iec61850_92_lenlog->log30.flg = 1;
	if(tmpval>=0x100){
		p_iec61850_92_lenlog->log30.grt_127=0x82;
	}
	else{
		p_iec61850_92_lenlog->log30.grt_127 = ((p_iec61850_92_lenlog->log30.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	}
	p_iec61850_92_lenlog->log30.len = (uint16)tmpval;

//ASDU序列
	tmpval = ((p_iec61850_92_lenlog->log30.flg == 1)?(p_iec61850_92_lenlog->log30.len + 2):(0));		//0xA2 squeunce of ASDU字节数
	if(p_iec61850_92_lenlog->log30.grt_127 == 0x81){
		tmpval +=1;
	}
	if(p_iec61850_92_lenlog->log30.grt_127 == 0x82){
		tmpval +=2;
	}

	p_iec61850_92_lenlog->log60_A2.flg = 1;
	if(p_iec61850_92_lenlog->log60_A2.flg ==1){
		if(tmpval>=0x100){
			p_iec61850_92_lenlog->log60_A2.grt_127=0x82;
		}
		else{
			p_iec61850_92_lenlog->log60_A2.grt_127 = ((p_iec61850_92_lenlog->log60_A2.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
		}
	}
	p_iec61850_92_lenlog->log60_A2.len = (uint16)tmpval;


	tmpval = 1;
	tmpval = ((p_iec61850_92_lenlog->log60_A2.flg == 1)?(p_iec61850_92_lenlog->log60_A2.len + 2):(0));		//0xA2 squeunce of ASDU字节数
	if(p_iec61850_92_lenlog->log60_A2.grt_127 == 0x81){
		tmpval += 1;
	}
	else if(p_iec61850_92_lenlog->log60_A2.grt_127 == 0x82){
		tmpval += 2;
	}

	p_iec61850_92_lenlog->log60_81.flg = 0;
	p_iec61850_92_lenlog->log60_81.grt_127 = ((p_iec61850_92_lenlog->log60_81.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log60_81.len = (unsigned short)tmpval;
//ASDU的个数
	tmpval = 1;
	p_iec61850_92_lenlog->log60_80.flg = 1;
	p_iec61850_92_lenlog->log60_80.grt_127 = ((p_iec61850_92_lenlog->log60_80.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->log60_80.len = (uint16)tmpval;

	tmpval = 0;

	tmpval += ((p_iec61850_92_lenlog->log60_A2.flg == 1)?(p_iec61850_92_lenlog->log60_A2.len + 2):(0));
	if(p_iec61850_92_lenlog->log60_A2.grt_127 == 0x81){
		tmpval +=1;
	}
	else if(p_iec61850_92_lenlog->log60_A2.grt_127==0x82){
		 tmpval=tmpval+2;
	}

	tmpval += ((p_iec61850_92_lenlog->log60_80.flg == 1)?(p_iec61850_92_lenlog->log60_80.len + 2):(0));
	if(p_iec61850_92_lenlog->log60_80.grt_127 == 0x81){
		tmpval +=1;
	}
	else if(p_iec61850_92_lenlog->log60_80.grt_127 == 0x82){
		tmpval +=2;
	}

	p_iec61850_92_lenlog->log60.flg = 1;
	p_iec61850_92_lenlog->log60.grt_127 = ((p_iec61850_92_lenlog->log60.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	if(tmpval>=256){
		p_iec61850_92_lenlog->log60.grt_127 =0x82;
	}
	p_iec61850_92_lenlog->log60.len = (unsigned short)tmpval;								//APDU的长度

	tmpval = 0;				  								//4*2
	tmpval += ((p_iec61850_92_lenlog->log60.flg == 1)?(p_iec61850_92_lenlog->log60.len + 2):(0));
	tmpval += ((p_iec61850_92_lenlog->log60.grt_127 == 0x81)?(1):(0));
	if(p_iec61850_92_lenlog->log60.grt_127==0x82){
		 tmpval=tmpval+2;
	}
// ##################################################################

	p_iec61850_92_lenlog->appid.flg = 1;
	p_iec61850_92_lenlog->appid.grt_127 = ((p_iec61850_92_lenlog->appid.flg == 1)?((tmpval <= 127)?0x7e:0x81):0);
	p_iec61850_92_lenlog->appid.len = (uint16)tmpval;

	tmpval += 8;

	sumlen = tmpval;
	p_iec61850_92_lenlog->Appid_len = tmpval;

	return sumlen;
}
#endif

