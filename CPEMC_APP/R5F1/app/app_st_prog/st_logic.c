#include "../app_common_prog/must_all_include.h"

#ifdef	OP_SLOT_FUNC_RUN

//逻辑插件定义DI1,DO1,OP1,  DI2,DO2,OP2  DI3,DO3,OP3
#ifdef	KAIPU_TEST_MODE
//																				开入s1 开出s7 OPs2 三个间隔一样      
const EACH_LOGIC_SLOT_DEF_STRUCT	Logic_Slot_def[MAX_ST_LOGIC_GROUP_NUMBER]={{  1,      7,    2 } ,  {1,  7,  1 },  {1,  7,  0}};			//均从0开始
#else
//																			  开入s1 开出s5 OPs11  s2  s6  s10   s3  s7  s9
const EACH_LOGIC_SLOT_DEF_STRUCT	Logic_Slot_def[MAX_ST_LOGIC_GROUP_NUMBER]={{1,      5,     2 } ,{2,  6,  1 }, {3,  7,  0}};			//均从0开始
#endif

EACH_GROUP_LOGIC_RESULT_STRUCT	Group_Logic_result[MAX_ST_LOGIC_GROUP_NUMBER];
EACH_GROUP_LOGIC_RESULT_STRUCT	Group_Logic_result_last[MAX_ST_LOGIC_GROUP_NUMBER];

G_LOGICRESULT_STRUCT		g_LogicResult_Total[MAX_ST_LOGIC_RESULT_NUMBER];			// 智能中断逻辑结果总
G_LOGICRESULT_STRUCT		g_LogicResult_Total_last[MAX_ST_LOGIC_RESULT_NUMBER];			// 智能中断逻辑结果总
uint32						LogicFirstRun[MAX_ST_LOGIC_RESULT_NUMBER];

int8 Send_Logic_DIO_control(uint32 slot_ID,uint32 road_ID,uint32 relay_out_state);
int8 ReadHHZT(uint8 *p_Hhzt);
void ST_Gap_Logic_Group_int_1ms(uint32	Logic_Gap_ID);


void init_Logic_param_prog(void)
{
uint8 Hhzt[MAX_ST_LOGIC_GROUP_NUMBER];
EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_Result;
uint32	loop_i;

    memset((char *)&Group_Logic_result, 0, sizeof(Group_Logic_result));
	memset((int8 *)&Group_Logic_result_last,0,sizeof(Group_Logic_result_last));

    memset((char *)&g_LogicResult_Total, 0, sizeof(g_LogicResult_Total));
	memset((char *)&g_LogicResult_Total_last, 0, sizeof(g_LogicResult_Total_last));
	for(loop_i=0;loop_i<MAX_ST_LOGIC_RESULT_NUMBER;loop_i++){
		LogicFirstRun[loop_i]=SWITCH_ON;
	}

	ReadHHZT(&Hhzt[0]);
	for(loop_i=0;loop_i<MAX_ST_LOGIC_GROUP_NUMBER;loop_i++){

		p_each_Group_Logic_Result = &Group_Logic_result[loop_i];
		p_each_Group_Logic_Result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state =Hhzt[loop_i];								//从EEPROM中读合后位置
		p_each_Group_Logic_Result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state =Hhzt[loop_i];
		p_each_Group_Logic_Result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_HHZT].LogicState =Hhzt[loop_i];			//初始化逻辑的合后状态
	}
}



