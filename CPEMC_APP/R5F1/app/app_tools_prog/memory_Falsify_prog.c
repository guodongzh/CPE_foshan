#include "../app_common_prog/must_all_include.h"

#ifdef	KAIPU_TEST_MODE
#ifdef  GETH_SV_PUB_FUNC_RUN
extern const int8 MU_AC_LIB_XUHAO_NAME_DEF[MAX_MU_AC_LIB_NAME_NUMBER][MU_LIB_XUHAO_NAME_NUMBER];
#endif
FALSIFY_RAM_ADDR_DEF_STRUCT		falsify_ram_addr_def;	
FALSIFY_RAM_CONTENT_INF_STRUCT	falsify_ram_content_inf;					//非保护区域
FALSIFY_RAM_CONTENT_INF_STRUCT	falsify_protect_ram_content_inf;			//保护区域
FALSIFY_RESTART_STACK_STRUCT	falsify_restart_stack;

void input_falsify_restart_report_5s(void);

void falsify_ram_task_1s(void)
{
static uint32	falsify_task_5s=0;

	falsify_ram_content_inf.ram_content_lifetime_1s++;
	if(falsify_ram_content_inf.ram_content_lifetime_1s>=1000){
		falsify_ram_content_inf.ram_content_lifetime_1s=1000;
	}
	if((falsify_ram_content_inf.ram_content_lifetime_1s>MAX_FALSIFY_RAM_LIFETIME)&&(falsify_ram_content_inf.addr_cleared_flag==0)){
		memset(&falsify_ram_content_inf.ram_falsify_addr[0],0,sizeof(falsify_ram_content_inf.ram_falsify_addr));
		falsify_ram_content_inf.addr_cleared_flag = SWITCH_ON;
		falsify_ram_content_inf.wr_point=0;
		falsify_ram_content_inf.ram_content_lifetime_1s=0;
	}
	falsify_task_5s ++;
	if(falsify_task_5s>=5)
	{
		falsify_task_5s = 0;
		input_falsify_restart_report_5s();
	}
}

//初始化各地址区域
void	init_falsify_ram_addr_prog(void)
{
	memset(&falsify_protect_ram_content_inf,0,sizeof(falsify_protect_ram_content_inf));
	memset(&falsify_ram_content_inf,0,sizeof(falsify_ram_content_inf));
	memset(&falsify_restart_stack,0,sizeof(falsify_restart_stack));
	falsify_ram_content_inf.ram_content_lifetime_1s =1000;


//代码段
	falsify_ram_addr_def.prog_ram_addr.start_addr=(uint32_t)&__TEXT_START;
	falsify_ram_addr_def.prog_ram_addr.end_addr =((uint32_t)&__TEXT_END)-4;
//常数	const的数据区域
	falsify_ram_addr_def.const_data_ram_addr.start_addr=(uint32_t)&__RODATA_START;
	falsify_ram_addr_def.const_data_ram_addr.end_addr =((uint32_t)&__RODATA_END)-4;
//配置段
//装置
	falsify_ram_addr_def.Equ_G1_cfg_inf_ram_addr.start_addr=(uint32_t)&Equ_G1_cfg_inf;
	falsify_ram_addr_def.Equ_G1_cfg_inf_ram_addr.end_addr =(((uint32_t)&Equ_G1_cfg_inf)+sizeof(Equ_G1_cfg_inf))-4;
#ifdef	GOOSESUB_FUNC_RUN
//GooseSub配置
	falsify_ram_addr_def.pii_gooseSub_ram_addr.start_addr=((uint32_t)&pii_gooseSub);
	falsify_ram_addr_def.pii_gooseSub_ram_addr.end_addr =(((uint32_t)&pii_gooseSub)+sizeof(pii_gooseSub))-4;
#endif

#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN))
//SV配置
	falsify_ram_addr_def.all_Src_SV_cfg_ram_addr.start_addr=((uint32_t)&all_Src_SV_cfg);
	falsify_ram_addr_def.all_Src_SV_cfg_ram_addr.end_addr =(((uint32_t)&all_Src_SV_cfg)+sizeof(all_Src_SV_cfg))-4;

//AD原始数据区
	falsify_ram_addr_def.all_SV_samp_src_lib_ram_addr.start_addr=(uint32_t)&all_SV_samp_src_lib;
	falsify_ram_addr_def.all_SV_samp_src_lib_ram_addr.end_addr =(((uint32_t)&all_SV_samp_src_lib)+sizeof(all_SV_samp_src_lib))-4;

#endif
//定值段
	falsify_ram_addr_def.Equ_all_Setting_ram_addr.start_addr=(uint32_t)&Equ_all_Setting;
	falsify_ram_addr_def.Equ_all_Setting_ram_addr.end_addr =(((uint32_t)&Equ_all_Setting)+sizeof(Equ_all_Setting))-4;


//没有用的RAM区域
	falsify_ram_addr_def.no_use_ram1_addr.start_addr=(uint32_t)&sdam0_FileRd_Buf[0];
	falsify_ram_addr_def.no_use_ram1_addr.end_addr=(((uint32_t)&sdam0_FileRd_Buf[0])+sizeof(sdam0_FileRd_Buf))-4;

	falsify_ram_addr_def.no_use_ram2_addr.start_addr=(uint32_t)&sdam0_FileWr_Buf[0];
	falsify_ram_addr_def.no_use_ram2_addr.end_addr=(((uint32_t)&sdam0_FileWr_Buf[0])+sizeof(sdam0_FileWr_Buf))-4;

//实时数据区
	falsify_ram_addr_def.RT_data_ram_addr.start_addr=(uint32_t)&__BSS_START;
	falsify_ram_addr_def.RT_data_ram_addr.end_addr=((uint32_t)&__BSS_END)-4;
}

