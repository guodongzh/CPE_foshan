/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       statcom.h
 *@author     wenjunf
 *@date       2024.05.13
 *@brief      脉冲板-阀控接口移植-宽频震荡低成本控制器接口
 *@par        History
 *Date        Version   Author     Description
 *2024.05.13  1.0       wenjunf    初始版本
 *2024.07.10  2.0       wenjunf    代码整理
 ******************************************************************************/
#ifndef STATCOM_H_
#define STATCOM_H_

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "basedefine.h"
#include "pcie_fpga.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
/**
 * 配置结构体
 */
typedef struct SLCfgTyp
{
    uint16_t HwType;         // 硬件类型
    uint16_t SwVersion;      // 软件版本号
    uint16_t Comm_tcnt_set;  // 控制周期设置
    /**
     * bit3-bit0：帧长度错误滤波延迟点数，连续该点数未收到数据则置位故障
     * bit4：通信中断屏蔽使能
     * bit5：帧长度错误屏蔽使能
     * bit6：通信模式选择: 1：fiber comm mode; 0：EX Board mode
     * bit7：保留
     * bit15-bit8：通信中断滤波延迟点数，连续该点数未收到数据则置位故障/通信中断恢复滤波延迟点数，连续该点数收到数据则清除故障
     */
    uint16_t ErrSetComErrSet;
    uint16_t Ctrlfbkdelay;  // 从板卡控制数据返回的时刻
    /**
     * bit0: Shcmden 共用数据使能信号
     * bit1: OneCfgEn 单主配置使能信号
     * bit2: SoftErrEn ECC等软件错误使能信号
     * bit7-bit3: reserve1 备用
     * bit15-bit8: Shcmdlen 共用数据长度
     */
    uint16_t ShcmdInfo;
} __attribute__((packed)) SLCfgTyp_t;

// 脉冲箱配置字
// 3
typedef struct PUinfoTyp
{
    uint16_t PUaddrbit;  // bit n 表示第n个槽位有板卡
    uint8_t  SMNum;      // 单个脉冲板的单元级数
    uint8_t  PUNum;      // 脉冲板个数
} __attribute__((packed)) PUinfoTyp_t;

typedef struct PUParamTyp
{
    uint32_t HBrgCommCfg;  // 屏蔽光口故障
    uint16_t SMCommTimeSet;
    uint16_t Pu_fiber_Num;  // 脉冲板光口数量
    uint32_t Rsv3[2];
} __attribute__((packed)) PUParamTyp_t;

typedef struct SMParamTyp
{
    uint16_t MinPulseTime;     // 最小脉冲宽度设定值
    uint16_t DeadTime;         // 死区时间设定值
    uint16_t FbrFltTime;       // 通信中断异常检测时间
    uint16_t FltDisbBit1;      // 功率模块内部异常屏蔽位
    uint8_t  IEGT_FreqLmt1;    // 100ms频率保护设定值
    uint8_t  IEGT_FreqLmt2;    // 10ms频率保护设定值
    uint16_t OVLmt;            // 解锁态(软件)过压设定阈值
    uint16_t LVLmt;            // 欠压设定阈值
    uint16_t FltDisbBit2;      // 功率模块内部异常屏蔽位2
    uint16_t PSFlt_OVLmt;      // 取能异常自旁路电压阈值
    uint16_t TEM_THRSHOLD;     // 单元温度过温
    uint16_t ContCfgTim;       // 接触器拒动检测时间阈值
    uint16_t HBVer;            // 半桥单元单元板FPGA固件版本号
    uint16_t FBVer;            // 全桥单元单元板FPGA固件版本号
    uint16_t BypReqTime;       // 单元发生旁路请求时间
    uint16_t DnCommFlt_OVLmt;  // 下行通信异常自旁路电压阈值
    uint16_t Reserve1;
    uint16_t FLTA_L_THRSHOLD;  // 连续a类异常次数阈值  单位次数
    uint16_t FltDisbBit3;      // 功率模块内部异常屏蔽位3
    uint16_t Reserve2;
    uint16_t OV_SELF_BP;     ////过压自旁路阈值
    uint16_t OV_SOFT_BP;     ////直流过压阈值
    uint16_t BYP_REQ_DIS1;   // 保护与旁路请求屏蔽字1
    uint16_t BYP_REQ_DIS2;   // 保护与旁路请求屏蔽字2
    uint16_t BYP_TL_TD_LMT;  // 旁路接触器长亮/长灭时间阈值/单位默认20ms
} __attribute__((packed)) SMParamTyp_t;

// 脉冲板配置
typedef struct PUCfgTyp
{
    SLCfgTyp_t   PU_PUSlcfg;
    PUParamTyp_t PUCfgData;  // 脉冲板本地配置
    SMParamTyp_t SMCfgData;  // 单元配置
} __attribute__((packed)) PUCfgTyp_t;

