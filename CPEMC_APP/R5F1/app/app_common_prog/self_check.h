#ifndef __SELF_CHECK_H__
#define __SELF_CHECK_H__                    1

// SOE类型定义
#define GOOSESUB_SOE_RECORD_TYPE            0x10
#define GOOSESUB_DO_SOE_RECORD_TYPE         0x11  // SDM

#define GOOSEPUB_SOE_RECORD_TYPE            0x20
#define GOOSEPUB_DO_SOE_RECORD_TYPE         0x21

#define DI_SOE_RECORD_TYPE                  0x50  // DI
#define DI_INPUT_SOE_RECORD_TYPE            0x51  // DI输入

#define DO_RET_SOE_RECORD_TYPE              0x60  // DO回采
#define DO_OUTPUT_SOE_RECORD_TYPE           0x61  // DO输出
#define DO_OUTPUT_SOE_QD_RECORD_TYPE        0x62  // DO输出启动

#define LOGIC_SOE_RECORD_TYPE               0xA0  // 逻辑出口
#define LOGIC_SOE_QD_RECORD_TYPE            0xA1  // 启动出口

// GooseSub订阅SOE
typedef struct
{
    uint8  soe_type;     // SOE类型 GooseSub--0x11  GoosePub--0x22
    uint8  net_ID;       // 网口号
    uint8  sub_ID;       // 订阅序号
	uint8	bak1;
	CCD_SARRD_STRUCT	ccd_sAddr;			//ccd的短地址	
    uint16 appid;		//APPID
    uint16 sub_data_ID;  // 订阅的数据集序号
    uint32 data_old;     // 以前的数据
    uint32 data_new;     // 新的数据
    uint32 st_Num;       // 当前st_Num
    uint32 sq_Num;       // 当前sq_Num
    uint32 st_Num_old;   // 上次st_Num
    uint32 sq_Num_old;   // 上次sq_Num
} GOOSESUB_SOE_RECORD_STRUCT;

// GoosePubSOE
typedef struct
{
    uint8		soe_type;   // SOE类型 GooseSub--0x11  GoosePub--0x22
    uint8		net_ID;     // 网口号
    uint8		pub_ID;     // 订阅序号
    uint8		bak1;		
	CCD_SARRD_STRUCT	ccd_sAddr;			//ccd的短地址	
    uint16 appid;
    uint16 pub_data_ID;		// 订阅的数据序号
    uint32 data_old;		 // 以前的数据
    uint32 data_new;		// 新的数据
} GOOSEPUB_SOE_RECORD_STRUCT;

// DI、DO的SOE
typedef struct
{
    uint8  soe_type;   // SOE类型	DI--0x55 DO--0x66 DIO--0x77,FDL--0x88
    uint8  slot_type;  // 插件类型
    uint8  slot_ID;    // 插件序号
    uint8  can_ID;     // CAN地址
    uint16 bak;
    uint16 data_ID;   // 数据序号
    uint32 data_old;  // 以前的数据
    uint32 data_new;  // 新的数据
} SLOT_SOE_RECORD_STRUCT;

// SOE的RAM录波
typedef struct
{
    uint32 soe_record_flag;  // SOE录波区标志
    uint32 soe_ID;           // SOE序号
    uint8  soe_type;
    uint8  year;
    uint8  mon;
    uint8  date;

    uint8  bak2;
    uint8  hour;
    uint8  minute;
    uint8  second;
    uint16 ms;         // 毫秒
    uint16 us;         // 1us为单位
    uint32 data_flag;  // 0xaaaaaaaa
    union
    {  // 4long *4
        GOOSESUB_SOE_RECORD_STRUCT gooseSub_soe_record;
        GOOSEPUB_SOE_RECORD_STRUCT goosePub_soe_record;
        SLOT_SOE_RECORD_STRUCT     slot_soe_record;
    } record_value_union;
} EACH_SOE_RECORD_RAM_STRUCT;


#define	 TOTAL_SOE_RECORD_INF_FLAG				0xcccc1111						//总SOE录波标志
#define	 EACH_SOE_RECORD_FLAG					0xcccc2222						//各SOE录波标志
#define	 MAX_SOE_RECORD_NUMBER					0x1ff							//512条(40*512=5000H)

typedef struct
{
	uint32	Soe_Record_inf_flag;			//SOE区总的标志
	uint32	Current_Soe_ID;					//当前Soe序号
	uint32	Total_Soe_ID;					//总的Soe序号
	EACH_SOE_RECORD_RAM_STRUCT	Soe_Record_Ram[MAX_SOE_RECORD_NUMBER + 1];
}TOTAL_SOE_RECORD_BUFF_STRUCT;

