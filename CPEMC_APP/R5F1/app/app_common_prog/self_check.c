#include "must_all_include.h"

#if ((!(defined	WINNT)) &&(!(defined KAIPU_TEST_MODE)))
	
#include <arm_acle.h>
#include "HwiP_armv7r_fault_record.h"
/* 使用内核已有扩展区，禁止通过增大参数数组越过非初始化RAM记录边界。 */
_Static_assert(SELF_RESTART_APP_PARAM_FIRST_WORD + SELF_RESTART_PARAM_MAX_NUMBER <=
       HWIP_FAULT_APP_DATA_WORD_COUNT, "重启参数超过故障留存区容量");
#endif

WATCHDOG_MONITOR_STRUCT watchdog_monitor;
ALL_SELF_CHECK_SUM_INF_STRUCT		all_self_check_self_sum_inf;
TOTAL_SOE_RECORD_BUFF_STRUCT		Total_Soe_Record_buff;


void init_self_check_prog(void)
{
	memset(&all_self_check_self_sum_inf,0,sizeof(all_self_check_self_sum_inf));
#if	!((defined KAIPU_TEST_MODE)||(defined WINNT))
	init_prog_sum(UNLOADCFG_INIT_PRO_SUM);
#endif
}

// ###########################################################################
//		Watchdog 管理程序区
// ###########################################################################
void watchdog_manage_100ms(void)
{
	if(watchdog_monitor.watchdog_start_flag==SWITCH_ON)
	{
		if(watchdog_monitor.watchdog_start_delay_100ms>0)
		{
			watchdog_monitor.watchdog_start_delay_100ms--;
/*
#if ((defined	WATCHDOG_FUNC) &&(!(defined KAIPU_TEST_MODE))&&(!(defined WINNT)))
            if (watchdog_monitor.watchdog_start_delay_100ms == 0u)
            {
                volatile uint32_t stackSnapshot[HWIP_FAULT_STACK_WORD_COUNT] = {0};
                HwiP_faultRecordCaptureInC(HWIP_FAULT_RECORD_EXCEPTION_LOGIC,
                    (uintptr_t)&stackSnapshot[0],
                    (uint32_t)(uintptr_t)__builtin_return_address(0),
                    __arm_rsr("spsr"));
            }
#endif
*/
		}
	}
//没有启动watchdog 或者 延时没有到则清看门狗
	if((watchdog_monitor.watchdog_start_flag!=SWITCH_ON)||(watchdog_monitor.watchdog_start_delay_100ms!=0))
	{
		wdg_monitor_core1_heartbeat_update();				//Core1清WatchDog
	}
	else{
		 run_led_toggle();  // 快速点运行灯			
	}
}


//填写重启时间
void input_restart_self_check_time(void)
{
uint32	temp_uint32;
UTC_TIME	UtcTime_src = {0}; // 转换接口还读取品质/小数秒，不能使用未初始化字段。
StruTime	StruTime_dest;


	UtcTime_src.utc_secs = gps_sync_inf.Irigb_Clk_Time_Edge.nUTC;		
	
	GooseSub_UtcTime_To_StruTime(&UtcTime_src,&StruTime_dest);

	temp_uint32 = StruTime_dest.Month % 100;
	temp_uint32 = temp_uint32 *100 +(StruTime_dest.Date %100);
	temp_uint32 = temp_uint32 *100 +(StruTime_dest.Hour %100);
	temp_uint32 = temp_uint32 *100 +(StruTime_dest.Min %100);
	temp_uint32 = temp_uint32 *100 +(StruTime_dest.Sec %100);

	all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_CORE1_RESTART_TIME]=temp_uint32;

    // 工具首项仍沿用本次启动5秒时的时间，不能被上一轮故障参数覆盖。
    all_self_check_self_sum_inf.self_restart_test_inf[SELF_CHECK_CORE1_RESTART_TIME] = temp_uint32;

}

#if ((!(defined WINNT )) &&(!(defined	KAIPU_TEST_MODE)))

