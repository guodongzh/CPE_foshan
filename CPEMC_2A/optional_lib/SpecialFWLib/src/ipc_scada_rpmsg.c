/**
 *************************************************************************
 * @file      ipc_scada_rpmsg.c
 * @author    zht
 * @date      2023/11/08
 * @brief     ipc for scada rpmessage, for yt, yk
 * @attention None
 *************************************************************************
 */

/* ========================================================================== */
/*                             Include Files                                  */
/* ================================ww========================================== */

#include "ipc_scada_rpmsg.h"
#include "ipc_scada_data.h"
#include "basedefine.h"
#include "platform.h"
#include "irig_b_interface.h"
#include "platform_comm_geth.h"
#include "common_lib_base_types.h"
/* ========================================================================== */
/*                            Global Variables                                */
/* ========================================================================== */
RPMessage_Object gRpMessage_ScadaObj;
/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */
#define YK_TIMER_NUM 10
static yk_Timer g_ykTimer[YK_TIMER_NUM];
static void ykTimerCallback(ClockP_Object *obj, void *arg)
{
    uint16_t ofs;
    uint8_t  bitNo;

    yk_Timer *pYk_Timer = (yk_Timer *)arg;

    ofs   = pYk_Timer->ofs;
    bitNo = pYk_Timer->bitNo;

    gIpcYkData[ofs] &= ~(1 << bitNo);
}

static void init_YkTimer(void)
{
    uint8_t       i;
    ClockP_Params clockParams;

    ClockP_Params_init(&clockParams);
    clockParams.timeout  = 5000; // 5s
    clockParams.period   = 0;
    clockParams.start    = 0;
    clockParams.callback = ykTimerCallback;

    for (i = 0; i < YK_TIMER_NUM; i++)
    {
        clockParams.args = &g_ykTimer[i];
        ClockP_construct(&g_ykTimer[i].timerObj, &clockParams);
    }
}

static int8_t isYkOpering(uint16_t ptNr)
{
    uint8_t i;

    for (i = 0; i < YK_TIMER_NUM; i++)
    {
        if (g_ykTimer[i].ptNr == ptNr && (ClockP_isActive(&g_ykTimer[i].timerObj) != 0U))
        {
            return (1);
        }
    }

    return (0);
}

static int8_t isYkTimerFree(void)
{
    uint8_t i;

    for (i = 0; i < YK_TIMER_NUM; i++)
    {
        if (ClockP_isActive(&g_ykTimer[i].timerObj) == 0U)
        {
            return (int8_t)i;
        }
    }

    return (-1);
}

static int8_t get_ykTimer(void)
{
    int8_t i;

    for (i = 0; i < YK_TIMER_NUM; i++)
    {
        if (ClockP_isActive(&g_ykTimer[i].timerObj) == 0U)
        {
            return i;
        }
    }

    return (-1);
}

static void start_ykTimer(yk_Timer *pTimer)
{
    ClockP_setTimeout(&pTimer->timerObj, 5000);
    ClockP_start(&pTimer->timerObj);
}

static int8_t check_Yk1_Order(MSG_YK_1_t *pYk, int8_t *timer)
{
    int8_t errCode = 0;
    int8_t i;

    // check.
    if ((pYk->val_pos == (uint8_t)(~(pYk->val_inv))) &&
        ((pYk->val_pos == YK_VAL_1_POS) || ( pYk->val_pos == YK_VAL_0_POS)))
    {
        if (pYk->Nr >= gIpcScadaCfg.yk_num)
        {
            errCode |= ERRCODE_YK_PTNR_INVALID;
            return errCode;
        }

        if (isYkOpering(pYk->Nr)) // 5s内不接受同一个点的重复遥控指令
        {
            errCode |= ERRCODE_YK_IS_OPERING;
            return errCode;
        }

        i = get_ykTimer();
        if (i < 0)
        {
            errCode |= ERRCODE_YK_TIMER_BUSY;
            return errCode;
        }

        *timer = i;

        return errCode;
    }
    else
    {
        errCode |= ERRCODE_YK_ORD_INVALID;
        return errCode;
    }
}

