
#ifndef _EQU_FACTORY_VER_H_
#define _EQU_FACTORY_VER_H_    1

// ############################################################
//		对内版本信息
// ############################################################

// ###########################################################
//			过程层装置统一版本号和日期
// ###########################################################
#define PROCESS_LEVEL_UNIFY_VER			1003 // 从1000开始
#define PROCESS_LEVEL_UNIFY_YEAR		2026  // 年
#define PROCESS_LEVEL_UNIFY_DATE		1107   // 月+日
// ########################################################
//					实际版本号 制造编码
// ########################################################
//const char MAINCTRL_CORE1_VER_CODE[8] = "Core1";  // 主控程序描述符

#define MAINCTRL_CORE1_YEAR  APP_BUILD_YEAR              // 主控程序年
#define MAINCTRL_CORE1_MONTH APP_BUILD_MONTH             // 主控程序月
#define MAINCTRL_CORE1_DATE  APP_BUILD_DAY              // 主控程序日

#define TEMP_FPGA_YEAR		26	//年
#define TEMP_FPGA_MONTH	    5	//月
#define TEMP_FPGA_DATE		28	//日

#define MAINCTRL_CORE1_CRC_H     0xB2				//主控程序CRC高
#define MAINCTRL_CORE1_CRC_L     0x96				//主控程序CRC低




#endif