/** @brief 按故障类型确定参数数量，未知类型不能生成有效启动记录。 */
static uint32 self_restart_param_number(uint32 reason)
{
    switch (reason)
    {
    case WATCHDOG_SRC_UNLOADCFG_PROG_SUM_ERROR:
    case WATCHDOG_SRC_PROG_SUM_ERROR:
    case WATCHDOG_SRC_CONST_DATA_SUM_ERROR:
    case WATCHDOG_SRC_EQU_ALL_SETTING_SUM_ERROR:
    case WATCHDOG_SRC_EQU_G1_CFG_INF_SUM_ERROR:
    case WATCHDOG_SRC_ALL_SRC_SV_CFG_SUM_ERROR:
    case WATCHDOG_SRC_PII_GOOSESUB_SUM_ERROR:
    case WATCHDOG_SRC_PII_GOOSEPUB_SUM_ERROR:
    case WATCHDOG_SRC_EQU_FUNC_DEFINE_SUM_ERROR:
    case WATCHDOG_SRC_SHARECFG_EQU_FUNC_DEFINE_SUM_ERROR:
        return SELF_RESTART_CHECKSUM_PARAM_NUMBER;
    case WATCHDOG_SRC_DATA_ABORT_ERROR:
    case WATCHDOG_SRC_PREFETCH_ABORT_ERROR:
        return SELF_RESTART_ABORT_PARAM_NUMBER;
    case WATCHDOG_SRC_UNDEFINED_ERROR:
    case WATCHDOG_SRC_SVC_ERROR:
        return SELF_RESTART_INSTRUCTION_PARAM_NUMBER;
    case WATCHDOG_SRC_FALSIFY_PROG_RAM:
    case WATCHDOG_SRC_FALSIFY_CONST_RAM:
    case WATCHDOG_SRC_FALSIFY_EQU_CFG_RAM:
    case WATCHDOG_SRC_FALSIFY_GOOSE_CFG_RAM:
    case WATCHDOG_SRC_FALSIFY_SV_CFG_RAM:
    case WATCHDOG_SRC_FALSIFY_SETTING_RAM:
        return SELF_RESTART_FALSIFY_PARAM_NUMBER;
    default:
        return (SELF_RESTART_PARAM_MAX_NUMBER+1);
    }
}

/**
 * @brief 在异常回调中提交重启原因和参数；不打印、不分配、不访问注入地址。
 * @details 逻辑故障使用申请时快照；CPU异常使用框架提供的只读现场，避免旧原因覆盖真异常。
 */
void HwiP_faultRecordAppCallback(
    uintptr_t stackPointer,
    HwiP_FaultRecordExceptionType exceptionType,
    const HwiP_FaultCallbackContext *context,
    volatile HwiP_FaultRecordAppData *applicationData)
{
    uint32 reason;
    uint32 paramCount = 0u;
    uint32 index;
    (void)stackPointer;

    if (applicationData == NULL)
    {
        return;
    }
    applicationData->wordCount = 0u; // 只有类型和参数都完整时才提交应用区。

    if (exceptionType == HWIP_FAULT_RECORD_EXCEPTION_LOGIC)
    {
        reason = watchdog_monitor.watchdog_restart_src;
        paramCount = self_restart_param_number(reason);
        if (((reason < 15u) || (reason > 20u)) &&
            ((paramCount == 0u) ||
             (watchdog_monitor.watchdog_restart_param.param_number != paramCount)))
        {
            return; // 非开普测试模拟故障：启动参数缺失或参数数量不匹配，不记录为有效故障现场。
        }
        for (index = 0u; index < paramCount; index++)
        {
            applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD + index] =
                watchdog_monitor.watchdog_restart_param.param[index];
        }
    }
    else
    {
        switch (exceptionType)
        {
        case HWIP_FAULT_RECORD_EXCEPTION_DATA_ABORT:
            reason = WATCHDOG_SRC_DATA_ABORT_ERROR;
            break;
        case HWIP_FAULT_RECORD_EXCEPTION_PREFETCH_ABORT:
            reason = WATCHDOG_SRC_PREFETCH_ABORT_ERROR;
            break;
        case HWIP_FAULT_RECORD_EXCEPTION_UNDEFINED:
            reason = WATCHDOG_SRC_UNDEFINED_ERROR;
            break;
        case HWIP_FAULT_RECORD_EXCEPTION_SVC:
            reason = WATCHDOG_SRC_SVC_ERROR;
            break;
        default:
            return;
        }
        if (context == NULL)
        {
            return; // 没有框架现场时不能伪造该异常类型所需的参数。
        }
        paramCount = self_restart_param_number(reason);
        // Abort：PC、故障地址、故障状态、SPSR；Undefined/SVC：PC、LR、SPSR。
        applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD] = context->faultPc;
        if ((exceptionType == HWIP_FAULT_RECORD_EXCEPTION_DATA_ABORT) ||
            (exceptionType == HWIP_FAULT_RECORD_EXCEPTION_PREFETCH_ABORT))
        {
            applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD + 1u] = context->faultAddress;
            applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD + 2u] = context->faultStatus;
            applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD + 3u] = context->spsr;
        }
        else
        {
            applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD + 1u] = context->exceptionLr;
            applicationData->words[SELF_RESTART_APP_PARAM_FIRST_WORD + 2u] = context->spsr;
        }
    }

    // 未使用参数清零；魔数和校验和由内核在回调返回后统一提交。
    for (index = SELF_RESTART_APP_PARAM_FIRST_WORD + paramCount;
         index < HWIP_FAULT_APP_DATA_WORD_COUNT; index++)
    {
        applicationData->words[index] = 0u;
    }
    applicationData->words[SELF_RESTART_APP_REASON_WORD] = reason;
    applicationData->words[SELF_RESTART_APP_PARAM_COUNT_WORD] = paramCount;
    applicationData->wordCount = SELF_RESTART_APP_PARAM_FIRST_WORD + paramCount;
}