//返回所在区域，=0 没有找到
int32	find_ram_region(uint32 *p_ram_addr)
{
uint32	ram_addr;

	ram_addr = (uint32) p_ram_addr;
//代码段
	if((ram_addr>=falsify_ram_addr_def.prog_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.prog_ram_addr.end_addr))
	{
		return	PROG_RAM_ADDR_REGION;
	}
//常数	const的数据区域
	if((ram_addr>=falsify_ram_addr_def.const_data_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.const_data_ram_addr.end_addr))
	{
		return	CONST_DATA_RAM_ADDR_REGION;
	}	
//配置段
//装置
	if((ram_addr>=falsify_ram_addr_def.Equ_G1_cfg_inf_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.Equ_G1_cfg_inf_ram_addr.end_addr))
	{
		return	EQU_CFG_RAM_ADDR_REGION;
	}
//SV配置
	if((ram_addr>=falsify_ram_addr_def.all_Src_SV_cfg_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.all_Src_SV_cfg_ram_addr.end_addr))
	{
		return	SV_CFG_RAM_ADDR_REGION;
	}
//Goose配置
	if((ram_addr>=falsify_ram_addr_def.pii_gooseSub_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.pii_gooseSub_ram_addr.end_addr))
	{
		return	GOOSE_CFG_RAM_ADDR_REGION;
	}

//定值段
	if((ram_addr>=falsify_ram_addr_def.Equ_all_Setting_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.Equ_all_Setting_ram_addr.end_addr))
	{
		return	SETTING_RAM_ADDR_REGION;
	}

//AD原始数据区
	if((ram_addr>=falsify_ram_addr_def.all_SV_samp_src_lib_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.all_SV_samp_src_lib_ram_addr.end_addr))
	{
		return	RT_AD_SRC_RAM_ADDR_REGION;
	}

//没有用的RAM区域sdam0_FileRd_Buf
	if((ram_addr>=falsify_ram_addr_def.no_use_ram1_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.no_use_ram1_addr.end_addr))
	{
		return	NO_USE_RAM1_ADDR_REGION;
	}
//sdam0_FileWr_Buf
	if((ram_addr>=falsify_ram_addr_def.no_use_ram2_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.no_use_ram2_addr.end_addr))
	{
		return	NO_USE_RAM2_ADDR_REGION;
	}

//实时数据区
	if((ram_addr>=falsify_ram_addr_def.RT_data_ram_addr.start_addr)&&(ram_addr<falsify_ram_addr_def.RT_data_ram_addr.end_addr))
	{
		return	RT_DATA_RAM_ADDR_REGION;
	}

	return FALSE;
}