//工具发送复位报文，在装置检修状态时，重新生成合后位，用于更换CPU插件时，重置"合后状态"
void set_HHZT_LAST_for_replace_cpu(void)
{
uint16 HJ_total,HHZT_SET_Flag;
uint16 TJ_total;
static uint8 FIRSTRUN =	 SWITCH_ON;						//合后=1
uint32	OP_slot_ID;
uint32	DI_slot_ID;
EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result;
uint32	loop_i;

	HHZT_SET_Flag = 0;
	HJ_total=0;
	TJ_total=0;

	if(FIRSTRUN != SWITCH_ON){						//装置上电后只允许修改一次
		return;
	}

	for(loop_i=0;loop_i<MAX_ST_LOGIC_GROUP_NUMBER;loop_i++){
		p_each_Group_Logic_result =&Group_Logic_result[loop_i];
		OP_slot_ID =Logic_Slot_def[loop_i].OP_slot_ID;
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){			//该操作插件没有投运
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state= SWITCH_OFF;						//合后=0
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state= SWITCH_OFF;
			continue;
		}

		DI_slot_ID =Logic_Slot_def[loop_i].DI_slot_ID;
//判断断路器是否在合位
		HJ_total = ST_DIO_RT_data_lib.Di_Slot_Data_state[DI_slot_ID][DI_LOGIC_HABC_YAOXIN].val;
		TJ_total = ST_DIO_RT_data_lib.Di_Slot_Data_state[DI_slot_ID][DI_LOGIC_TABC_YAOXIN].val;

		if((HJ_total==SWITCH_ON) && (TJ_total!=SWITCH_ON)){			//合位=1 跳位=0
			HHZT_SET_Flag = SWITCH_ON;
		}
		else{
			HHZT_SET_Flag = SWITCH_OFF;
		}

		if((HHZT_SET_Flag == SWITCH_ON) && (FIRSTRUN == SWITCH_ON)){
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state= SWITCH_ON;						//合后=1
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state= SWITCH_ON;						//合后=1
		}
		else{
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state= SWITCH_OFF;						//合后=0
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state= SWITCH_OFF;						//合后=0
		}

	}
	FIRSTRUN = 0;
}



//合后状态写EEPROM
int8 Write_Hhzt_2_Eeprom( uint8 *p_hhzt_temp)
{
HHZT_EEPROM_SAVE_STRUCT	Hhzt_eeprom_save_src;
HHZT_EEPROM_SAVE_STRUCT	Hhzt_eeprom_save_dest;
EACH_HHZT_STATE_STRUCT	*p_each_Hhzt_state;
uint32	loop_i;
uint8	*p_src_uint8;
uint8	*p_dest_uint8;


	Hhzt_eeprom_save_src.Hhzt_flag =0x1234;
	for(loop_i=0;loop_i<MAX_ST_LOGIC_GROUP_NUMBER;loop_i++){
		p_each_Hhzt_state = &Hhzt_eeprom_save_src.Hhzt_state[loop_i];
		p_each_Hhzt_state->Hhzt=p_hhzt_temp[loop_i];
		p_each_Hhzt_state->Hhzt_Reverse = ((~p_each_Hhzt_state->Hhzt) & 0xff);
	}

	Hhzt_eeprom_save_src.Hhzt_crc =sys_CalcArrayCrc_16_loop((uint8 *)&Hhzt_eeprom_save_src,(sizeof(Hhzt_eeprom_save_src)-2),0);

	if(MultiCoreEeprom_AT24C_write(HHZT_EEPROM_OFFSET_1,(uint8 *)&Hhzt_eeprom_save_src,sizeof(Hhzt_eeprom_save_src))<0){
		return FALSE;
	}
	if(MultiCoreEeprom_AT24C_read(HHZT_EEPROM_OFFSET_1,(uint8 *)&Hhzt_eeprom_save_dest,sizeof(Hhzt_eeprom_save_dest))<0){
		return FALSE;
	}
	p_src_uint8 =(uint8 *)&Hhzt_eeprom_save_src;
	p_dest_uint8 =(uint8 *)&Hhzt_eeprom_save_dest;
	for(loop_i=0;loop_i<sizeof(Hhzt_eeprom_save_src);loop_i++){
		if((*p_src_uint8)!=(*p_dest_uint8)){
			return FALSE;
		}
		p_src_uint8 ++;
		p_dest_uint8 ++;
	}

	if(MultiCoreEeprom_AT24C_write(HHZT_EEPROM_OFFSET_2,(uint8 *)&Hhzt_eeprom_save_src,sizeof(Hhzt_eeprom_save_src))<0){
		return FALSE;
	}
	if(MultiCoreEeprom_AT24C_read(HHZT_EEPROM_OFFSET_2,(uint8 *)&Hhzt_eeprom_save_dest,sizeof(Hhzt_eeprom_save_dest))<0){
		return FALSE;
	}
	p_src_uint8 =(uint8 *)&Hhzt_eeprom_save_src;
	p_dest_uint8 =(uint8 *)&Hhzt_eeprom_save_dest;
	for(loop_i=0;loop_i<sizeof(Hhzt_eeprom_save_src);loop_i++){
		if((*p_src_uint8)!=(*p_dest_uint8)){
			return FALSE;
		}
		p_src_uint8 ++;
		p_dest_uint8 ++;
	}
	return	TRUE;
}

