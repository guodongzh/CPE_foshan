#include "../../app_common_prog/must_all_include.h"

#ifdef	FT3_SUB_FUNC_RUN

void init_FT3Sub_NanRui_24Bit_1Road_100K_20M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg);
void init_FT3Sub_Yongchen_24Bit_4Road_100K_20M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg);
void init_FT3Sub_NanRui_24Bit_4Road_100K_20M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg);
void init_FT3Sub_GD_282_three_phase_U_I_4K_5M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg);
void init_FT3Sub_GD_282_one_phase_U_I_4K_5M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg);
int8 unpack_Yongchen_24Bit_4Road_100K_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp);
int8 unpack_NanRui_24Bit_4Road_100K_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp);
int8 unpack_NanRui_24Bit_1Road_100K_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp);
int8 unpack_GD_282_three_phase_U_I_4K_5M_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp);
int8 unpack_GD_282_one_phase_U_I_4K_5M_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp);

void init_FT3Sub_main_prog(void)
{
FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg;
ft3_cfg_use_t	FT3Sub_cfg;
uint32			loop_Port;

	for(loop_Port=0;loop_Port<MAX_FT3_PORT_NUMBER;loop_Port++){
		p_FT3Sub_samp_frame_cfg=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[loop_Port];
		if(p_FT3Sub_samp_frame_cfg->cfgFlag !=SWITCH_ON){			//该端口没有配置
			continue;
		}
		memset(&FT3Sub_cfg,0,sizeof(FT3Sub_cfg));
		switch(p_FT3Sub_samp_frame_cfg->FT3_Sub_Type_Lib_ID){
			case	FT3SUB_TYPE_LIB_NANRUI_24BIT_1ROAD_100K_20M:
				init_FT3Sub_NanRui_24Bit_1Road_100K_20M(&FT3Sub_cfg,p_FT3Sub_samp_frame_cfg);
				FT3Sub_cfg.FT3Type=FT3SUB_TYPE_LIB_NANRUI_24BIT_1ROAD_100K_20M;
				break;

			case	FT3SUB_TYPE_LIB_NANRUI_24BIT_4ROAD_100K_20M:
				init_FT3Sub_NanRui_24Bit_4Road_100K_20M(&FT3Sub_cfg,p_FT3Sub_samp_frame_cfg);
				FT3Sub_cfg.FT3Type=FT3SUB_TYPE_LIB_NANRUI_24BIT_4ROAD_100K_20M;
				break;
/*
			case	FT3SUB_TYPE_LIB_YONGCHEN_24BIT_4ROAD_100K_20M:
				init_FT3Sub_Yongchen_24Bit_4Road_100K_20M(&FT3Sub_cfg,p_FT3Sub_samp_frame_cfg);
				FT3Sub_cfg.FT3Type=FT3SUB_TYPE_LIB_YONGCHEN_24BIT_4ROAD_100K_20M;
				break;

			case	FT3SUB_TYPE_LIB_GD_282_THREE_PHASE_U_I_4K_5M:
				init_FT3Sub_GD_282_three_phase_U_I_4K_5M(&FT3Sub_cfg,p_FT3Sub_samp_frame_cfg);
				FT3Sub_cfg.FT3Type=FT3SUB_TYPE_LIB_GD_282_THREE_PHASE_U_I_4K_5M;
				break;

			case	FT3SUB_TYPE_LIB_GD_282_ONE_PHASE_U_I_4K_5M:
				init_FT3Sub_GD_282_one_phase_U_I_4K_5M(&FT3Sub_cfg,p_FT3Sub_samp_frame_cfg);
				FT3Sub_cfg.FT3Type=FT3SUB_TYPE_LIB_GD_282_ONE_PHASE_U_I_4K_5M;
				break;
*/
			default:
				return;
		}		

		/* 保留FT3配置库的条件编译，运行期关闭PSCODE时恢复普通FT3配置下发。 */
#ifndef PSCODE_FUNC_RUN
		platform_comm_ft3_spi_cfg(0, loop_Port + 17, &FT3Sub_cfg);			// Port口从0开始
#endif
	}
}