/** @brief 根据重启原因选择告警正文；旧原因编码保留，未知原因使用通用告警。 */
static uint8 self_restart_alarm_id(uint32 reason)
{
    static const uint8 alarmId[] = {
        FILE_SELFCHECK_ERR_RESTART_OK,
        SELF_RESTART_UNLOADCFG_PROG_SUM_ALM,
        SELF_RESTART_PROG_SUM_ALM,
        SELF_RESTART_CONST_SUM_ALM,
        SELF_RESTART_SETTING_SUM_ALM,
        SELF_RESTART_G1_CFG_SUM_ALM,
        SELF_RESTART_SV_CFG_SUM_ALM,
        SELF_RESTART_GOOSESUB_SUM_ALM,
        SELF_RESTART_GOOSEPUB_SUM_ALM,
        SELF_RESTART_FUNC_SUM_ALM,
        SELF_RESTART_SHARECFG_SUM_ALM,
        SELF_RESTART_DATA_ABORT_ALM,
        SELF_RESTART_PREFETCH_ABORT_ALM,
        SELF_RESTART_UNDEFINED_ALM,
        SELF_RESTART_SVC_ALM,
        SELF_RESTART_FALSIFY_PROG_ALM,
        SELF_RESTART_FALSIFY_CONST_ALM,
        SELF_RESTART_FALSIFY_EQU_CFG_ALM,
        SELF_RESTART_FALSIFY_GOOSE_CFG_ALM,
        SELF_RESTART_FALSIFY_SV_CFG_ALM,
        SELF_RESTART_FALSIFY_SETTING_ALM
    };
    if (reason >= (sizeof(alarmId) / sizeof(alarmId[0])))
    {
        return FILE_SELFCHECK_ERR_RESTART_OK;
    }
    return alarmId[reason];
}

/**
 * @brief 启动5秒时消费上一轮故障记录，生成工具快照和实际原因告警。
 * @details 当前故障类型需要2~4个参数，均能完整装入42字节报告参数栏。
 *          字符串前缀“总数@起始下标:”指明参数顺序，正文由告警序号查Alm_Inf_String。
 */
