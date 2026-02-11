

#include "base_funcs.h"

/*--------------------------
函数功能:获得系统字节序
1 大端序;0 小端序;-1 未知
-----------------------*/
int CBaseFuncs::GetEndian()
{
    union
    {
        unsigned short s;
        unsigned char c[sizeof(short)];
    } un;
    un.s = 0x1234;

    if(sizeof(short) == 2)
    {
        if(un.c[0] == 0x12 && un.c[1] == 0x34)
        {
            printf("big-endian\n");
            return 1;
        }
        else if(un.c[0] == 0x34 && un.c[1] == 0x12)
        {
            printf("little-endian\n");
            return 0;
        }
        else
        {
            printf("unkowmn\n");
            return -1;
        }
    }

#if __BYTE_ORDER == __LITTLE_ENDIAN
    printf("little-endian\n");
#else
    printf("big-endian\n");
#endif
}

/*---------------------------
功能描述：进程设为守护进程
---------------------------*/
void CBaseFuncs::DaemonInit()
{
    int iPid;
    if(iPid = fork())
    {
        exit(0);
    }
    else if(iPid < 0)
    {
        exit(1);
    }

    setsid();
    chdir("./");
    umask(0);
}

/*--------
功能描述:判断进程是否存在
1:存在
0:不存在
---------*/
int CBaseFuncs::DetectProcess(const char *pcProcessName)
{
    FILE *pFp       = NULL;
    char aBuff[512] = {0};
    char aPs[128]   = {0};

    memset(aPs, 0x00, sizeof(aPs));
    sprintf(aPs, "ps -ef|grep -c '%s$' ", pcProcessName);
    strcpy(aBuff, "ABNORMAL");
    if((pFp = popen(aPs, "r")) != NULL)
    {
        while(fgets(aBuff, 512, pFp) != NULL)
        {
            if(atoi(aBuff) >= 2)
            {
                pclose(pFp);
                return 1;
            }
        }
    }

    if(strcmp(aBuff, "ABNORMAL") == 0)
    {
        return 0;
    }

    pclose(pFp);
    return 0;
}

int CBaseFuncs::Char2Byte(const char *pcIndata, unsigned char *pu8OutData, unsigned int u32OutDataLen)
{
    char arrTemp[3];
    char *pcToken;
    for(unsigned int i = 0; i < u32OutDataLen; i++)
    {
        memset(arrTemp, 0x00, sizeof(arrTemp));
        memcpy(arrTemp, pcIndata + i * 2, 2);
        pu8OutData[i] = (unsigned char)strtoul(arrTemp, &pcToken, 16);
    }
    return 1;
}

string CBaseFuncs::GetHexString(const unsigned char *pu8Indata, unsigned int u32InDataLen)
{
    ostringstream strRet;
    char arrTemp[3];
    for(unsigned int i = 0; i < u32InDataLen; i++)
    {
        memset(arrTemp, 0x00, sizeof(arrTemp));
        sprintf(arrTemp, "%02X", pu8Indata[i]);
        strRet << arrTemp;
    }

    return strRet.str();
}

string CBaseFuncs::GetLocalTime()
{
    time_t objLongTime;
    struct tm stNewTime;
    struct timeval stTMsec;
    char arrBuffer[100];

    /*------毫秒---------------*/
    gettimeofday(&stTMsec, NULL);
    time(&objLongTime);
    memset(&stNewTime, 0x00, sizeof(stNewTime));
    localtime_r(&objLongTime, &stNewTime);
    sprintf(arrBuffer, "%04d-%02d-%02d %02d:%02d:%02d:%03d ", (stNewTime.tm_year + 1900), (stNewTime.tm_mon + 1), stNewTime.tm_mday, stNewTime.tm_hour, stNewTime.tm_min, stNewTime.tm_sec,
            stTMsec.tv_usec / 1000);

    return string(arrBuffer);
}

