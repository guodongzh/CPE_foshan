/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       can_ipc.c
 *@author     wenjunf
 *@date       2025.04.01
 *@brief      CAN网核间通信底层接口
 *@par        History
 *Date        Version   Author     Description
 *2025.04.01  1.0       wenjunf    CAN网核间通信底层接口
 ******************************************************************************/
// #if defined(CORE_R5F0) || defined(CORE_R5F1)
/*---------------------------------------------------------------------------*/
/*                             Include Files                                 */
/*---------------------------------------------------------------------------*/
#include "ipc_common.h"
#include "can_ipc.h"
#include "net_profile.h"
#include "down_file_can_interface.h"
#include "spi_fpga.h"

/* -------------------------------------------------------------------------- */
/*                            Global Variables                                */
/* -------------------------------------------------------------------------- */
can_car_rx_t can_rx_shm[CAN_NUM][CAN_B_CAR_NUM] __attribute__((section(".rx_can_que")))       = {0};
uint32_t     can_reg_rx_shm[CAN_NUM][CAN_REG_NUM] __attribute__((section(".rx_can_reg_que"))) = {0};

can_car_tx_t r0_tx_r1_canque[CAN_NUM][CAN_S_CAR_NUM] __attribute__((section(".r0_tx_r1_canque"))) = {0};
can_car_tx_t r2_tx_r1_canque[CAN_NUM][CAN_S_CAR_NUM] __attribute__((section(".r2_tx_r1_canque"))) = {0};
can_car_tx_t r3_tx_r1_canque[CAN_NUM][CAN_S_CAR_NUM] __attribute__((section(".r3_tx_r1_canque"))) = {0};

CORE_CAN_QUEUE_MONITOR_INF_STRUCT Core_Can_queue_monitor_inf = {0};

#ifdef CORE_R5F1
uint8_t core1_can_tx_fifo_full = 0;
// R0核CAN网报文的PCIE私有发送队列，用于缓存多个核对同一个can端口的发送报文
pcie_can_tx_queue_t pcie_r1_tx_canque[CAN_NUM] = {0};
#endif

// R0核/R1核发送私有循环队列，用于缓存R0核/R1核can应用的发送报文
pcie_can_tx_queue_t ipc_tx_canque[CAN_NUM] = {0};

#ifdef CORE_R5F0
// 不考虑核间can通讯
static tx_ctrl_t can_tx_ctrls[CAN_NUM] = {
    [0].frame_num      = S_CAR_MAX_NUM,
    [0].active_buf_idx = 0,
    [0].last_send_cnt  = 0,

    [1].frame_num      = S_CAR_MAX_NUM,
    [1].active_buf_idx = 0,
    [1].last_send_cnt  = 0,

    [2].frame_num      = S_CAR_MAX_NUM,
    [2].active_buf_idx = 0,
    [2].last_send_cnt  = 0,
};  // 发送R0
#endif

#ifdef CORE_R5F1
static rx_ctrl_t can_rx_ctrls[SHM_DIR_NUM][CAN_NUM] = {
    [0][0].frame_num      = S_CAR_MAX_NUM,  // R1->R0 : CAN0
    [0][0].active_buf_idx = 0,
    [0][0].last_recv_cnt  = 0,

    [0][1].frame_num      = S_CAR_MAX_NUM,  // R1->R0 : CAN1
    [0][1].active_buf_idx = 0,
    [0][1].last_recv_cnt  = 0,

    [0][2].frame_num      = S_CAR_MAX_NUM,  // R1->R0 : CAN2
    [0][2].active_buf_idx = 0,
    [0][2].last_recv_cnt  = 0,
};  // 接收R1/R2/R3/A53方向
#endif