int8_t self_check_start_info_save(void)
{
    const volatile HwiP_FaultRecord *record = HwiP_faultRecordGet();
    uint32 paramCount = 0u;
    uint32 index;
    uint32 reason;
    uint32 *pTest = all_self_check_self_sum_inf.self_restart_test_inf;
    INPUT_ALM_REPORT_INF_STRUCT alarmInfo;

    if (!HwiP_faultRecordIsValidAt(record) ||
        (record->coreId != 1u) ||
        // 当前校验接口错误时返回非零位图，只有1表示有效，不能当bool判断。
        (HwiP_faultRecordAppDataIsValid(&record->applicationData) != 1u))
    {
        return -1;
    }

    // 原因决定所需参数数量；拒绝旧布局、未知类型和参数数量不匹配的记录。
    reason = record->applicationData.words[SELF_RESTART_APP_REASON_WORD];
    paramCount = self_restart_param_number(reason);
    if ((paramCount > SELF_RESTART_PARAM_MAX_NUMBER) ||
        (record->applicationData.words[SELF_RESTART_APP_PARAM_COUNT_WORD] != paramCount) ||
        (record->applicationData.wordCount != SELF_RESTART_APP_PARAM_FIRST_WORD + paramCount))
    {
        return -2;
    }

    // 仅更新工具快照，不恢复看门狗启动标志，以免启动后重复触发复位。
    for (index = 1u; index < SELF_RESTART_TEST_WORD_NUMBER; index++)
    {
        pTest[index] = 0u;
    }
    pTest[1] = reason;
    pTest[2] = paramCount;
    for (index = 0u; index < paramCount; index++)
    {
        pTest[3u + index] = record->applicationData.words[SELF_RESTART_APP_PARAM_FIRST_WORD + index];
    }

    alarmInfo.Alm_ID = self_restart_alarm_id(reason);
    alarmInfo.Alm_new_state = 1u;
    {
        int8 reportParam[42] = {0};
        uint32 used = 0u;
        for (index = 0u; index < paramCount; index++)
        {
            used += (uint32)snprintf((char *)&reportParam[used], sizeof(reportParam),
                                    "%s%08X", (index == 0u) ? "" : " ",
                                    (unsigned)pTest[3u + index]);
        }
        Input_Alm_Report_Save_Flash(&alarmInfo, reportParam);
    }

    // 沿用已有入队后消费规则；主循环负责上送告警和最终Flash存盘。
    HwiP_faultRecordClear();
    return 1;
}

/**
 * @brief 快照首个逻辑故障的原因/参数，再由100ms任务延时约3秒提交留存并热复位。
 * @details 不保留调用者指针；参数数量必须符合故障类型，拒绝缺失或不匹配参数。
 */
void set_self_restart_flag(uint8 watchdog_src_ID, SELF_WATCHDOG_INF_STRUCT *p_param)
{
#ifdef WATCHDOG_FUNC
    uint32 index;
    uint32 paramCount = self_restart_param_number(watchdog_src_ID);
    if (watchdog_monitor.watchdog_start_flag == SWITCH_ON)
    {
        return; // 保留首个故障，不允许后续检测覆盖参数或反复重置倒计时。
    }
    if ((paramCount > SELF_RESTART_PARAM_MAX_NUMBER) || (p_param == NULL) || (p_param->param_number != paramCount))
    {
        return; // 不启动无法形成完整故障记录的复位申请。
    }
    for (index = 0u; index < SELF_RESTART_PARAM_MAX_NUMBER; index++)
    {
        watchdog_monitor.watchdog_restart_param.param[index] =
            (index < paramCount) ? p_param->param[index] : 0u;
    }
    watchdog_monitor.watchdog_restart_param.param_number = paramCount;
    watchdog_monitor.watchdog_restart_src = watchdog_src_ID;
    watchdog_monitor.watchdog_start_delay_100ms = SELF_RESTART_DELAY_100MS;
    watchdog_monitor.watchdog_start_flag = SWITCH_ON; // 参数全部就绪后再开启倒计时。
#else
    (void)watchdog_src_ID;
    (void)p_param;
#endif
}

