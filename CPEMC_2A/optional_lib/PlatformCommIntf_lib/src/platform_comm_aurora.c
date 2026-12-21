/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       platform_comm_aurora.c
 *@author     wenjunf
 *@date       2026.05.12
 *@brief      Aurora RTDS 接口实现
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "platform_comm_aurora.h"
#include "gpio_intr.h"
#include "spi_fpga.h"
/*---------------------------------------------------------------------------*/
/*                            Global Variables                               */
/*---------------------------------------------------------------------------*/
AURORA_MANAGER_STRUCT Aurora_Manager = {
    .cfg_flag = false,
};

static AURORA_RAW_PKG_INFO g_aurora_raw_pkg;

AURORA_MONITOR_INFO_STRUCT Aurora_monitor_info;
/*---------------------------------------------------------------------------*/
/*                          Function Definitions                             */
/*---------------------------------------------------------------------------*/
void init_aurora(void)
{
    memset(&Aurora_Manager, 0, sizeof(Aurora_Manager));
    memset(&Aurora_monitor_info, 0, sizeof(Aurora_monitor_info));
    memset(&g_aurora_raw_pkg, 0, sizeof(g_aurora_raw_pkg));

    Aurora_Manager.cfg_flag = true;
}

int32_t sendto_raw_aurora(const uint8_t *pRawPkg,
                          uint32_t       nLength,
                          uint8_t        send_mode,
                          uint32_t       dstport_en_slot1)
{
    static uint16_t         port_frame_cnt = 0;
    AURORA_TX_QUEUE_STRUCT *pTxQueue;
    aurora_tx_frame_t      *pFrame;
    uint32_t                 length_byte = 0;
    uint32_t                 length_byte_aligned = 0;
    uint32_t                 length_4 = 0;
    uint32_t                 *p_uint32 = NULL;
    extern spi_init_param_t spi_init_param_private;

    if (Aurora_Manager.cfg_flag != true)
    {
        Aurora_monitor_info.Aurora_sendraw_err_number++;
        Aurora_monitor_info.Aurora_sendraw_err_location = 10;
        return AURORA_CFG_ERR;
    }

    if (pRawPkg == NULL)
    {
        Aurora_monitor_info.Aurora_sendraw_err_number++;
        Aurora_monitor_info.Aurora_sendraw_err_location = 11;
        return AURORA_PARA_ERR;
    }

    if (nLength > AURORA_MAX_LEN)
    {
        Aurora_monitor_info.Aurora_length_err_number++;
        Aurora_monitor_info.Aurora_sendraw_err_location = 12;
        return AURORA_PARA_ERR;
    }

    pTxQueue = &Aurora_Manager.tx_queue;

    if (((pTxQueue->wr_point + 1) & AURORA_TX_QUEUE_SIZE) == pTxQueue->rd_point)
    {
        Aurora_monitor_info.Aurora_tx_queue_full_number++;
        Aurora_monitor_info.Aurora_sendraw_err_location = 13;
        return AURORA_QUE_FULL;
    }

    pFrame = &pTxQueue->packets[pTxQueue->wr_point];

    port_frame_cnt++;

    pFrame->fream_head     = CPU_TO_FPGA;
    pFrame->port_frame_cnt = port_frame_cnt;

    pFrame->msg_type = FRAME_TYPE_AURORA;

    pFrame->send_mode1 = send_mode & 0x0F;        // 发送模式1
    pFrame->send_mode2 = (send_mode >> 4) & 0x0f; // 发送模式2;

    pFrame->length = nLength;

    pFrame->dstport_en_slot1 = dstport_en_slot1;
    
    uint8_t coreId = getCoreNr();
    switch (coreId)
    {
    case CORE_ID_R0:
        pFrame->irq_num = spi_init_param_private.core_irq_num.r0;
        break;
    case CORE_ID_R1:
        pFrame->irq_num = spi_init_param_private.core_irq_num.r1;
        break;
    case CORE_ID_R2:
        pFrame->irq_num = spi_init_param_private.core_irq_num.r2;
        break;
    case CORE_ID_R3:
        pFrame->irq_num = spi_init_param_private.core_irq_num.r3;
        break;
    default:
        Aurora_monitor_info.Aurora_sendraw_err_number++;
        Aurora_monitor_info.Aurora_sendraw_err_location = 14;
        return AURORA_PARA_ERR;
    }

    memcpy(pFrame->payload, pRawPkg, nLength);

    // 16字节对齐
    length_byte = CAR_HEADER_LEN + pFrame->length + 4; //包含车头、 payload、 校验和
    length_byte_aligned = (length_byte + ALIGNED_SIZE - 1) / ALIGNED_SIZE * ALIGNED_SIZE; // 向上取整到16字节倍数
    pTxQueue->packets_length[pTxQueue->wr_point] = length_byte_aligned; // 将16字节对齐后的总长度入队
    length_4    = (length_byte_aligned / 4) - 1;
    // 填写校验和
    p_uint32           = (uint32_t *)&pFrame->fream_head;
    p_uint32[length_4] = cal_aurora_send_checksum_prog(pFrame);

    pTxQueue->wr_point = (pTxQueue->wr_point + 1) & AURORA_TX_QUEUE_SIZE;

    Aurora_monitor_info.Aurora_sendraw_ok_number++;

    return 0;
}

