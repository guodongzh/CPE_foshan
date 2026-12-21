#ifndef _CFG_TEXT_PARSE_H
#define _CFG_TEXT_PARSE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "cfg_prase_drv.h"

#define CFG_PARSE_NAME_LEN        (32U)
#define CFG_PARSE_DETAIL_LEN      (64U)
#define CFG_PARSE_DIAG_MAX_NUMBER (8U)

/* 当前公共读取接口实际支持的文件类型。字段语义仍由各核应用侧解析。 */
typedef enum
{
    CFG_FILE_TYPE_IRIGB_IP = 0,
    CFG_FILE_TYPE_G1,
    CFG_FILE_TYPE_CONFIGURED_CCD,
    CFG_FILE_TYPE_MAX
} CFG_FILE_TYPE_E;

/* FAT 文件读取阶段的统一错误码，应用侧据此转换为本核告警或监视信息。 */
typedef enum
{
    CFG_FILE_READ_OK = 0,
    CFG_FILE_READ_ERR_PARAM = -1,
    CFG_FILE_READ_ERR_OPEN = -2,
    CFG_FILE_READ_ERR_INFO = -3,
    CFG_FILE_READ_ERR_LENGTH = -4,
    CFG_FILE_READ_ERR_BUFFER = -5,
    CFG_FILE_READ_ERR_SUM_INVALID = -6,
    CFG_FILE_READ_ERR_READ = -7,
    CFG_FILE_READ_ERR_CLOSE = -8,
    CFG_FILE_READ_ERR_CHECKSUM = -9
} CFG_FILE_READ_STATUS_E;

/* 原始文件读取结果，供 Core0/Core1 应用侧继续做字段解析、CRC 计算或告警转换。 */
typedef struct
{
    CFG_FILE_TYPE_E file_type;    /* 本次读取的文件类型。 */
    const char     *file_name;    /* common 内部匹配到的文件名。 */
    uint8_t        *file_buf;     /* common 静态读文件缓冲区，下一次读文件会被覆盖。 */
    uint32_t        file_len;     /* FAT 文件表记录的有效文件长度。 */
    uint32_t        file_sum;     /* FAT 文件表记录的 File_Sum。 */
    int32_t         read_status;  /* CFG_FILE_READ_STATUS_E，便于调用方保存最后状态。 */
} CFG_FILE_RAW_DATA_S;

/* 单条解析诊断信息，预留给应用侧把 common 错误桥接为本核告警。 */
typedef struct
{
    int32_t         err_code;
    uint32_t        err_step;
    CFG_FILE_TYPE_E file_type;
    int8_t          section_or_tag[CFG_PARSE_NAME_LEN];
    int8_t          field_name[CFG_PARSE_NAME_LEN];
    int8_t          detail_msg[CFG_PARSE_DETAIL_LEN];
} CFG_PARSE_DIAG_S;

/* 固定长度诊断列表，避免 common 引入动态内存或应用侧告警依赖。 */
typedef struct
{
    uint32_t         diag_number;
    CFG_PARSE_DIAG_S diag_list[CFG_PARSE_DIAG_MAX_NUMBER];
} CFG_PARSE_DIAG_LIST_S;

typedef struct
{
    uint8_t *work_buf;       /* 调用方提供的解析工作区，初始化成功后底层 ini 索引保存在这里。 */
    uint32_t work_buf_size;  /* work_buf 的字节数，接口内部会换算成 ini_Initialize 需要的 int 个数。 */
    uint8_t init_ok;         /* 1=当前上下文已经初始化成功，0=未初始化或初始化失败。 */
} CFG_TEXT_CTX_S;

/*
 * 按文件类型统一读取配置文件或模型文件。
 * 返回值为 CFG_FILE_READ_STATUS_E，成功后 result 中带出原始缓冲区、长度和文件和。
 *
 * 注意：result->file_buf 指向 common 内部静态缓冲区，下一次调用本接口会覆盖
 * 该缓冲区。应用侧应在读取成功后立即完成 irigb_ip.cfg、G1.cfg 或
 * configured.ccd 的字段解析/CRC 计算。
 */
int32_t      cfg_file_read_by_type(CFG_FILE_TYPE_E file_type, CFG_FILE_RAW_DATA_S *result);

/*
 * 使用 common 内唯一的 ini/cfg 底层解析器初始化文本上下文。
 * file_buf 需要是以 '\0' 结尾的文件内容；cfg_file_read_by_type() 返回的缓冲区
 * 已经清零补齐，可直接传入。初始化成功后，应用侧可以继续使用旧 ini_GetVarStr()
 * 读取字段，也可以使用 cfg_text_get_value() 读取字段。
 */
int32_t      cfg_text_init(const uint8_t *file_buf, uint32_t file_len, CFG_TEXT_CTX_S *ctx);

/*
 * 按 section/key 读取 cfg 文本中的原始字符串。
 * 返回指针由解析上下文管理，调用方不要释放，也不要在下一次 cfg_text_init()
 * 后继续保存旧指针。
 */
const int8_t *cfg_text_get_value(CFG_TEXT_CTX_S *ctx, const char *section, const char *key, int32_t *child_count);

/*
 * 按分隔符拆分配置值，返回指定序号的子串。
 * index 从 0 开始；value_ptr 指向原字符串内部位置，value_len 返回子串长度。
 */
int32_t      cfg_text_get_split_value(const int8_t *src, char split_char, int16_t index, int32_t *value_len, int8_t **value_ptr);

/*
 * 计算 cfg 文本在 [CheckCode] 之前的 32 位分组校验和。
 * 当前主链路优先使用 FAT 文件表 File_Sum，本接口用于兼容仍需要文本内
 * CheckCode 的场景。
 */
uint32_t     cfg_text_calc_checksum(const uint8_t *file_buf);

/* 移除回车换行，得到用于 checksum 计算或日志比对的连续文本。 */
uint32_t     cfg_text_remove_line_break(const uint8_t *src, uint8_t *dst, uint32_t dst_size);

#ifdef __cplusplus
}
#endif

#endif
