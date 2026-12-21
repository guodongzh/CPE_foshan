#include "../app_common_prog/must_all_include.h"

#ifdef    AURORA_RTDS_FUNC_RUN

int32_t Init_Aurora_Prog() {
    uint8 loop_board;
    memset(&ST_AURORA_TO_DO_RT_data_lib, 0, sizeof(ST_AURORA_TO_DO_RT_data_lib));
    memset(&ST_AURORA_TO_DO_RT_data_lib_bak, 0, sizeof(ST_AURORA_TO_DO_RT_data_lib_bak));
    memset(&ST_DI_TO_AURORA_RT_data_lib, 0, sizeof(ST_DI_TO_AURORA_RT_data_lib));
    memset(&ST_DI_TO_AURORA_RT_data_lib_bak, 0, sizeof(ST_DI_TO_AURORA_RT_data_lib_bak));
    for (loop_board = 0; loop_board < AURORA_MAX_DIO_NUM; loop_board++)
        AURORA_DO_Seq[loop_board] = 2;
    init_aurora();
    return 0;
}

bool Process_Aurora_Trans_main(AURORA_RAW_PKG_INFO *pInfo) {
    uint32 loop_board;
    uint8 SrcCanID;
    uint8 DestCanID;
    uint16 old_state;
    uint16 new_state;

    uint16 start_mask;
    uint16 reset_mask;

    uint8 start_f6;
    uint8 reset_f6;

    uint8 start_f7;
    uint8 reset_f7;

    // 收Aurora-DI转换DO数据
    memcpy(&ST_AURORA_TO_DO_RT_data_lib, pInfo->pRawPkg, pInfo->nLength);

    loop_board = 0;
    for (loop_board = 0; loop_board < AURORA_MAX_DIO_NUM; loop_board++) {
        if (Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_board].cfg_flag != SWITCH_ON) {
            continue;
        }

        old_state = ST_AURORA_TO_DO_RT_data_lib_bak[loop_board];
        new_state = ST_AURORA_TO_DO_RT_data_lib[loop_board];

        if (old_state == new_state) {
            continue;
        }

        SrcCanID = ST_MAIN_CTRL_CORE1_CAN_ID;
        DestCanID = loop_board + DO_BASE_CAN_ID;

        AURORA_DO_Seq[loop_board]++;
        if (AURORA_DO_Seq[loop_board] >= 255) {
            AURORA_DO_Seq[loop_board] = 2;
        }

        // @wenjunf 20260602
        /* 计算变化位 */
        start_mask = (~old_state) & new_state;   /* 0 -> 1 */
        reset_mask = old_state & (~new_state);   /* 1 -> 0 */

        /* F6组(bit0~7) */
        start_f6 = (uint8) (start_mask & 0xFF);
        reset_f6 = (uint8) (reset_mask & 0xFF);

        /* F7组(bit8~13) */
        start_f7 = (uint8) ((start_mask >> 8) & 0x3F);
        reset_f7 = (uint8) ((reset_mask >> 8) & 0x3F);

        /* 更新运行态DO状态 */
        ST_DIO_RT_data_lib.total_doStateCSD[loop_board][0] =
                (uint8) (new_state & 0xFF);

        ST_DIO_RT_data_lib.total_doStateCSD[loop_board][1] =
                (uint8) ((new_state >> 8) & 0x3F);

        /* F6动作 */
        if (start_f6 != 0) {
            Send_Do_Start(AURORA_DO_Seq[loop_board],
                          1,
                          start_f6,
                          SrcCanID,
                          DestCanID);
        }

        if (reset_f6 != 0) {
            Send_Do_Reset(AURORA_DO_Seq[loop_board],
                          1,
                          reset_f6,
                          SrcCanID,
                          DestCanID);
        }

        /* F7动作 */
        if (start_f7 != 0) {
            Send_Do_Start(AURORA_DO_Seq[loop_board],
                          2,
                          start_f7,
                          SrcCanID,
                          DestCanID);
        }

        if (reset_f7 != 0) {
            Send_Do_Reset(AURORA_DO_Seq[loop_board],
                          2,
                          reset_f7,
                          SrcCanID,
                          DestCanID);
        }

        ST_AURORA_TO_DO_RT_data_lib_bak[loop_board] = new_state;
    }

    return 0;
}

int32_t Trans_DI_To_Aurora() {

    uint32 loop_board;
    uint32 loop_entry;
    uint8_t *pRawPkg;
    int32_t send_result;
    uint32_t dstport_en_slot1;
    uint32 DI_board_num;
    loop_board = 0;
    loop_entry = 0;
    DI_board_num = 0;

    for (loop_board = 0; loop_board < AURORA_MAX_DIO_NUM; loop_board++) {
        ST_DI_TO_AURORA_RT_data_lib[loop_board] = 0;
        //板卡没配置，跳过
        if (Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_board].cfg_flag != SWITCH_ON) {
            continue;
        }
        DI_board_num = loop_board+1; // 记录最后1个有DI的板卡
        //位合成
        for (loop_entry = 0; loop_entry < MAX_DI_NUM_IN_BOARD; loop_entry++) {
            ST_DI_TO_AURORA_RT_data_lib[loop_board] += (
                    (ST_DIO_RT_data_lib.Statcom_DI_state[loop_board][loop_entry] & 0x01) << loop_entry);
        }
    }

    pRawPkg = (uint8_t *) &ST_DI_TO_AURORA_RT_data_lib;
    dstport_en_slot1 = Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32;
    send_result = sendto_raw_aurora(pRawPkg, sizeof(uint32_t) * DI_board_num, 0, dstport_en_slot1);
    memcpy(ST_DI_TO_AURORA_RT_data_lib_bak, ST_DI_TO_AURORA_RT_data_lib, sizeof(ST_DI_TO_AURORA_RT_data_lib));
    return send_result;
}

#endif