void pull_aurora_frm_to_pcie(train_tx_t *tx_cfg)
{
    car_tx_t *car;
    uint8_t   car_index = 0;

    aurora_tx_frame_t *p_frame;
    uint16_t           length;

    if (Aurora_Manager.cfg_flag != true)
    {
        Aurora_monitor_info.Aurora_send_int_err_number++;
        Aurora_monitor_info.Aurora_send_int_err_location = 20;
        return;
    }

    if (dequeue_aurora_tx_packet(&p_frame, &length))
    {
        train_tx_get_buff(tx_cfg, CAR_TYPE_B, &car);
        car_index = tx_cfg->write_index_b - 1;
        if (car != NULL)
        {
            memcpy(car, &p_frame->fream_head, length);
            tx_cfg->car_len_b[car_index] = length;
            Aurora_monitor_info.Aurora_send_int_ok_number++;
        }
        else
        {
            Aurora_monitor_info.Aurora_send_int_err_number++;
            Aurora_monitor_info.Aurora_send_int_err_location = 21;
            return;
        }
    }
}

void parse_aurora_data_frame(car_rx_t **car, train_rx_t *train_cfg, uint32_t i)
{
    enqueue_aurora_rx_packet((const aurora_rx_frame_t *)car[i]);
}

int32_t aurora_rxfifo_to_app(callback_recvfrom_aurora pCallback, int32_t nCount)
{
    int32_t           ret;
    int32_t           validpkgnum = 0;
    aurora_rx_frame_t *rxFrame = NULL;

    if ((pCallback == NULL) || (nCount <= 0))
    {
        Aurora_monitor_info.Aurora_recv_err_number++;
        Aurora_monitor_info.Aurora_recv_err_location = 10;
        return AURORA_PARA_ERR;
    }

    while (nCount--)
    {
        ret = dequeue_aurora_rx_packet(&rxFrame);

        if (ret != 0)
        {
            break;
        }

        g_aurora_raw_pkg.nLength     = rxFrame->length;
        g_aurora_raw_pkg.pRawPkg     = rxFrame->payload;
        g_aurora_raw_pkg.nTimeTag    = rxFrame->time_stamp;
        g_aurora_raw_pkg.PortType    = rxFrame->port_type;
        g_aurora_raw_pkg.Src_Slot_ID = rxFrame->src_slot;
        g_aurora_raw_pkg.Src_Port_ID = rxFrame->src_port;

        pCallback(&g_aurora_raw_pkg);

        validpkgnum++;
    }

    return validpkgnum;
}