//################################################################
//	自检结构区
//###############################################################
#define		MAX_WATCHDOG_ERR_NUMBER					3	//最大出错次数后，启动watchdog

//初始化校验类型
#define		UNLOADCFG_INIT_PRO_SUM					0						//未初始化配置程序校验			
#define		LOADCFG_INIT_PRO_SUM					1						//初始化配置程序校验

//WATCHDOG启动原因
#define		WATCHDOG_SRC_UNLOADCFG_PROG_SUM_ERROR			1		//未初始化配置程序校验和出错
#define		WATCHDOG_SRC_PROG_SUM_ERROR						2		//程序校验和出错
#define		WATCHDOG_SRC_CONST_DATA_SUM_ERROR				3		//常数区校验和出错
#define		WATCHDOG_SRC_EQU_ALL_SETTING_SUM_ERROR			4		//Equ_all_Setting定值校验和出错
#define     WATCHDOG_SRC_EQU_G1_CFG_INF_SUM_ERROR           5       //G1.cfg装置配置校验和出错
#define     WATCHDOG_SRC_ALL_SRC_SV_CFG_SUM_ERROR           6       //SV来源配置校验和出错
#define     WATCHDOG_SRC_PII_GOOSESUB_SUM_ERROR             7       //GooseSub配置校验和
#define     WATCHDOG_SRC_PII_GOOSEPUB_SUM_ERROR             8       //GoosePub配置校验和
#define     WATCHDOG_SRC_EQU_FUNC_DEFINE_SUM_ERROR          9       //equ_func_define配置校验和
#define     WATCHDOG_SRC_SHARECFG_EQU_FUNC_DEFINE_SUM_ERROR          10      //sharecfg_equ_func_define配置校验和出错
#define     WATCHDOG_SRC_DATA_ABORT_ERROR                            11      // data abort error
#define     WATCHDOG_SRC_PREFETCH_ABORT_ERROR                            12      // prefetch abort error
#define     WATCHDOG_SRC_UNDEFINED_ERROR                            13      // undefined error
#define     WATCHDOG_SRC_SVC_ERROR                            14      // svc error

// 开普模拟篡改单独编码，避免把地址/新旧值误解为真实校验和。
#define WATCHDOG_SRC_FALSIFY_PROG_RAM                 15  // 程序区模拟篡改
#define WATCHDOG_SRC_FALSIFY_CONST_RAM                16  // 常数区模拟篡改
#define WATCHDOG_SRC_FALSIFY_EQU_CFG_RAM              17  // G1配置区模拟篡改
#define WATCHDOG_SRC_FALSIFY_GOOSE_CFG_RAM            18  // GooseSub配置区模拟篡改
#define WATCHDOG_SRC_FALSIFY_SV_CFG_RAM               19  // SV配置区模拟篡改
#define WATCHDOG_SRC_FALSIFY_SETTING_RAM              20  // 定值区模拟篡改

#define SELF_RESTART_PARAM_MAX_NUMBER                 8u  // 与留存区容量配套的参数上限
#define SELF_RESTART_TEST_WORD_NUMBER                24u  // 工具报文保持24个32位通道
#define SELF_RESTART_DELAY_100MS                     30u  // 逻辑故障延时约3秒热复位

// 非初始化RAM只存原因、参数数量和实际参数；wordCount随故障类型变化。
#define SELF_RESTART_APP_REASON_WORD                  0u
#define SELF_RESTART_APP_PARAM_COUNT_WORD             1u
#define SELF_RESTART_APP_PARAM_FIRST_WORD             2u
#define SELF_RESTART_CHECKSUM_PARAM_NUMBER            2u  // 基准、实测校验和
#define SELF_RESTART_ABORT_PARAM_NUMBER               4u  // PC、故障地址、状态、SPSR
#define SELF_RESTART_INSTRUCTION_PARAM_NUMBER         3u  // PC、异常LR、SPSR
#define SELF_RESTART_FALSIFY_PARAM_NUMBER             0u  // 开普模拟故障不存参数


