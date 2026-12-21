/******************************************************************************
 *@copyright  Copyright(c) 2026 RXHK.Co.,Ltd.
 *@file       cfg_text_parse.c
 *@author     wenjunf
 *@date       2026.06.27
 *@brief      配置文件读取和文本配置解析公共接口。
 ******************************************************************************/

#include "cfg_text_parse.h"
#include <string.h>
#include "file_system.h"

/*
 * common 内部读文件缓冲区大小。
 * Core0 当前只读取 irigb_ip.cfg，保留较小缓冲即可；Core1 需要读取 G1.cfg
 * 和 configured.ccd，缓冲区按历史 Core1 配置文件缓冲的 2 * 100 * 4K 尺寸保留。
 * 这里不能使用 Core1 应用侧全局缓冲，避免 common 反向依赖应用工程目录。
 */
#define CFG_CORE0_FILE_BUF_SIZE (32U * 1024U)
#define CFG_CORE1_FILE_BUF_SIZE (2U * 100U * 4096U)

/* 当前统一治理后由 common 负责读取的文件名，字段解析仍由各核应用侧完成。 */
static const char *g_cfg_file_name_table[CFG_FILE_TYPE_MAX] = {
    "irigb_ip.cfg",
    "G1.cfg",
    "configured.ccd"
};

#if defined(CORE_R5F1)
/* 使用 uint32_t 定义缓冲区，保证后续按 32 位累加文件和时地址对齐。 */
static uint32_t g_cfg_file_read_buf[(CFG_CORE1_FILE_BUF_SIZE + 3U) / 4U];
#else
/* Core0 管理核只承载 irigb_ip.cfg 读取，避免无意义占用较大静态内存。 */
static uint32_t g_cfg_file_read_buf[(CFG_CORE0_FILE_BUF_SIZE + 3U) / 4U];
#endif

/*
 * 取得当前核可用的 common 读文件缓冲区。
 * 返回的缓冲区归 common 管理，上层拿到 CFG_FILE_RAW_DATA_S 后应立即完成解析，
 * 下一次 cfg_file_read_by_type() 会覆盖同一块缓冲区。
 */
static uint8_t *cfg_file_get_read_buffer(uint32_t *buffer_size)
{
    if (buffer_size != NULL)
    {
        *buffer_size = (uint32_t)sizeof(g_cfg_file_read_buf);
    }

    return (uint8_t *)&g_cfg_file_read_buf[0];
}

/*
 * 按文件类型读取配置文件或模型文件。
 *
 * 调用方式：
 * 1. Core0 读取 irigb_ip.cfg 时传入 CFG_FILE_TYPE_IRIGB_IP；
 * 2. Core1 读取 G1.cfg 时传入 CFG_FILE_TYPE_G1；
 * 3. Core1 读取 configured.ccd 时传入 CFG_FILE_TYPE_CONFIGURED_CCD。
 *
 * 本函数只处理 FAT 文件打开、长度检查、读取和 File_Sum 校验，不解析业务字段。
 * 成功后 result->file_buf 指向 common 内部静态缓冲区，调用方不要释放，也不要在
 * 下一次读取文件后继续使用旧指针。
 */