bool dequeue_aurora_tx_packet(aurora_tx_frame_t **pFrame, uint16_t *pLength)
{
    AURORA_TX_QUEUE_STRUCT *pTxQueue;

    if (Aurora_Manager.cfg_flag != true)
    {
        Aurora_monitor_info.Aurora_send_int_err_number++;
        Aurora_monitor_info.Aurora_send_int_err_location = 1;
        return false;
    }

    if ((pFrame == NULL) || (pLength == NULL))
    {
        Aurora_monitor_info.Aurora_send_int_err_number++;
        Aurora_monitor_info.Aurora_send_int_err_location = 2;
        return false;
    }

    pTxQueue = &Aurora_Manager.tx_queue;
    if (pTxQueue->rd_point == pTxQueue->wr_point)
    {
        return false;
    }

    *pFrame            = &pTxQueue->packets[pTxQueue->rd_point];
    *pLength           = pTxQueue->packets_length[pTxQueue->rd_point];
    pTxQueue->rd_point = (pTxQueue->rd_point + 1) & AURORA_TX_QUEUE_SIZE;

    return true;
}

int32_t enqueue_aurora_rx_packet(const aurora_rx_frame_t *pFrame)
{
    AURORA_RX_QUEUE_STRUCT *pRxQueue;

    if (Aurora_Manager.cfg_flag != true)
    {
        Aurora_monitor_info.Aurora_recv_err_number++;
        Aurora_monitor_info.Aurora_recv_err_location = 1;
        return AURORA_CFG_ERR;
    }

    if (pFrame == NULL)
    {
        Aurora_monitor_info.Aurora_recv_err_number++;
        Aurora_monitor_info.Aurora_recv_err_location = 2;
        return AURORA_PARA_ERR;
    }
    
    if (pFrame->length > AURORA_MAX_LEN)
    {
        Aurora_monitor_info.Aurora_recv_err_number++;
        Aurora_monitor_info.Aurora_recv_err_location = 3;
        return AURORA_LENGTH_ERR;
    }
    pRxQueue = &Aurora_Manager.rx_queue;

    if (((pRxQueue->wr_point + 1) & AURORA_RX_QUEUE_SIZE) == pRxQueue->rd_point)
    {
        return AURORA_QUE_FULL;
    }

    memcpy(&pRxQueue->packets[pRxQueue->wr_point], pFrame, CAR_HEADER_LEN+pFrame->length);

    pRxQueue->wr_point = (pRxQueue->wr_point + 1) & AURORA_RX_QUEUE_SIZE;

    return 0;
}

int32_t dequeue_aurora_rx_packet(aurora_rx_frame_t **pFrame)
{
    AURORA_RX_QUEUE_STRUCT *pRxQueue;

    if (Aurora_Manager.cfg_flag != true)
    {
        Aurora_monitor_info.Aurora_recv_err_number++;
        Aurora_monitor_info.Aurora_recv_err_location = 4;
        return AURORA_CFG_ERR;
    }

    if (pFrame == NULL)
    {
        Aurora_monitor_info.Aurora_recv_err_number++;
        Aurora_monitor_info.Aurora_recv_err_location = 5;
        return AURORA_PARA_ERR;
    }

    pRxQueue = &Aurora_Manager.rx_queue;

    if (pRxQueue->rd_point == pRxQueue->wr_point)
    {
        return AURORA_QUE_EMPTY;
    }

    *pFrame = &pRxQueue->packets[pRxQueue->rd_point];

    pRxQueue->rd_point = (pRxQueue->rd_point + 1) & AURORA_RX_QUEUE_SIZE;

    return 0;
}

// 计算aurora列车发送校验和
// 返回校验和
uint32_t cal_aurora_send_checksum_prog(aurora_tx_frame_t *tx_frame)
{
    uint32_t        calc_checksum;
    uint32_t        length_byte;
    uint32_t        length_16 = 0;  // 16字节个数
    uint32_t        length_4  = 0;  // 4字节个数
    const uint32_t *p_uint32;

    // 计算32位加和
    p_uint32 = (const uint32_t *)&tx_frame->fream_head;

    length_byte = CAR_HEADER_LEN + tx_frame->length + 4;  // 包含车头、 payload、 校验和

    length_16 = (length_byte + ALIGNED_SIZE - 1) / ALIGNED_SIZE;
    length_4  = (length_16 * 4) - 1;

    calc_checksum = 0;
    for (uint32_t i = 0; i < length_4; i++)
    {
        calc_checksum += p_uint32[i];
    }

    return calc_checksum;
}