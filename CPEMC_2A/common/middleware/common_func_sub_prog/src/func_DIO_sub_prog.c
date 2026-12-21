#ifndef	WINNT
#include "net_all_include.h"
#else
#include	"all_DIO_include.h"
#endif
#include "func_DIO_sub_prog.h"



//////////////////////////////////////////////////////////////////////////
// CCD文件的CRC计算方法
int32_t CCDCrctable[256] = {
    0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f, 0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
    0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2, 0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
    0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
    0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423, 0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
    0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106, 0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d, 0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
    0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950, 0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
    0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
    0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81, 0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
    0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84, 0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
    0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e, 0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
    0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
    0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f, 0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
    0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
    0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc, 0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
    0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d};

// ####################################################################
//   计算CCD的CRC
// ####################################################################
uint32_t crcbyTable(uint32_t crc, uint8_t *data, int32_t length)
{
    uint8_t ch;
    int32_t loop_i = 0;

    for (loop_i = 0; loop_i < length; loop_i++)
    {
        ch  = data[loop_i];
        crc = (crc >> 8) ^ CCDCrctable[(crc ^ ch) & 0xff];
    }
    crc = crc ^ 0xffffffff;
    return crc;
}

// 计算byte校验和
uint8_t sys_CalcCheckSum_8(const uint8_t *dest, uint16_t u16len)
{

    uint8_t u8Sum = 0;
	if (u16len > 1500-2)
        return u8Sum;
    while (u16len--)
    {
        u8Sum += (*dest++);
    }

    return (u8Sum & 0xff);
}

// 计算32位校验和
uint32_t sys_CalcCheckSum_32(uint32_t *p_start, uint32_t sum_len)
{
    uint32_t  sum;
    uint32_t *p_sum_32;
    uint32_t  loop_i;

    p_sum_32 = p_start;
    sum      = 0;
    for (loop_i = 0; loop_i < sum_len; loop_i++)
    {
        sum = sum + (*p_sum_32);
        p_sum_32++;
    }

    return sum;
}

// ##################################################################################
//	CRC计算子程序
// #################################################################################
uint16_t sys_CalcSingleCharCrc(uint16_t u16crc, uint8_t input)
{
    uint8_t i;
    uint8_t temp;

    temp = input;

    for (i = 0; i < 8; i++)
    {
        if ((temp & 0x80) == 0x80)
        {
            if ((u16crc & 0x8000) == 0)
            {
                u16crc ^= 0x0810;
                u16crc = u16crc << 1;
                u16crc = u16crc | 0x0001;
            }
            else
            {
                u16crc = u16crc << 1;
                u16crc = u16crc & 0xfffe;
            }
        }
        else
        {
            if ((u16crc & 0x8000) != 0)
            {
                u16crc ^= 0x0810;
                u16crc = u16crc << 1;
                u16crc = u16crc | 0x00001;
            }
            else
            {
                u16crc = u16crc << 1;
                u16crc = u16crc & 0xfffe;
            }
        }
        temp = temp << 1;
    }
    return (u16crc & 0xffff);
}

// ######################################################################
// 循环任务的CRC子程序
// u16crc--固定为0
// dest--起始地址
// u32len--BYTE长度
// #######################################################################
uint16_t sys_CalcArrayCrc_16_loop(const uint8_t *dest, uint32_t u32len, uint16_t u16crc)
{
    while (u32len--)
    {
        u16crc = sys_CalcSingleCharCrc(u16crc, *dest++);
    }

    return (u16crc & 0xffff);
}

// #################################################################################
//			中断程序用计算CRC
//  #################################################################################

uint16_t sys_CalSingleCharCrc_16_Interrupt(uint16_t u16crc, uint8_t input)
{
    uint8_t i;
    uint8_t temp;

    temp = input;

    for (i = 0; i < 8; i++)
    {
        if ((temp & 0x80) == 0x80)
        {
            if ((u16crc & 0x8000) == 0)
            {
                u16crc ^= 0x0810;
                u16crc = u16crc << 1;
                u16crc = u16crc | 0x0001;
            }
            else
            {
                u16crc = u16crc << 1;
                u16crc = u16crc & 0xfffe;
            }
        }
        else
        {
            if ((u16crc & 0x8000) != 0)
            {
                u16crc ^= 0x0810;
                u16crc = u16crc << 1;
                u16crc = u16crc | 0x00001;
            }
            else
            {
                u16crc = u16crc << 1;
                u16crc = u16crc & 0xfffe;
            }
        }
        temp = temp << 1;
    }
    return (u16crc & 0xffff);
}

uint16_t sys_CalcArrayCrc_16_Interrupt(const uint8_t *dest, uint32_t u32len, uint16_t u16crc)
{
    while (u32len--)
    {
        u16crc = sys_CalSingleCharCrc_16_Interrupt(u16crc, *dest++);
    }

    return (u16crc & 0xffff);
}



// BCD码转10进制
uint8_t GetByteFrmHex(uint8_t data)
{
    uint8_t value;

    value = ((data & 0xf0) >> 4) * 10 + (data & 0x0f);
    return (value);
}


// Core 800MHz
// 按11个指令为1us来计时
void delay_us_app(uint32_t xus)
{

    volatile uint32_t cycles;
    volatile uint32_t loop_i;

    cycles = SYSTEM_CORE_CLOCK / 1000000 * xus;  // Add few cycles penalty

    cycles = cycles / 15;
    for (loop_i = 0; loop_i < cycles; loop_i++)
    {
#ifndef WINNT
        __asm volatile("nop");
#endif
    }
}

void delay_ms_app(uint32_t xms)
{
    uint32_t loop_i;

    for (loop_i = 0; loop_i < 1000; loop_i++)
    {
        delay_us_app(xms);
    }
}


// ########################################################################
//			CAN报文处理子程序区
// ########################################################################
// 判断新收到的CNT是否满足要求
// report_cnt_new--新的CNT，report_cnt_old-旧的CNT
// 返回：TRUE--CNT递增 ，FALSE--不递增
int8_t judge_qd_cnt_add(uint8_t report_cnt_new, uint8_t report_cnt_old)
{
    if (report_cnt_new == 0)
    {  // 序号为0，则无条件接收
        return true;
    }
    if (report_cnt_old == 0)
    {
        return true;
        ;
    }
    if (report_cnt_new == report_cnt_old)
    {  // 重复报文
        return false;
    }

    if ((report_cnt_new >= 0x80) && (report_cnt_old >= 0x80))
    {  // 没有翻转
        if (report_cnt_new > report_cnt_old)
        {
            return true;
        }
        return false;
    }
    if ((report_cnt_new <= 0x80) && (report_cnt_old <= 0x80))
    {
        if (report_cnt_new > report_cnt_old)
        {
            return true;
        }
        return false;
    }

    if ((report_cnt_new < 10) && (report_cnt_old > 0xF0))
    {  // CNT翻转
        return true;
    }
    if ((report_cnt_new > 10) && (report_cnt_new < 0xf0))
    {
        if ((report_cnt_old > 10) && (report_cnt_old < 0xf0))
        {
            if (report_cnt_new > report_cnt_old)
            {
                return true;
            }
        }
    }
    return false;
}