// ####################################################################################
//		自检程序区
// ####################################################################################
//初始化计算程序校验和
void init_prog_sum(uint8 init_prog_sum_ID)
{
uint32	*p_prog;
uint32	sum;
uint32	loop_i;
SELF_WATCHDOG_INF_STRUCT	self_watchdog_inf;

	memset((char *)&self_watchdog_inf,0,sizeof(self_watchdog_inf));
	if(init_prog_sum_ID == UNLOADCFG_INIT_PRO_SUM){
		all_self_check_self_sum_inf.prog_sum_inf.prog_start = (uint32)&__TEXT_START;
		all_self_check_self_sum_inf.prog_sum_inf.prog_end = (uint32)&__TEXT_END;
		all_self_check_self_sum_inf.prog_sum_inf.prog_total_len = (all_self_check_self_sum_inf.prog_sum_inf.prog_end-all_self_check_self_sum_inf.prog_sum_inf.prog_start)/sizeof(uint32);
	}
	sum =0;
	p_prog =(uint32 *)all_self_check_self_sum_inf.prog_sum_inf.prog_start;
	for(loop_i=0;loop_i<all_self_check_self_sum_inf.prog_sum_inf.prog_total_len;loop_i++){
		sum = sum+(*p_prog);
		p_prog++;
	}
//程序刚进入
	if(init_prog_sum_ID == UNLOADCFG_INIT_PRO_SUM){
		all_self_check_self_sum_inf.prog_sum_inf.unloadcfg_init_prog_sum = sum;
		all_self_check_self_sum_inf.prog_sum_inf.init_prog_sum = all_self_check_self_sum_inf.prog_sum_inf.unloadcfg_init_prog_sum;
	}
//程序初始化完毕
	if(init_prog_sum_ID == LOADCFG_INIT_PRO_SUM){
		all_self_check_self_sum_inf.prog_sum_inf.init_prog_sum= sum;
	}
//判断初始化阶段程序是否被篡改
	if(all_self_check_self_sum_inf.prog_sum_inf.init_prog_sum != all_self_check_self_sum_inf.prog_sum_inf.unloadcfg_init_prog_sum){
		all_self_check_self_sum_inf.prog_sum_inf.loadcfg_sum_error_flag = TRUE;
		all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_CORE1_RAM_PROG_SUM_INIT_ERR_ALM);
		// 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
		self_watchdog_inf.param_number = 2u;
		self_watchdog_inf.param[0] = all_self_check_self_sum_inf.prog_sum_inf.unloadcfg_init_prog_sum;
		self_watchdog_inf.param[1] = all_self_check_self_sum_inf.prog_sum_inf.init_prog_sum;
		set_self_restart_flag(WATCHDOG_SRC_UNLOADCFG_PROG_SUM_ERROR,&self_watchdog_inf); 
	}
	all_self_check_self_sum_inf.prog_sum_inf.cal_sum=0;
	all_self_check_self_sum_inf.prog_sum_inf.cal_len=0;
	all_self_check_self_sum_inf.prog_sum_inf.sum_error_number=0;
	all_self_check_self_sum_inf.prog_sum_inf.p_prog_sum=(uint32 *)all_self_check_self_sum_inf.prog_sum_inf.prog_start;
}

//程序长度为 494688/(32*4)=3864次 =9秒
void cal_prog_sum(void)
{
uint32	loop_i;
uint8	prog_end_flag;
SELF_WATCHDOG_INF_STRUCT	self_watchdog_inf;

	memset((char *)&self_watchdog_inf,0,sizeof(self_watchdog_inf));
	prog_end_flag = 0;
	for(loop_i=0;loop_i<32;loop_i++){
		all_self_check_self_sum_inf.prog_sum_inf.cal_sum=all_self_check_self_sum_inf.prog_sum_inf.cal_sum +(*all_self_check_self_sum_inf.prog_sum_inf.p_prog_sum);
		all_self_check_self_sum_inf.prog_sum_inf.p_prog_sum++;
		all_self_check_self_sum_inf.prog_sum_inf.cal_len++;
		if(all_self_check_self_sum_inf.prog_sum_inf.cal_len>=all_self_check_self_sum_inf.prog_sum_inf.prog_total_len){
			prog_end_flag =SWITCH_ON;			
			break;
		}
	}

	if(prog_end_flag==SWITCH_ON){			//计算到程序最后
		all_self_check_self_sum_inf.self_check_test_inf[SELF_CHECK_CORE1_RAM_PROG_CAL_SUM]=all_self_check_self_sum_inf.prog_sum_inf.cal_sum;
		if(all_self_check_self_sum_inf.prog_sum_inf.cal_sum!=all_self_check_self_sum_inf.prog_sum_inf.init_prog_sum){		//校验和出错
			all_self_check_self_sum_inf.prog_sum_inf.sum_error_number++;				//次数+1
			if(all_self_check_self_sum_inf.prog_sum_inf.sum_error_number>MAX_WATCHDOG_ERR_NUMBER){
				// 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
				self_watchdog_inf.param_number = 2u;
				self_watchdog_inf.param[0] = all_self_check_self_sum_inf.prog_sum_inf.init_prog_sum;
				self_watchdog_inf.param[1] = all_self_check_self_sum_inf.prog_sum_inf.cal_sum;
				set_self_restart_flag(WATCHDOG_SRC_PROG_SUM_ERROR,&self_watchdog_inf);				//装置重启	
				all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_CORE1_RAM_PROG_SUM_ERR_ALM);				
			}
		}
		else{
			all_self_check_self_sum_inf.prog_sum_inf.sum_error_number=0;
		}
//重新开始
		all_self_check_self_sum_inf.prog_sum_inf.cal_sum=0;			//已计算校验和
		all_self_check_self_sum_inf.prog_sum_inf.cal_len=0;			//已计算的长度 
		all_self_check_self_sum_inf.prog_sum_inf.p_prog_sum=(uint32 *)all_self_check_self_sum_inf.prog_sum_inf.prog_start;		//正在计算程序指针
	}
}