int8 read_HHZT_eeprom(uint32 eeprom_offset,uint8 *p_result_uint8)
{
HHZT_EEPROM_SAVE_STRUCT	Hhzt_eeprom_save;
EACH_HHZT_STATE_STRUCT	*p_each_Hhzt_state;
uint16	cal_crc_uint16;
uint32	loop_group;


	for(loop_group=0;loop_group<MAX_ST_LOGIC_GROUP_NUMBER;loop_group++){
		p_result_uint8[loop_group] = SWITCH_OFF;
	}
	if(MultiCoreEeprom_AT24C_read(eeprom_offset,(uint8 *)&Hhzt_eeprom_save,sizeof(Hhzt_eeprom_save))<0){
		return -1;
	}
	if(Hhzt_eeprom_save.Hhzt_flag!=0x1234){
		return -2;
	}
	for(loop_group=0;loop_group<MAX_ST_LOGIC_GROUP_NUMBER;loop_group++){
		p_each_Hhzt_state =&Hhzt_eeprom_save.Hhzt_state[loop_group];
		if(p_each_Hhzt_state->Hhzt!=((~p_each_Hhzt_state->Hhzt_Reverse) & 0xff)){
			return -3;
		}
		if((p_each_Hhzt_state->Hhzt!=SWITCH_ON) && (p_each_Hhzt_state->Hhzt !=SWITCH_OFF)){
			return -4;
		}
	}
	cal_crc_uint16=sys_CalcArrayCrc_16_loop((const uint8 *)&Hhzt_eeprom_save,(sizeof(Hhzt_eeprom_save)-2),0);

	if(cal_crc_uint16!=Hhzt_eeprom_save.Hhzt_crc){
		return -5;
	}
	for(loop_group=0;loop_group<MAX_ST_LOGIC_GROUP_NUMBER;loop_group++){
		p_result_uint8[loop_group]=Hhzt_eeprom_save.Hhzt_state[loop_group].Hhzt;
	}

	return TRUE;			//返回合后位置
}

//从EEPROM读合后状态
//0x1234，合后位置，合后位置反码，16位CRC校验
int8 ReadHHZT(uint8 *p_Hhzt)
{
int8	ret_val;
uint32	loop_i;

	ret_val = read_HHZT_eeprom(HHZT_EEPROM_OFFSET_1,p_Hhzt);
	if(ret_val<0){
		ret_val =read_HHZT_eeprom(HHZT_EEPROM_OFFSET_2,p_Hhzt);
		if(ret_val<0){
			for(loop_i=0;loop_i<MAX_ST_LOGIC_GROUP_NUMBER;loop_i++){
				p_Hhzt[loop_i]=SWITCH_OFF;
			}
			tools_monitor_run_inf.base.Equ_alarm_state_flag |= (1<<EQU_ALARM_EEPROM_ERR);
			return FALSE;
		}
	}
	return TRUE;
}



//监视合后状态是否发生变化，如变化则写EEPROM
void Check_Hhzt_change_1s(void)
{
uint8	Hhzt[MAX_ST_LOGIC_GROUP_NUMBER];
EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result;
uint32	fire_eeprom_flag;
uint32	loop_Group;
uint32	OP_slot_ID;



	fire_eeprom_flag=0;
//比较是否合后位置有变化
	for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++){
		OP_slot_ID=Logic_Slot_def[loop_Group].OP_slot_ID;
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){			//该操作插件没有投运
			continue;
		}
		p_each_Group_Logic_result = &Group_Logic_result[loop_Group];
		if(p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state != p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_HHZT].LogicState)			//判断合后状态是否发生变化
		{
			fire_eeprom_flag = SWITCH_ON;
			break;
		}
	}

	if(fire_eeprom_flag!=SWITCH_ON){			//合后位置有变化
		return;
	}

	for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++){
		OP_slot_ID=Logic_Slot_def[loop_Group].OP_slot_ID;
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){			//该操作插件没有投运
			Hhzt[loop_Group]=SWITCH_OFF;
			continue;
		}
		p_each_Group_Logic_result = &Group_Logic_result[loop_Group];
		Hhzt[loop_Group]=p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state;
		if((Hhzt[loop_Group]!=SWITCH_ON) &&(Hhzt[loop_Group]!=SWITCH_OFF)){
			Hhzt[loop_Group]=SWITCH_OFF;
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state=SWITCH_OFF;
		}
	}

	if(Write_Hhzt_2_Eeprom(&Hhzt[0])==TRUE){				//写正确
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_OK_number++;		 // 写FLASH次数+1
		tools_monitor_run_inf.base.Equ_alarm_state_flag &=~(1<<EQU_ALARM_EEPROM_ERR);
		tools_monitor_run_inf.base.Equ_alarm_state_flag_number[EQU_ALARM_EEPROM_ERR]=0;
		for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++){			//刷新合后状态
			p_each_Group_Logic_result = &Group_Logic_result[loop_Group];
			p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_HHZT].LogicState=Hhzt[loop_Group];
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state=Hhzt[loop_Group];
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state=Hhzt[loop_Group];
		}
	}
	else{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.write_flash_eeprom_Err_number++;		 // 写EEPORM出错次数+1
		tools_monitor_run_inf.base.Equ_alarm_state_flag_number[EQU_ALARM_EEPROM_ERR]++;
		if(tools_monitor_run_inf.base.Equ_alarm_state_flag_number[EQU_ALARM_EEPROM_ERR]>5){		//写EEPROM已大于5次出错
			tools_monitor_run_inf.base.Equ_alarm_state_flag |=(1<<EQU_ALARM_EEPROM_ERR);
			tools_monitor_run_inf.base.Equ_alarm_state_flag_number[EQU_ALARM_EEPROM_ERR]=0;
			for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++){			//刷新合后状态
				p_each_Group_Logic_result = &Group_Logic_result[loop_Group];
				p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_HHZT].LogicState=Hhzt[loop_Group];
				p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state=Hhzt[loop_Group];
				p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state=Hhzt[loop_Group];
			}
		}
	}

}


