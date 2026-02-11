
/*Copyright (C), 2023, 国科量子
 *@file    base_funcs.h
 *@brief
 *@date    2023年5月16日
 */

/*--------------------------------------------------------------------------*/

#pragma once

#ifndef _BASE_FUNCS_H_
#define _BASE_FUNCS_H_

#include <arpa/inet.h>
#include <dirent.h>
#include <iconv.h>
#include <ifaddrs.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sstream>
#include <string>

using namespace std;

#define MAXBUFFERLEN 8192
#pragma pack(1)
typedef struct _ST_IP_MSG
{
    char interfaceName[32];      // 网卡内容
    int iIpType;                 // 4或者6
    char addr[INET6_ADDRSTRLEN]; // IP地址内容
    char netmask[16];            // ipV4的netmask
    char broadcast[16];          // ipV4的nbroadcast
} ST_IP_MSG;

#pragma pack()

class CBaseFuncs
{
private:
    /* data */
public:
    CBaseFuncs(){};
    ~CBaseFuncs(){};

public:
    static int GetEndian();
    static int DetectProcess(const char *pcProcessName);
    static void DaemonInit();

    static int Char2Byte(const char *pcIndata, unsigned char *pu8OutData, unsigned int u32OutDataLen);
    static string GetHexString(const unsigned char *pu8Indata, unsigned int u32InDataLen);
    static string GetLocalTime();
    static int GetLocalDateTime(char *pcBuffer);
    static int Get16TimeSize(int i32OriginLen);
    static int code_convert(const char *from_charset, const char *to_charset, char *inbuf, size_t inlen, char *outbuf, size_t outlen);
    static int utf82gbk(const char *inbuf, size_t inlen, char *outbuf, size_t outlen);
    static int gbk2utf8(const char *inbuf, size_t inlen, char *outbuf, size_t outlen);
    static int ReadFile2Buffer(const char *pcFlag, const char *pcFileName, int iFileLen, char *pcBuffer);
    static int WriteBuffer2File(const char *pcFlag, const char *pcFileName, int iFileLen, const char *pcBuffer);
    static int GetInvalidDataLen(const unsigned char *pu8Indata, unsigned int u32InDataLen); // 0x80及若干个0的长度
    static int GetAppPath(char *pucPath);                                                    // 获取APP目录，并在末尾加上"/"
    static int DirIsExists(const char *pucDirPath);                                          // 判断目录是否存在，1存在，0不存在
    static int CreateDir(const char *pucDirPath);                                            // 创建目录
    static int DeleteOverDaysFileInDir(const char *pszDir, int iLimitDays);
    static int DeleteLeftZero(const char *pcIndata, unsigned int u32InDataLen, unsigned char *pu8OutData, unsigned int *pu32OutDataLen);
    static int GetCpuStat(unsigned long long *pu64TotalTime, unsigned long long *pu64UserTime, unsigned long long *pu64SysTime, unsigned long long *pu64IdleTime);
    static int GetMemInfo(unsigned long long *pu64TotalMem, unsigned long long *pu64FreeMem);
    static int GetSystemVersionInfo(char *pcMsg, unsigned int *pu32MsgLen);
    static int GetUUID(char *pcMsg, unsigned int *pu32MsgLen);
    static int GetAllIpContent(ST_IP_MSG *pstIpMsg, unsigned int *pu32IpCount);
    static int GetStrLastNum(const char *pucStr, unsigned int u32StrLen, unsigned int *pu32Num);
    static int SwitchBits2Bytes(unsigned char u8InByte, unsigned char au8Out[8]);
    static int SwitchBits2Bytes(unsigned int u32InByte, unsigned char au8Out[32]);
    static unsigned char Crc8(const unsigned char *data, size_t size);
    static void my_sleep(unsigned int u32Seconds);
    static void my_msleep(unsigned int u32MicroSeconds);
};

#endif