/**
 * 2个算法块
 * SLCfgTyp_t CA_SLCfg;
 * 剩下组成一个算法块
 */
typedef struct CAparamTyp
{
    SLCfgTyp_t  CA_SLCfg;
    uint32_t    sm_exdata_sel;  // 扩展数据帧选择
    uint8_t     drivephA_set;
    uint8_t     drivephB_set;
    uint8_t     drivephC_set;
    uint8_t     PU_SMNum;
    uint16_t    rsv1;
    uint16_t    PU_Info;
    uint16_t    BypNumSet;       // 脉冲板数量及地址设置
    uint16_t    BypcmdHoldTime;  // 旁路命令下发时间
    uint16_t    CAEnbSet;
    uint16_t    CA_SMNum;  // 运算板配置的模块级数
    uint32_t    SHCmden;   // 广播数使能
    uint32_t    EXFrmen;   // 扩展帧使能
    PUinfoTyp_t PUinfo;
    uint16_t    PUCmdLen;
    uint16_t    PUFbkLen;
    uint16_t    PUCfgLen;  // 点对点，脉冲板配置模式改变
    uint16_t    rsv2;
    uint32_t    Backup2;
} __attribute__((packed)) CAparamTyp_t;

typedef struct _sw_cfg_typ
{
    uint16_t     frame_head;
    uint8_t      train_id;
    uint8_t      resv1;
    uint16_t     cfg_len;
    uint16_t     ctrl_fbk_len;
    CAparamTyp_t CAParam;  // CA板配置
    PUCfgTyp_t   PUCfg;    // 脉冲板配置
    uint32_t     SWCfg_AddSum;
} __attribute__((packed)) sw_cfg_t;

typedef struct _sw_cfg_chk
{
    uint32_t cfg_state;     // 配置数据完成标志
    sw_cfg_t cfg_data;      // 配置数据下发
    sw_cfg_t cfg_data_bak;  // 配置数据读回
} sw_cfg_chk_t;

/**
 * 下行控制命令数据结构体
 */
// CA board control command each task1
typedef struct OnePhaseCmdTyp
{
    uint16_t CtrlCmd;            // 顺控命令
    uint16_t VmodCmd;            // 调制信号命令(应用自己转换为有符号数)
    uint16_t ISync;              // 桥臂电流方向
    uint16_t VdcRef;             // at statcom no use
    uint16_t DeltaU;             // at statcom no use
    uint16_t SerDesCyc;          //
    uint16_t SM_Index_Freq;      // at statcom no use
    uint16_t DisAble_104data;    // at statcom no use
    uint16_t CtrlRatio;          // at statcom no use
    uint16_t RealBypNum;         // 实际旁路个数
    uint16_t BypSMCorrectEn;     // 校正使能
    uint16_t BypSMCorrectIndex;  // 主套阀控记录的实际旁路单元序号
    uint16_t SMTest_Index;       // 测试单元序号
    /**
     * SMTest_Cmd比特位定义：
     * SMTest_IGBTCmd     : 4 bit
     * SMTest_OtherIGBTCmd: 4 bit
     * SMTest_BypNextCmd  : 1 bit
     * SMTest_BypSelfCmd  : 1 bit
     * reserved           : 6 bit
     */
    uint16_t SMTest_Cmd;
    /**
     * SCR_Fre_Info比特位定义：
     * SCR_Cmd	 :  4 bit
     * reserved2 :  4 bit
     * Fre100_Ena:  4 bit
     * Fre10_Ena :  4 bit
     */
    uint16_t SCR_Fre_Info;
    uint16_t UrefMax;  // 调制波最大值
    uint16_t Umax_Set;
    uint16_t Umin_Set;
    uint16_t K_uref_vdc;
    /**
     * Vdccompdelay_info比特位定义：
     * Vdccompdelay: 2  bit
     * reserved3   : 14 bit
     */
    uint16_t Vdccompdelay_info;
} __attribute__((packed)) OnePhaseCmdTyp_t;

typedef struct _broadcast_cmd
{
    uint8_t  Switch_Cmd;
    uint8_t  Run_State;
    uint32_t Reserve1;
} __attribute__((packed)) broadcast_cmd_t;

// SW board control command each task1
typedef struct SWCmdTyp
{
    broadcast_cmd_t  broadcast_cmd;
    gps_info_t       gps_info;
    OnePhaseCmdTyp_t PhaseCmd[3];   // ABC
    uint32_t         SwCmd_AddSum;  // 加和校验 底层加和
} __attribute__((packed)) SWCmdTyp_t;

/**
 * 上行反馈数据结构体
 */
typedef struct HeadFbkTyp
{
    uint16_t cfg_rx_err_info;
    uint16_t cfg_err_data;  // 配置出错的反馈参数
} HeadFbkTyp_t;