//p_Logic_Ack_state--逻辑状态指针
//Ack_Delay_Time_ms--确认时间
void Run_Logic_TimeRelay(LOGIC_ACK_STATE_STRUCT *p_Logic_Ack_state,  uint32	Ack_Setting_Delay_Time_ms)
{
	if(p_Logic_Ack_state->Ack_state!=SWITCH_ON)			//当前确认状态=0
	{
		if( p_Logic_Ack_state->RT_state==SWITCH_ON)		//实时状态为1
		{
			p_Logic_Ack_state->Ack_Delay_Timer++;
			if( p_Logic_Ack_state->Ack_Delay_Timer >= Ack_Setting_Delay_Time_ms )
			{
				p_Logic_Ack_state->Ack_state=SWITCH_ON;
				p_Logic_Ack_state->Ack_Delay_Timer=0;
			}
		}
		else
		{
			p_Logic_Ack_state->Ack_Delay_Timer=0;
		}
	}
	else													//当前确认状态=1
	{
		if( p_Logic_Ack_state->RT_state!=SWITCH_ON )		//实时状态为0
		{
			p_Logic_Ack_state->Ack_Delay_Timer++;
			if( p_Logic_Ack_state->Ack_Delay_Timer >= Ack_Setting_Delay_Time_ms )
			{
				p_Logic_Ack_state->Ack_state=0;
				p_Logic_Ack_state->Ack_Delay_Timer=0;
			}
		}
		else
		{
			p_Logic_Ack_state->Ack_Delay_Timer =0;
		}
	}
}


//判断事故总（位置不对应）程序
//判断手合、手跳、事故总，合后位置
void ST_WZBDY_Logic_prog(uint32	Logic_Gap_ID)
{
EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result;
uint32 btemp1, btemp2, btemp3;
uint32	DI_slot_ID;
uint32	DO_slot_ID;
uint32	OP_slot_ID;


	DI_slot_ID = Logic_Slot_def[Logic_Gap_ID].DI_slot_ID;			//DO插件序号
	DO_slot_ID = Logic_Slot_def[Logic_Gap_ID].DO_slot_ID;			//DO插件序号
	OP_slot_ID = Logic_Slot_def[Logic_Gap_ID].OP_slot_ID;			//操作插件序号

	p_each_Group_Logic_result=&Group_Logic_result[Logic_Gap_ID];

//ST_LOGIC_RESULT_SINGLE_SH   0 手合逻辑
	btemp1 = ST_DIO_RT_data_lib.Di_Slot_Data_state[DI_slot_ID][DI_LOGIC_SH_YAOXIN].val;		//另一套智能终端手合开入
	if((ST_DIO_RT_data_lib.doStateCSD[ETH_OR_SEQ][DO_slot_ID][0] & (1<<DO_LOGIC_REMOTE_CLOSE_OUT))!=0){
		btemp2 = SWITCH_ON; //测控遥控合闸
	}
	else{
		btemp2 = SWITCH_OFF;
	}
	btemp3 = ST_DIO_RT_data_lib.OP_Slot_Data_state[OP_slot_ID][OP_LOGIC_CZX_SH_DI].val;		//操作箱手合入口开入
	if((btemp1==SWITCH_ON)||(btemp2==SWITCH_ON)||(btemp3==SWITCH_ON)){
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].RT_state = SWITCH_ON;
	}
	else{
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].RT_state	= SWITCH_OFF;
	}
