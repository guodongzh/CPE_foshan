
#ifndef _EQU_USER_VER_H_
#define _EQU_USER_VER_H_    1

// ############################################################
//		对外版本信息
// ############################################################
// 对外版本号，除送检外，固定后不可更改
//主控CPU的版本信息

#define KAIPU_MAIN_CTRL_CORE0_YEAR		26	//年
#define KAIPU_MAIN_CTRL_CORE0_MONTH		10	//月
#define KAIPU_MAIN_CTRL_CORE0_DATE		27	//日

#define KAIPU_MAIN_CTRL_CORE0_PROG_VER_H     1					//版本高
#define KAIPU_MAIN_CTRL_CORE0_PROG_VER_L     1					//版本低
#define KAIPU_MAIN_CTRL_CORE0_PROG_CRC		 0xE74F				// 软件版本CRC

#define KAIPU_MAIN_CTRL_CORE1_YEAR		26	//年
#define KAIPU_MAIN_CTRL_CORE1_MONTH		10	//月
#define KAIPU_MAIN_CTRL_CORE1_DATE		27	//日

#define KAIPU_MAIN_CTRL_CORE1_PROG_VER_H     1					//版本高
#define KAIPU_MAIN_CTRL_CORE1_PROG_VER_L     1					//版本低
#define KAIPU_MAIN_CTRL_CORE1_PROG_CRC		 0xD29B				// 软件版本CRC

//FPGA的版本信息
#define KAIPU_FPGA_YEAR		26	//年
#define KAIPU_FPGA_MONTH	8	//月
#define KAIPU_FPGA_DATE		21	//日

#define KAIPU_FPGA_PROG_VER_H     1					//版本高
#define KAIPU_FPGA_PROG_VER_L     0					//版本低
#define KAIPU_FPGA_PROG_CRC		 0x327C				// 软件版本CRC

//DI版本信息
#define KAIPU_DI_YEAR		26	//年
#define KAIPU_DI_MONTH		7	//月
#define KAIPU_DI_DATE		15	//日

#define KAIPU_DI_PROG_VER_H     1	//版本高
#define KAIPU_DI_PROG_VER_L     0	//版本低
#define KAIPU_DI_PROG_CRC		    0x2A7B  // 软件版本CRC


//DO版本信息
#define KAIPU_DO_YEAR		26	//年
#define KAIPU_DO_MONTH		6	//月
#define KAIPU_DO_DATE		2	//日

#define KAIPU_DO_PROG_VER_H     1		//版本高
#define KAIPU_DO_PROG_VER_L     0		//版本低
#define KAIPU_DO_PROG_CRC		    0x36A9  // 软件版本CRC
			
//AI版本信息
#define KAIPU_AI_YEAR		26	//年
#define KAIPU_AI_MONTH		8	//月
#define KAIPU_AI_DATE		5	//日

#define KAIPU_AI_PROG_VER_H     1					//版本高
#define KAIPU_AI_PROG_VER_L     0					//版本低
#define KAIPU_AI_PROG_CRC		    0x58BE  // 软件版本CRC


//OP版本信息
#define KAIPU_OP_YEAR		26	//年
#define KAIPU_OP_MONTH		8	//月
#define KAIPU_OP_DATE		24	//日

#define KAIPU_OP_PROG_VER_H     1	//版本高
#define KAIPU_OP_PROG_VER_L     0	//版本低
#define KAIPU_OP_PROG_CRC		    0x2785  // 软件版本CRC


#endif