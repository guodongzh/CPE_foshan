#ifndef __MEMORY_FALSIFY_PROG_H_
#define __MEMORY_FALSIFY_PROG_H_ 1

#define		 PROG_RAM_ADDR_REGION				1					//程序区域
#define		 CONST_DATA_RAM_ADDR_REGION			2					//常数区域
#define		 EQU_CFG_RAM_ADDR_REGION			3					//Equ配置区域
#define		 GOOSE_CFG_RAM_ADDR_REGION			4					//GOOSE配置区域
#define		 SV_CFG_RAM_ADDR_REGION				5					//SV配置区域
#define		 SETTING_RAM_ADDR_REGION			6					//定值区域
#define		 RT_DATA_RAM_ADDR_REGION			10					//实时数据区域
#define		 RT_AD_SRC_RAM_ADDR_REGION			11					//AD原始数据区域
#define		 NO_USE_RAM1_ADDR_REGION			20					//没有用的RAM1区域
#define		 NO_USE_RAM2_ADDR_REGION			21					//没有用的RAM1区域
		

#define		MAX_FALSIFY_RAM_LIFETIME			10				//篡改内存生存时间
#define		FALSIFY_REDTART_LIFETIME_100MS		50				//篡改重启时间5s

typedef struct
{

    EACH_RAM_ADDR_STRUCT prog_ram_addr;						//程序区域
    EACH_RAM_ADDR_STRUCT const_data_ram_addr;				//常数区域
	EACH_RAM_ADDR_STRUCT Equ_G1_cfg_inf_ram_addr;					//Equ配置区域
	EACH_RAM_ADDR_STRUCT all_Src_SV_cfg_ram_addr;			//SV配置区域
	EACH_RAM_ADDR_STRUCT pii_gooseSub_ram_addr;				//GOOSE配置区域
    EACH_RAM_ADDR_STRUCT Equ_all_Setting_ram_addr;			//定值区域
    EACH_RAM_ADDR_STRUCT all_SV_samp_src_lib_ram_addr;		//AD原始数据区区域
    EACH_RAM_ADDR_STRUCT no_use_ram1_addr;					//没有用的RAM1区域
    EACH_RAM_ADDR_STRUCT no_use_ram2_addr;					//没有用的RAM2区域
    EACH_RAM_ADDR_STRUCT RT_data_ram_addr;					//实时数据区域

} FALSIFY_RAM_ADDR_DEF_STRUCT;

#define	MAX_FALSIFY_RAM_NUMBER				0x7F

typedef struct
{
	uint32	addr_cleared_flag;						//地址已清除标志
	uint32	ram_content_lifetime_1s;				//ram内存生存时间 3秒
	uint32	wr_point;								//当前写指针

	uint32  ram_falsify_addr[MAX_FALSIFY_RAM_NUMBER];				//ram篡改地址
	uint32	ram_falsify_content[MAX_FALSIFY_RAM_NUMBER];				//ram篡改内容
}FALSIFY_RAM_CONTENT_INF_STRUCT;

#define		MAX_FALSIFY_STACK_NUMBER		10

typedef struct
{
	uint32	falsify_flag;					//篡改标志
	uint32	falsify_restart_ID;				//重启序号
	uint32	watchdog_start_delay_100ms;		//启动延时
	int8    param[50];
}EACH_FALSIFY_STACK_STRUCT;

typedef struct
{
	EACH_FALSIFY_STACK_STRUCT	falsify_stack[MAX_FALSIFY_STACK_NUMBER];				//篡改重启序号
	uint32	read_p;
	uint32	wr_p;
}FALSIFY_RESTART_STACK_STRUCT;

void	Handle_tools_Falsify_memory(uint8 *p_tools_report_buff);
void falsify_ram_task_1s(void);
void	init_falsify_ram_addr_prog(void);

#endif