//不能延时确认
	p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].Ack_state=p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].RT_state;
	if(p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_SH].LogicState != p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].Ack_state){
		if(p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].Ack_state==SWITCH_ON){						//手合继电器闭合，给另一套智能终端
			Send_Logic_DIO_control(DO_slot_ID,DO_LOGIC_HAND_CLOSE_OUT,SWITCH_ON);
		}
		else{
			Send_Logic_DIO_control(DO_slot_ID,DO_LOGIC_HAND_CLOSE_OUT,SWITCH_OFF);				// 收手合继电器
		}
	}
	p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_SH].LogicState = p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_SH].Ack_state;

	if(p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_SH].LogicState == SWITCH_ON)			//手合逻辑 为1 置合后状态=1
	{
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state = SWITCH_ON;
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state=p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state;
	}

//ST_LOGIC_RESULT_SINGLE_ST  1  手跳逻辑
	btemp1 = ST_DIO_RT_data_lib.Di_Slot_Data_state[DI_slot_ID][DI_LOGIC_ST_YAOXIN].val;		//手跳开入
	//取遥跳开出点
	if((ST_DIO_RT_data_lib.doStateCSD[ETH_OR_SEQ][DO_slot_ID][0] & (1<<DO_LOGIC_REMOTE_OPEN_OUT))!=0){
		btemp2 = SWITCH_ON; //测控遥控跳闸
	}
	else{
		btemp2 = SWITCH_OFF;
	}
	btemp3 = ST_DIO_RT_data_lib.OP_Slot_Data_state[OP_slot_ID][OP_LOGIC_CZX_ST_DI].val;		//操作箱手合入口开入
	if((btemp1==SWITCH_ON)||(btemp2==SWITCH_ON)||(btemp3==SWITCH_ON)){
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].RT_state = SWITCH_ON;
	}
	else{
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].RT_state	= SWITCH_OFF;
	}
//给另一套信号不能延时确认
	p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].Ack_state = p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].RT_state;
	if(p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_ST].LogicState != p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].Ack_state){
		if(p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].Ack_state==SWITCH_ON){			//手跳继电器闭合，给另一套智能终端
			Send_Logic_DIO_control(DO_slot_ID,DO_LOGIC_HAND_OPEN_OUT,SWITCH_ON);
		}
		else{
			Send_Logic_DIO_control(DO_slot_ID,DO_LOGIC_HAND_OPEN_OUT,SWITCH_OFF);			// 收手跳继电器
		}
	}
	p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_ST].LogicState = p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_ST].Ack_state;
	if(p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_ST].LogicState == SWITCH_ON)			//手跳逻辑 为1 置合后状态=0
	{
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state = SWITCH_OFF;
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].Ack_state=p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_HHZT].RT_state;
	}

//	ST_LOGIC_RESULT_SINGLE_WZBDY    事故总
// 位置不对应 ,根据合后状态和跳位 判事故总
	if(ST_DIO_RT_data_lib.Di_Slot_Data_state[DI_slot_ID][DI_LOGIC_TABC_YAOXIN].val==SWITCH_ON){			//断路器位置TWJ =1
		btemp1 = SWITCH_ON;
	}
	else{
		btemp1 = SWITCH_OFF;
	}
	if((p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_HHZT].LogicState==SWITCH_ON)&&(btemp1==SWITCH_ON)){
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_WZBDY].RT_state = SWITCH_ON;
	}
	else{
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_WZBDY].RT_state  = SWITCH_OFF;
	}

	Run_Logic_TimeRelay(&p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_WZBDY],LOGIC_ACK_SHORT_TIME_MS);
	p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_WZBDY].LogicState = p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_WZBDY].Ack_state;

}