//自检告警信息
#define SELF_CHECK_CORE1_RAM_PROG_SUM_INIT_ERR_ALM				0	//内存程序初始化校验和出错告警
#define SELF_CHECK_CORE1_RAM_PROG_SUM_ERR_ALM					1	//内存程序校验和出错告警
#define SELF_CHECK_CONST_DATA_SUM_ERR_ALM						2	//常数区校验和出错告警
#define SELF_CHECK_EQU_ALL_SETTING_SUM_ERR_ALM					3	//Equ_all_setting定值校验和出错告警
#define SELF_CHECK_EQU_G1_CFG_INF_SUM_ERR_ALM					4	//G1.cfg装置配置校验和出错告警
#define SELF_CHECK_ALL_SRC_SV_CFG_SUM_ERR_ALM					5	//SV来源配置校验和出错告警
#define SELF_CHECK_PII_GOOSESUB_SUM_ERR_ALM						6	//pii_GooseSub配置校验和出错告警
#define SELF_CHECK_PII_GOOSEPUB_SUM_ERR_ALM						7	//pii_GoosePub配置校验和出错告警
#define SELF_CHECK_EQU_FUNC_DEFINE_SUM_ERR_ALM					8	//equ_func_define校验和出错告警
#define SELF_CHECK_SHARECFG_EQU_FUNC_DEFINE_SUM_ERR_ALM			        9	//sharecfg_equ_func_define校验和出错告警


//自检调试信息
#define	SELF_CHECK_UNIFY_VER							0	//统一版本号
#define	SELF_CHECK_UNIFY_YEAR							1	//统一年
#define	SELF_CHECK_UNIFY_DATE							2	//统一日
#define	SELF_CHECK_CORE1_RESTART_TIME					3	//装置重启时间,月日时分秒
#define	SELF_CHECK_CORE1_WATCHDOG_SRC					4	//装置重启原因
#define SELF_CHECK_CORE1_RAM_PROG_INIT_SUM				5	//内存程序初始化校验和
#define SELF_CHECK_CORE1_RAM_PROG_CAL_SUM				6	//内存程序计算校验和
#define	SELF_CHECK_CORE1_RAM_PROG_SUM_ERR_NUMBER		7	//内存程序校验和出错次数
#define SELF_CHECK_CONST_DATA_SUM_ERR_NUMBER			8	//常数区校验和出错次数
#define SELF_CHECK_EQU_ALL_SETTING_SUM_ERR_NUMBER		9	//Equ_all_setting定值校验和出错次数
#define SELF_CHECK_EQU_G1_CFG_INF_SUM_ERR_NUMBER		10	//G1.cfg装置配置校验和出错次数
#define SELF_CHECK_ALL_SRC_SV_CFG_SUM_ERR_NUMBER		11	//SV来源配置校验和出错次数
#define SELF_CHECK_PII_GOOSESUB_SUM_ERR_NUMBER			12	//pii_GooseSub配置校验和出错次数
#define SELF_CHECK_PII_GOOSEPUB_SUM_ERR_NUMBER			13	//pii_GoosePub配置校验和出错次数
#define SELF_CHECK_EQU_FUNC_DEFINE_SUM_ERR_NUMBER			14	//装置功能equ_func_define校验和出错次数
#define SELF_CHECK_SHARECFG_EQU_FUNC_DEFINE_SUM_ERR_NUMBER		15	//sharecfg_equ_func_define校验和出错次数

//篡改监视
#define	SELF_CHECK_FALSIFY_PROG_RAM_ADDR_NUMBER					16	//程序区域篡改次数
#define	SELF_CHECK_FALSIFY_CONST_DATA_RAM_ADDR_NUMBER			17	//常数区域篡改次数
#define	SELF_CHECK_FALSIFY_EQU_G1_CFG_INF_RAM_ADDR_NUMBER		18	//Equ配置区域篡改次数
#define	SELF_CHECK_FALSIFY_ALL_SRC_SV_CFG_RAM_ADDR_NUMBER		19	//SV配置区域篡改次数
#define	SELF_CHECK_FALSIFY_PII_GOOSESUB_RAM_ADDR_NUMBER			20	//Goossub配置区域篡改次数
#define	SELF_CHECK_FALSIFY_EQU_ALL_SETTING_RAM_ADDR_NUMBER		21//定值区域篡改次数
#define	SELF_CHECK_FALSIFY_RT_DATA_RAM_ADDR_NUMBER				22	//其它实时数据区域篡改次数
//#define	SELF_CHECK_FALSIFY_ALL_SV_SAMP_SRC_LIB_RAM_ADDR_NUMBER	19//AD原始数据区区域篡改次数
//#define	SELF_CHECK_FALSIFY_NO_USE_RAM1_ADDR_NUMBER				20//没有用的RAM1区域篡改次数
//#define	SELF_CHECK_FALSIFY_NO_USE_RAM2_ADDR_NUMBER				21	//没有用的RAM2区域篡改次数