int32_t Scada_TaskInit(uint32_t wait_timeout_sec)
{
    int32_t                status;
    RPMessage_CreateParams params;

    uint32_t timeout_ticks;

    if ((wait_timeout_sec < 10U) || (wait_timeout_sec > 40U))
    {
        wait_timeout_sec = 15;
        DebugP_logWarn("[R%d][SCADA] wait_timeout_sec out of range, use default 10s\r\n", getCoreNr());
    }
    timeout_ticks = ClockP_usecToTicks((uint64_t)wait_timeout_sec * 1000000ULL);
    status = RPMessage_waitForLinuxReady(timeout_ticks);
    if (status != SystemP_SUCCESS)
    {
        DebugP_log("[R%d][SCADA] Linux RPMessage handshake timeout\r\n", getCoreNr());
        return status;
    }

    RPMessage_CreateParams_init(&params);
    params.localEndPt = LOCAL_ENDPT_FOR_SCADA_RECV;
    status            = RPMessage_construct(&gRpMessage_ScadaObj, &params);
    if (status == SystemP_FAILURE)
    {
        DebugP_logError("Failed to create endpoint\n");
        return status;
    }
    else
    {
        SCADA_log("create endpoint %d\n", params.localEndPt);
    }
    status = RPMessage_announce(CSL_CORE_ID_A53SS0_0, params.localEndPt, "rpmsg_chrdev");
    if (status != SystemP_SUCCESS)
    {
        return status;
    }

    init_YkTimer();
    DebugP_log("[R%d][SCADA] Scada_TaskInit OK\r\n", getCoreNr());
    return SystemP_SUCCESS;
}