/* -------------------------------------------------------------------------- */
/*                          Function Declarations                             */
/* -------------------------------------------------------------------------- */
static uint8_t verify_can_checksum(can_car_tx_t *tx_frame);
static void    calc_checksum(can_car_tx_t *tx_frame);
#ifdef CORE_R5F1
static bool enqueue_pcie_can_frame(uint8_t can_id, const can_car_tx_t *packet);
static bool dequeue_pcie_can_frame(uint8_t can_id, can_car_tx_t **packet);
#endif
static bool enqueue_can_tx_frame(uint32_t can_perip, can_car_tx_t *packet);
static bool dequeue_can_tx_frame(uint32_t can_perip, can_car_tx_t *packet);
/* -------------------------------------------------------------------------- */
/*                          Function Definitions                              */
/* -------------------------------------------------------------------------- */
#ifdef CORE_R5F1
/**
 * CAN网报文转发R1负责：负责将FPGA->CPU的PCIE列车CAN网数据拷贝到核间共享接收缓冲区
 * @param car_addr: 传车厢首地址
 * @param car_idx
 * @param effect_car_num
 */
void pcie_to_can_rxque(uint8_t *car_addr, uint8_t car_idx, uint8_t effect_car_num)
{
    static uint8_t write_idx_local[3] = {0};
    // 端口映射(can0,can1,can2: 0,1,2)
    uint8_t       can_id         = ((car_rx_t *)car_addr)->src_port;
    uint8_t      *canx_write_pos = &ipc_shm_info.rx_ctrl_info.canx_write_pos[0];
    can_car_rx_t *dst_frame      = &can_rx_shm[can_id][(write_idx_local[can_id] + 1) & 0x3F];

    memcpy(dst_frame, car_addr, sizeof(can_car_rx_t));  // can报文长度固定
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
    rx_convert_byte_order(&dst_frame->payload);         // 转换can应用报文的字节序
#pragma GCC diagnostic pop

#if defined(__aarch64__) || defined(__arm__)
    __asm__ __volatile__("dsb sy"
                         "\n\t"
                         :
                         :
                         : "memory");
    __asm__ __volatile__("isb sy"
                         "\n\t"
                         :
                         :
                         : "memory");
#endif
    cache_wb_com(dst_frame, sizeof(can_car_rx_t), CacheP_TYPE_ALLD);

    write_idx_local[can_id] = (write_idx_local[can_id] + 1) & 0x3F;  // 最多64帧CAN网报文

    // 最后一帧时共享写索引（对所有can报文都刷新写索引）
    if (car_idx == effect_car_num - 1)
    {
        memcpy(canx_write_pos, write_idx_local, sizeof(write_idx_local));
#if defined(__aarch64__) || defined(__arm__)
        __asm__ __volatile__("dsb sy"
                             "\n\t"
                             :
                             :
                             : "memory");
        __asm__ __volatile__("isb sy"
                             "\n\t"
                             :
                             :
                             : "memory");
#endif
    }
}

/**
 * 管理核R0:
 * FPGA每个中断向Core0循环发送1个Can寄存器的内容，
 * Core0将该寄存器按序号放到相应的共享内存中
 * @param car_addr: 传车厢首地址
 */
inline void pcie_to_can_reg_rxque(void *LoopFbkData)
{
    uint8_t can_perip  = ((can_reg_t *)LoopFbkData)->can_perip;
    uint8_t can_reg_id = ((can_reg_t *)LoopFbkData)->reg_id;

    // 检测FPGA上行can_id和can_reg_id
    if (can_perip >= 3 || can_reg_id >= 9)
    {
        // can_id上送异常
        // can_reg_id上送异常
        return;
    }
    can_reg_rx_shm[can_perip][can_reg_id] = ((can_reg_t *)LoopFbkData)->can_reg;
}
#endif

void tx_convert_byte_order(each_can_report_t *p_can_report)
{
    uint32_t id_word = 0;
    uint32_t id_struct;

    // 获取原始的CAN扩展帧ID
    id_struct = p_can_report->can_efid;

    // 对CAN扩展帧ID进行位操作，调整其格式
    id_struct <<= 3;
    id_word |= id_struct & 0xffe00000;
    id_word |= (id_struct & 0x001ffff8) >> 2;
    id_word &= ~(0x01 << 0);
    id_word |= (0x01 << 19);
    id_word &= ~(0x01 << 20);

    // 将调整后的ID写回CAN报告结构
    p_can_report->can_efid = id_word;

    // can_data部分：前4个字节做一次字节反转
    uint32_t *data0 = (uint32_t *)&p_can_report->can_data[0];
    *data0          = ntohl(*data0);

    // can_data部分：后4个字节也做一次字节反转
    uint32_t *data1 = (uint32_t *)&p_can_report->can_data[4];
    *data1          = ntohl(*data1);
}