int CBaseFuncs::GetLocalDateTime(char *pcBuffer)
{
    time_t objLongTime;
    struct tm stNewTime;

    time(&objLongTime);
    memset(&stNewTime, 0x00, sizeof(stNewTime));
    localtime_r(&objLongTime, &stNewTime);
    sprintf(pcBuffer, "%04d%02d%02d", (stNewTime.tm_year + 1900), (stNewTime.tm_mon + 1), stNewTime.tm_mday);

    return 1;
}

int CBaseFuncs::Get16TimeSize(int i32OriginLen)
{
    int i32NewLen = i32OriginLen;
    if(i32OriginLen % 16 != 0) // 明文长度不是16的整数倍，补齐16的整数倍
    {
        i32NewLen = i32OriginLen + (16 - i32OriginLen % 16);
    }
    return i32NewLen;
}

int CBaseFuncs::code_convert(const char *from_charset, const char *to_charset, char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    iconv_t cd;
    char **pin  = &inbuf;
    char **pout = &outbuf;

    cd = iconv_open(to_charset, from_charset);
    if(cd == 0) return -1;
    memset(outbuf, 0, outlen);
    if(iconv(cd, pin, &inlen, pout, &outlen) == -1) return -1;
    iconv_close(cd);
    *pout = '\0';

    return 0;
}

int CBaseFuncs::utf82gbk(const char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    // return code_convert("utf-8", "gb2312", (char*)inbuf, inlen, outbuf, outlen);
    // return code_convert("utf-8", "gbk", (char*)inbuf, inlen, outbuf, outlen);
    return code_convert("utf-8", "gb18030", (char *)inbuf, inlen, outbuf, outlen);
}

int CBaseFuncs::gbk2utf8(const char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    // return code_convert("gb2312", "utf-8", (char*)inbuf, inlen, outbuf, outlen);
    // return code_convert("gbk", "utf-8", (char*)inbuf, inlen, outbuf, outlen);
    return code_convert("gb18030", "utf-8", (char *)inbuf, inlen, outbuf, outlen);
}

/*-----------
功能描述：读取文件 cFileName中的内容到Buffer
返回值：大于0 成功
0 错误
------------*/
int CBaseFuncs::ReadFile2Buffer(const char *pcFlag, const char *pcFileName, int iFileLen, char *pcBuffer)
{
    FILE *pFp;
    size_t sCount, sReadCount;
    int iRet = 0;
    pFp      = fopen(pcFileName, pcFlag);
    if(NULL == pFp)
    {
        return 0;
    }

    sCount     = 0;
    sReadCount = 0;
    while(!feof(pFp))
    {
        sReadCount = fread(pcBuffer + sReadCount, sizeof(char), iFileLen - sCount, pFp);
        if((ferror(pFp)) && (!feof(pFp)))
        {
            iRet = 0;
            break;
        }

        sCount = sCount + sReadCount;
        if((int)sCount == iFileLen)
        {
            iRet = sCount;
            break;
        }
    }

    fclose(pFp);
    return iRet;
}

int CBaseFuncs::WriteBuffer2File(const char *pcFlag, const char *pcFileName, int iFileLen, const char *pcBuffer)
{
    FILE *pFp;
    int iNLeft, iNSend, iNCount;
    int iRet = 0;

    pFp = fopen(pcFileName, pcFlag);
    if(NULL == pFp)
    {
        return 0;
    }

    iNLeft = iFileLen;
    iNSend = 0;
    while(iNLeft > 0)
    {
        iNCount = fwrite(pcBuffer + iNSend, sizeof(char), iNLeft, pFp);
        if(ferror(pFp))
        {
            iRet = 0;
            break;
        }

        iNLeft = iNLeft - iNCount;
        iNSend = iNSend + iNCount;
        if(iNSend == iFileLen)
        {
            iRet = 1;
            break;
        }
    }

    fflush(pFp);
    fclose(pFp);
    return iRet;
}