//1--LS板100K规约
//1个payload，40MHz曼码，采样率100K，4K上送，抽点25点抽1点
//1个通道，每个通道24Bit
void init_FT3Sub_NanRui_24Bit_1Road_100K_20M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg)
{
	p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num	=1;					//该规约1个通道

    p_FT3Sub_cfg->blk_num				=	1 ;						//payload个数
    p_FT3Sub_cfg->last_blk_len			=	10 ;					//最后1个payload长度,包含CRC
    p_FT3Sub_cfg->max_time_out			=	5000;					//超时时间报断链延时，以1us为1个单位,5ms
    p_FT3Sub_cfg->comm_t_set			=	20;					//FT3发送周期，以1us为1个单位,20us
    p_FT3Sub_cfg->bps_div				=	5;						//40MHz分频系数，时钟为200MHz
    p_FT3Sub_cfg->polset				=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag;						//极性
    p_FT3Sub_cfg->unlock_com_err_dis	=	0;						//通讯故障屏蔽位
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//FT3Sub回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	1;
	}
	else				//不回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	0;
	}
    p_FT3Sub_cfg->monitor_samp_slow_mode			=	0;								// 均匀抽点  
	p_FT3Sub_cfg->monitor_samp_slow_point			=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Extract_point_number;		//抽点数，25点抽1点
	p_FT3Sub_cfg->DevName = (uint8_t)p_FT3Sub_samp_frame_cfg->FT3_Sub_Appid;

}




//2--南瑞继保100K规约
//1个payload，40MHz曼码，采样率100K，4K上送，抽点25点抽1点
//3个通道，每个通道24Bit
//FIXME 使用继保仪测试FT3-100K，3通道，1个block数据时，极性需要取反，配置为1

void init_FT3Sub_NanRui_24Bit_4Road_100K_20M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg)
{
	p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num	=4;					//该规约3个通道

    p_FT3Sub_cfg->blk_num				=	1 ;						//payload个数
    p_FT3Sub_cfg->last_blk_len			=	18 ;					//最后1个payload长度,包含CRC
    p_FT3Sub_cfg->max_time_out			=	5000;					//超时时间报断链延时，以1us为1个单位,5ms
    p_FT3Sub_cfg->comm_t_set			=	20;					//FT3发送周期，以1us为1个单位,20us
    p_FT3Sub_cfg->bps_div				=	5;						//40MHz分频系数，时钟为200MHz
    p_FT3Sub_cfg->polset				=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag;						//极性
    p_FT3Sub_cfg->unlock_com_err_dis	=	0;						//通讯故障屏蔽位
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//FT3Sub回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	1;
	}
	else				//不回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	0;
	}
    p_FT3Sub_cfg->monitor_samp_slow_mode			=	0;								// 均匀抽点  
	p_FT3Sub_cfg->monitor_samp_slow_point			=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Extract_point_number;		//抽点数，25点抽1点
	p_FT3Sub_cfg->DevName = (uint8_t)p_FT3Sub_samp_frame_cfg->FT3_Sub_Appid;
}

/*
//3--长沙永成100K规约
//1个payload，40MHz曼码，采样率100K，4K上送，抽点25点抽1点
//4个通道，每个通道24Bit
//FIXME 使用继保仪测试FT3-100K，3通道，1个block数据时，极性需要取反，配置为1

void init_FT3Sub_Yongchen_24Bit_4Road_100K_20M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg)
{
	p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num	=3;					//该规约3个通道

    p_FT3Sub_cfg->blk_num				=	1 ;						//payload个数
    p_FT3Sub_cfg->last_blk_len			=	18 ;					//最后1个payload长度,包含CRC
    p_FT3Sub_cfg->max_time_out			=	5000;					//超时时间报断链延时，以1us为1个单位,5ms
    p_FT3Sub_cfg->comm_t_set			=	20;					//FT3发送周期，以1us为1个单位,20us
    p_FT3Sub_cfg->bps_div				=	5;						//40MHz分频系数，时钟为200MHz
    p_FT3Sub_cfg->polset				=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag;						//极性
    p_FT3Sub_cfg->unlock_com_err_dis	=	0;						//通讯故障屏蔽位
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//FT3Sub回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	1;
	}
	else				//不回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	0;
	}
    p_FT3Sub_cfg->monitor_samp_slow_mode			=	0;								// 均匀抽点  
	p_FT3Sub_cfg->monitor_samp_slow_point			=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Extract_point_number;		//抽点数，25点抽1点
}

//国网282标准三相电压、电流规约
//15个通道，3个Payload，最后payload为14Byte(包含CRC),速率曼码10MHz，报文4K
void init_FT3Sub_GD_282_three_phase_U_I_4K_5M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg)
{
	p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num	= 15;					//该规约15个通道

    p_FT3Sub_cfg->blk_num				=	3 ;						//payload个数
    p_FT3Sub_cfg->last_blk_len			=	14 ;					//最后1个payload长度,包含CRC
    p_FT3Sub_cfg->max_time_out			=	5000;					//超时时间报断链延时，以1us为1个单位,5ms
    p_FT3Sub_cfg->comm_t_set			=	25;					//FT3发送周期，以1us为1个单位,25us
    p_FT3Sub_cfg->bps_div				=	20;						//10MHz分频系数，时钟为200MHz
    p_FT3Sub_cfg->polset				=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag;						//极性
    p_FT3Sub_cfg->unlock_com_err_dis	=	0;						//通讯故障屏蔽位
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//FT3Sub回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	1;
	}
	else				//不回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	0;
	}	
	p_FT3Sub_cfg->monitor_samp_slow_mode			=	0;								// 均匀抽点  
    p_FT3Sub_cfg->monitor_samp_slow_point            =	p_FT3Sub_samp_frame_cfg->FT3_Sub_Extract_point_number;						//抽点数

}

//国网282标准单相电压、电流规约
//5个通道，2个Payload，最后payload为10Byte(包含CRC),速率曼码10MHz，报文4K
void init_FT3Sub_GD_282_one_phase_U_I_4K_5M(ft3_cfg_use_t	*p_FT3Sub_cfg,FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg)
{
	p_FT3Sub_samp_frame_cfg->FT3_Sub_road_Num	= 5;					//该规约5个通道

    p_FT3Sub_cfg->blk_num				=	2 ;						//payload个数
    p_FT3Sub_cfg->last_blk_len			=	10 ;					//最后1个payload长度,包含CRC
    p_FT3Sub_cfg->max_time_out			=	5000;					//超时时间报断链延时，以1us为1个单位,5ms
    p_FT3Sub_cfg->comm_t_set			=	25;					//FT3发送周期，以1us为1个单位,25us
    p_FT3Sub_cfg->bps_div				=	20;						//10MHz分频系数，时钟为200MHz
    p_FT3Sub_cfg->polset				=	p_FT3Sub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag;						//极性
    p_FT3Sub_cfg->unlock_com_err_dis	=	0;						//通讯故障屏蔽位
	if(equ_func_define.Mu_SVPUB_Monitor_FT3Sub_run_flag==SWITCH_ON)			//FT3Sub回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	1;
	}
	else				//不回拉
	{
		p_FT3Sub_cfg->monitor_mode			=	0;
	}
	p_FT3Sub_cfg->monitor_samp_slow_mode			=	0;								// 均匀抽点  
    p_FT3Sub_cfg->monitor_samp_slow_point            =	p_FT3Sub_samp_frame_cfg->FT3_Sub_Extract_point_number;						//抽点数

}
*/