//压入篡改重启队列
void push_falsify_stack(EACH_FALSIFY_STACK_STRUCT	*p_src_each_falsify_stack)
{
static uint32 falsify_restart_ID=0xff;
EACH_FALSIFY_STACK_STRUCT	*p_dest_each_falsify_stack;

	if(falsify_restart_ID==p_src_each_falsify_stack->falsify_restart_ID)			//重启序号相等退出
	{
		return;
	}
	falsify_restart_ID = p_src_each_falsify_stack->falsify_restart_ID;

	p_dest_each_falsify_stack=&falsify_restart_stack.falsify_stack[falsify_restart_stack.wr_p];	
	falsify_restart_stack.wr_p++;
	if(falsify_restart_stack.wr_p>=MAX_FALSIFY_STACK_NUMBER-1)
	{
		falsify_restart_stack.wr_p=MAX_FALSIFY_STACK_NUMBER-1;
	}

	memcpy(p_dest_each_falsify_stack,p_src_each_falsify_stack,sizeof(EACH_FALSIFY_STACK_STRUCT));
}

//弹出篡改重启队列
//返回 FALSE--无队列数据，TRUE--队列有数据
int8	pop_falsify_stack(EACH_FALSIFY_STACK_STRUCT	*p_dest_each_falsify_stack)
{
EACH_FALSIFY_STACK_STRUCT	*p_src_each_falsify_stack;

	if(falsify_restart_stack.wr_p == falsify_restart_stack.read_p)
	{
		return FALSE;
	}
	p_src_each_falsify_stack =&falsify_restart_stack.falsify_stack[falsify_restart_stack.read_p];
	falsify_restart_stack.read_p++;
	if(falsify_restart_stack.read_p>=MAX_FALSIFY_STACK_NUMBER-1)
	{
		falsify_restart_stack.read_p=MAX_FALSIFY_STACK_NUMBER-1;
	}

	if(p_src_each_falsify_stack->falsify_flag!=SWITCH_ON)
	{
		return FALSE;
	}

	memcpy(p_dest_each_falsify_stack,p_src_each_falsify_stack,sizeof(EACH_FALSIFY_STACK_STRUCT));
	return TRUE;
}

//填写篡改重启报告
void input_falsify_restart_report_5s(void)
{
EACH_FALSIFY_STACK_STRUCT	dest_falsify_stack_buff;
INPUT_ALM_REPORT_INF_STRUCT Alm_Report_inf;

	if(pop_falsify_stack(&dest_falsify_stack_buff)==FALSE)
	{
		return;
	}
	watchdog_monitor.watchdog_start_delay_100ms=dest_falsify_stack_buff.watchdog_start_delay_100ms;			// 启动延时
	watchdog_monitor.watchdog_start_flag = SWITCH_ON;    // 看门狗启动延时标志				
	Alm_Report_inf.Alm_ID        = FILE_SELFCHECK_ERR_RESTART_OK;     // 告警序号
	Alm_Report_inf.Alm_new_state = 1;  // 告警状态
	Input_Alm_Report_Save_Flash(&Alm_Report_inf, &dest_falsify_stack_buff.param[0]);
	DevAlmState[ALL_EQU_ALM] = SWITCH_ON;
	DevAlmStateChg[ALL_EQU_ALM]=SWITCH_ON;
	DevAlmState[ALL_RUN_ALM] = SWITCH_ON;
	DevAlmStateChg[ALL_RUN_ALM]=SWITCH_ON;
}


int8 tools_monitor_app_handle_memory_falsify(uint8 *p_tools_report_buff)
{
    /*
     * Source:
     *   smartdev_mu_branch/Core1/app/app_tools_prog/memory_Falsify_prog.c
     * Reason:
     *   KAIPU memory falsify is a Core1 application test feature. common only
     *   recognizes command 0x81 and calls this strong adapter when present.
     */
    Handle_tools_Falsify_memory(p_tools_report_buff);
    return TRUE;

}

