#ifndef _PII_ASN1_H_
#define _PII_ASN1_H_ 1

/* asn.1 simple data */
typedef struct
{
    uint32 tag : 8;
    uint32 len : 8;
    uint32 LOrS : 8;  // BOOL类型时代表状态，其他情况下代表字节个数的低位
    uint32 dlen : 8;

    union
    {
        uint32 data[2];
        int    str[18];
    } value;
} tAsn1Data;

typedef struct
{
    uint8 tag;
    uint8 len;
    union
    {
        uint8 BoolVal;
        uint8 data[8];
        char  str[64];
    } value;
} tAsn1Datan;

typedef struct
{
    uint8 tag;
    uint8 transfer_code;
    uint8 len;
    uint8 buff[8];
} tAsn1Datan_transfer_code_struct;

// 32位数据转8位数据
typedef struct
{
    uint32 value_h1 : 8;  // 高地址
    uint32 value_h2 : 8;
    uint32 value_l1 : 8;
    uint32 value_l2 : 8;  // 低地址
} STRUCT_32_TO_8;

// 32位数据转16位数据
typedef struct
{
    uint32 value_h : 16;  // 高地址
    uint32 value_l : 16;  // 低地址
} STRUCT_32_TO_16;

typedef struct
{
    uint16 value_h : 8;  // 高地址
    uint16 value_l : 8;  // 低地址
} STRUCT_16_TO_8;

/* 读取ASN.1的长度 */

/* 读取ASN.1的长度 */
/* (uint8 *)_p指向tag，执行完毕后指向数据,len--长度 */
// i--1--8位 ,2--16位
#define asn1_buff2Length_sv(_p, _len)                                                                                                                \
    {                                                                                                                                                \
        uint8 i_;                                                                                                                                    \
        i_ = *++_p;                                                                                                                                  \
        _p++;                                                                                                                                        \
        if (0x80 & i_)                                                                                                                               \
        {                                                                                                                                            \
            switch (0x7f & i_)                                                                                                                       \
            {                                                                                                                                        \
            case 1:                                                                                                                                  \
                _len = *_p++;                                                                                                                        \
                break;                                                                                                                               \
            case 2:                                                                                                                                  \
                _len = (*_p++) << 8;                                                                                                                 \
                _len += *_p++;                                                                                                                       \
                break;                                                                                                                               \
            default:                                                                                                                                 \
                _p -= 2;                                                                                                                             \
                _len = 0;                                                                                                                            \
                break;                                                                                                                               \
            }                                                                                                                                        \
        }                                                                                                                                            \
        else                                                                                                                                         \
            _len = i_;                                                                                                                               \
    }

#define asn1_buff2Length(cnt, _p, _len)                                                                                                              \
    {                                                                                                                                                \
        uint8 i_;                                                                                                                                    \
        i_ = *++_p;                                                                                                                                  \
        _p++;                                                                                                                                        \
        if (0x80 & i_)                                                                                                                               \
        {                                                                                                                                            \
            switch (0x7f & i_)                                                                                                                       \
            {                                                                                                                                        \
            case 1:                                                                                                                                  \
                _len = *_p++;                                                                                                                        \
                cnt += 3;                                                                                                                            \
                break;                                                                                                                               \
            case 2:                                                                                                                                  \
                _len = (*_p++) << 8;                                                                                                                 \
                _len += *_p++;                                                                                                                       \
                cnt += 4;                                                                                                                            \
                break;                                                                                                                               \
            default:                                                                                                                                 \
                _p -= 2;                                                                                                                             \
                _len = 0;                                                                                                                            \
                break;                                                                                                                               \
            }                                                                                                                                        \
        }                                                                                                                                            \
        else                                                                                                                                         \
        {                                                                                                                                            \
            _len = i_;                                                                                                                               \
            cnt += 2;                                                                                                                                \
        }                                                                                                                                            \
    }

/* 从ASN.1读取int8 */
#define asn1_readBool(_b, _asn1)  _b = _asn1->LOrS

/* 从ASN.1读取int8 */
#define asn1_readBooln(_b, _asn1) _b = _asn1->value.BoolVal

extern int8 asn1_writeBooln(int8 val, tAsn1Datan *p_asn1, int8 check_tag_flag);

/* 从ASN.1读取整数 */
extern void asn1_readInt(uint32 *i, const tAsn1Data *p);
/* 从ASN.1读取整数 */
extern void asn1_readIntn(uint32 *i, const tAsn1Datan *p);

/* 将int写入ASN.1，len随数据大小变化 */
// extern void  asn1_writeVarInt(uint32 i, tAsn1Data * p);

/* 将int写入ASN.1，len随数据大小变化 */
// extern void  asn1_writeVarIntn(uint32 i, tAsn1Datan * p);

/* 将utc写入ASN.1，len=8 */
// extern void  asn1_writeUtcTime(UTC_TIME * utc, tAsn1Data * p);

/* 将utc写入ASN.1，len=8 */
extern int8 asn1_writeUtcTimen(UTC_TIME *utc, tAsn1Datan *p, int8 check_tag_flag);

/* 从ASN.1读取utc，len=8 */
extern void asn1_readUtcTime(UTC_TIME *utc, const tAsn1Datan *p);

/* 将8位数据进行32位对齐，不足补零 */
extern int asn1_buff8to32(int *pbuf32, char *pBuff8, int datalen);

// extern void  asn1_writeStr(tAsn1Datan * p,char *pBuff8, uint8 datalen);

/* 将FLOAT32写入ASN.1，len=5 */
// extern void  asn1_writeFloat(float32 f, tAsn1Data * p);

/* 将FLOAT32写入ASN.1，len=5 */
extern int8 asn1_writeFloatn(float32 f, tAsn1Datan *p);

/* 将4字节模拟量数值不经处理直接写入ASN.1，len=5 */
// extern void  asn1_writeFloat32(uint8 *pbuf, tAsn1Data * p);
// extern void  asn1_writeFloat32n(uint8 *pbuf, tAsn1Datan * p);
// extern void asn1_writeInt(uint32 i, tAsn1Data * p);
extern int8 asn1_writeIntn(uint32 i, tAsn1Datan *p, int8 check_tag_flag);
extern int8 asn1_write_signed_Intn(int32 i, tAsn1Datan *p);
extern int8 asn1_write_unsigned_Intn(uint32 i, tAsn1Datan *p);
// extern void asn1_writeInt32(uint32 i, tAsn1Data * p);
extern uint32 asn1_readInt32(tAsn1Data *p);

// extern void asn1_writeInt32n(uint32 i, tAsn1Datan * p);
extern uint32 asn1_readInt32n(tAsn1Datan *p);
extern uint32 asn1_readVarIntn(tAsn1Datan *p);
extern uint16 pii_read16(const void *p);
extern int8   asn1_judge_high_bit(const tAsn1Datan *p);
uint8         asn1_readBoolRtn(tAsn1Datan *p);
int32         asn1_compareAsn1Key(const void *buff, const char *str);
int32         asn1_compareAsn1Key_qd(const void *buff, const char *str);

#endif