int CBaseFuncs::GetInvalidDataLen(const unsigned char *pu8Indata, unsigned int u32InDataLen)
{
    int i32InvalidDataLen = 0;
    int iFinishFlag       = 0;
    u32InDataLen--; // 到达最后一个值

    unsigned char u8Temp = *(pu8Indata + u32InDataLen);

    while(1)
    {
        switch(u8Temp)
        {
        case 0x80:
            i32InvalidDataLen++;
            iFinishFlag = 1;
            break;
        case 0x00:
            i32InvalidDataLen++;
            u32InDataLen--;
            iFinishFlag = 0;
            break;
        default:
            iFinishFlag = 1;
            break;
        }
        if(1 == iFinishFlag)
        {
            break;
        }
        u8Temp = *(pu8Indata + u32InDataLen);
    }
    return i32InvalidDataLen;
}

int CBaseFuncs::GetAppPath(char *pucPath)
{
    char aPathName[256] = {0};

    if(!getcwd(aPathName, 256))
    {
        return 0;
    }

    if(aPathName[strlen(aPathName) - 1] != '/')
    {
        strcat(aPathName, "/");
    }

    memcpy(pucPath, aPathName, strlen(aPathName));
    return 1;
}

int CBaseFuncs::DirIsExists(const char *pucDirPath)
{
    int iRet = 0;
    DIR *pDp;

    pDp = opendir(pucDirPath);
    if(pDp != NULL)
    {
        closedir(pDp);

        iRet = 1;
    }

    return iRet;
}

int CBaseFuncs::CreateDir(const char *pucDirPath)
{
    int iRet = 1;

    if(0 == DirIsExists(pucDirPath))
    {
        if(mkdir(pucDirPath, 0777) != 0)
        {
            iRet = 0;
        }
    }

    return iRet;
}

int CBaseFuncs::DeleteOverDaysFileInDir(const char *pszDir, int iLimitDays)
{
    DIR *pDp;
    int iCurDays;
    time_t objCurTime, objFileTime;
    struct tm stTmCur, stTmFile;
    char szFileName[256];
    struct dirent *pDirp;
    struct stat stFile;

    /*-------打开目录-------*/
    if(NULL == (pDp = opendir(pszDir)))
    {
        return 0;
    }

    /*------获得当前时间----------*/
    time(&objCurTime);
    memset(&stTmCur, 0x00, sizeof(struct tm));
    localtime_r(&objCurTime, &stTmCur);

    /*------删除文件----------*/
    while((pDirp = readdir(pDp)) != NULL)
    {
        if(strcmp(pDirp->d_name, ".") == 0 || strcmp(pDirp->d_name, "..") == 0)
        {
            continue;
        }

        /*----读取文件---------*/
        memset(szFileName, 0x00, sizeof(szFileName));
        sprintf(szFileName, "%s%s", pszDir, pDirp->d_name);
        stat(szFileName, &stFile);
        objFileTime = stFile.st_ctime;
        memset(&stTmFile, 0x00, sizeof(struct tm));
        localtime_r(&objFileTime, &stTmFile);

        iCurDays = stTmCur.tm_yday;
        if(stTmCur.tm_yday < stTmFile.tm_yday)
        {
            iCurDays = iCurDays + 365;
        }

        if((iCurDays - stTmFile.tm_yday) > iLimitDays)
        {
            remove(szFileName);
        }
    }

    closedir(pDp);
    return 1;
}

int CBaseFuncs::DeleteLeftZero(const char *pcIndata, unsigned int u32InDataLen, unsigned char *pu8OutData, unsigned int *pu32OutDataLen)
{
    int iLeftZeroCount = 0;
    while(1)
    {
        if(*(pcIndata + iLeftZeroCount) == 0x00)
        {
            iLeftZeroCount++;
        }
        else
        {
            break;
        }

        if(iLeftZeroCount >= u32InDataLen)
        {
            break;
        }
    }
    *pu32OutDataLen = u32InDataLen - iLeftZeroCount;
    memcpy(pu8OutData, pcIndata + iLeftZeroCount, *pu32OutDataLen);

    return 1;
}