// #################################################################################	
//		FT3Sub接收主函数处理区
// ##################################################################################

//FT3Sub接收回调函数
bool app_recvfrom_FT3Sub_main(uint8 *p_car_FT3Sub)
{
	FT3SUB_SAMP_FRAME_CFG_STRUCT		*p_FT3_Sub_Pub_SvFrameCfg;
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;
	uint32	phy_port_ID;
    car_rx_t *p_car         = (car_rx_t *)p_car_FT3Sub;
	uint32	Timestamp;
	bool	Ret_val;


	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[0];
	phy_port_ID= p_car->src_port;				//物理端口序号从0开始，实际从16开始
	if((phy_port_ID<16)||(phy_port_ID>=(MAX_FT3_PORT_NUMBER+16))){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=1;
		return FALSE;
	}
	phy_port_ID = phy_port_ID - 16;			//第16个FT3口为0
	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[phy_port_ID];

   // 检查帧头错误
    if (p_car->fream_head != FPGA_TO_CPU)
    {
        p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=2;
		return FALSE;
    }

    // 检查帧类型错误
    if (p_car->port_type != FRAME_TYPE_FT3)
    {
        p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=3;
		return FALSE;
    }
 
	p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[phy_port_ID];
	if(p_FT3_Sub_Pub_SvFrameCfg->cfgFlag!=SWITCH_ON){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=4;
		return FALSE;
	}

	if(p_FT3_Sub_Pub_SvFrameCfg->cfgFlag!=SWITCH_ON){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=5;
		return FALSE;
	}
	if(p_FT3_Sub_Pub_SvFrameCfg->FT3_Type!=SV_FT3_SUB_FLAG){			//不是FT3Sub报文处理
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=6;
		return FALSE;		
	}


	Timestamp=p_car->time_cnt;
	
	switch(p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Type_Lib_ID){
		case	FT3SUB_TYPE_LIB_NANRUI_24BIT_1ROAD_100K_20M:		//南瑞继保100K24Bit的1通道规约，数据速率为20M
				Ret_val =unpack_NanRui_24Bit_1Road_100K_FT3Sub(phy_port_ID,&p_car->payload,Timestamp);
				break;
		case	FT3SUB_TYPE_LIB_NANRUI_24BIT_4ROAD_100K_20M:		//南瑞继保100K的24Bit四通道规约，数据速率为20M
				Ret_val =unpack_NanRui_24Bit_4Road_100K_FT3Sub(phy_port_ID,&p_car->payload,Timestamp);
				break;	
/*
		case	FT3SUB_TYPE_LIB_YONGCHEN_24BIT_4ROAD_100K_20M:		//长沙永成100K的24Bit的4通道的规约，数据速率为20M
				Ret_val =unpack_Yongchen_24Bit_4Road_100K_FT3Sub(phy_port_ID,&p_car->payload,Timestamp);
				break;	

		case	FT3SUB_TYPE_LIB_GD_282_THREE_PHASE_U_I_4K_5M:		//国标三相电压、电流规约
				Ret_val =unpack_GD_282_three_phase_U_I_4K_5M_FT3Sub(phy_port_ID,&p_car->payload,Timestamp);

				break;	
		case	FT3SUB_TYPE_LIB_GD_282_ONE_PHASE_U_I_4K_5M:			//国标单相电压、电流规约
				Ret_val =unpack_GD_282_one_phase_U_I_4K_5M_FT3Sub(phy_port_ID,&p_car->payload,Timestamp);
				break;	
*/
		default:
			p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
			p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=7;
			return FALSE;
	}
	
	return Ret_val;
}