//重启参数
typedef struct
{
    uint32	param_number;					//参数个数
    uint32	param[SELF_RESTART_PARAM_MAX_NUMBER]; // 校验故障：基准/实测校验和；开普：地址/原值/请求值/区域号
}SELF_WATCHDOG_INF_STRUCT;

//看门狗监视结构体
typedef struct
{
    uint32	watchdog_start_delay_100ms;		// 启动延时
    uint32	watchdog_start_flag;			// 看门狗启动延时标志，SWITCH_ON--为启动看门狗
    uint32	watchdog_restart_src;					//重启原因
    SELF_WATCHDOG_INF_STRUCT	watchdog_restart_param;				//重启参数
} WATCHDOG_MONITOR_STRUCT;

typedef	struct{
	uint32	prog_start;					//程序起始地址
	uint32	prog_end;					//程序末端地址
	uint32	prog_total_len;				//整个长度
	uint32	*p_prog_sum;				//计算指针
	uint32	cal_len;					//已计算长度
	uint32	cal_sum;					//计算校验和
	uint32	unloadcfg_init_prog_sum;			//未初始化程序校验和
	uint32	init_prog_sum;					//初始化后程序校验和
	uint32	sum_error_number;			//校验和出错次数
	uint32	loadcfg_sum_error_flag;	    //初始化校验和出错标记
}PROG_SUM_INF_PROG;

typedef	struct{
	uint32	cal_sum;					//计算校验和
	uint32	sum_err_number;				//出错次数
}EACH_SELF_CHECK_INF_STRUCT;



typedef	struct{
	uint32							self_check_alarm_state_flag;			//自检告警信息
	uint32							self_check_test_inf[24];	//自检调试信息
    uint32 self_restart_test_inf[SELF_RESTART_TEST_WORD_NUMBER]; // 启动快照：时间、原因、参数数量、参数；独立于实时计数

	PROG_SUM_INF_PROG				prog_sum_inf;				//计算程序校验和信息

	EACH_SELF_CHECK_INF_STRUCT		const_data_sum_inf;			//常数区校验和
	EACH_SELF_CHECK_INF_STRUCT		Equ_all_setting_sum_inf;	//定值校验和
	EACH_SELF_CHECK_INF_STRUCT		Equ_G1_cfg_inf_sum_inf;		//G1.cfg装置配置校验和
	EACH_SELF_CHECK_INF_STRUCT		all_Src_SV_cfg_sum_inf;		//SV来源配置校验和
	EACH_SELF_CHECK_INF_STRUCT		pii_gooseSub_sum_inf;		//GooseSub配置校验和
	EACH_SELF_CHECK_INF_STRUCT		pii_goosePub_sum_inf;		//GoosePub配置校验和
	EACH_SELF_CHECK_INF_STRUCT		equ_func_define_sum_inf;		//装置功能校验和
	EACH_SELF_CHECK_INF_STRUCT		sharecfg_equ_func_define_sum_inf;		//装置功能校验和
}ALL_SELF_CHECK_SUM_INF_STRUCT;



extern uint32_t __TEXT_START;
extern uint32_t __TEXT_END;
extern uint32_t	__BSS_START;
extern uint32_t	__BSS_END;
extern uint32_t	__RODATA_START;
extern uint32_t	__RODATA_END;


extern WATCHDOG_MONITOR_STRUCT watchdog_monitor;
extern	ALL_SELF_CHECK_SUM_INF_STRUCT		all_self_check_self_sum_inf;

void cal_prog_sum(void);
void init_self_check_prog(void);
void init_all_cfg_struct_sum_prog(void);
void init_prog_sum(uint8 init_prog_sum_ID);
void self_check_all_cfg_struct_sum_main_10s(void);
void watchdog_manage_100ms(void);


void non_init_ram_soe_record(uint8 *p_soe_record, StruTime *p_soe_time);
void input_restart_self_check_time(void);
int8_t self_check_start_info_save(void);
// 复制首个故障参数并启动倒计时；此函数返回，留存提交与软复位在100ms任务到期时执行。
void set_self_restart_flag(uint8 watchdog_src_ID,SELF_WATCHDOG_INF_STRUCT *p_param);
#endif