/*------
得到CPU总的使用时间和空闲时间
成功返回1
失败返回小于0
---*/
int CBaseFuncs::GetCpuStat(unsigned long long *pu64TotalTime, unsigned long long *pu64UserTime, unsigned long long *pu64SysTime, unsigned long long *pu64IdleTime)
{
    FILE *pFp = NULL;
    char aLineText[512];
    char *pToken;
    char *pSaveOpt;
    char *pTr;
    unsigned long long u64User    = 0;
    unsigned long long u64Nice    = 0;
    unsigned long long u64System  = 0;
    unsigned long long u64Idle    = 0;
    unsigned long long u64Iowait  = 0;
    unsigned long long u64Irq     = 0;
    unsigned long long u64SoftIrq = 0;

    int iRet = 0;
    pFp      = fopen("/proc/stat", "r");
    if(NULL == pFp)
    {
        return -1;
    }

    memset(aLineText, 0x00, sizeof(aLineText));
    if(NULL == fgets(aLineText, sizeof(aLineText), pFp))
    {
        fclose(pFp);
        return -2;
    }

    if(strncmp(aLineText, "cpu", 3) != 0)
    {
        fclose(pFp);
        return -3;
    }

    printf("\n");
    printf(aLineText);
    printf("\n");

    //  name user     nice system idle       iowait irq  softirq
    //  cpu  10163218 3945 520028 4001051325 5026 312963 2132374 0 0 0
    pToken  = strtok_r(aLineText, " ", &pSaveOpt);
    pToken  = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64User = strtoul(pToken, &pTr, 10);

    pToken  = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64Nice = strtoul(pToken, &pTr, 10);

    pToken    = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64System = strtoul(pToken, &pTr, 10);

    pToken  = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64Idle = strtoul(pToken, &pTr, 10);

    pToken    = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64Iowait = strtoul(pToken, &pTr, 10);

    pToken = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64Irq = strtoul(pToken, &pTr, 10);

    pToken     = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64SoftIrq = strtoul(pToken, &pTr, 10);

    printf("%lld %lld %lld %lld %lld %lld %lld\n", u64User, u64Nice, u64System, u64Idle, u64Iowait, u64Irq, u64SoftIrq);

    *pu64TotalTime = u64User + u64Nice + u64System + u64Idle + u64Iowait + u64Irq + u64SoftIrq;
    *pu64SysTime   = u64System;
    *pu64UserTime  = u64User;
    *pu64IdleTime  = u64Idle;

    fclose(pFp);
    return 1;
}

/*------
得到内存总的使用量和空闲量
成功返回1
失败返回小于0
---*/
int CBaseFuncs::GetMemInfo(unsigned long long *pu64TotalMem, unsigned long long *pu64FreeMem)
{
    FILE *pFp = NULL;
    char aLineText1[512];
    char aLineText2[512];
    char *pToken;
    char *pSaveOpt;
    char *pTr;
    unsigned long long u64TotalMem = 0;
    unsigned long long u64FreeMem  = 0;

    int iRet = 0;
    pFp      = fopen("/proc/meminfo", "r");
    if(NULL == pFp)
    {
        return -1;
    }

    memset(aLineText1, 0x00, sizeof(aLineText1));
    if(NULL == fgets(aLineText1, sizeof(aLineText1), pFp))
    {
        fclose(pFp);
        return -2;
    }

    if(NULL == fgets(aLineText2, sizeof(aLineText2), pFp))
    {
        fclose(pFp);
        return -3;
    }

    printf("\n");
    printf(aLineText1);
    printf("\n");

    printf("\n");
    printf(aLineText2);
    printf("\n");

    // MemTotal: 65324864 kB
    // MemFree : 24909440 kB

    if(strncmp(aLineText1, "MemTotal", strlen("MemTotal")) != 0)
    {
        fclose(pFp);
        return -4;
    }

    if(strncmp(aLineText2, "MemFree", strlen("MemFree")) != 0)
    {
        fclose(pFp);
        return -5;
    }

    // MemTotal: 65324864 kB
    pToken      = strtok_r(aLineText1, ":", &pSaveOpt);
    pToken      = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64TotalMem = strtoul(pToken, &pTr, 10);

    // MemFree : 24909440 kB
    pToken     = strtok_r(aLineText2, ":", &pSaveOpt);
    pToken     = strtok_r(pSaveOpt, " ", &pSaveOpt);
    u64FreeMem = strtoul(pToken, &pTr, 10);

    *pu64TotalMem = u64TotalMem;
    *pu64FreeMem  = u64FreeMem;

    printf("%lld %lld\n", u64TotalMem, u64FreeMem);

    fclose(pFp);
    return 1;
}