//LS板：100K24Bit一通道规约
//rec_ctpt_buff--接收数据缓存区指针
//phy_FT3_Port_ID--物理端口
//Timestamp--时间戳
int8 unpack_NanRui_24Bit_1Road_100K_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp)
{
	FT3SUB_SAMP_FRAME_CFG_STRUCT		*p_FT3_Sub_Pub_SvFrameCfg;
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_sub_samp_src_lib;
	EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT	*p_each_Group_samp_FT3_sub_data_lib;
	const uint16	*p_uint16_rec_buff;
	uint16			temp_uint16;
	int32			temp_int32;
	uint32			temp_uint32;

	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[phy_FT3_Port_ID];
	p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[phy_FT3_Port_ID];
//判断报头	
	p_uint16_rec_buff =(const uint16 *)p_rec_FT3_Sub_buff;

	if(*p_uint16_rec_buff !=0x0564){						//起始符不对
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=10;
		return FALSE;				
	}			
	p_uint16_rec_buff++;
	
	
	p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_OK_NUMBER]++;			//接收正确帧数+1

	p_each_port_FT3_sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[phy_FT3_Port_ID];
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p++;
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p &=MAX_SAMP_BUFF_NUMBER;

	p_each_port_FT3_sub_samp_src_lib->rec_report_number++;
	p_each_port_FT3_sub_samp_src_lib->Logic_Name_ID &=0xFE; 	
	p_each_port_FT3_sub_samp_src_lib->Road_num = 1;
	
	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p];	
	
//填数据	
	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;
	p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp=Timestamp;

	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;

	temp_uint16 =*p_uint16_rec_buff;
	p_uint16_rec_buff++;
//报文解析
	p_each_port_FT3_sub_samp_src_lib->Logic_Name_ID=(temp_uint16>>8) & 0xff;			//逻辑设备名
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_samp_state=p_each_port_FT3_sub_samp_src_lib->Logic_Name_ID;				//状态
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_Equ_logic_ID=(p_each_port_FT3_sub_samp_src_lib->Logic_Name_ID>>1) & 0xff;		//FT3Sub设备序号
	p_each_Group_samp_FT3_sub_data_lib->Invalid_flag =(p_each_port_FT3_sub_samp_src_lib->Logic_Name_ID & 0x01);	//bit0-表示数据的品质位。1为品质坏，0为好。
	if(p_each_Group_samp_FT3_sub_data_lib->Invalid_flag!=0)				//为无效状态
	{
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_INVALID_NUMBER]++;		//接收无效帧数
	}

//填写实时数据
	temp_int32=temp_uint16 & 0xff;							//高位
	temp_int32 = temp_int32*0x10000 +(*p_uint16_rec_buff);		//中位、低位
	p_uint16_rec_buff++;
	if(temp_int32 & 0x800000){						//Bit24为符号位
		temp_int32 |=0xFF000000;					//变为负数，补码
	}
	p_each_Group_samp_FT3_sub_data_lib->SV_data[0].val=temp_int32;

	p_uint16_rec_buff++;			//设备状态序号+设备状态
//读CNT值
    temp_uint32=*p_uint16_rec_buff;

	if((p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt!=temp_uint32)&&(temp_uint32>(p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Extract_point_number + 1))){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_LOST_NUMBER]++;		//丢帧次数
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_rec_lost_number ++;
	}
	p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt=temp_uint32 +p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Extract_point_number + 1;
	
	return TRUE;
}

volatile int32  FT3_samp_buff[1000];  // 通道1采样数据缓存
volatile uint32 FT3_samp_wr_p = 0;    // 采样数据写指针
volatile uint8_t FT3__buff[30];  	  // 通道1数据缓存