//各间隔智能终端逻辑判断
//输入：逻辑间隔序号
void ST_Gap_Logic_main_INT_1ms(void)
{
uint32	loop_Group;
uint32	loop_road;
uint32	OP_slot_ID;
EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result;
uint32	alm_flag;
uint32	op_run_flag;

	op_run_flag =0;
	for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++){
		OP_slot_ID=Logic_Slot_def[loop_Group].OP_slot_ID;
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){			//该操作插件没有投运
			continue;
		}
		op_run_flag =SWITCH_ON;
		ST_Gap_Logic_Group_int_1ms(loop_Group);

	}
	if(op_run_flag==0)			//OP插件没有投运
	{
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_number++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_location=10;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_Gap_ID=0;
		return;
	}
//逻辑合成

	for(loop_road=0;loop_road<MAX_ST_LOGIC_RESULT_NUMBER;loop_road++){
	    alm_flag=0;
		for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++)
		{
		    OP_slot_ID=Logic_Slot_def[loop_Group].OP_slot_ID;
		    if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){         //该操作插件没有投运
		        continue;
		    }
		    p_each_Group_Logic_result =&Group_Logic_result[loop_Group];
			if(p_each_Group_Logic_result->g_LogicResult[loop_road].LogicState==SWITCH_ON){
				alm_flag = SWITCH_ON;
				break;
			}
		}
		if(alm_flag==SWITCH_ON){
			g_LogicResult_Total[loop_road].LogicState=SWITCH_ON;
		}
		else{
			g_LogicResult_Total[loop_road].LogicState=SWITCH_OFF;
		}
	}

//置告警标志
//控制回路断线
	if(g_LogicResult_Total[ST_LOGIC_RESULT_SINGLE_KZHLDX].LogicState==SWITCH_ON){
		tools_monitor_run_inf.base.st_alarm_state_flag |= (1<<ST_RUN_ALARM_CONTROL_CIRCUIT_BREAK_ALM);
	}
	else{
		tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1<<ST_RUN_ALARM_CONTROL_CIRCUIT_BREAK_ALM);
	}
//操作电源丢失
	if(g_LogicResult_Total[ST_LOGIC_RESULT_SINGLE_CZDY_LOST].LogicState==SWITCH_ON){
		tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_CZDY_POWER_LOST_ALM);
	}
	else{
		tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_CZDY_POWER_LOST_ALM);
	}
//事故总
	if(g_LogicResult_Total[ST_LOGIC_RESULT_SINGLE_WZBDY].LogicState==SWITCH_ON){
		tools_monitor_run_inf.base.st_alarm_state_flag |= (1 << ST_RUN_ALARM_WZBDY_ALM);
	}
	else{
		tools_monitor_run_inf.base.st_alarm_state_flag &= ~(1 << ST_RUN_ALARM_WZBDY_ALM);
	}
}