//工具篡改内存处理程序
// 从命令码开始
void	Handle_tools_Falsify_memory(uint8 *p_tools_report_buff)
{
EACH_FALSIFY_STACK_STRUCT	each_falsify_stack;
uint32	temp_uint32;
uint32	*p_uint32_addr;
uint32	loop_i;
uint32	loop_ram;
int32	ret_region;
uint32	find_flag;


	falsify_ram_content_inf.addr_cleared_flag=0;
	falsify_ram_content_inf.ram_content_lifetime_1s=0;			//清修改内存生存时间，修改数据保持2秒


	temp_uint32 =0;
	for(loop_i=0;loop_i<4;loop_i++)
	{
		temp_uint32 =temp_uint32 *0x100 + p_tools_report_buff[4-loop_i];
	}
	temp_uint32 = temp_uint32 & 0xFFFFFFFC;  // 4字节对齐


	p_uint32_addr = (uint32 *)temp_uint32;

	for(loop_ram=0;loop_ram<24;loop_ram++)
	{
		for(loop_i=0;loop_i<4;loop_i++)
		{
			temp_uint32 =temp_uint32 *0x100 + p_tools_report_buff[(loop_ram *4)+4-loop_i + 4];
		}
		if (check_ram_area_ok_TI6442(p_uint32_addr) == FALSE)			//不在合理范围以内
		{
			p_uint32_addr++;
			continue;
		}
		ret_region=find_ram_region(p_uint32_addr);					//返回所在区域，<=0 没有找到
		if(ret_region<=0)			//没有找到
		{
			p_uint32_addr++;
			continue;
		}

		if(ret_region<RT_DATA_RAM_ADDR_REGION)					//为保护区域
		{
			if(*p_uint32_addr==temp_uint32)						//没有更改
			{
				for(loop_i=0;loop_i<MAX_FALSIFY_RAM_NUMBER+1;loop_i++)
				{
					if(falsify_protect_ram_content_inf.ram_falsify_addr[loop_i]==0)
					{
						continue;
					}
					if(((uint32)p_uint32_addr)==falsify_protect_ram_content_inf.ram_falsify_addr[loop_i])
					{
						falsify_protect_ram_content_inf.ram_falsify_content[loop_i]=temp_uint32;
						break;
					}
				}
				p_uint32_addr++;
				continue;
			}
			else					//更改
			{
				find_flag =0;
				for(loop_i=0;loop_i<MAX_FALSIFY_RAM_NUMBER+1;loop_i++)
				{
					if(falsify_protect_ram_content_inf.ram_falsify_addr[loop_i]==0)
					{
						continue;
					}
					if(((uint32)p_uint32_addr)==falsify_protect_ram_content_inf.ram_falsify_addr[loop_i])
					{
						falsify_protect_ram_content_inf.ram_falsify_content[loop_i]=temp_uint32;
						find_flag=SWITCH_ON;
						break;
					}
				}
				if(find_flag==0)			//在库里没有找到
				{
		//篡改地址
					falsify_protect_ram_content_inf.ram_falsify_addr[falsify_protect_ram_content_inf.wr_point]=(uint32)p_uint32_addr;
		//篡改内容
					falsify_protect_ram_content_inf.ram_falsify_content[falsify_protect_ram_content_inf.wr_point]=temp_uint32;
					falsify_protect_ram_content_inf.wr_point++;
					falsify_protect_ram_content_inf.wr_point &=MAX_FALSIFY_RAM_NUMBER;
				}
			}
		}
		else if(ret_region==RT_DATA_RAM_ADDR_REGION)						//实时数据区
		{
			if(*p_uint32_addr==temp_uint32)						//没有更改
			{
				for(loop_i=0;loop_i<MAX_FALSIFY_RAM_NUMBER+1;loop_i++)
				{
					if(falsify_ram_content_inf.ram_falsify_addr[loop_i]==0)
					{
						continue;
					}
					if(((uint32)p_uint32_addr)==falsify_ram_content_inf.ram_falsify_addr[loop_i])
					{
						falsify_ram_content_inf.ram_falsify_content[loop_i]=temp_uint32;
						break;
					}
				}
				p_uint32_addr++;
				continue;
			}
			find_flag =0;
			for(loop_i=0;loop_i<MAX_FALSIFY_RAM_NUMBER+1;loop_i++)
			{
				if(falsify_ram_content_inf.ram_falsify_addr[loop_i]==0)
				{
					continue;
				}
				if(((uint32)p_uint32_addr)==falsify_ram_content_inf.ram_falsify_addr[loop_i])
				{
					falsify_ram_content_inf.ram_falsify_content[loop_i]=temp_uint32;
					find_flag=SWITCH_ON;
					break;
				}
			}
			if(find_flag==0)			//在库里没有找到
			{
	//篡改地址
				falsify_ram_content_inf.ram_falsify_addr[falsify_ram_content_inf.wr_point]=(uint32)p_uint32_addr;
	//篡改内容
				falsify_ram_content_inf.ram_falsify_content[falsify_ram_content_inf.wr_point]=temp_uint32;
				falsify_ram_content_inf.wr_point++;
				falsify_ram_content_inf.wr_point &=MAX_FALSIFY_RAM_NUMBER;
			}
		}

		 switch(ret_region)
		 {	
			case	 PROG_RAM_ADDR_REGION:							//程序区域
				each_falsify_stack.falsify_flag=SWITCH_ON;
				each_falsify_stack.falsify_restart_ID=ret_region;
				each_falsify_stack.watchdog_start_delay_100ms=FALSIFY_REDTART_LIFETIME_100MS;
				sprintf(&each_falsify_stack.param[0], "程序校验出错,申请重启");
				push_falsify_stack(&each_falsify_stack);
				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_PROG_RAM_ADDR_NUMBER]++;
				break;
				
			case	CONST_DATA_RAM_ADDR_REGION:				//常数区域
				each_falsify_stack.falsify_flag=SWITCH_ON;
				each_falsify_stack.falsify_restart_ID=ret_region;
				each_falsify_stack.watchdog_start_delay_100ms=FALSIFY_REDTART_LIFETIME_100MS;
				sprintf(&each_falsify_stack.param[0], "常数校验出错,申请重启");
				push_falsify_stack(&each_falsify_stack);
				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_CONST_DATA_RAM_ADDR_NUMBER]++;
				break;
			case	EQU_CFG_RAM_ADDR_REGION:							//Equ配置区域
				each_falsify_stack.falsify_flag=SWITCH_ON;
				each_falsify_stack.falsify_restart_ID=ret_region;
				each_falsify_stack.watchdog_start_delay_100ms=FALSIFY_REDTART_LIFETIME_100MS;
				sprintf(&each_falsify_stack.param[0], "装置配置校验出错,申请重启");
				push_falsify_stack(&each_falsify_stack);
				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_EQU_G1_CFG_INF_RAM_ADDR_NUMBER]++;
				break;
			case	GOOSE_CFG_RAM_ADDR_REGION:							//GOOSE配置区域
				each_falsify_stack.falsify_flag=SWITCH_ON;
				each_falsify_stack.falsify_restart_ID=ret_region;
				each_falsify_stack.watchdog_start_delay_100ms=FALSIFY_REDTART_LIFETIME_100MS;
				sprintf(&each_falsify_stack.param[0], "GoSub配置校验出错,申请重启");
				push_falsify_stack(&each_falsify_stack);
				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_PII_GOOSESUB_RAM_ADDR_NUMBER]++;
				break;
			case	SV_CFG_RAM_ADDR_REGION:								//SV配置区域
				each_falsify_stack.falsify_flag=SWITCH_ON;
				each_falsify_stack.falsify_restart_ID=ret_region;
				each_falsify_stack.watchdog_start_delay_100ms=FALSIFY_REDTART_LIFETIME_100MS;
				sprintf(&each_falsify_stack.param[0], "SV配置校验出错,申请重启");
				push_falsify_stack(&each_falsify_stack);
				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_ALL_SRC_SV_CFG_RAM_ADDR_NUMBER]++;
				break;
			case	SETTING_RAM_ADDR_REGION:							//定值区域
				each_falsify_stack.falsify_flag=SWITCH_ON;
				each_falsify_stack.falsify_restart_ID=ret_region;
				each_falsify_stack.watchdog_start_delay_100ms=FALSIFY_REDTART_LIFETIME_100MS;
				sprintf(&each_falsify_stack.param[0], "定值校验出错,申请重启");
				push_falsify_stack(&each_falsify_stack);
				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_EQU_ALL_SETTING_RAM_ADDR_NUMBER]++;
				break;
			case    RT_AD_SRC_RAM_ADDR_REGION:								//AD原始数据区	
				 *p_uint32_addr=temp_uint32;				//更改