//南瑞继保100K24Bi的4通道规约
//rec_ctpt_buff--接收数据缓存区指针
//phy_FT3_Port_ID--物理端口
//Timestamp--时间戳
int8 unpack_NanRui_24Bit_4Road_100K_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp)
{
	FT3SUB_SAMP_FRAME_CFG_STRUCT		*p_FT3_Sub_Pub_SvFrameCfg;
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_sub_samp_src_lib;
	EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT	*p_each_Group_samp_FT3_sub_data_lib;
	const uint16	*p_uint16_rec_buf;
	uint32			temp_uint32;
	uint16			temp_uint16;
	uint32			samp_status;
	uint16			sampCnt;
	uint32			Equ_logic_ID;



	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[phy_FT3_Port_ID];
	p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[phy_FT3_Port_ID];

//保存一帧通道1的完整数据帧供调试查看
	for (uint32 i = 0; i < 30; i++)
    {
        FT3__buff[i] = p_rec_FT3_Sub_buff[i];
    }
	//判断报头
	p_uint16_rec_buf =(const uint16 *)p_rec_FT3_Sub_buff;
	temp_uint16=*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	if(temp_uint16 !=0x0564){						//起始符不对
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=10;
		return FALSE;				
	}				
	
	p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_OK_NUMBER]++;			//接收正确帧数+1

	p_each_port_FT3_sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[phy_FT3_Port_ID];
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p++;
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p &=MAX_SAMP_BUFF_NUMBER;
	p_each_port_FT3_sub_samp_src_lib->rec_report_number++;
	p_each_port_FT3_sub_samp_src_lib->Road_num = 4;

	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p];	
//填数据	
	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;
	p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp=Timestamp;
	
	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;

//报文解析
	temp_uint16=*p_uint16_rec_buf;		
	p_uint16_rec_buf++;
//逻辑设备名
	Equ_logic_ID= (temp_uint16 & 0xff00)>>8;	
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_Equ_logic_ID=Equ_logic_ID;
	if(Equ_logic_ID!=p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Appid)			//逻辑设备名不等退出
	{
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=11;
		return FALSE;
	}
//有效状态
	samp_status= (temp_uint16 & 0x00ff);											//数据状态
	if((samp_status & p_FT3_Sub_Pub_SvFrameCfg->Ft3_Sub_Valid_road_Mask)!=0)		//有效通道出现无效标志
	{
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_INVALID_NUMBER]++;		//接收无效帧数
	}
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_samp_state=samp_status;			
	p_each_Group_samp_FT3_sub_data_lib->Invalid_flag =0;

//第1个通道
	temp_uint32 =*p_uint16_rec_buf;								//高位
	p_uint16_rec_buf++;
	temp_uint16=*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32=temp_uint32 * 0x100 + ((temp_uint16& 0xff00)>>8);	//低16位		
//字节序	
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}
	p_each_Group_samp_FT3_sub_data_lib->SV_data[0].val=temp_uint32;

	if(FT3_samp_wr_p >= 1000)
	{
	    FT3_samp_wr_p = 0;
	}
	// 保存通道1的1000点采样数据
	    FT3_samp_buff[FT3_samp_wr_p] = p_each_Group_samp_FT3_sub_data_lib->SV_data[0].val;
	    FT3_samp_wr_p++;


	if((samp_status & 0x01)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[0].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x01;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[0].quility=0;
	}

//第2个通道
	temp_uint32 =(temp_uint16 & 0xff);
	temp_uint16 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32 = temp_uint32 * 0x10000 + temp_uint16;

//字节序	
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}

	p_each_Group_samp_FT3_sub_data_lib->SV_data[1].val=temp_uint32;
	if((samp_status & 0x02)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[1].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x02;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[1].quility=0;
	}

//第3通道
	temp_uint32 =*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint16 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32=temp_uint32 *0x100 + ((temp_uint16 & 0xff00)>>8);	
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}

	p_each_Group_samp_FT3_sub_data_lib->SV_data[2].val=temp_uint32;	
	if((samp_status & 0x04)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[2].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x04;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[2].quility=0;
	}
//读sampCnt
	sampCnt = temp_uint16 & 0xff;
	temp_uint16=*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	sampCnt =sampCnt * 0x100 + ((temp_uint16 & 0xff00)>>8);

	if((p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt!=sampCnt)&&(sampCnt>(p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Extract_point_number + 1))){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_LOST_NUMBER]++;		//丢帧次数
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_rec_lost_number ++;					//FT3Sub丢帧次数
	}

	p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt=sampCnt +p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Extract_point_number + 1;


//第4通道
	temp_uint32 = temp_uint16 & 0xff;
	temp_uint16 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32 =temp_uint32 * 0x10000 + temp_uint16;
//字节序	
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}
	p_each_Group_samp_FT3_sub_data_lib->SV_data[3].val=temp_uint32;
	if((samp_status & 0x08)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[3].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x08;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[3].quility=0;
	}
	return TRUE;
}