int CBaseFuncs::GetSystemVersionInfo(char *pcMsg, unsigned int *pu32MsgLen)
{
    FILE *pFp = NULL;
    char aLineText1[512];

    char *pTr;

    int iRet = 0;
    pFp      = fopen("/proc/version", "r");
    if(NULL == pFp)
    {
        return -1;
    }

    memset(aLineText1, 0x00, sizeof(aLineText1));
    if(NULL == fgets(aLineText1, sizeof(aLineText1), pFp))
    {
        fclose(pFp);
        return -2;
    }

    printf("\n");
    printf(aLineText1);
    printf("\n");

    memcpy(pcMsg, aLineText1, strlen(aLineText1));
    *pu32MsgLen = strlen(aLineText1);

    fclose(pFp);
    return 1;
}


int CBaseFuncs::GetUUID(char *pcMsg, unsigned int *pu32MsgLen)
{
    FILE *pFp = NULL;
    char aLineText1[512];

    char *pTr;

    int iRet = 0;
    pFp      = fopen("/proc/sys/kernel/random/uuid", "r");
    if(NULL == pFp)
    {
        return -1;
    }

    memset(aLineText1, 0x00, sizeof(aLineText1));
    if(NULL == fgets(aLineText1, sizeof(aLineText1), pFp))
    {
        fclose(pFp);
        return -2;
    }

    printf("\n");
    printf(aLineText1);
    printf("\n");

    memcpy(pcMsg, aLineText1, strlen(aLineText1));
    *pu32MsgLen = strlen(aLineText1);

    fclose(pFp);
    return 1;
}

  

int CBaseFuncs::GetAllIpContent(ST_IP_MSG *pstIpMsg, unsigned int *pu32IpCount)
{
    char aHName[128] = {0};
    struct hostent *pobjHent;
    gethostname(aHName, sizeof(aHName));
    pobjHent = gethostbyname(aHName);
    printf("\n hostname:%s address list:", pobjHent->h_name);
    for(int i = 0; pobjHent->h_addr_list[i]; i++)
    {
        printf("%s\t", inet_ntoa(*(struct in_addr *)(pobjHent->h_addr_list[i])));
    }

    struct sockaddr_in *sin   = NULL;
    struct sockaddr_in6 *sin6 = NULL;
    struct ifaddrs *ifa       = NULL, *ifList;
    char addr[INET6_ADDRSTRLEN];
    unsigned int u32IpCount = 0;

    if(getifaddrs(&ifList) < 0)
    {
        *pu32IpCount = u32IpCount;
        return -1;
    };

    for(ifa = ifList; ifa != NULL; ifa = ifa->ifa_next)
    {
        if(ifa->ifa_addr->sa_family == AF_INET)
        {
            memset(pstIpMsg + u32IpCount, 0x00, sizeof(ST_IP_MSG));
            (pstIpMsg + u32IpCount)->iIpType = 0x04;

            printf("IPV4:\n");
            printf("interfaceName:%s \n", ifa->ifa_name);

            sprintf((pstIpMsg + u32IpCount)->interfaceName, "%s", ifa->ifa_name);

            sin = (struct sockaddr_in *)ifa->ifa_addr;
            printf("ipAddress:%s \n", inet_ntoa(sin->sin_addr));

            sprintf((pstIpMsg + u32IpCount)->addr, "%s", inet_ntoa(sin->sin_addr));

            sin = (struct sockaddr_in *)ifa->ifa_dstaddr;
            printf("broadcast:%s \n", inet_ntoa(sin->sin_addr));

            sprintf((pstIpMsg + u32IpCount)->broadcast, "%s", inet_ntoa(sin->sin_addr));

            sin = (struct sockaddr_in *)ifa->ifa_netmask;
            printf("subnetMask:%s \n", inet_ntoa(sin->sin_addr));

            sprintf((pstIpMsg + u32IpCount)->netmask, "%s", inet_ntoa(sin->sin_addr));
            printf("\n");

            u32IpCount++;
        }

        if(ifa->ifa_addr->sa_family == AF_INET6)
        {
            memset(pstIpMsg + u32IpCount, 0x00, sizeof(ST_IP_MSG));
            (pstIpMsg + u32IpCount)->iIpType = 0x06;

            sin6 = (struct sockaddr_in6 *)ifa->ifa_addr;

            if(inet_ntop(AF_INET6, (void *)&sin6->sin6_addr, addr, INET6_ADDRSTRLEN) == NULL)
            {
                continue;
            }

            printf("IPV6:%s :%s\n", ifa->ifa_name, addr);

            sprintf((pstIpMsg + u32IpCount)->interfaceName, "%s", ifa->ifa_name);
            sprintf((pstIpMsg + u32IpCount)->addr, "%s", addr);

            u32IpCount++;
        }
    }

    *pu32IpCount = u32IpCount;
    freeifaddrs(ifList);

    return 1;
}

