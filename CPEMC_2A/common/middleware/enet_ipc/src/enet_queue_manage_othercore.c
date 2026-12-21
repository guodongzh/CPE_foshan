/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       enet_queue_manage_othercore.c
 *@author     wenjunf
 *@date       2024.07.01
 *@brief      以太网核间通信底层其他核接口
 *@par        History
 *Date        Version   Author     Description
 *2024.07.01  1.0       wenjunf    以太网核间通信底层其他核接口
 ******************************************************************************/

/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "net_all_include.h"
#include "spi_fpga.h"

CORE_ENET_QUEUE_MONITOR_INF_STRUCT Core_enet_queue_monitor_inf;

extern tx_ctrl_t tx_ctrls[SHM_DIR_NUM];
#ifndef CORE_R5F0
// 获取对应共享内存指针，各核的报文发送到共享队列中
// Src_Core_ID --报文来源的Core序号
static enet_car_tx_t *get_send_shm_to_txfifo(uint8_t Src_Core_ID)
{

    if (Src_Core_ID == CORE1_ID)
    {
        return r1_tx_r0_que[0];
    }
    else if (Src_Core_ID == CORE2_ID)
    {
        return r2_tx_r0_que[0];
    }
    else if (Src_Core_ID == CORE3_ID)
    {
        return r3_tx_r0_que[0];
    }
    else if (Src_Core_ID == CORE53_ID)
    {
        return a_tx_r0_que;
    }
    else
    {
        return NULL;
    }
}

// 各Core->R0:核间通信发送：将应用报文写入Core0共享发送缓存区
void ipc_prog_othercore_rawpkg_to_shm_txque(enet_car_tx_t *p_frame_src)
{
    // 获取发送给对应核心的共享内存指针
    tx_ctrl_t      *p_ctrl_dest;
    uint8_t         buf_idx_dest;
    enet_car_tx_t  *p_shm_dest;  // 读取当前共享队列指针
    enet_car_tx_t  *p_frame_dest;
    static uint32_t ipc_shmque_frame_cnt = 0;
    uint32_t        length_byte;
    uint32_t        length_16 = 0;  // 16字节个数
    uint32_t        length_4  = 0;  // 4字节个数
    uint8_t         Core_ID;

    Core_ID = get_Current_Core_ID();  // 获得当前Core序号

    p_shm_dest = get_send_shm_to_txfifo(Core_ID);  // 读取当前共享队列指针
    if (p_shm_dest == NULL)
    {
        Core_enet_queue_monitor_inf.Enet_send_err_number++;
        Core_enet_queue_monitor_inf.Enet_send_err_location = 10;
        return;
    }
    p_ctrl_dest  = &tx_ctrls[Core_ID];
    buf_idx_dest = p_ctrl_dest->active_buf_idx;
    p_frame_dest = &p_shm_dest[buf_idx_dest];

    ipc_shmque_frame_cnt++;  // 从1开始
    if (ipc_shmque_frame_cnt == 0)
    {  // 防止反转 为0
        ipc_shmque_frame_cnt = 1;
    }
    p_frame_src->ipc_frame_cnt = ipc_shmque_frame_cnt;  // 核间通信帧计数

    length_byte = CAR_HEADER_LEN + p_frame_src->length + 4;  /// 包含车头、 payload、 校验和
    // 16字节对齐
    length_16 = (length_byte + ALIGNED_SIZE - 1) / ALIGNED_SIZE;
    length_4  = length_16 * 4;

    length_4    = length_4 + 1;  // ipc_frame_cnt
    length_byte = length_4 * 4;  // 转换为Byte

    // 将一帧报文写入共享内存
    memcpy(p_frame_dest, p_frame_src, length_byte);
    cache_wb_com(p_frame_dest, length_byte, CacheP_TYPE_ALL);  // 刷新Cache

    // 切换缓冲区
    p_ctrl_dest->active_buf_idx = ((p_ctrl_dest->active_buf_idx + 1) & (p_ctrl_dest->frame_num - 1));

    Core_enet_queue_monitor_inf.Enet_send_Core_2_ShmRam_queue_OK_number++;
}