void yt_yk_task(void)
{
    IPC_SCADA_MSG_t recv_data;
    IPC_SCADA_MSG_t send_data;
    int32_t         status;
    uint16_t        len;
    uint16_t        remote_endpt;
    uint16_t        remote_core_id;
    MSG_YT_1_t     *yt1;
    MSG_YT_N_t     *ytN;
    MSG_YK_1_t     *yk1;
    MSG_YK_N_t     *ykN;
    MSG_ACK_t      *pAck = (MSG_ACK_t *)&send_data.data[0];
    uint32_t        sum_check;
    uint8_t         flag    = 1;
    uint8_t         errCode = 0;
    int8_t          timerNo;
    uint16_t        ofs;
    uint8_t         bitNo;

    memset(&send_data, 0, sizeof(IPC_SCADA_MSG_t));
    send_data.dst = CSL_CORE_ID_A53SS0_0;
    send_data.src = IpcNotify_getSelfCoreId();
    send_data.typ = IPC_SCADA_MSG_ACK;
    send_data.len = sizeof(MSG_ACK_t);

    while (1)
    {
        len = sizeof(IPC_SCADA_MSG_t);
        memset(&recv_data, 0, sizeof(IPC_SCADA_MSG_t));

        status = RPMessage_recv(&gRpMessage_ScadaObj,
                                (void *)&recv_data,
                                &len,
                                &remote_core_id,
                                &remote_endpt,
                                SystemP_NO_WAIT);
        if (status != SystemP_SUCCESS)
        {
            //            DebugP_logError("failed with code %d\n", status);
            break;
        }
        else
        {
            SCADA_log("scada ipc from R5F%d\n", remote_core_id);
            sum_check = 0;
            for (int i = 0; i < recv_data.len; ++i)
            {
                sum_check += recv_data.data[i];
            }
            if (sum_check == recv_data.sum)
            {
                switch (recv_data.typ)
                {
                case IPC_SCADA_MSG_CMD_YT_1: // 单点遥调指令
                    yt1 = (MSG_YT_1_t *)recv_data.data;
                    SCADA_log("yt1->Nr=%d %f\r\n", yt1->Nr, yt1->val);
                    if (yt1->Nr < gIpcScadaCfg.yt_num)
                    {
                        gIpcYtData[yt1->Nr] = yt1->val;
                        gIpcYtData_flag[yt1->Nr / 8] |= 0x01 << (yt1->Nr % 8);
                    }
                    pAck->cmd = IPC_SCADA_MSG_CMD_YT_1;
                    pAck->ack = ACK_SUCCED;
                    pAck->num = 1;
                    flag      = 1;
                    break;
                case IPC_SCADA_MSG_CMD_YT_N: // 批量遥调
                    ytN = (MSG_YT_N_t *)recv_data.data;
                    // TODO 裸机经验证不存在批量遥调访问读写不一致问题，故不需要额外处理
                    for (int i = 0; i < ytN->num; ++i)
                    {
                        if (ytN->val[i].Nr < gIpcScadaCfg.yt_num)
                        {
                            gIpcYtData[ytN->val[i].Nr] = ytN->val[i].val;
                            gIpcYtData_flag[ytN->val[i].Nr / 8] |= 0x01 << (ytN->val[i].Nr % 8);
                        }
                        SCADA_log("Nr[%d].val=%f ", ytN->val[i].Nr, ytN->val[i].val);
                    }
                    SCADA_log("\n");
                    pAck->cmd = IPC_SCADA_MSG_CMD_YT_N;
                    pAck->ack = ACK_SUCCED;
                    pAck->num = ytN->num;
                    flag      = 1;
                    break;
                case IPC_SCADA_MSG_CMD_YK_1: // 单点遥控指令
                    yk1 = (MSG_YK_1_t *)recv_data.data;
                    SCADA_log("yk1->Nr=%d val_pos=%d val_inv=%d", yk1->Nr, yk1->val_pos, yk1->val_inv);

                    errCode = check_Yk1_Order(yk1, &timerNo);
                    if (errCode != 0)
                    {
                        pAck->ack     = ACK_FAILED;
                        pAck->errCode = (uint8_t)errCode;
                        pAck->num     = 1;
                        pAck->Nr[0]   = yk1->Nr;
                    }
                    else
                    {
                        ofs   = yk1->Nr / 8;
                        bitNo = (yk1->Nr % 8) * 2;

                        g_ykTimer[timerNo].ptNr = yk1->Nr;
                        g_ykTimer[timerNo].ofs  = ofs;

                        if (yk1->val_pos == YK_VAL_1_POS)
                        {
                            gIpcYkData[ofs] |= (1 << bitNo); // 置合位
                            g_ykTimer[timerNo].bitNo = bitNo;
                        }

                        if (yk1->val_pos == YK_VAL_0_POS)
                        {
                            gIpcYkData[ofs] |= (1 << (bitNo + 1)); // 置分位
                            g_ykTimer[timerNo].bitNo = bitNo + 1;
                        }

                        start_ykTimer(&g_ykTimer[timerNo]);

                        // ack
                        pAck->ack     = ACK_SUCCED;
                        pAck->errCode = 0;
                        pAck->num     = 1;
                        pAck->Nr[0]   = yk1->Nr;
                    }

                    pAck->cmd = IPC_SCADA_MSG_CMD_YK_1;

                    pAck->num = 1;
                    flag      = 1;
                    break;
                case IPC_SCADA_MSG_CMD_YK_N: // 批量遥控
                    ykN = (MSG_YK_N_t *)recv_data.data;
                    for (int i = 0; i < ykN->num; ++i)
                    {
                        SCADA_log("ykN->val[%d].val_pos=%d val_inv=%d", i,
                                  ykN->val[ykN->num].val_pos, ykN->val[ykN->num].val_inv);
                    }
                    pAck->cmd = IPC_SCADA_MSG_CMD_YK_N;
                    pAck->ack = ACK_SUCCED;
                    pAck->num = ykN->num;
                    flag      = 1;
                    break;
                default:
                    flag = 0;
                    break;
                }
                if (flag)
                {
                    send_data.sum = 0;
                    for (int i = 0; i < send_data.len; ++i)
                    {
                        send_data.sum += send_data.data[i];
                    }
                    status = RPMessage_send((void *)&send_data,
                                            sizeof(IPC_SCADA_MSG_t),
                                            remote_core_id,
                                            remote_endpt,
                                            RPMessage_getLocalEndPt(&gRpMessage_ScadaObj),
                                            SystemP_NO_WAIT);
                    DebugP_assert(status == SystemP_SUCCESS);
                }
            }
        }
    }
}