int32_t cfg_file_read_by_type(CFG_FILE_TYPE_E file_type, CFG_FILE_RAW_DATA_S *result)
{
    FILE_INFO file_info = {0};
    uint8_t  *read_buf;
    uint32_t  buffer_size;
    uint32_t  read_len_align;
    uint32_t  calc_sum;
    uint32_t *p_u32;
    int32_t   file_handle;
    int32_t   read_len;
    uint32_t  loop_i;

    if ((result == NULL) || (file_type >= CFG_FILE_TYPE_MAX))
    {
        return CFG_FILE_READ_ERR_PARAM;
    }

    memset(result, 0, sizeof(*result));
    result->file_type = file_type;
    result->file_name = g_cfg_file_name_table[file_type];
    result->read_status = CFG_FILE_READ_ERR_PARAM;

    read_buf = cfg_file_get_read_buffer(&buffer_size);
    if ((read_buf == NULL) || (buffer_size == 0U))
    {
        result->read_status = CFG_FILE_READ_ERR_BUFFER;
        return result->read_status;
    }

    file_handle = file_open(result->file_name, FAT_MODE_R_OPEN);
    if (file_handle < 0)
    {
        result->read_status = CFG_FILE_READ_ERR_OPEN;
        return result->read_status;
    }

    if (file_info_read(file_handle, &file_info) < 1U)
    {
        file_close(file_handle, 0);
        result->read_status = CFG_FILE_READ_ERR_INFO;
        return result->read_status;
    }

    if (file_info.Size < 4U)
    {
        file_close(file_handle, 0);
        result->read_status = CFG_FILE_READ_ERR_LENGTH;
        return result->read_status;
    }

    read_len_align = ((file_info.Size + 3U) / 4U) * 4U;
    if (read_len_align > buffer_size)
    {
        file_close(file_handle, 0);
        result->read_status = CFG_FILE_READ_ERR_BUFFER;
        return result->read_status;
    }

    if ((file_info.Use_Flag != 0xA5) || (file_info.File_Sum != file_info.File_Src_Sum))
    {
        file_close(file_handle, 0);
        result->read_status = CFG_FILE_READ_ERR_SUM_INVALID;
        return result->read_status;
    }

    memset(read_buf, 0, buffer_size);
    read_len = file_read(read_buf, 0, file_info.Size, file_handle);
    if (read_len != (int32_t)file_info.Size)
    {
        file_close(file_handle, 0);
        result->read_status = CFG_FILE_READ_ERR_READ;
        return result->read_status;
    }

    if (file_close(file_handle, 0) < 0)
    {
        result->read_status = CFG_FILE_READ_ERR_CLOSE;
        return result->read_status;
    }

    for (loop_i = file_info.Size; loop_i < read_len_align; loop_i++)
    {
        read_buf[loop_i] = 0U;
    }

    calc_sum = 0U;
    p_u32 = (uint32_t *)read_buf;
    for (loop_i = 0; loop_i < (read_len_align / 4U); loop_i++)
    {
        calc_sum += *p_u32;
        p_u32++;
    }

    if (calc_sum != file_info.File_Sum)
    {
        result->read_status = CFG_FILE_READ_ERR_CHECKSUM;
        return result->read_status;
    }

    result->file_buf = read_buf;
    result->file_len = file_info.Size;
    result->file_sum = file_info.File_Sum;
    result->read_status = CFG_FILE_READ_OK;

    return result->read_status;
}

/*
 * 初始化 cfg 文本解析上下文。
 *
 * 调用方需要先准备 CFG_TEXT_CTX_S：
 * - file_buf/file_len 来自 cfg_file_read_by_type() 或应用侧已有文件缓冲区；
 * - ctx->work_buf 指向调用方提供的解析工作区；
 * - ctx->work_buf_size 填工作区字节数。
 *
 * 初始化成功后，底层 ini 解析环境被刷新，后续可以继续使用
 * cfg_text_get_value() / cfg_text_get_split_value()，也可以兼容调用旧的
 * ini_GetVarStr() 系列函数。当前 Core0 的 irigb_ip.cfg 和 Core1 的 G1.cfg
 * 都通过该入口初始化文本解析底座。
 */
int32_t cfg_text_init(const uint8_t *file_buf, uint32_t file_len, CFG_TEXT_CTX_S *ctx)
{
    int work_len_int;

    if ((file_buf == NULL) || (ctx == NULL) || (ctx->work_buf == NULL) || (ctx->work_buf_size == 0U))
    {
        return -1;
    }

    if (file_len == 0U)
    {
        return -2;
    }

    work_len_int = (int)(ctx->work_buf_size / sizeof(int32_t));
    if (work_len_int <= 0)
    {
        return -3;
    }

    ctx->init_ok = 0U;
    if (ini_Initialize((const char *)file_buf, (int *)ctx->work_buf, work_len_int) != 0)
    {
        return -4;
    }

    ctx->init_ok = 1U;
    return 0;
}