//				 all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_ALL_SV_SAMP_SRC_LIB_RAM_ADDR_NUMBER]++;
				 break;

			case	NO_USE_RAM1_ADDR_REGION:								//没有用的RAM1区域
				*p_uint32_addr=temp_uint32;					//更改
//				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_NO_USE_RAM1_ADDR_NUMBER]++;

				 break;
			case	NO_USE_RAM2_ADDR_REGION:								//没有用的RAM1区域
				*p_uint32_addr=temp_uint32;				//更改
//				all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_NO_USE_RAM2_ADDR_NUMBER]++;

				break;
			case	RT_DATA_RAM_ADDR_REGION:								//实时数据区域
				 all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_FALSIFY_RT_DATA_RAM_ADDR_NUMBER]++;
				 break;			
			 default:
				break;
		 }
		 p_uint32_addr++;
	 }
}

						 

// 开普试验调取内存数据
//当开普测试时替换实际的input_st_2_tools_upload_memory_content_report_8_X_X程序
int8 kaipu_input_st_2_tools_upload_memory_content_report_8_X_X(uint8 *p_buff, uint32 *p_report_len)
{
    uint32        loop_ram;
	uint32		  loop_i;
    uint8        *p_report_uint8;
    uint32       *p_uint32_addr;
    static uint32 start_addr;  // 起始地址
    static uint32 ram_length;  // 调取长度
    uint32        ram_content=0xDEADDEAD;
    uint32        send_first_addr;
	int32		  ret_region;

    if (monitor_tools_eth_check_send_report.send_report_seq == 0)
    {
		if(monitor_tools_eth_check_send_report.param[0]==0x01){				//调取内存
			// 内存长度
			ram_length = monitor_tools_eth_check_send_report.param[4];
			ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[3];
			ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[2];
			ram_length = (ram_length << 8) + monitor_tools_eth_check_send_report.param[1];

			ram_length =24;				//只调取24个uint32
			// 起始地址
			start_addr = monitor_tools_eth_check_send_report.param[8];
			start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[7];
			start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[6];
			start_addr = (start_addr << 8) + monitor_tools_eth_check_send_report.param[5];
			start_addr = start_addr & 0xFFFFFFFC;  // 4字节对齐
		}
		else{
			clear_eth_life_time();  // 发送完毕
			return FALSE;
		}
    }

    send_first_addr = monitor_tools_eth_check_send_report.send_report_seq * 24 + start_addr;

    // 1帧传输24个uint32
    p_report_uint8 = p_buff;
    // 填帧序号
    *p_report_uint8 = monitor_tools_eth_check_send_report.send_report_seq;
    if ((((uint32)(monitor_tools_eth_check_send_report.send_report_seq + 1)) * 24) >= ram_length)
    {  // 大于等于发送长度 则为末尾帧
        *p_report_uint8 |= 0x80;
    }

    p_report_uint8++;

	*p_report_uint8 = 0x01;				//调取内存
	p_report_uint8++;

    // 填写起始地址
    *p_report_uint8 = (send_first_addr & 0xff);  // 起始地址低位
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 8) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 16) & 0xff);
    p_report_uint8++;
    *p_report_uint8 = ((send_first_addr >> 24) & 0xff);  // 高位
    p_report_uint8++;

    p_uint32_addr = (uint32 *)send_first_addr;
    // 装置调试信息
    for (loop_ram = 0; loop_ram < 24; loop_ram++)
    {

        if (check_ram_area_ok_TI6442(p_uint32_addr) == FALSE)
        {
            ram_content = 0xDEADDEAD;
        }
        else
        {
            ram_content = *p_uint32_addr;
        }
		ret_region=find_ram_region(p_uint32_addr);					//返回所在区域，<=0 没有找到
		if((ret_region>0)&&(ret_region<RT_DATA_RAM_ADDR_REGION))	//为保护区域
		{
			for(loop_i=0;loop_i<MAX_FALSIFY_RAM_NUMBER+1;loop_i++)
			{
				if(falsify_protect_ram_content_inf.ram_falsify_addr[loop_i]==0)
				{
					continue;
				}
				if(((uint32)p_uint32_addr)==falsify_protect_ram_content_inf.ram_falsify_addr[loop_i])
				{
					ram_content =falsify_protect_ram_content_inf.ram_falsify_content[loop_i];
					break;
				}
			}
		}
		else if(ret_region==RT_DATA_RAM_ADDR_REGION)
		{
			for(loop_i=0;loop_i<MAX_FALSIFY_RAM_NUMBER+1;loop_i++)
			{
				if(falsify_ram_content_inf.ram_falsify_addr[loop_i]==0)
				{
					continue;
				}
				if(((uint32)p_uint32_addr)==falsify_ram_content_inf.ram_falsify_addr[loop_i])
				{
					ram_content =falsify_ram_content_inf.ram_falsify_content[loop_i];
					break;
				}
			}
		}
		 
        *p_report_uint8 = (uint8)(ram_content & 0xff);  // 低
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 8) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 16) & 0xff);
        p_report_uint8++;
        *p_report_uint8 = (uint8)((ram_content >> 24) & 0xff);  // 高
        p_report_uint8++;

        p_uint32_addr++;
    }

    *p_report_len = p_report_uint8 - p_buff;

    monitor_tools_eth_check_send_report.send_report_seq++;
    if ((monitor_tools_eth_check_send_report.send_report_seq * 24) >= ram_length)
    {                           // 大于等于发送长度 则为末尾帧,发送完毕
        clear_eth_life_time();  // 发送完毕
    }
    return TRUE;
}

#endif