uint32  cal_self_check_sum(uint32 *p_check_content,uint32 len_32)
{
uint32  cal_sum;
uint32  *p_uint32;
uint32  loop_i;

    cal_sum = 0;
    p_uint32 = p_check_content;
    for(loop_i=0;loop_i<len_32;loop_i++)
    {
        cal_sum += *p_uint32;
        p_uint32 ++;
    }
    return cal_sum;
}

//初始化各配置机构体的校验和
void init_all_cfg_struct_sum_prog(void)
{
uint32  len32;
uint32  *p_check_content_uint32;
uint32  start_addr;
uint32  end_addr;


//常数项校验和
    p_check_content_uint32 = (uint32 *)&__RODATA_START;
    start_addr=(uint32)&__RODATA_START;
    end_addr=(uint32)&__RODATA_END;
    len32 =end_addr - start_addr;
    len32 = (len32 + 3) /4;
    all_self_check_self_sum_inf.const_data_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.const_data_sum_inf.sum_err_number=0;

//定值校验和
    p_check_content_uint32 = (uint32 *)&Equ_all_Setting;
    len32 = (sizeof(Equ_all_Setting) +3 )/4;
    all_self_check_self_sum_inf.Equ_all_setting_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.Equ_all_setting_sum_inf.sum_err_number=0;


//G1.cfg装置配置校验和
    p_check_content_uint32 = (uint32 *)&Equ_G1_cfg_inf;
    len32 = (sizeof(Equ_G1_cfg_inf) +3 )/4;
    all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.sum_err_number=0;

//equ_func_define配置校验和
    p_check_content_uint32 = (uint32 *)&equ_func_define;
    len32 = (sizeof(equ_func_define) +3 )/4;
    all_self_check_self_sum_inf.equ_func_define_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.equ_func_define_sum_inf.sum_err_number=0;

    //sharecfg_equ_func_define配置校验和
#ifdef PSCODE_FUNC_RUN
    p_check_content_uint32 = (uint32 *)&sharecfg_equ_func_define;
    len32 = (sizeof(sharecfg_equ_func_define) +3 )/4;
    all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.sum_err_number=0;
#endif

#ifdef  ETH_MONITOR_SV_PUB_FUNC_RUN
//SV来源配置校验和
    p_check_content_uint32 = (uint32 *)&all_Src_SV_cfg;
    len32 = (sizeof(all_Src_SV_cfg) +3 )/4;
    all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.sum_err_number=0;
#endif

#ifdef  GOOSESUB_FUNC_RUN
//GooseSub配置校验和
    p_check_content_uint32 = (uint32 *)&pii_gooseSub;
    len32 = (sizeof(pii_gooseSub) +3 )/4;
    all_self_check_self_sum_inf.pii_gooseSub_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.pii_gooseSub_sum_inf.sum_err_number=0;
#endif

#ifdef  GOOSEPUB_FUNC_RUN
//GoosePub配置校验和
    p_check_content_uint32 = (uint32 *)&pii_goosePub;
    len32 = (sizeof(pii_goosePub) +3 )/4;
    all_self_check_self_sum_inf.pii_goosePub_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
    all_self_check_self_sum_inf.pii_goosePub_sum_inf.sum_err_number=0;
#endif
}


