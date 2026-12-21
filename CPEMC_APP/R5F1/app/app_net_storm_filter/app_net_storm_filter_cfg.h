/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       net_storm_filter_cfg.h
 *@author     wenjunf
 *@date       2025.12.23
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.12.23  1.0       wenjunf    example
 ******************************************************************************/
#ifndef __APP_NET_STORM_FILTER_CFG_H__
#define __APP_NET_STORM_FILTER_CFG_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define		MAX_NET_STORM_ACK_NUMBER			3			//网络风暴确认次数

//FPGA的NetStormState风暴标志
#define		FPGA_NET_STORM_CRC_EQU_FLAG					0x01			//CRC重复报文发生风暴
#define		FPGA_NET_STORM_GOOSESUB_STREAM_FLAG			0x02			//GooseSub流控发生风暴
#define		FPGA_NET_STORM_SVSUB_STREAM_FLAG			0x04			//SVSub流控发生风暴
#define		FPGA_NET_STORM_MMS_STREAM_FLAG				0x08			//MMS流控发生风暴
#define		FPGA_NET_STORM_SINGLE_CAST_FLAG				0x10			//单播报文发生风暴
#define		FPGA_NET_STORM_MUTIL_CAST_FLAG				0x20			//多播报文发生风暴

void app_net_storm_cfg_no_fenbao_func_init(void);
void app_net_storm_cfg_kaipu_init(void);
void app_net_storm_cfg_normal_init(void);
void CheckGooseSub_Net_Storm_100ms_Loop(void);
int8 Judge_GooseSub_Storm(NET_RAW_PKG_INFO *pInfo,uint32 GooseSub_ID, uint32 EthNo);
int8 Judge_GooseSub_Storm_qd(NET_RAW_PKG_INFO *pInfo, uint32 GooseSub_ID, uint32 EthNo);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __NET_STORM_FILTER_CFG_H__ */