void rx_convert_byte_order(each_can_report_t *p_can_report)
{
    uint32_t raw_id = p_can_report->can_efid;

    uint32_t  extracted_id = 0;
    uint32_t *data         = NULL;

    // 提取标准ID部分（bit[31:21]），放到扩展ID的高11位
    extracted_id |= (raw_id >> 21) & 0x7FF;  // 11 bits

    // 左移给扩展ID空出18位
    extracted_id <<= 18;

    // 提取扩展ID部分（bit[18:1]），放到扩展ID的低18位
    extracted_id |= (raw_id >> 1) & 0x3FFFF;  // 18 bits

    // 更新结构体
    p_can_report->can_efid = extracted_id;

    // can_data部分：前4个字节做一次字节反转
    data  = (uint32_t *)p_can_report->can_data;
    *data = ntohl(*data);

    data  = (uint32_t *)&p_can_report->can_data[4];
    *data = ntohl(*data);
}

/**
 * 应用层获取Can寄存器的内容
 * @param can_perip: can序号
 * @param reg_ID: 寄存器序号，从0开始
 * @param p_can_Regstate: Can状态寄存器返回值
 */
inline void get_Can_stateReg_prog(uint8_t can_perip, uint8_t reg_ID, uint32_t *p_can_Regstate)
{
    cache_inv_com(&can_reg_rx_shm[can_perip], sizeof(can_reg_rx_shm[can_perip]), CacheP_TYPE_ALL);
    *p_can_Regstate = can_reg_rx_shm[can_perip][reg_ID];
}

#ifdef CORE_R5F1
/**
 * 管理核R0:
 * 核间通信接收：顺序扫描除本核以外的用于核间通信的报文发送缓冲区
 * 当前仅用作转发A53核心的以太网报文到 PCIE
 */
volatile uint32_t tx_r1_can_frame_cnt     = 0;
volatile uint32_t tx_r1_err_can_frame_cnt = 0;

void ipc_scan_can_txque_to_pcie(void)
{
    can_car_tx_t *frame = NULL;

    // 按顺序扫描各核共享内存队列
    // TODO 目前只扫描R0->R1核的CAN网报文
    for (uint8_t can_idx = 0; can_idx < CAN_NUM; ++can_idx)
    {
        can_car_tx_t *shm  = &r0_tx_r1_canque[can_idx][0];
        rx_ctrl_t    *ctrl = &can_rx_ctrls[0][can_idx];  // 只转发R1发送的CAN网报文
        cache_inv_com(r0_tx_r1_canque, sizeof(r0_tx_r1_canque), CacheP_TYPE_ALL);
        for (uint8_t i = 0; i < ctrl->frame_num; ++i)  // 遍历缓存区读空为止
        {
            uint8_t  buf_idx       = ctrl->active_buf_idx;
            uint32_t ipc_frame_cnt = shm[buf_idx].ipc_frame_cnt;
            uint32_t last_recv_cnt = ctrl->last_recv_cnt;

            // 判断是否为新数据?
            bool is_new_frame = check_frame_u32_cnt_add(ipc_frame_cnt, last_recv_cnt);
            if (is_new_frame)
            {
                frame = &shm[buf_idx];
#if CHK_CAN_SUM
                bool sum_ok = verify_can_checksum(frame);  // 判断核间通信校验和
                if (sum_ok)
                {
                    tx_r1_can_frame_cnt++;
                    // TODO 若为新数据则存入各Can的循环发送队列中
                    enqueue_pcie_can_frame(can_idx, frame);
                }
                else
                {
                    tx_r1_err_can_frame_cnt++;
                    Core_Can_queue_monitor_inf.Can_send_err_number[can_idx]++;
                    Core_Can_queue_monitor_inf.Can_send_err_location[can_idx] = 2;
                }
#else
                enqueue_pcie_can_frame(can_idx, frame);
#endif
                // 切换缓冲区
                ctrl->active_buf_idx = ((ctrl->active_buf_idx + 1) & (ctrl->frame_num - 1));
            }
            ctrl->last_recv_cnt = ipc_frame_cnt;  // 更新帧计数值
        }
    }
}

