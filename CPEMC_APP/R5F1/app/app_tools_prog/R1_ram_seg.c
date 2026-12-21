#include "../app_common_prog/must_all_include.h"

// 链接器导出的符号在 C 里其实就是个“没有存储的变量名”，所以可以用extern声明，但不能给他们赋值
// 这些符号的值就是地址
#ifndef WINNT
	#ifdef	CPU_PLATFORM_TI6442
extern uint32_t __TEXT_START;
extern uint32_t __TEXT_END;
extern uint32_t __RODATA_START;
extern uint32_t __RODATA_END;
extern uint32_t __DATA_START;
extern uint32_t __DATA_END;
extern uint32_t __BSS_START;
extern uint32_t __BSS_END;
extern uint32_t __SYSMEM_START;
extern uint32_t __SYSMEM_END;
extern uint32_t __MAIN_STACK_START;
extern uint32_t __MAIN_STACK_END;
extern uint32_t __IRQ_STACK_START;
extern uint32_t __IRQ_STACK_END;
extern uint32_t __SVC_STACK_START;
extern uint32_t __SVC_STACK_END;
extern uint32_t __ABORT_STACK_START;
extern uint32_t __ABORT_STACK_END;
extern uint32_t __UNDEFINED_STACK_START;
extern uint32_t __UNDEFINED_STACK_END;
extern uint32_t __BSS_SOFTVER_SHARED_START;
extern uint32_t __BSS_SOFTVER_SHARED_END;
extern uint32_t __BSS_ANALOG_SHARED_START;
extern uint32_t __BSS_ANALOG_SHARED_END;
extern uint32_t __BSS_FLAG_SHARED_START;
extern uint32_t __BSS_FLAG_SHARED_END;
extern uint32_t __BSS_INIT_PARAM_START;
extern uint32_t __BSS_INIT_PARAM_END;
extern uint32_t __COMM_FUNC_SHM_START;
extern uint32_t __COMM_FUNC_SHM_END;
extern uint32_t __R1_CFG_PRASE_INFO_START;
extern uint32_t __R1_CFG_PRASE_INFO_END;
extern uint32_t __IRIGB_SHM_START;
extern uint32_t __IRIGB_SHM_END;
extern uint32_t __FPGA_MONITOR_SHM_START;
extern uint32_t __FPGA_MONITOR_SHM_END;
extern uint32_t __WDG_SHM_START;
extern uint32_t __WDG_SHM_END;
extern uint32_t __R1_IPC_DATA_DRV_START;
extern uint32_t __R1_IPC_DATA_DRV_END;
extern uint32_t __PCIE_IB_START;
extern uint32_t __PCIE_IB_END;
extern uint32_t __IPC_SHM_INFO_START;
extern uint32_t __IPC_SHM_INFO_END;
extern uint32_t __RX_ENETQUE_START;
extern uint32_t __RX_ENETQUE_END;
extern uint32_t __R1_TX_RO_ENETQUE_START;
extern uint32_t __R1_TX_RO_ENETQUE_END;
extern uint32_t __RX_CAN_QUE_START;
extern uint32_t __RX_CAN_QUE_END;
extern uint32_t __RX_CAN_REG_QUE_START;
extern uint32_t __RX_CAN_REG_QUE_END;
extern uint32_t __R0_TX_R1_CANQUE_START;
extern uint32_t __R0_TX_R1_CANQUE_END;