//检查各结构校验和
void self_check_all_cfg_struct_sum_main_10s(void)
{
static uint32  item_ID=0;
uint32  cal_sum32;
uint32  *p_check_content_uint32;
uint32  len32;
SELF_WATCHDOG_INF_STRUCT    self_watchdog_inf;
uint32  Equ_alm_bit_map;
uint32  start_addr;
uint32  end_addr;


    Equ_alm_bit_map=(1<<EQU_ALARM_ST_FILE_CCD_ERROR) |(1<<EQU_ALARM_ST_FILE_CFG_ERROR);
    Equ_alm_bit_map |=(1<<EQU_ALARM_ST_SETTING_ERR_ALM) | (1<<EQU_ALARM_ST_OTHER_ERR_ALM);

    if((tools_monitor_run_inf.base.Equ_alarm_state_flag & Equ_alm_bit_map)!=0){          //配置文件出错，不检查校验和
        return;
    }

    if(watchdog_monitor.watchdog_start_flag==SWITCH_ON)                //已启动Watchdog,则不再检查
    {
        return;
    }

    memset((char *)&self_watchdog_inf,0,sizeof(self_watchdog_inf));

    item_ID++;
    switch(item_ID)
    {
		case	1:			//常数区
			p_check_content_uint32 = (uint32 *)&__RODATA_START;
			start_addr=(uint32)&__RODATA_START;
			end_addr=(uint32)&__RODATA_END;
			len32 =end_addr - start_addr;
			len32 = (len32 + 3) /4;

            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.const_data_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.const_data_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.const_data_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.const_data_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_CONST_DATA_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_CONST_DATA_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.const_data_sum_inf.sum_err_number=0;
            }
			break;
		case	2:			//定值校验和
			p_check_content_uint32 = (uint32 *)&Equ_all_Setting;
            len32 = (sizeof(Equ_all_Setting) +3 )/4;
            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.Equ_all_setting_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.Equ_all_setting_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.Equ_all_setting_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.Equ_all_setting_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_EQU_ALL_SETTING_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_EQU_ALL_SETTING_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.Equ_all_setting_sum_inf.sum_err_number=0;
            }
            break;
        case    3:                  //G1.cfg装置配置校验和
            p_check_content_uint32 = (uint32 *)&Equ_G1_cfg_inf;
            len32 = (sizeof(Equ_G1_cfg_inf) +3 )/4;
            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_EQU_G1_CFG_INF_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_EQU_G1_CFG_INF_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.Equ_G1_cfg_inf_sum_inf.sum_err_number=0;
            }
            break;
		case	4:					//功能结构体equ_func_define
            p_check_content_uint32 = (uint32 *)&equ_func_define;
            len32 = (sizeof(equ_func_define) +3 )/4;
            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.equ_func_define_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.equ_func_define_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.equ_func_define_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.equ_func_define_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_EQU_FUNC_DEFINE_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_EQU_FUNC_DEFINE_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.equ_func_define_sum_inf.sum_err_number=0;
            }
            break;
        case 5:                            //功能结构体sharecfg_equ_func_define
#ifdef PSCODE_FUNC_RUN
                    p_check_content_uint32 = (uint32 *)&sharecfg_equ_func_define;
                    len32 = (sizeof(sharecfg_equ_func_define) +3 )/4;
                    cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
                    if(cal_sum32!= all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.cal_sum)
                    {
                        all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.sum_err_number++;
                        if(all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                        {
                            // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                            self_watchdog_inf.param_number = 2u;
                            self_watchdog_inf.param[0] = all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.cal_sum;
                            self_watchdog_inf.param[1] = cal_sum32;
                            set_self_restart_flag(WATCHDOG_SRC_SHARECFG_EQU_FUNC_DEFINE_SUM_ERROR,&self_watchdog_inf);              //装置重启
                            all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_SHARECFG_EQU_FUNC_DEFINE_SUM_ERR_ALM);
                        }
                    }
                    else{
                        all_self_check_self_sum_inf.sharecfg_equ_func_define_sum_inf.sum_err_number=0;
                    }
#endif
                    break;
        case    6:                  //SV来源配置校验和
#ifdef  GETH_SV_PUB_FUNC_RUN
			if(tools_monitor_run_inf.all_Src_SV_cfg_param_change_flag==SWITCH_ON)
			{
				tools_monitor_run_inf.all_Src_SV_cfg_param_change_flag=0;			//重新计算all_Src_SV_cfg校验和
				p_check_content_uint32 = (uint32 *)&all_Src_SV_cfg;
				len32 = (sizeof(all_Src_SV_cfg) +3 )/4;
				all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.cal_sum = cal_self_check_sum(p_check_content_uint32,len32);
				all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.sum_err_number=0;
				break;
			}
            p_check_content_uint32 = (uint32 *)&all_Src_SV_cfg;
            len32 = (sizeof(all_Src_SV_cfg) +3 )/4;
            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_ALL_SRC_SV_CFG_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_ALL_SRC_SV_CFG_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.all_Src_SV_cfg_sum_inf.sum_err_number=0;
            }
#endif
            break;
        case    7:                  //GooseSub配置校验和
#ifdef  GOOSESUB_FUNC_RUN
            p_check_content_uint32 = (uint32 *)&pii_gooseSub;
            len32 = (sizeof(pii_gooseSub) +3 )/4;
            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.pii_gooseSub_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.pii_gooseSub_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.pii_gooseSub_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.pii_gooseSub_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_PII_GOOSESUB_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_PII_GOOSESUB_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.pii_gooseSub_sum_inf.sum_err_number=0;
            }