bool inline is_core1_pcie_can_tx_fifo_full(uint8_t can_idx)
{
    // bit0~bit2: 对应CAN0~CAN2的发送FIFO满标志
    return (core1_can_tx_fifo_full & (0x01 << can_idx));
}

/**
 * CAN发送管理：R1核:将CAN网报文用PCIE发出(R1->PCIE->FPGA)
 * g_train_tx[6]: CAN网报文使用快速6号列车小车厢
 * @param can_car_tx_t *packet
 */
void pull_can_frm_to_pcie(train_tx_t *tx_cfg)
{
    car_tx_t       *car;
    uint8_t         car_index       = 0;
    can_car_tx_t   *packet          = NULL;
    static uint32_t hw_gpio_isr_cnt = 0;
    bool            should_send     = false;
    hw_gpio_isr_cnt++;
    extern spi_init_param_t spi_init_param_private;
    uint32_t                r1_main_intr_time = spi_init_param_private.core1_main_intr_time;

    // 根据控制周期判断发送频率
    // 若控制周期大于等于125us,则每周期都要发送CAN网报文
    // 若控制周期小于125us,则每125us发送一次CAN网报文
    if (r1_main_intr_time >= 125)
    {
        should_send = true;  // 控制周期>=125us，每次都发送
    }
    else
    {
        should_send = (hw_gpio_isr_cnt & 0x01);  // 控制周期<125us，隔次发送
    }
    if (should_send)
    {
        for (uint8_t can_idx = 0; can_idx < CAN_NUM; ++can_idx)
        {
            // 获取CAN网发送FIFO是否已满标志
            bool is_full = is_core1_pcie_can_tx_fifo_full(can_idx);
            if (is_full)
            {
                // 记录对应CAN的FIFO满错误次数
                switch (can_idx)
                {
                case 0:
                    Core_Can_queue_monitor_inf.Can0_fifo_full_number++;
                    break;
                case 1:
                    Core_Can_queue_monitor_inf.Can1_fifo_full_number++;
                    break;
                case 2:
                    Core_Can_queue_monitor_inf.Can2_fifo_full_number++;
                    break;
                default:
                    break;
                }
                continue; // 若FIFO满则跳过
            }
            
            if (dequeue_pcie_can_frame(can_idx, &packet))
            {
                train_tx_get_buff(tx_cfg, CAR_TYPE_S, &car);
                car_index = tx_cfg->write_index_s - 1;
                if (car != NULL)
                {
                    // 发送端保证长度16字节对齐
                    // CAN网报文长度固定，发送端需对补零的字节清零
                    uint16_t length = sizeof(can_car_tx_t) - 4u;  // 除去核间帧计数
                    memcpy(car, &packet->fream_head, length);
                    tx_cfg->car_len_s[car_index] = length;
                    Core_Can_queue_monitor_inf.Can_send_Core1_2_FPGA_OK_number[can_idx]++;
                }
                else
                {
                    Core_Can_queue_monitor_inf.Can_send_err_number[can_idx]++;
                    Core_Can_queue_monitor_inf.Can_send_err_location[can_idx] = 1;
                }
            }
        }
    }
}
#endif

/**
 * CAN应用 R1核:
 * 核间通信接收：扫描核间共享接收缓冲区，从中取出一帧数据
 */