typedef struct SMLoopTyp
{
    uint16_t SMIndex;
    uint16_t SM_BypInfo;
    uint16_t BypInfo_GPS_Year;
    uint16_t BypInfo_GPS_Day;
    uint16_t BypInfo_GPS_ms;
    uint8_t  BypInfo_GPS_Hour;
    uint8_t  BypInfo_GPS_Minute;
    uint32_t BypInfo;
    uint16_t SM_FW;
    uint16_t SM_ST;
    uint16_t SM_Voltage;
    uint16_t SM_ST2;
} __attribute__((packed)) SMLoopTyp_t;

typedef struct PULoopTyp
{
    uint16_t PUIndex;  // 从0开始，脉冲箱脉冲板
    uint16_t Rsv;
    uint32_t PUChkCode;
    ///////FPGA芯片1////////////
    uint16_t PUCfgOkFlag_Data1;
    uint16_t PUCfgErrData1;
    uint16_t Bus1_PUSta;
    uint16_t PUSoftErrSta1;
} __attribute__((packed)) PULoopTyp_t;

typedef struct OnePhaseFbkTyp
{
    uint32_t    VdcArmSum;  // 应用自己转换为有符号数
    uint16_t    FB_VdcMax;
    uint16_t    FB_VdcMin;
    uint16_t    FB_SM_addr_Vmax;
    uint16_t    FB_SM_addr_Vmin;
    uint16_t    FB_VdcAvg;
    uint16_t    FB_FireNum;
    uint16_t    HB_VdcMax;
    uint16_t    HB_VdcMin;
    uint16_t    HB_SM_addr_Vmax;
    uint16_t    HB_SM_addr_Vmin;
    uint16_t    HB_VdcAvg;
    uint16_t    HB_FireNum;
    uint16_t    ArmST;
    uint16_t    ArmFW;
    uint16_t    SMRun_Num;
    uint16_t    Bypass_Num;
    uint16_t    FSMNO;  // 全桥个数
    uint16_t    HSMNO;  // 半桥个数
    uint16_t    Arm_Ave;
    uint16_t    Fire_num_out;  // 应用自己转换为有符号数
    uint16_t    Uref_out;      // 应用自己转换为有符号数
    uint16_t    Uref_PCP;      // 应用自己转换为有符号数
    uint16_t    VdcDelta;      // 桥臂电流*K_uref_vdc
    uint16_t    VcmdOut;       // 算法最终调制波
    SMLoopTyp_t SMLoopData;
} __attribute__((packed)) OnePhaseFbkTyp_t;

typedef struct LocalFbkTyp
{
    uint16_t SWPor1;
    uint16_t backup1;
    uint16_t SWPor2;
    uint16_t backup2;
    uint16_t BusCommErr1;
    uint16_t BusComm_Info;
    uint16_t PS_SW_Info;
    uint16_t SWDayaCyc;
} __attribute__((packed)) LocalFbkTyp_t;

typedef struct SWFbkTyp
{
    HeadFbkTyp_t     SWHeadFbk;
    OnePhaseFbkTyp_t PhaseFbk[3];  // ABC
    PULoopTyp_t      PULoopData;
    LocalFbkTyp_t    LocalFbk;
    uint16_t         Board_StaInfo1;
    uint16_t         SW_Deg;  // 切换板FPGA芯片温度
    uint16_t         reserved2;
    uint16_t         Board_StaInfo2;
    uint32_t         SW_swchkcode;
    uint8_t          SM_Freq_12;    // 第一位开关次数是否更新，后7位为100ms开关次数
    uint8_t          SM_Freq_34;    // 第一位开关次数是否更新，后7位为100ms开关次数
    uint16_t         SWSoftErrSta;  // 软件错误状态字
    uint32_t         SWFbk_AddSum;
} __attribute__((packed)) SWFbkTyp_t;
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
#ifdef CORE_R5F1
extern sw_cfg_chk_t sw1_cfg_all;
#endif

#ifdef CORE_R5F1
void     sw_set_cfg(sw_cfg_t *cfg_data);
uint32_t sw_get_cfg(sw_cfg_t *cfg_data);
void     sw_pcie_send_cfg(void);
uint8_t *sw_send_cmd(void);
void     sw_build_tx_car(train_tx_t *tx_cfg, train_rx_t *train_cfg, uint8_t tx_irq_num, pcie_cmd_ptr_t *pPcieCmdPtr);
void     sw_calc_checksum(pcie_cmd_ptr_t *pPcieCmdPtr);
#endif
void         parse_sw_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i);
void         handle_sw_car_sum_error(void);
void         handle_sw_header_sum_error(void);
uint8_t     *sw_recv_fbk(void);
diag_info_t *get_sw_diag_info(void);
#endif