void ST_Gap_Logic_Group_int_1ms(uint32	Logic_Gap_ID)
{
EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result;
uint32 btemp1;
uint32	DI_slot_ID;
uint32	DO_slot_ID;
uint32	OP_slot_ID;


	if((task_time.start_time<ALARM_DELAY_MID_30)&&(tools_monitor_run_inf.rec_Can_all_DIO_slot!=SWITCH_ON)){			//上电延时30秒或DIO插件均收齐
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_number++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_location=0;	
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_Gap_ID=Logic_Gap_ID+1;
		return;
	}

	p_each_Group_Logic_result =&Group_Logic_result[Logic_Gap_ID];

	DI_slot_ID = Logic_Slot_def[Logic_Gap_ID].DI_slot_ID;			//DI插件序号
	DO_slot_ID = Logic_Slot_def[Logic_Gap_ID].DO_slot_ID;			//DO插件序号
	OP_slot_ID = Logic_Slot_def[Logic_Gap_ID].OP_slot_ID;			//操作插件序号

	if(Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[DI_slot_ID].cfg_flag != SWITCH_ON){			//该DI插件没有投运
		tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_LOGIC_FUNC_ALM]++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_number++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_location=1;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_Gap_ID=Logic_Gap_ID+1;
		return;
	}
	if(Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[DO_slot_ID].cfg_flag != SWITCH_ON){			//该DO插件没有投运
		tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_LOGIC_FUNC_ALM]++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_number++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_location=2;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_Gap_ID=Logic_Gap_ID+1;
		return;
	}
	if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){			//该OP操作插件没有投运											//该OP插件没有投运
		tools_monitor_run_inf.base.st_alarm_state_flag_number[ST_RUN_ALARM_LOGIC_FUNC_ALM]++;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_location=3;
		tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.ST_logic_run_err_Gap_ID=Logic_Gap_ID+1;
		return;
	}

	ST_WZBDY_Logic_prog(Logic_Gap_ID);					//判断手合、手跳、事故总，合后位置

	if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].OP_slot_quit_flag!=SWITCH_ON)			//该OP插件没有退出，需要判断逻辑
		{
	//ST_LOGIC_RESULT_SINGLE_KZHLDX  2 控制回路断线,跳位、合位
		btemp1 = SWITCH_OFF;
		if(ST_DIO_RT_data_lib.OP_Slot_Data_state[OP_slot_ID][OP_LOGIC_CZX_JS_HWJ_DI].val==SWITCH_OFF)		//如HWJ=0
		{
			if(ST_DIO_RT_data_lib.OP_Slot_Data_state[OP_slot_ID][OP_LOGIC_CZX_JS_TWJ_DI].val==SWITCH_OFF)		//TWJ=0
			{
				btemp1 =SWITCH_ON;				//控制回路断线
			}
		}

	//单线圈
		p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_KZHLDX].RT_state = btemp1 ;					//控制回路断线实时状态

		Run_Logic_TimeRelay(&p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_KZHLDX],LOGIC_ACK_LONG_TIME_MS);
		p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_KZHLDX].LogicState = p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_KZHLDX].Ack_state;


	//ST_LOGIC_RESULT_SINGLE_CZDY_LOST 操作电源丢失
		if(ST_DIO_RT_data_lib.OP_Slot_Data_state[OP_slot_ID][OP_LOGIC_CZX_CZDY_POWER_LOST_DI].val==SWITCH_ON){
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_CZDY_LOST].RT_state = SWITCH_OFF;
		}
		else{
			p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_CZDY_LOST].RT_state = SWITCH_ON;
		}
		Run_Logic_TimeRelay(&p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_CZDY_LOST],2 * LOGIC_ACK_LONG_TIME_MS);

		p_each_Group_Logic_result->g_LogicResult[ST_LOGIC_RESULT_SINGLE_CZDY_LOST].LogicState	= p_each_Group_Logic_result->Logic_Ack_state[ST_LOGIC_RESULT_SINGLE_CZDY_LOST].Ack_state;
	}
}

//逻辑点发送DIO逻辑控制
//Relay_ID--继电器序号,relay_out_state--继电器输出状态
int8 Send_Logic_DIO_control(uint32 slot_ID,uint32 road_ID,uint32 relay_out_state)
{
    EACH_DIO_CONTROL_CAN_SOCKET_STRUCT  each_Dio_control_can_socket;
	DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *p_DO_can_control_queue_report_buff;
	uint8	out_group_ID;
	uint32	out_road_ID;

	each_Dio_control_can_socket.socket_len            = 6;
    p_DO_can_control_queue_report_buff                = (DO_CAN_CONTROL_QUEUE_REPORT_STRUCT *)&each_Dio_control_can_socket.socket_buff[0];
    p_DO_can_control_queue_report_buff->DO_report_len = 4;
    if (relay_out_state == SWITCH_ON)
    {
        p_DO_can_control_queue_report_buff->Report_type = CAN_CODE_INT_DO_REC_OUT_CLOSE;
    }
    else if (relay_out_state == SWITCH_OFF)
    {
        p_DO_can_control_queue_report_buff->Report_type = CAN_CODE_INT_DO_REC_OUT_OPEN;
    }
    else
    {
        return FALSE;
    }

	if(road_ID<8){
		out_group_ID =0;
		out_road_ID = road_ID;
	}
	else{
		out_group_ID =1;
		out_road_ID = road_ID-8;
	}

    operate_relay.operate_delay_5s                  = 0;
    operate_relay.operate_qd_delay_5s               = 0;
    operate_relay.Tools_operate_flag                = SWITCH_ON;
    operate_relay.Tools_operate_qd_flag             = SWITCH_ON;
    p_DO_can_control_queue_report_buff->DO_slot_ID  = slot_ID;		//DO的槽位号
    p_DO_can_control_queue_report_buff->DO_Group_ID = out_group_ID;						// 组号
    p_DO_can_control_queue_report_buff->DO_state    = (1<<out_road_ID);					// 组内编码
    p_DO_can_control_queue_report_buff->sum =
        sys_CalcCheckSum_8(&each_Dio_control_can_socket.socket_buff[0], p_DO_can_control_queue_report_buff->DO_report_len + 1);
    push_Logic_send_DIO_control_can_socket_queue(&each_Dio_control_can_socket);
    push_Logic_send_DIO_control_can_socket_queue_qd(&each_Dio_control_can_socket);
	return TRUE;
}