each_can_report_t *ipc_scan_can_rxque(uint32_t can_perip)
{
    static uint8_t     read_idx[CAN_NUM] = {0};
    each_can_report_t *can_frame         = NULL;
    uint8_t           *write_idx         = &ipc_shm_info.rx_ctrl_info.canx_write_pos[can_perip];

    // 循环读取帧，当本地读索引等于写索引时，停止读取
    if (read_idx[can_perip] != *write_idx)
    {
        can_frame = &can_rx_shm[can_perip][(read_idx[can_perip] + 1) & 0x3F].payload;
        // 更新索引
        read_idx[can_perip] = (read_idx[can_perip] + 1) & 0x3F;
    }
    return can_frame;
}

// CAN应用 R1核:
// 驱动层填写发送Core共享内存
// can_perip—can序号，从1开始
// 返回：TRUE—发送正确  ，FALSE—发送出错
// 功能：将本Core的各Can网循环队列中各取出1帧Can发送报文，填到Core1的乒乓共享内存中
bool can_txfifo_to_fpga(uint32_t can_perip)
{
    can_car_tx_t packet = {0};

    if (dequeue_can_tx_frame(can_perip, &packet))
    {
#ifdef CORE_R5F1
        enqueue_pcie_can_frame(can_perip, &packet);
#endif
#ifdef CORE_R5F0
        ipc_prog_pkg_to_can_txque(can_perip, &packet);
#endif
        return true;
    }
    else
    {
        return false;
    }
}

#ifdef CORE_R5F0
/**
 * CAN应用 R0核通过核间通信发给 R1核转发
 * 核间通信发送：将应用报文写入共享发送缓存区
 * @param dir 共享内存方向
 * @param packet 发送报文
 */
void ipc_prog_pkg_to_can_txque(uint32_t can_perip, can_car_tx_t *packet)
{
    // 获取发送给对应核心的共享内存指针
    if (can_perip <= 2u)
    {
        tx_ctrl_t    *ctrl    = &can_tx_ctrls[can_perip];
        uint8_t       buf_idx = ctrl->active_buf_idx;
        can_car_tx_t *shm     = &r0_tx_r1_canque[can_perip][0];
        can_car_tx_t *frame   = &shm[buf_idx];

        // 将一帧报文写入共享发送队列
        memcpy(frame, packet, sizeof(can_car_tx_t));

        // 更新计数器(变量溢出回1)
        ctrl->last_send_cnt  = (ctrl->last_send_cnt + 1 == 0) ? 1 : (ctrl->last_send_cnt + 1);
        frame->ipc_frame_cnt = ctrl->last_send_cnt;
        cache_wb_com(frame, sizeof(can_car_tx_t), CacheP_TYPE_ALLD);

        // 切换缓冲区
        ctrl->active_buf_idx = ((ctrl->active_buf_idx + 1) & (ctrl->frame_num - 1));
        Core_Can_queue_monitor_inf.Can_send_Corex_2_Core1_number++;
    }
}
#endif

// CAN应用 Rx核:
// can_perip—can序号，从0开始
// 需发送Can网的报文
int8_t Can_send_app(uint32_t can_perip, each_can_report_t *p_can_report)
{
    bool            status                 = true;
    can_car_tx_t    packet                 = {0};
    static uint16_t can_frame_cnt[CAN_NUM] = {0};
    uint8_t coreId = getCoreNr();

    if (can_perip >= CAN_NUM)
    {
        DebugP_log("ERROR: can_perip:%d invalid![Can_send_app]\r\n", can_perip);
        return -1;  // 无效的socket_ID
    }

    if (p_can_report == NULL)
    {
        DebugP_log("ERROR: p_can_report is invalid![Can_send_app]\r\n");
        return -2;
    }

    tx_convert_byte_order(p_can_report);

    can_frame_cnt[can_perip]++;
    packet.fream_head     = CPU_TO_FPGA;
    packet.port_frame_cnt = can_frame_cnt[can_perip];

    extern spi_init_param_t spi_init_param_private;
    if (coreId == 0)
    {
        packet.irq_num = spi_init_param_private.core_irq_num.r0;
    }
    else if (coreId == 1)
    {
        packet.irq_num = spi_init_param_private.core_irq_num.r1;
    }
    packet.send_mode1 = 1;  // 立即发送
    packet.send_mode2 = 0;
    packet.length     = sizeof(each_can_report_t);
    packet.dstport_en_slot1 |= (1 << can_perip);
    packet.msg_type = FRAME_TYPE_CAN;
    memcpy(&packet.payload, p_can_report, sizeof(each_can_report_t));

    calc_checksum(&packet);

    status = enqueue_can_tx_frame(can_perip, &packet);
    if (!status)
    {
        return -3;
    }

    return true;
}

