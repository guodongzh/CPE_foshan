/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       fw_can_io.c
 *@author     xuesen
 *@date       2025.04.02
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.04.02  1.0       xuesen     Initial version
 ******************************************************************************/
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "fw_can_io.h"

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */

/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
/* -------------------------------------------------------------------------- */
/********算法库调用接口*********/
void fw_di_rx_27b(uint8_t  node_id,
                  uint8_t *b0,
                  uint8_t *b1,
                  uint8_t *b2,
                  uint8_t *b3,
                  uint8_t *b4,
                  uint8_t *b5,
                  uint8_t *b6,
                  uint8_t *b7,
                  uint8_t *b8,
                  uint8_t *b9,
                  uint8_t *b10,
                  uint8_t *b11,
                  uint8_t *b12,
                  uint8_t *b13,
                  uint8_t *b14,
                  uint8_t *b15,
                  uint8_t *b16,
                  uint8_t *b17,
                  uint8_t *b18,
                  uint8_t *b19,
                  uint8_t *b20,
                  uint8_t *b21,
                  uint8_t *b22,
                  uint8_t *b23,
                  uint8_t *b24,
                  uint8_t *b25,
                  uint8_t *b26)
{
    // 创建指针数组统一管理输出参数
    uint8_t *out_ptrs[DI_CHANNEL_NUM] = {b0,  b1,  b2,  b3,  b4,  b5,  b6,  b7,  b8,  b9,  b10, b11, b12, b13,
                                         b14, b15, b16, b17, b18, b19, b20, b21, b22, b23, b24, b25, b26};
    // 参数有效性校验
    if (node_id - 5 >= MAX_NODE_ID)
    {
        for (uint8_t i = 0; i < DI_CHANNEL_NUM; i++)
        {
            if (out_ptrs[i])
                *out_ptrs[i] = 0;
        }
        return;
    }

    // 直接访问源数据避免内存拷贝
    for (uint8_t i = 0; i < DI_CHANNEL_NUM; i++)
    {
        if (out_ptrs[i] && i < MAX_DI_NUM_IN_BOARD)
        {  // 双重边界校验
            *out_ptrs[i] = ST_DIO_RT_data_lib.Statcom_DI_state[node_id - 5][i];
        }
    }
}

void fw_dt_rx_14b(uint8_t node_id,
                  float  *ch0,
                  float  *ch1,
                  float  *ch2,
                  float  *ch3,
                  float  *ch4,
                  float  *ch5,
                  float  *ch6,
                  float  *ch7,
                  float  *ch8,
                  float  *ch9,
                  float  *ch10,
                  float  *ch11,
                  float  *ch12,
                  float  *ch13)
{
    // 将所有通道指针统一放进数组便于处理
    float *out_ptrs[DT_CHANNEL_NUM] = {
        ch0, ch1, ch2, ch3, ch4, ch5, ch6, ch7, ch8, ch9, ch10, ch11, ch12, ch13};

    // 参数有效性校验：AI板节点号约定为10~15，对应物理槽位 10~15（CAN地址0x17~0x1C）
    if (node_id - 10 >= MAX_AICPU_NUM)
    {
        // 节点号非法，所有输出清零
        for (uint8_t i = 0; i < DT_CHANNEL_NUM; i++)
        {
            if (out_ptrs[i])
                *out_ptrs[i] = 0.0f;
        }
        return;
    }

    // 遍历所有通道，读取 val_float
    for (uint8_t i = 0; i < DT_CHANNEL_NUM; i++)
    {
        if (out_ptrs[i])
        {
            *out_ptrs[i] = ST_DIO_RT_data_lib.AI_Slot_Data_Value[node_id - 10][i].val_float;
        }
    }
}