// ########################################################################
//处理逻辑结果时间处理
// ####################################################################
#ifdef GOOSEPUB_FUNC_RUN
//操作插件、逻辑结果填写GoosePub报文
int8 LogicResult_Send_GoosePub_main_1ms_int(void)
{
	EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result;
	EACH_GROUP_LOGIC_RESULT_STRUCT	*p_each_Group_Logic_result_last;
	uint32	loop_Group;
	uint32 loop_logic;
	static uint32 GoosePub_LogicFirstRun=SWITCH_ON;
	uint32	OP_slot_ID;
	GOOSEPUB_DATA_CFG_STRUCT *pGsPubData;
    uint32                    TempMapNum;
	uint32					  Logic_state;

/*
	if (task_time.PowerOnWaitTime_int_1ms < MAX_WAIT_DISTATE_TIME)
    {
        return FALSE;
    }
*/

	for(loop_Group=0;loop_Group<MAX_ST_LOGIC_GROUP_NUMBER;loop_Group++)
	{
		OP_slot_ID =Logic_Slot_def[loop_Group].OP_slot_ID;
		if(Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[OP_slot_ID].cfg_flag != SWITCH_ON){			//该操作插件没有投运
			continue;
		}
		p_each_Group_Logic_result=&Group_Logic_result[loop_Group];
		p_each_Group_Logic_result_last=&Group_Logic_result_last[loop_Group];

		for(loop_logic=0;loop_logic<MAX_ST_LOGIC_RESULT_NUMBER;loop_logic++)						//10个逻辑
		{
			if((p_each_Group_Logic_result->g_LogicResult[loop_logic].LogicState != p_each_Group_Logic_result_last->g_LogicResult[loop_logic].LogicState)||(GoosePub_LogicFirstRun==SWITCH_ON))    //与上一次逻辑状态不等，或第1次进入
			{
				Logic_state =p_each_Group_Logic_result->g_LogicResult[loop_logic].LogicState;
				pGsPubData = &GoosePub_ST_Logic_Slot_Cfg[loop_Group][loop_logic];
				TempMapNum = pGsPubData->GsPubMapNum;
				if (TempMapNum == 0)
				{
                    p_each_Group_Logic_result_last->g_LogicResult[loop_logic].LogicState = p_each_Group_Logic_result->g_LogicResult[loop_logic].LogicState;
					continue;
				}
				if (TempMapNum > MAX_GS_PUB_MAP_NUM)
				{
					input_GoosePub_Common_err_prog(141);
					p_each_Group_Logic_result_last->g_LogicResult[loop_logic].LogicState = p_each_Group_Logic_result->g_LogicResult[loop_logic].LogicState;
					continue;
				}
				GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, Logic_state, GoosePub_LogicFirstRun);

				p_each_Group_Logic_result_last->g_LogicResult[loop_logic].LogicState=p_each_Group_Logic_result->g_LogicResult[loop_logic].LogicState;
			}
		}
	}

	for(loop_logic=0;loop_logic<MAX_ST_LOGIC_RESULT_NUMBER;loop_logic++)						//10个逻辑
	{
		if((g_LogicResult_Total[loop_logic].LogicState != g_LogicResult_Total_last[loop_logic].LogicState)||(GoosePub_LogicFirstRun==SWITCH_ON))    //与上一次逻辑状态不等，或第1次进入
		{
			Logic_state= g_LogicResult_Total[loop_logic].LogicState;
			pGsPubData = &GoosePub_ST_Logic_Total_Slot_Cfg[loop_logic];
			TempMapNum = pGsPubData->GsPubMapNum;
			if (TempMapNum == 0)
			{
			    g_LogicResult_Total_last[loop_logic].LogicState = g_LogicResult_Total[loop_logic].LogicState;
				continue;
			}
			if (TempMapNum > MAX_GS_PUB_MAP_NUM)
			{
				input_GoosePub_Common_err_prog(142);
				g_LogicResult_Total_last[loop_logic].LogicState = g_LogicResult_Total[loop_logic].LogicState;

                continue;
			}
			GoosePub_Logic_Bit_E_Data_Type_Common_From_prog(pGsPubData, Logic_state, GoosePub_LogicFirstRun);
			g_LogicResult_Total_last[loop_logic].LogicState =g_LogicResult_Total[loop_logic].LogicState;
		}
	}

	GoosePub_LogicFirstRun=0;
	return TRUE;

}
#endif

#endif