/**
 *  CAN应用 R1核:
 * @param can_perip : can序号,从0开始
 * @param pCallback : 回调函数接口
 * @param nCount : 回调函数重复调用个数,读空立即退出,若为0则读空为止
 * @param pEnv : 一个预留的指针，传参用。默认可赋 NULL
 * @return : 实际处理的报文数量
 */
int32_t can_rxfifo_to_app(uint32_t can_perip, callback_recvfrom_can pCallback, uint32_t nCount, void *pEnv)
{
    int32_t            validpkgnum = 0;
    uint32_t           maxCount;
    each_can_report_t *p_can_frame = NULL;

    if (can_perip >= CAN_NUM)
    {
        //        DebugP_log("ERROR: can_perip:%d invalid![can_rxfifo_to_app]\r\n", can_perip);
        return -1;  // 无效的socket_ID
    }

    if (pCallback == NULL)
    {
        //        DebugP_log("ERROR: pCallback == NULL![can_rxfifo_to_app]\r\n");
        return -2;  // 无效的回调函数
    }

    // 若 nCount 为 0，则设为队列最大值，保证循环读取直到队列为空
    maxCount = (nCount == 0) ? CAN_B_CAR_NUM : nCount;
    while (maxCount--)
    {
        p_can_frame = ipc_scan_can_rxque(can_perip);
        // 按fpga-can寄存器组帧
        if (p_can_frame != NULL)
        {
            cache_inv_com(p_can_frame, sizeof(each_can_report_t), CacheP_TYPE_ALL);
#ifdef CORE_R5F0
            if (pCallback(p_can_frame) == FALSE)
            {
                // Core0按实际CAN通道将一键下载响应压入独立处理队列。
                if (can_perip == CAN1_APP_ID)
                {
                    down_file_push_rec_can1_queue_int(p_can_frame);
                }
                else if (can_perip == CAN2_APP_ID)
                {
                    down_file_push_rec_can2_queue_int(p_can_frame);
                }
            }
#else
            pCallback(p_can_frame);  // 其它Core没有一键下载报文
#endif

            Core_Can_queue_monitor_inf.Can_rec_callback_number++;
            validpkgnum++;
        }
        else
        {
            break;
        }
    }
    return validpkgnum;
}

static bool enqueue_can_tx_frame(uint32_t can_perip, can_car_tx_t *packet)
{
    pcie_can_tx_queue_t *queue  = &ipc_tx_canque[can_perip];
    queue->packets[queue->tail] = *packet;
    uint8_t newTail             = (queue->tail + 1) & CAN_QUEUE_MASK;

    if (newTail == queue->head)
    {
        // 队列满，覆盖最旧的数据包
        queue->head = (queue->head + 1) & CAN_QUEUE_MASK;
        queue->tail = newTail;
        return false;
    }
    else
    {
        queue->tail = newTail;
        return true;
    }
}

static bool dequeue_can_tx_frame(uint32_t can_perip, can_car_tx_t *packet)
{
    pcie_can_tx_queue_t *queue = &ipc_tx_canque[can_perip];
    if (queue->head == queue->tail)
    {
        return false;  // 队列为空
    }

    *packet     = queue->packets[queue->head];
    queue->head = (queue->head + 1) & CAN_QUEUE_MASK;
    return true;
}