/*
//长沙永成100K24Bi的4通道规约
//rec_ctpt_buff--接收数据缓存区指针
//phy_FT3_Port_ID--物理端口
//Timestamp--时间戳
int8 unpack_Yongchen_24Bit_4Road_100K_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp)
{
	FT3SUB_SAMP_FRAME_CFG_STRUCT		*p_FT3_Sub_Pub_SvFrameCfg;
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_sub_samp_src_lib;
	EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT	*p_each_Group_samp_FT3_sub_data_lib;
	const uint16	*p_uint16_rec_buf;
	uint32			temp_uint32;
	uint16			temp_uint16;
	uint32			samp_status;
	uint32			sampCnt;


	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[phy_FT3_Port_ID];
	p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[phy_FT3_Port_ID];
//判断报头	
	p_uint16_rec_buf =(const uint16 *)p_rec_FT3_Sub_buff;
	temp_uint16=*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	if(temp_uint16 !=0x0564){						//起始符不对
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=10;
		return FALSE;				
	}				
	
	p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_OK_NUMBER]++;			//接收正确帧数+1

	p_each_port_FT3_sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[phy_FT3_Port_ID];
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p++;
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p &=MAX_SAMP_BUFF_NUMBER;
	p_each_port_FT3_sub_samp_src_lib->rec_report_number++;
	p_each_port_FT3_sub_samp_src_lib->Road_num = 3;

	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p];	
//填数据	
	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;
	p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp=Timestamp;
	
	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;

//报文解析
	temp_uint16=*p_uint16_rec_buf;		
	p_uint16_rec_buf++;
	samp_status= (temp_uint16 & 0xff00)>>8;											//数据状态
	if((samp_status & p_FT3_Sub_Pub_SvFrameCfg->Ft3_Sub_Valid_road_Mask)!=0)		//有效通道出现无效标志
	{
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_INVALID_NUMBER]++;		//接收无效帧数
	}
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_rec_samp_state=samp_status;			//数据状态

	p_each_Group_samp_FT3_sub_data_lib->Invalid_flag =0;

//第1个通道
	temp_uint32 =temp_uint16 & 0xff;							//高位
	temp_uint32=temp_uint32 * 0x10000 + (*p_uint16_rec_buf);	//低16位	
	p_uint16_rec_buf++;
//字节序	
//	temp_uint32=htonl_86(temp_uint32);
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}
	p_each_Group_samp_FT3_sub_data_lib->SV_data[0].val=temp_uint32;
	if((samp_status & 0x01)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[0].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x01;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[0].quility=0;
	}

//第2个通道
	temp_uint32 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint16 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32 = temp_uint32 * 0x100 + ((temp_uint16 & 0xff00)>>8);

//字节序	
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}

	p_each_Group_samp_FT3_sub_data_lib->SV_data[1].val=temp_uint32;
	if((samp_status & 0x02)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[1].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x02;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[1].quility=0;
	}

//第3通道
	temp_uint32 =temp_uint16 & 0xff;
	temp_uint16 =*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32=temp_uint32 *0x10000;
	temp_uint32=temp_uint32+temp_uint16;
	
//字节序	
//	temp_uint32=htonl_86(temp_uint32);

	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}

	p_each_Group_samp_FT3_sub_data_lib->SV_data[2].val=temp_uint32;	
	if((samp_status & 0x04)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[2].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x04;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[2].quility=0;
	}

//第4通道
	temp_uint32 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint16 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	temp_uint32 =temp_uint32 * 0x10000 + ((temp_uint16 & 0xff00)>>8);
//字节序	
	if((temp_uint32 & 0x800000)==0x800000)			
	{
		temp_uint32 |=0xFF000000; 
	}
	p_each_Group_samp_FT3_sub_data_lib->SV_data[3].val=temp_uint32;
	if((samp_status & 0x08)!=0){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[3].quility=IEC61850_SV_QUITITY_INVALID;
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=0x08;			//置无效标志
	}
	else{
		p_each_Group_samp_FT3_sub_data_lib->SV_data[3].quility=0;
	}


//读sampCnt
	sampCnt = temp_uint16 & 0xff;
	temp_uint16=*p_uint16_rec_buf;
	p_uint16_rec_buf++;
	sampCnt =sampCnt * 0x10000 + temp_uint16;


	if((p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt!=sampCnt)&&(sampCnt>(p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Extract_point_number + 1))){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_LOST_NUMBER]++;		//丢帧次数
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_rec_lost_number ++;					//FT3Sub丢帧次数
	}

	p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt=sampCnt +p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_Extract_point_number + 1;


	return TRUE;
}
 

//国标三相电压、电流规约
//rec_ctpt_buff--接收数据缓存区指针
//phy_FT3_Port_ID--物理端口
//Timestamp--时间戳
int8 unpack_GD_282_three_phase_U_I_4K_5M_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp)
{

	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_sub_samp_src_lib;
	EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT	*p_each_Group_samp_FT3_sub_data_lib;
	uint16			*p_uint16_rec_buf;
	int32			temp_uint32;
	uint32			samp_status1;
	uint32			samp_status2;
	uint32			loop_i;
	uint32			BitMap_uint32;
	uint32			bitmap_Invalid;


	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[phy_FT3_Port_ID];
//判断报头	
	p_uint16_rec_buf =(uint16 *)p_rec_FT3_Sub_buff;
	p_uint16_rec_buf++;
	if((*p_uint16_rec_buf) !=0x0564){						//起始符不对
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=10;
		return FALSE;				
	}			
	
	p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_OK_NUMBER]++;			//接收正确帧数+1

	p_each_port_FT3_sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[phy_FT3_Port_ID];
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p++;
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p &=MAX_SAMP_BUFF_NUMBER;

	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p];
	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;
	p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp=Timestamp;	
	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;
	
	p_each_port_FT3_sub_samp_src_lib->rec_report_number++;

//填数据	

//报文解析
	if(((*p_uint16_rec_buf)!=0x04)&&((*p_uint16_rec_buf)!=0x05)&&((*p_uint16_rec_buf)!=0x06)){		//报文类型不正确
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=11;
		return FALSE;		
	}

	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;

	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;

	p_uint16_rec_buf++;
//额定延时
	p_each_port_FT3_sub_samp_src_lib->rec_rated_delay_us=*p_uint16_rec_buf;
	p_uint16_rec_buf++;

	for(loop_i=0;loop_i<6;loop_i++){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].val=(*p_uint16_rec_buf);
		p_uint16_rec_buf++;
	}
//CRC
	p_uint16_rec_buf++;
	for(loop_i=0;loop_i<8;loop_i++){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[6 + loop_i].val=(*p_uint16_rec_buf);
		p_uint16_rec_buf++;
	}
//CRC
	p_uint16_rec_buf++;
	p_each_Group_samp_FT3_sub_data_lib->SV_data[14].val=(*p_uint16_rec_buf);
	p_uint16_rec_buf++;
	samp_status1 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
	samp_status2 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;	

//填写SV的品质
	p_each_port_FT3_sub_samp_src_lib->Road_num = 15;				//15路
	p_each_Group_samp_FT3_sub_data_lib->Invalid_flag =0;
	if((samp_status1 & 0x01)==0x01){					//告警
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag = 0xFFFFFFFF;				//置无效标志
		for(loop_i=0;loop_i<15;loop_i++){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility=IEC61850_SV_QUITITY_INVALID;

		}
	}
	else{
		for(loop_i=0;loop_i<15;loop_i++){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility=0;
		}
	}
	if((samp_status1 & 0x02)==0x02){					//检修
		for(loop_i=0;loop_i<15;loop_i++){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility |=IEC61850_SV_QUITITY_CHECK;
		}
	}
	BitMap_uint32=0x20;
	bitmap_Invalid=0x01;
	for(loop_i=0;loop_i<7;loop_i++){
		if((samp_status1 & BitMap_uint32)== BitMap_uint32){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility |=IEC61850_SV_QUITITY_INVALID;
			p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=bitmap_Invalid;
		}
		BitMap_uint32 = BitMap_uint32 * 2;
		bitmap_Invalid = bitmap_Invalid * 2;
	}

	BitMap_uint32=0x01;
	for(loop_i=0;loop_i<8;loop_i++){
		if((samp_status2 & BitMap_uint32)== BitMap_uint32){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[7 + loop_i].quility |=IEC61850_SV_QUITITY_INVALID;
			p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=bitmap_Invalid;
		}
		BitMap_uint32 = BitMap_uint32 * 2;
		bitmap_Invalid = bitmap_Invalid * 2;
	}

//读CNT值
	temp_uint32=*p_uint16_rec_buf;
	if(p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt!=temp_uint32){
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_rec_lost_number ++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_LOST_NUMBER]++;		//丢帧次数
	}

	p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt=temp_uint32 +1;
	if(p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt>=SAMP_RATED_DOT_1SEC){
		p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt =0;
	}


	return TRUE;
}

//国标单相电压、电流规约
//rec_ctpt_buff--接收数据缓存区指针
//phy_FT3_Port_ID--物理端口
//Timestamp--时间戳
int8 unpack_GD_282_one_phase_U_I_4K_5M_FT3Sub(uint32 phy_FT3_Port_ID,const uint8 *p_rec_FT3_Sub_buff,uint32 Timestamp)
{
	EACH_FT3_COMM_STATE_MONITOR_INF_STRUCT	*p_each_FT3Sub_comm_state_monitor_inf;
	EACH_PORT_FT3_SUB_SAMP_SRC_LIB_STRUCT	*p_each_port_FT3_sub_samp_src_lib;
	EACH_GROUP_SAMP_FT3_SUB_DATA_LIB_STRUCT	*p_each_Group_samp_FT3_sub_data_lib;
	uint16			*p_uint16_rec_buf;
	int32			temp_uint32;
	uint32			samp_status1;
	uint32			loop_i;
	uint32			BitMap_uint32;
	uint32			bitmap_Invalid;


	p_each_FT3Sub_comm_state_monitor_inf=&all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[phy_FT3_Port_ID];
//判断报头	
	p_uint16_rec_buf =(uint16 *)p_rec_FT3_Sub_buff;
	p_uint16_rec_buf++;
	if((*p_uint16_rec_buf) !=0x0564){						//起始符不对
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=10;
		return	FALSE;				
	}			
	
	p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_OK_NUMBER]++;			//接收正确帧数+1

	p_each_port_FT3_sub_samp_src_lib =&all_SV_samp_src_lib.all_FT3_Sub_samp_src_lib.FT3_Sub_sv_lib_data[phy_FT3_Port_ID];
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p++;
	p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p &=MAX_SAMP_BUFF_NUMBER;

	p_each_Group_samp_FT3_sub_data_lib = &p_each_port_FT3_sub_samp_src_lib->each_time_FT3_Sub_sv_lib_data[p_each_port_FT3_sub_samp_src_lib->FT3Sub_wr_p];	
	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;
	p_each_Group_samp_FT3_sub_data_lib->rec_Timestamp=Timestamp;	
	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;	
	p_each_port_FT3_sub_samp_src_lib->rec_report_number++;

//填数据	

//报文解析
	if(((*p_uint16_rec_buf)!=0x01)&&((*p_uint16_rec_buf)!=0x02)&&((*p_uint16_rec_buf)!=0x03)){		//报文类型不正确
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_SOCKET_ERR_NUMBER]++;
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_ERR_LOCATE]=11;
		return	FALSE;		
	}

	p_each_Group_samp_FT3_sub_data_lib->rec_flag=SWITCH_ON;
	
	p_each_FT3Sub_comm_state_monitor_inf->not_rec_time_1s=0;

	p_uint16_rec_buf++;
//额定延时
	p_each_port_FT3_sub_samp_src_lib->rec_rated_delay_us=*p_uint16_rec_buf;
	p_uint16_rec_buf++;

	for(loop_i=0;loop_i<5;loop_i++){
		p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].val=(*p_uint16_rec_buf);
		p_uint16_rec_buf++;
	}
//状态1
	samp_status1 = *p_uint16_rec_buf;
	p_uint16_rec_buf++;
//CRC
	p_uint16_rec_buf++;

	p_each_port_FT3_sub_samp_src_lib->Road_num = 5;				//5路

//填写SV的品质
	p_each_Group_samp_FT3_sub_data_lib->Invalid_flag =0;
	if((samp_status1 & 0x01)==0x01){					//告警
		p_each_Group_samp_FT3_sub_data_lib->Invalid_flag = 0xFFFFFFFF;
		for(loop_i=0;loop_i<15;loop_i++){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility=IEC61850_SV_QUITITY_INVALID;

		}
	}
	else{
		for(loop_i=0;loop_i<15;loop_i++){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility=0;
		}
	}
	if((samp_status1 & 0x02)==0x02){					//检修
		for(loop_i=0;loop_i<15;loop_i++){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility |=IEC61850_SV_QUITITY_CHECK;
		}
	}
	BitMap_uint32=0x20;
	bitmap_Invalid=0x01;
	for(loop_i=0;loop_i<5;loop_i++){
		if((samp_status1 & BitMap_uint32)== samp_status1){
			p_each_Group_samp_FT3_sub_data_lib->SV_data[loop_i].quility |=IEC61850_SV_QUITITY_INVALID;
			p_each_Group_samp_FT3_sub_data_lib->Invalid_flag |=bitmap_Invalid;
		}
		BitMap_uint32 = BitMap_uint32 * 2;
		bitmap_Invalid = bitmap_Invalid * 2;
	}


//读CNT值
	temp_uint32=*p_uint16_rec_buf;
	if(p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt!=temp_uint32){
		p_each_FT3Sub_comm_state_monitor_inf->monitor_FT3_Sub_inf[FT3SUB_CPU_REC_LOST_NUMBER]++;		//丢帧次数
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.FT3_Sub_rec_lost_number ++;
	}

	p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt=temp_uint32 +1;
	if(p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt>=SAMP_RATED_DOT_1SEC){
		p_each_FT3Sub_comm_state_monitor_inf->expect_rec_cnt =0;
	}

	return TRUE;
}
*/

#endif