void soe_upload(void)
{
    // 依次检测数组中的每个元素是否发生变化
    for (uint8_t ofs = 0; ofs < IPC_YX_MAX_BUF_SIZE_WORDS; ++ofs)
    {
        if (gIpcYxData[ofs] != gIpcYxDataBak[ofs])
        {
            IPC_SCADA_MSG_t send_data;
            MSG_SOE_t      *soe = (MSG_SOE_t *)&send_data.data[0];
            int32_t         status;
            uint8_t         temp, temp1;
            APP_UTC_TIME	UtcTime_src = {0};
            APP_StruTime	StruTime_dest = {0};

            send_data.dst         = CSL_CORE_ID_A53SS0_0;
            send_data.src         = IpcNotify_getSelfCoreId();
            send_data.typ         = IPC_SCADA_MSG_SOE;
            send_data.len         = sizeof(MSG_SOE_t);
            // soe->timestamp.wYear  = 2023;
            // soe->timestamp.byMon  = 12;
            // soe->timestamp.byDay  = 21;
            // soe->timestamp.byHour = 12;
            // soe->timestamp.byMin  = 30;
            // soe->timestamp.wMs    = 0;
            cache_inv_com(&g_shm_irigb_info.Clk_time_Edge, sizeof(CLK_TIME_EDGE), CacheP_TYPE_ALL);
            UtcTime_src.utc_secs=g_shm_irigb_info.Clk_time_Edge.nUTC;
            UtcTime_src.fraction=g_shm_irigb_info.Clk_time_Edge.nFrc;
            UtcTime_src.uSec_100 = g_shm_irigb_info.Clk_time_Edge.uSec_100_cnt;
            UtcTime_To_StruTime_app(&UtcTime_src, &StruTime_dest, g_shm_irigb_info.Clk_time_Edge.sTimeZone_min);
            soe->timestamp.wYear  = StruTime_dest.Year;
            soe->timestamp.byMon  = StruTime_dest.Month;
            soe->timestamp.byDay  = StruTime_dest.Date;
            soe->timestamp.byHour = StruTime_dest.Hour;
            soe->timestamp.byMin  = StruTime_dest.Min;
            soe->timestamp.wMs   = StruTime_dest.uSec_100 / 10;
            soe->num = 0;
            for (uint8_t index = 0; index < 16; ++index)  // 依次检测每个位是否发生变化
            {
                temp  = (gIpcYxData[ofs] >> index) & 0x0001;
                temp1 = (gIpcYxDataBak[ofs] >> index) & 0x0001;
                if (temp1 != temp)
                {
                    soe->DI_CHG[soe->num].Nr     = (ofs * 16) + index + 1;
                    soe->DI_CHG[soe->num].diSta1 = temp1;
                    soe->DI_CHG[soe->num].diSta2 = temp;
                    soe->num += 1;
                }
            }

            send_data.sum = 0;
            for (int i = 0; i < send_data.len; ++i)
            {
                send_data.sum += send_data.data[i];
            }

            status = RPMessage_send((void *)&send_data,
                                    sizeof(IPC_SCADA_MSG_t),
                                    CSL_CORE_ID_A53SS0_0,
                                    REMOTE_ENDPT_FOR_SCADA_SEND,
                                    RPMessage_getLocalEndPt(&gRpMessage_ScadaObj),
                                    SystemP_WAIT_FOREVER);
//            DebugP_assert(status == SystemP_SUCCESS);
            (void)status;  // 旧断言关闭后保留返回值，避免未使用告警。
            gIpcYxDataBak[ofs] = gIpcYxData[ofs];
        }
    }
}

uint8_t Scada_RPMessage_InitByShareCfg(void)
{
    scada_rpmsg_share_cfg_t cfg = {0};
    int32_t status;

    /* 只读取R5F1发布的配置；本函数不写运行期开关，避免其它核覆盖R5F1配置快照。 */
    if (platform_comm_geth_share_scada_rpmsg(1U, &cfg) == 0U)
    {
        DebugP_log("[R%d][SCADA] ShareCfg Scada Rpmsg not found\r\n", getCoreNr());
        return SWITCH_OFF;
    }

    /* 共享配置Scada_RPMessage_Func_Run功能关闭时，不创建端点，也不影响本核其它业务启动。 */
    if (cfg.enable != SWITCH_ON)
    {
        DebugP_log("[R%d][SCADA] ShareCfg Scada Rpmsg function switch off\r\n", getCoreNr());
        return SWITCH_OFF;
    }

    platform_comm_geth_update_scada_rpmsg_state(1U);
    status = Scada_TaskInit(cfg.wait_timeout_sec);
    platform_comm_geth_update_scada_rpmsg_state((status == SystemP_SUCCESS) ? 2U : 3U);
    return (status == SystemP_SUCCESS) ? SWITCH_ON : SWITCH_OFF;
}