int CBaseFuncs::GetStrLastNum(const char *pucStr, unsigned int u32StrLen, unsigned int *pu32Num)
{
    unsigned int u32Num       = 0;
    unsigned int u32LastStart = u32StrLen - 1;
    int i32Index              = (int)u32StrLen - 1;
    char *pTr;
    char aTemp[10];

    while(i32Index >= 0)
    {
        if(isdigit(*(pucStr + i32Index)))
        {
            u32Num = 1;
            if(i32Index > 0)
            {
                i32Index--;
            }
            else
            {
                break;
            }
        }
        else
        {
            i32Index++;
            break;
        }
    }

    if(1 == u32Num)
    {
        u32LastStart = i32Index;
        memcpy(aTemp, pucStr + u32LastStart, u32StrLen - u32LastStart);
        *pu32Num = strtoul(aTemp, &pTr, 10);
        return 1;
    }
    else
    {
        return 0;
    }
}

int CBaseFuncs::SwitchBits2Bytes(unsigned char u8InByte, unsigned char au8Out[8])
{
    for(size_t i = 0; i < 8; i++)
    {
        unsigned char u8Mask = (unsigned char)(1L << (7 - i));
        au8Out[i]            = (u8InByte & u8Mask) && u8Mask;
    }
    return 1;
}

int CBaseFuncs::SwitchBits2Bytes(unsigned int u32InByte, unsigned char au8Out[32])
{
    for(size_t i = 0; i < 32; i++)
    {
        unsigned char u32Mask = (unsigned int)(1L << (32 - i));
        au8Out[i]             = (u32InByte & u32Mask) && u32Mask;
    }
    return 1;
}

unsigned char CBaseFuncs::Crc8(const unsigned char *data, size_t size)
{
    unsigned char crc = 0x00;
    for(size_t i = 0; i < size; ++i)
    {
        crc ^= data[i];
        for(unsigned char bit = 8; bit > 0; --bit)
        {
            if(crc & 0x80)
            {
                crc = (crc << 1) ^ 0x07;
            }
            else
            {
                crc <<= 1;
            }
        }
    }
    return crc;
}
void CBaseFuncs::my_sleep(unsigned int u32Seconds)
{
    struct timeval objTime;
    objTime.tv_sec  = u32Seconds;
    objTime.tv_usec = 0;
    select(0, NULL, NULL, NULL, &objTime);
}
void CBaseFuncs::my_msleep(unsigned int u32MicroSeconds)
{
    struct timeval objTime;
    objTime.tv_sec  = u32MicroSeconds / 1000;
    objTime.tv_usec = (u32MicroSeconds % 1000) * 1000;
    select(0, NULL, NULL, NULL, &objTime);
}