/*
 * 按 section/key 读取 cfg 文本中的原始字符串。
 *
 * 返回值直接指向解析工作区中的字符串，调用方不要释放或长期保存。
 * child_count 可选，用于返回该值按逗号分割后的字段个数；不关心时传 NULL。
 */
const int8_t *cfg_text_get_value(CFG_TEXT_CTX_S *ctx, const char *section, const char *key, int32_t *child_count)
{
    if ((ctx == NULL) || (ctx->init_ok == 0U) || (section == NULL) || (key == NULL))
    {
        return NULL;
    }

    return (const int8_t *)ini_GetVarStr(section, key, child_count);
}

/*
 * 从一个配置值字符串中按分隔符截取指定子项。
 *
 * 典型场景：配置值为 "1,2,3" 时，split_char 传 ','，index 从 0 开始取字段。
 * value_ptr 返回的子串仍指向底层解析工作区，value_len 为该子串有效长度。
 */
int32_t cfg_text_get_split_value(const int8_t *src, char split_char, int16_t index, int32_t *value_len, int8_t **value_ptr)
{
    int8_t *split_value;

    if ((src == NULL) || (value_len == NULL) || (value_ptr == NULL))
    {
        return -1;
    }

    split_value = (int8_t *)ini_splitStr((const char *)src, split_char, index, value_len);
    if ((split_value == NULL) || (*value_len <= 0))
    {
        *value_ptr = NULL;
        return -2;
    }

    *value_ptr = split_value;
    return 0;
}

/*
 * 移除文本中的回车和换行。
 *
 * 用于旧 cfg 文本 checksum 计算前的文本规整。dst_size 必须包含结尾 '\0'
 * 的空间；返回写入 dst 的有效字符数，不包含结尾 '\0'。
 */
uint32_t cfg_text_remove_line_break(const uint8_t *src, uint8_t *dst, uint32_t dst_size)
{
    uint32_t src_i = 0U;
    uint32_t dst_i = 0U;

    if ((src == NULL) || (dst == NULL) || (dst_size == 0U))
    {
        return 0U;
    }

    while ((src[src_i] != '\0') && ((dst_i + 1U) < dst_size))
    {
        if ((src[src_i] != '\r') && (src[src_i] != '\n'))
        {
            dst[dst_i] = src[src_i];
            dst_i++;
        }
        src_i++;
    }

    dst[dst_i] = '\0';
    return dst_i;
}

/*
 * 计算 cfg 文本校验和。
 *
 * 规则：跳过回车换行，从文件开头累计到 [CheckCode] 段之前；每 4 个字节按
 * 小端方式组成 32 位整数累加，最后不足 4 字节按 0 补齐。当前主链路优先
 * 使用 FAT 文件表里的 File_Sum 校验，本函数保留给仍需要 cfg 文本内校验
 * 的调用点。
 */
uint32_t cfg_text_calc_checksum(const uint8_t *file_buf)
{
    const char *calc_end;
    const char *src_ptr;
    uint32_t    checksum = 0U;
    uint32_t    word_value = 0U;
    uint32_t    word_byte_index = 0U;
    uint8_t     ch;

    if (file_buf == NULL)
    {
        return 0U;
    }

    src_ptr = (const char *)file_buf;
    calc_end = strstr(src_ptr, "[CheckCode]");
    if (calc_end == NULL)
    {
        calc_end = src_ptr + strlen(src_ptr);
    }

    while (src_ptr < calc_end)
    {
        ch = (uint8_t)(*src_ptr);
        if ((ch != '\r') && (ch != '\n'))
        {
            word_value |= ((uint32_t)ch << (8U * word_byte_index));
            word_byte_index++;
            if (word_byte_index >= 4U)
            {
                checksum += word_value;
                word_value = 0U;
                word_byte_index = 0U;
            }
        }

        src_ptr++;
    }

    if (word_byte_index != 0U)
    {
        checksum += word_value;
    }

    return checksum;
}