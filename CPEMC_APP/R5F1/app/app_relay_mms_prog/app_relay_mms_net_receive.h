#ifndef __APP_RELAY_MMS_NET_RECEIVE_H_INCLUDE__
#define __APP_RELAY_MMS_NET_RECEIVE_H_INCLUDE__

typedef struct
{
    uint16 FrameHead;       // 帧头
    uint16 len;             // length
    uint8  type;            // Frame type
    uint8  status;          // 状态位
    uint16 delayus;         // delay
    uint16 St_No;           // ST
    uint16 Sq_No;           // SQ
    uint32  Cnt_No;          // 序号
    uint8  buff[500];       // 数据段偏移
} RELAY_MMS_INSIDE_NET_REPORT_STRUCT;

bool handle_Relay_mms_EthDecode_main(NET_RAW_PKG_INFO *pInfo);
void check_Relay_MMS_DO_state_DBlib_unsame_1min(void);
void judge_relay_mms_net_break_1s(void);
#endif