#ifdef CORE_R5F1
uint8_t fw_do_tx14b(uint8_t  node_id,
                    uint8_t  with_start_relay,
                    uint8_t *b0,
                    uint8_t *b1,
                    uint8_t *b2,
                    uint8_t *b3,
                    uint8_t *b4,
                    uint8_t *b5,
                    uint8_t *b6,
                    uint8_t *b7,
                    uint8_t *b8,
                    uint8_t *b9,
                    uint8_t *b10,
                    uint8_t *b11,
                    uint8_t *b12,
                    uint8_t *b13)
{
    static uint16_t last_value[MAX_NODE_ID + 1] = {0};  // 每块板卡的继电器状态
    static uint8_t  tracked[MAX_NODE_ID + 1]    = {0};  // 是否带启动继电器 (1=带，0=不带)
    static uint8_t  relay_counter               = 0;    // 自增计数器 (uint8 溢出回绕)
    static uint8_t  start_relay_on              = 0;    // 启动继电器当前状态 (0=断开, 1=闭合)

    uint16_t new_value = 0;
    uint8_t  SrcCanID  = 0;
    uint8_t  DestCanID = 0;

    if (node_id - 5 >= MAX_NODE_ID)
    {
        return 0;
    }

    SrcCanID  = ST_MAIN_CTRL_CORE1_CAN_ID;
    DestCanID = DI_BASE_CAN_ID; // 带启动继电器的DI板卡固定放第0槽位(不算主控的槽位)

    // 将参数存入数组，生成新的继电器状态
    const uint8_t bits[] = {*b0, *b1, *b2, *b3, *b4, *b5, *b6, *b7, *b8, *b9, *b10, *b11, *b12, *b13};

    for (uint8_t i = 0; i < sizeof(bits); i++)
    {
        new_value |= ((bits[i] & 0x01) << i);
    }

    if (with_start_relay)
    {
        tracked[node_id - 5] = 1;  // 记录该板卡带启动继电器

        uint16_t diff         = last_value[node_id - 5] ^ new_value;
        uint16_t closing_mask = diff & new_value;            // 从0->1
        uint16_t opening_mask = diff & last_value[node_id - 5];  // 从1->0

        // 有闭合动作，且启动继电器尚未闭合
        if (closing_mask && start_relay_on == 0)
        {
            relay_counter++;
            app_Switch_Start_Relay_qd(relay_counter, SWITCH_ON, SrcCanID, DestCanID);
            start_relay_on = 1;   // 标记启动继电器已闭合
        }

        // 下发 DO 状态（不管有没有 closing，都要更新 DO）
        CSDdoQProcess_statcom(node_id - 5, new_value);

        last_value[node_id - 5] = new_value;  // 更新状态

        // 有断开动作
        if (opening_mask)
        {
            // 检查所有带启动继电器的板卡是否都为 0
            uint8_t all_zero = 1;
            for (uint8_t i = 0; i < 11; i++)
            {
                if ((tracked[i] == 1) && (last_value[i] != 0))
                {
                    all_zero = 0;
                    break;
                }
            }

            // 所有 DO 都断开了，可以收回启动继电器
            if (all_zero == 1 && start_relay_on == 1)
            {
                relay_counter++;
                app_Switch_Start_Relay_qd(relay_counter, SWITCH_OFF, SrcCanID, DestCanID);
                start_relay_on = 0;  // 标记启动继电器已断开
            }
        }
    }
    else
    {
        tracked[node_id - 5] = 0;  // 不带启动继电器
        CSDdoQProcess_statcom(node_id - 5, new_value);
        last_value[node_id - 5] = new_value;  // 更新状态
    }

    return 1;
}

void get_can_comm_stat(uint8_t *can_lost_1, uint8_t *can_lost_2, uint8_t *dio_all_alm, uint8_t *dio_locate_alm)
{
    // 获取告警状态
    *can_lost_1 = (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_SINGLE_CAN_BREAK] == SWITCH_ON) ? true : false; // CAN单网断链告警
    *can_lost_2 = (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALL_BREAK] == SWITCH_ON) ? true : false; // CAN双网断链告警
    *dio_all_alm = (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_ALM] == SWITCH_ON) ? true : false; // DIO插件总告警
    *dio_locate_alm = (DevAlmState_DIO_lib[DEVALMSTATE_DIO_LIB_SLOT_DIO_SLOT_LOCATE_ERR] == SWITCH_ON) ? true : false; // DIO插件位置异常告警,带启动DI、经启动DO
}
#endif
/********算法库调用接口*********/