/*
 * @brief 其他核从应用发送队列中取出一帧报文，直接装入PCIe发送列车拉走
 * @param 无
 * @return 无
 * @note 该函数只能在其他核调用,且只能在主中断内调用
 */
void hw_enet_pcie_send_train_to_fpga(void)
{
#if defined(CORE_R5F1)
    train_tx_t *tx_cfg = &g_train_tx[7]; // 特定以太网端口数据进快速7号列车大车厢
#elif defined(CORE_R5F2)
    train_tx_t *tx_cfg = &g_train_tx[6]; // 特定以太网端口数据进快速6号列车大车厢
#elif defined(CORE_R5F3)
    train_tx_t *tx_cfg = &g_train_tx[5]; // 特定以太网端口数据进快速5号列车大车厢
#endif
    car_tx_t                     *car;
    uint8_t                       car_index = 0;
    EACH_TX_SOCKET_CONFIG_STRUCT *p_each_tx_socket_config;
    EACH_TX_QUEUE_STRUCT         *p_Tx_queue = NULL;
    uint32_t                      loop_socket;
    enet_car_tx_t                *p_frame_src;
    uint16_t                      length          = 0;
    bool                          should_send     = false;
    static uint32_t               hw_gpio_isr_cnt = 0;

    extern spi_init_param_t spi_init_param_private;
    uint32_t                r1_main_intr_time = spi_init_param_private.core1_main_intr_time;

    hw_gpio_isr_cnt++;
    should_send = (r1_main_intr_time >= 125) ? true : (hw_gpio_isr_cnt & 0x01);
    if (should_send)
    {
        for (loop_socket = 1; loop_socket < MAX_METH_SOCKET_ID; loop_socket++)
        {
            p_each_tx_socket_config = &Tx_Meth_Socket_Manager.tx_socket_configs[loop_socket];
            if (p_each_tx_socket_config->send_mode != 0 && p_each_tx_socket_config->cfg_flag == true)
            {
                p_Tx_queue = &p_each_tx_socket_config->queue;
                break;
            }
        }
        if ((p_Tx_queue == NULL) || (p_Tx_queue->rd_point == p_Tx_queue->wr_point))
        {
            // 未找到可发送的队列或该队列缓存区空
            Core_enet_queue_monitor_inf.Enet_send_err_number++;
            Core_enet_queue_monitor_inf.Enet_send_err_location = 33;
        }
        else
        {
            train_tx_get_buff(tx_cfg, CAR_TYPE_B, &car);  // 向PCIe发送列车序号
            car_index = tx_cfg->write_index_b - 1;
            if (car != NULL)  // 没有空车厢
            {
                p_frame_src = &p_Tx_queue->packets[p_Tx_queue->rd_point];
                length      = CAR_HEADER_LEN + p_frame_src->length + 4;  // 包含车头、 payload、 校验和
                // 16字节对齐
                length = (length + ALIGNED_SIZE - 1) / ALIGNED_SIZE;
                length = length * ALIGNED_SIZE;
                memcpy(car, ((uint8_t *)p_frame_src) + sizeof(p_frame_src->ipc_frame_cnt), length);
                tx_cfg->car_len_b[car_index] = length;
                p_Tx_queue->rd_point++;
                p_Tx_queue->rd_point &= TX_QUEUE_SIZE;
            }
            else
            {
                Core_enet_queue_monitor_inf.Enet_send_err_number++;
                Core_enet_queue_monitor_inf.Enet_send_err_location = 34;
            }
        }
    }
    // 刷新索引车列车
#if defined(CORE_R5F1)
    Core_enet_queue_monitor_inf.Enet_send_Core1_2_FPGA_OK_number++;
    train_tx_update_header(&g_train_tx[7]);  // 应用决定单独的外网口走PCIe的快速7号列车
#endif
}
#endif