// ZYNQ的RAM范围
const CPU_RAM_ADDR_STRUCT TI6442_ram_addr_c1 = {
    .RamNum = 27,
    // text段
    .each_ram_addr[0].start_addr = (uint32_t)&__TEXT_START,
    .each_ram_addr[0].end_addr   = (uint32_t)&__TEXT_END,
    // rodata段
    .each_ram_addr[1].start_addr = (uint32_t)&__RODATA_START,
    .each_ram_addr[1].end_addr   = (uint32_t)&__RODATA_END,
    // data段
    .each_ram_addr[2].start_addr = (uint32_t)&__DATA_START,
    .each_ram_addr[2].end_addr   = (uint32_t)&__DATA_END,
    // bss段
    .each_ram_addr[3].start_addr = (uint32_t)&__BSS_START,
    .each_ram_addr[3].end_addr   = (uint32_t)&__BSS_END,
    // 堆
    .each_ram_addr[4].start_addr = (uint32_t)&__SYSMEM_START,
    .each_ram_addr[4].end_addr   = (uint32_t)&__SYSMEM_END,
    // 栈
    .each_ram_addr[5].start_addr = (uint32_t)&__MAIN_STACK_START,
    .each_ram_addr[5].end_addr   = (uint32_t)&__MAIN_STACK_END,
    // 异常模式栈-IRQ：用于处理中断
    .each_ram_addr[6].start_addr = (uint32_t)&__IRQ_STACK_START,
    .each_ram_addr[6].end_addr   = (uint32_t)&__IRQ_STACK_END,
    // 异常模式栈-SVC：用于系统调用或操作系统内核
    .each_ram_addr[7].start_addr = (uint32_t)&__SVC_STACK_START,
    .each_ram_addr[7].end_addr   = (uint32_t)&__SVC_STACK_END,
    // 异常模式栈-ABORT：用于访问异常
    .each_ram_addr[8].start_addr = (uint32_t)&__ABORT_STACK_START,
    .each_ram_addr[8].end_addr   = (uint32_t)&__ABORT_STACK_END,
    // 异常模式栈-UNDEFINED：用于执行未定义指令异常
    .each_ram_addr[9].start_addr = (uint32_t)&__UNDEFINED_STACK_START,
    .each_ram_addr[9].end_addr   = (uint32_t)&__UNDEFINED_STACK_END,
    // 用于各核软件版本信息
    .each_ram_addr[10].start_addr = (uint32_t)&__BSS_SOFTVER_SHARED_START,
    .each_ram_addr[10].end_addr   = (uint32_t)&__BSS_SOFTVER_SHARED_END,
    // 用于模拟量信息
    .each_ram_addr[11].start_addr = (uint32_t)&__BSS_ANALOG_SHARED_START,
    .each_ram_addr[11].end_addr   = (uint32_t)&__BSS_ANALOG_SHARED_END,

    // R核间用于驱动(Flash/PCIe/E2PROM)初始化完成的共享标志位区域
    .each_ram_addr[12].start_addr = (uint32_t)&__BSS_FLAG_SHARED_START,
    .each_ram_addr[12].end_addr   = (uint32_t)&__BSS_FLAG_SHARED_END,
    // 用于R1核SPI配置周期系统配置参数共享区域
    .each_ram_addr[13].start_addr = (uint32_t)&__BSS_INIT_PARAM_START,
    .each_ram_addr[13].end_addr   = (uint32_t)&__BSS_INIT_PARAM_END,

    .each_ram_addr[14].start_addr = (uint32_t)&__COMM_FUNC_SHM_START,
    .each_ram_addr[14].end_addr   = (uint32_t)&__COMM_FUNC_SHM_END,

    .each_ram_addr[15].start_addr = (uint32_t)&__R1_CFG_PRASE_INFO_START,
    .each_ram_addr[15].end_addr   = (uint32_t)&__R1_CFG_PRASE_INFO_END,

    .each_ram_addr[16].start_addr = (uint32_t)&__IRIGB_SHM_START,
    .each_ram_addr[16].end_addr   = (uint32_t)&__IRIGB_SHM_END,

    .each_ram_addr[17].start_addr = (uint32_t)&__FPGA_MONITOR_SHM_START,
    .each_ram_addr[17].end_addr   = (uint32_t)&__FPGA_MONITOR_SHM_END,

    .each_ram_addr[18].start_addr = (uint32_t)&__WDG_SHM_START,
    .each_ram_addr[18].end_addr   = (uint32_t)&__WDG_SHM_END,

    .each_ram_addr[19].start_addr = (uint32_t)&__R1_IPC_DATA_DRV_START,
    .each_ram_addr[19].end_addr   = (uint32_t)&__R1_IPC_DATA_DRV_END,

    // R核PCIe列车区域
    .each_ram_addr[20].start_addr = (uint32_t)&__PCIE_IB_START,
    .each_ram_addr[20].end_addr   = (uint32_t)&__PCIE_IB_END,
    // 以太网/CAN网核间通信辅助信息区域
    .each_ram_addr[21].start_addr = (uint32_t)&__IPC_SHM_INFO_START,
    .each_ram_addr[21].end_addr   = (uint32_t)&__IPC_SHM_INFO_END,
    // 以太网接收报文共享内存队列
    .each_ram_addr[22].start_addr = (uint32_t)&__RX_ENETQUE_START,
    .each_ram_addr[22].end_addr   = (uint32_t)&__RX_ENETQUE_END,
    // R1->R0的以太网发送队列
    .each_ram_addr[23].start_addr = (uint32_t)&__R1_TX_RO_ENETQUE_START,
    .each_ram_addr[23].end_addr   = (uint32_t)&__R1_TX_RO_ENETQUE_END,
    // can接收报文共享内存队列
    .each_ram_addr[24].start_addr = (uint32_t)&__RX_CAN_QUE_START,
    .each_ram_addr[24].end_addr   = (uint32_t)&__RX_CAN_QUE_END,
    // can寄存器区域<FPGA循环上送>
    .each_ram_addr[25].start_addr = (uint32_t)&__RX_CAN_REG_QUE_START,
    .each_ram_addr[25].end_addr   = (uint32_t)&__RX_CAN_REG_QUE_END,
    // R0->R1的can发送队列
    .each_ram_addr[26].start_addr = (uint32_t)&__R0_TX_R1_CANQUE_START,
    .each_ram_addr[26].end_addr   = (uint32_t)&__R0_TX_R1_CANQUE_END,
};
#else
const CPU_RAM_ADDR_STRUCT TI6442_ram_addr_c1 = {
    .RamNum = 0,

};
#endif
#endif