#endif
            break;
        case    8:                  //GoosePub配置校验和
#ifdef  GOOSEPUB_FUNC_RUN
            p_check_content_uint32 = (uint32 *)&pii_goosePub;
            len32 = (sizeof(pii_goosePub) +3 )/4;
            cal_sum32=cal_self_check_sum(p_check_content_uint32,len32);
            if(cal_sum32!= all_self_check_self_sum_inf.pii_goosePub_sum_inf.cal_sum)
            {
                all_self_check_self_sum_inf.pii_goosePub_sum_inf.sum_err_number++;
                if(all_self_check_self_sum_inf.pii_goosePub_sum_inf.sum_err_number>=MAX_WATCHDOG_ERR_NUMBER)
                {
                    // 快照故障时比较的基准值和实际值，避免倒计时内重算覆盖。
                    self_watchdog_inf.param_number = 2u;
                    self_watchdog_inf.param[0] = all_self_check_self_sum_inf.pii_goosePub_sum_inf.cal_sum;
                    self_watchdog_inf.param[1] = cal_sum32;
                    set_self_restart_flag(WATCHDOG_SRC_PII_GOOSEPUB_SUM_ERROR,&self_watchdog_inf);              //装置重启
                    all_self_check_self_sum_inf.self_check_alarm_state_flag |=(1<<SELF_CHECK_PII_GOOSEPUB_SUM_ERR_ALM);
                }
            }
            else{
                all_self_check_self_sum_inf.pii_goosePub_sum_inf.sum_err_number=0;
            }
#endif
            break;
        default:
            item_ID=0;
            break;
    }
}



// ##################################################################################
// soe录波
void non_init_ram_soe_record(uint8 *p_soe_record, StruTime *p_soe_time)
{
EACH_SOE_RECORD_RAM_STRUCT	*p_each_soe_record_ram;
GOOSESUB_SOE_RECORD_STRUCT	*p_GooseSub_Soe_Record;
uint32	temp_uint32;

    if(Total_Soe_Record_buff.Soe_Record_inf_flag != TOTAL_SOE_RECORD_INF_FLAG){			//以前没有录波
		Total_Soe_Record_buff.Soe_Record_inf_flag = TOTAL_SOE_RECORD_INF_FLAG;		//置标志
		Total_Soe_Record_buff.Current_Soe_ID=0;
		Total_Soe_Record_buff.Total_Soe_ID=0;
    }
    else {
		Total_Soe_Record_buff.Current_Soe_ID++;
		Total_Soe_Record_buff.Current_Soe_ID &=MAX_SOE_RECORD_NUMBER;
		Total_Soe_Record_buff.Total_Soe_ID++;
    }
	p_GooseSub_Soe_Record =(GOOSESUB_SOE_RECORD_STRUCT *)p_soe_record;
    p_each_soe_record_ram=&Total_Soe_Record_buff.Soe_Record_Ram[Total_Soe_Record_buff.Current_Soe_ID];
//填写报告
    p_each_soe_record_ram->soe_record_flag =EACH_SOE_RECORD_FLAG;
    p_each_soe_record_ram->soe_ID=Total_Soe_Record_buff.Total_Soe_ID;
    p_each_soe_record_ram->soe_type=p_GooseSub_Soe_Record->soe_type;

    p_each_soe_record_ram->year= p_soe_time->Year;
    p_each_soe_record_ram->mon =p_soe_time->Month;
    p_each_soe_record_ram->date=p_soe_time->Date ;
    p_each_soe_record_ram->hour=p_soe_time->Hour;
    p_each_soe_record_ram->minute =p_soe_time->Min;
    p_each_soe_record_ram->second =p_soe_time->Sec;
	temp_uint32=p_soe_time->uSec_100 *100;					//转换为us数
    p_each_soe_record_ram->ms = temp_uint32 / 1000;
    p_each_soe_record_ram->us=temp_uint32 % 1000;

    p_each_soe_record_ram->data_flag =0xaaaaaaaa;				//数据标志

    memcpy((int8*)&p_each_soe_record_ram->record_value_union.gooseSub_soe_record,(int8*)p_soe_record,sizeof(GOOSESUB_SOE_RECORD_STRUCT));

}
#else
void non_init_ram_soe_record(uint8 *p_soe_record, StruTime *p_soe_time)
{

}
#endif


