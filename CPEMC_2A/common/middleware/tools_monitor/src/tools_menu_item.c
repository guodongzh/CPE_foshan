/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       tools_menu_item.c
 *@brief      调试工具监视功能的固定菜单函数表。
 ******************************************************************************/
#ifdef	WINNT
#include "tools_monitor_private_win.h"
#else
#include "tools_monitor/include/tools_menu_item.h"
#endif
/*
 * 解耦来源：
 *   CPEMC_APP/R5F1/app/app_tools_prog/tools_menu_item.h
 *
 * 该表是调试工具报文菜单号到处理函数的固定映射：[Main][Sub1][Sub2]。
 * 将函数表放到 common 后，工具界面成型后只需要维护这一份规约框架；
 * 不同装置或不同应用分支通过实现同名 input_st_2_tools_* 函数提供具体数据。
 *
 * 注意：
 *   1. common 只持有函数指针表，不访问应用全局变量、不判断应用功能宏；
 *   2. tools_monitor_weak.c 提供 weak 默认实现，用于 lib 独立编译和未实现页面；
 *   3. Core1 应用侧 st_monitor_sub.c、memory_Falsify_prog.c 中的同名强实现会在
 *      链接阶段自动覆盖 weak 默认实现。
 */
//******************[Main][Sub1][Sub2]*********
//	工具菜单与执行程序对应表
// ##################################################################################
handler pToolFunCall[MAX_MAIN_UI_COUNT][MAX_SUB1_UI_COUNT][MAX_SUB2_UI_COUNT] = {
    {
        // Main=1 //通讯
        {
            // Sub1=1 //端口类型分
            input_st_2_tools_comm_1_1_1_ETH,  // sub2=1 以太网
            input_st_2_tools_comm_1_1_2_CAN,  // sub2=2 Can
            input_st_2_tools_comm_1_1_3_FT3,  // sub2=3 FT3
        },
        {
            // Sub1=2 //按插件类型分
            input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP,  // 面板插件
            input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP,  // DI插件
            input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP,  // DO插件
            input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP,  // AI插件
            input_st_2_tools_comm_GooseSub_1_2_5,
            input_st_2_tools_comm_GoosePub_1_2_6,
            input_st_2_tools_comm_SVSub_1_2_7,
            input_st_2_tools_comm_SVPub_1_2_8,
            input_st_2_tools_comm_FT3Sub_1_2_9,
            input_st_2_tools_comm_FT3Pub_1_2_10,
            input_st_2_tools_comm_1_2_X_MMI_DI_DO_AI_OP,  // OP插件操作插件
        },
        {
            // Sub1=3 //can网
            input_st_2_tools_comm_CANMonitor_1_3_1,
            input_st_2_tools_comm_CANSend_1_3_2,
        },
    },
    {
        // Main=2 关键信息
        {
            // Sub1=1 //告警信息
            input_st_2_tools_KeyInf_AlmAll_2_1_X,  // 装置告警信息
            input_st_2_tools_KeyInf_AlmAll_2_1_X,  // 智能终端告警
            input_st_2_tools_KeyInf_AlmAll_2_1_X,  // 合并单元告警
            input_st_2_tools_KeyInf_AlmAll_2_1_X,  // 其它告警
        },
        {
            // Sub1=2
            input_st_2_tools_KeyInf_TestAll_2_2_X,  // 装置调试信息
            input_st_2_tools_KeyInf_TestAll_2_2_X,  // 智能终端调试信息
            input_st_2_tools_KeyInf_TestAll_2_2_X,  // 合并单元调试信息
            input_st_2_tools_KeyInf_TestAll_2_2_X,  // 其它调试信息
        },
        {
            // Sub1=3
            input_st_2_tools_KeyInf_Restart_Inf_2_3_1,  // 装置启动信息
        },
    },
    {
        // Main=3 刻度调整
        {
            // Sub1=1 直流量调整
            input_st_2_DC_Hand_Adj_3_1_1,  // 手动调整
            input_st_2_DC_Auto_Adj_3_1_2,  // 自动调整
        },
        {
            // Sub1=2  交流调整
            input_st_2_AC_Hand_Adj_3_2_1,  // 手动调整
            input_st_2_AC_Auto_Adj_3_2_2,  // 自动调整
        },
        {
            // Sub1=3
            input_temp_report_X_X_X,
        },
    },
    {
        // Main=4 设定
        {
            // Sub1=1
            input_st_2_tools_SettingValues_4_1_X,  // 设定主控的遥信电压，GoosePub端口等
        },
        {
            // Sub1=2
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
        },
        {
            // Sub1=3
            input_temp_report_X_X_X,
        },
    },
    {
        // Main=5	传动
        {
            // Sub1=1
            input_st_2_tools_manual_Control_DO_State_5_1_X,  // 开出传动
        },
        {
            // Sub1=2
            input_temp_report_X_X_X,  // 遥调<暂未使用到>
        },
        {
            // Sub1=3
            input_temp_report_X_X_X,  // 其他命令-装置复归
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
        },
        {
            // Sub1=4
            input_temp_report_X_X_X, // 输入内部命令
        },
    },
    {
        // Main=6	实时信息
        {
            // Sub1=1 开入遥信
            input_st_2_tools_comm_DIState_6_1_X,

        },
        {
            // Sub1=2 开出返校信息
            input_st_2_tools_comm_DoState_6_2_X,
        },
        {
            // Sub1=3 GooseSub信息
            input_st_2_tools_comm_GooseSubinf_6_3_1,
        },
        {
            // Sub1=4 GoosePub信息
            input_st_2_tools_comm_GoosePubinf_6_4_1,
        },
        {
            // Sub1=5	启动继电器状态
            input_st_2_tools_comm_QdState_6_5_1,
        },
        {
            // Sub1=6 //遥测信息
            input_st_2_tools_comm_AIValue_6_6_X,
        },
        {
            // Sub1=7 //本CPU的采集值
            input_st_2_tools_comm_CpuValue_6_7_1,
        },
        {
            // Sub1=8	 采样值
            input_st_2_tools_comm_FT3Sub_Value_6_8_1,	//FT3Sub订阅 采样值
            input_st_2_tools_comm_GethPub_Value_6_8_2,  // 千兆发布 采样值
            input_st_2_tools_comm_FT3Pub_Value_6_8_3,	//FT3Pub发布 采样值
        },
        {
            // Sub1=9 //装置运行信息
            input_st_2_tools_comm_Runinf_6_9_1,
        },
        {
            // Sub1=10 //光功率监视
            input_st_2_tools_comm_Optical_6_10_1,
        },
        {
            // Sub1=11 //操作插件OP
            input_st_2_tools_comm_OPState_6_11_X,
        },
    },
    {
        // Main=7 对时信息
        {
            // Sub1=1
            input_st_2_tools_comm_TimeInf_7_1_1,           // 对时整体信息
            input_st_2_tools_comm_Irigb_bit_inf_7_1_2,     // 对时Bit信息
            input_st_2_tools_comm_Irigb_uint32_inf_7_1_3,  // 对时调试信息
        },
    },
    {
        // Main=8	内存
        {
            // Sub1=1 //调取内存
            input_st_2_tools_upload_memory_content_report_8_X_X,  // 调取一页内存数据
        },
        {
            // Sub1=2
            input_st_2_tools_upload_continue_memory_content_report_8_X_X,  // 连续调取内存
        },
    },
    {
        // Main=9 //报告查询
        {
            // Sub1=1
            input_st_2_tools_report_9_X_X,
        },
        {
            // Sub1=2
            input_st_2_tools_report_9_X_X,
        },
        {
            // Sub1=3
            input_st_2_tools_report_9_X_X,
        },
        {
            // Sub1=4
            input_st_2_tools_report_9_X_X,
        },
        {
            // Sub1=5
            input_st_2_tools_report_9_X_X,
        },
        {
            // Sub1=3
            input_st_2_tools_report_9_X_X,
        },
    },
    {
        // Main=10 //出错信息
        {
            // Sub1=1
            input_st_2_tools_FileErr_inf_10_X_X,  // CFG配置文件出错信息
        },
        {
            // Sub1=2 //CCD出错信息
            input_st_2_tools_FileErr_inf_10_X_X,
        },
        {
            // Sub1=3 //定值出错信息
            input_st_2_tools_FileErr_inf_10_X_X,
        },
        {
            // Sub1=4 //其他出错信息
            input_st_2_tools_FileErr_inf_10_X_X,
        },
    },
    {
        // Main=11	自定义信息
        {
            // Sub1=1
            input_st_2_tools_self_defined_alarm_11_1_1,                     // 告警
            input_st_2_tools_self_defined_equ_func_define_11_1_2,           // equ_func_define-功能投入状态
            input_st_2_tools_self_defined_Macro_define_11_1_3,              // 宏定义状态
            input_st_2_tools_self_defined_st_Logic_define_11_1_4,           // 智能终端逻辑状态
        },
        {
            // Sub1=2 //自检信息
            input_st_2_tools_self_def_self_check_alarm_state_11_2_1,  // 自检告警信息
            input_st_2_tools_self_def_self_check_test_inf_11_2_2,     // 自检调试信息
			input_st_2_tools_self_def_self_time_manage_inf_11_2_3,     //对时管理信息
        },
        {
            // Sub1=4
            input_temp_report_X_X_X,
        },
    },
    {
        // Main=12	装置版本
        {
            // Sub1=1
            input_st_2_tools_prog_ver_report_12_X_X,  // 调取
        },
    },
    {
        // Main=13 FPGA调试信息
        {
            // Sub1=1
            input_FPGA_Gen_Test_inf_13_1_1,  // FPGA通用调试信息
            input_temp_report_X_X_X		
        },
        {
            // Sub1=2
            input_FPGA_Com_all_Inf_13_2_eth_X,  // 各端口以太网通讯信息
            input_temp_report_X_X_X,			
            input_temp_report_X_X_X,			
            input_temp_report_X_X_X,			
            input_temp_report_X_X_X				
        },
        {
            input_CPU_Ret_FPGA_inf_13_3_1,      // FPGA配置周期接口状态
            input_FPGA_2_CPU_PCIe_train_13_3_2, // FPGA PCIe列车监视信息
            input_FPGA_2_CPU_Fast_Portstate_13_3_3, // FPGA索引车快速端口状态监视信息
        },
    },
    {
        // Main=14 //文件传输
        {
            // Sub1=1
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
        },
        {
            // Sub1=2
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
        },
        {
            // Sub1=3
            input_temp_report_X_X_X,
        },
    },
    {
        // Main=15 //用户管理
        {
            // Sub1=1
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
        },
        {
            // Sub1=2
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
            input_temp_report_X_X_X,
        },
        {
            // Sub1=3
            input_temp_report_X_X_X,
        },
    },
};