#ifdef CORE_R5F1
// 从pcie_can发送队列入队报文
static bool enqueue_pcie_can_frame(uint8_t can_id, const can_car_tx_t *packet)
{
    pcie_can_tx_queue_t *queue = &pcie_r1_tx_canque[can_id];

    queue->packets[queue->tail] = *packet;
    uint8_t newTail             = (queue->tail + 1) & CAN_QUEUE_MASK;

    if (newTail == queue->head)
    {
        // 队列满，覆盖最旧的数据包
        queue->head = (queue->head + 1) & CAN_QUEUE_MASK;
        queue->tail = newTail;
        Core_Can_queue_monitor_inf.Can_send_err_number[can_id]++;
        Core_Can_queue_monitor_inf.Can_send_err_location[can_id] = 3;
        return false;
    }
    else
    {
        Core_Can_queue_monitor_inf.Can_send_Core1_Rec_Corex_number++;
        queue->tail = newTail;
        return true;
    }
}

// 从pcie_can发送队列出队报文
static bool dequeue_pcie_can_frame(uint8_t can_id, can_car_tx_t **packet)
{
    pcie_can_tx_queue_t *queue = &pcie_r1_tx_canque[can_id];

    if (queue->head == queue->tail)
    {
        return false;  // 队列为空
    }

    // TODO 取指针返回，省略拷贝

    *packet     = &queue->packets[queue->head];
    queue->head = (queue->head + 1) & CAN_QUEUE_MASK;
    return true;
}
#endif

static void calc_checksum(can_car_tx_t *tx_frame)
{
    uint32_t calc_checksum = 0;

    // 计算32位加和
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Waddress-of-packed-member"
    uint32_t *data = (uint32_t *)(&tx_frame->fream_head);
    #pragma GCC diagnostic pop

    // 不计算帧计数加和校验
    uint16_t length = CAR_HEADER_LEN + 4 + tx_frame->length;
    uint16_t diff   = length % ALIGNED_SIZE;
    if (diff != 0)
    {
        diff = ALIGNED_SIZE - diff;
        length += diff;
    }
    uint32_t data_size = length / 4 - 1;
    for (uint32_t i = 0; i < data_size; i++)
    {
        calc_checksum += data[i];
    }

    tx_frame->sum_check = calc_checksum;
}

static uint8_t verify_can_checksum(can_car_tx_t *tx_frame)
{
    uint32_t calc_checksum = 0;
    uint16_t length        = 0;
    // 计算32位加和
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Waddress-of-packed-member"
    uint32_t *data = (uint32_t *)(&tx_frame->fream_head);
    #pragma GCC diagnostic pop
    length         = CAR_HEADER_LEN + 4 + tx_frame->length;

    uint16_t diff = length % ALIGNED_SIZE;
    if (diff != 0)
    {
        diff = ALIGNED_SIZE - diff;
        length += diff;
    }

    uint32_t data_size = length / 4 - 1;
    for (uint32_t i = 0; i < data_size; i++)
    {
        calc_checksum += data[i];
    }

    // 比较计算的和校验与结构体中的 checksum
    return (calc_checksum == data[data_size]) ? 1 : 0;
}

/**
 * @brief 根据槽位号和核号生成主控板卡 CAN ID
 *
 * @return uint8_t CAN ID，返回 0 表示无效
 */
uint8_t calc_master_canid(void)
{
    uint8_t slot_id = get_Current_Slot_ID();
    uint8_t core_id = getCoreNr();
    uint8_t base_id = 0x41;  // 默认槽位（未插机箱时按槽位0处理）
    uint8_t offset  = 0;

    /* 槽位基础 CAN ID：只处理 0、2、4，其余按默认 0x41 */
    switch (slot_id)
    {
    case 0:
        base_id = 0x41;
        break;
    case 2:
        base_id = 0x51;
        break;
    case 4:
        base_id = 0x61;
        break;
    default:
        base_id = 0x41;  // 未插机箱，槽位乱数 → 按槽位0处理
        break;
    }

    /* 核号偏移 */
    switch (core_id)
    {
    case 0:
        offset = 0;
        break;
    case 1:
        offset = 1;
        break;
    case 3:
        offset = 2;
        break;
    case 4:
        offset = 3;
        break;
    default:
        offset = 0;  // 未定义核号 → 按核0处理
        break;
    }

    return base_id + offset;
}

// #endif