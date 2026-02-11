
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>

#include "../base/base_define.h"
#include "../base/base_funcs.h"
#include "../base/base_log.h"
#include "../base/tcp_socket.h"
#include "../json/json.h"
#include "../tinyxml/tinyxml2.h"
#include "qot_client_api.h"

#define QOT_CUS_VERSION             0x01 // qot版本
#define QOT_APP_ID_A0               0xA0
#define QOT_ALICE_ROT_REQ_A0_B3     0xB3 // ALICE端ROT请求消息
#define QOT_BOB_ROT_REQ_A0_B4       0xB4 // BOB端ROT请求消息


#pragma pack(1)
typedef struct
{
    unsigned char u8Version;     // 版本号
    unsigned char RFC[3];        // 保留
    unsigned long long u64MsgID; // 消息ID
    unsigned int u32PduLen;      // PDU长度
    unsigned int u32SendID;      // 发送方ID
    unsigned int u32RecvID;      // 接收方ID
    unsigned char u8AppID;       // 应用标识
    unsigned char u8Type;        // 类型
} ST_CUS_REPORT_HEAD;

#pragma pack()

/*
#define QOT_ALICE_ROT_REQ_A0_B3     0xB3 // ALICE端ROT请求消息
REQ:
{
    "msg_id":123123123123,
    "peer_bob_qot_id":1,
    "group_count":1,
    "group_len":32,
    "m0_content":"23423432423423423",
    "m1_content":"ABCD12312412412",
}
ACK:
{
}

#define QOT_BOB_ROT_REQ_A0_B4       0xB4 // BOB端ROT请求消息
REQ:
{
    "msg_id":123123123123,
    "peer_alice_qot_id":1,
    "group_count":1,
    "group_len":32,
    "select_content":"00010001010101"
}

ACK:
{
    "select_result":"23423432423423423"
}
*/

static unsigned long long g_u64MsgID = 0;

const char *qot_client_api_version() { return QOT_CLIENT_API_VERSION; }

static void qot_log_init()
{
    char szTemp[512]    = {0};
    char szCurPath[256] = {0};
    static bool bIsInit = false;
    if(bIsInit) return;

    /*-------新建log目录-------*/
    CBaseFuncs::GetAppPath(szCurPath);
    sprintf(szTemp, "%s%s", szCurPath, "log/");
    if(!CBaseFuncs::DirIsExists(szTemp))
    {
        CBaseFuncs::CreateDir(szTemp);
    }

    c_init_log("qot_client.log", 0, szTemp, 360);
    c_log_imp("qot_client_api_version[%s]", qot_client_api_version());
    bIsInit = true;
    return;
}

QOT_CLIENT_CODE qot_client_config_parse(char *pszConfigName, bool bIsAlice, char *pszIP, uint32_t *pu32Port, uint32_t *pu32ServeID)
{
    qot_log_init();

    std::string strTemp;
    char szTemp[256] = {0};
    tinyxml2::XMLDocument doc;
    tinyxml2::XMLElement *root = NULL;

    if(pszConfigName)
    {
        strcat(szTemp, pszConfigName);
        if(doc.LoadFile(szTemp) != tinyxml2::XML_SUCCESS)
        {
            std::cout << "load " << szTemp << " error!" << std::endl;
            return QOT_CLIENT_ERROR;
        }
    }
    else
    {
        if(bIsAlice)
        {
            strcat(szTemp, "qot_client_config_a.xml");
        }
        else
        {
            strcat(szTemp, "qot_client_config_b.xml");
        }
        if(doc.LoadFile(szTemp) != tinyxml2::XML_SUCCESS)
        {
            std::cout << "load " << szTemp << " error!" << std::endl;
            memset(szTemp, 0x00, sizeof(szTemp));
            strcat(szTemp, "qot_client_config.xml");
            if(doc.LoadFile(szTemp) != tinyxml2::XML_SUCCESS)
            {
                std::cout << "load " << szTemp << " error!" << std::endl;
                return QOT_CLIENT_ERROR;
            }
        }
    }

    root    = doc.RootElement();
    strTemp = root->FirstChildElement("QOT_SERVER_IP")->GetText();
    memcpy(pszIP, strTemp.c_str(), strTemp.size());
    root->FirstChildElement("QOT_SERVER_PORT")->QueryIntText((int *)pu32Port);
    root->FirstChildElement("QOT_SERVER_ID")->QueryIntText((int *)pu32ServeID);

    return QOT_CLIENT_OK;
}

static int qot_client_common(const char *szIP, unsigned int u32Port, ST_CUS_REPORT_HEAD *pstReq, const uint8_t *pu8BodyData, unsigned char *pu8ResultData, unsigned int *pu32DataLen)
{
    unsigned int u32PduLen       = 0;
    static unsigned int u32Count = 1;
    static double timeDuringSum  = 0;

    char szMsg[256] = {0};
    int iRtn;

    int iResult = -1;
    int iConnFd = -1;
    int iSock   = -1;
    int iRet    = QOT_CLIENT_ERROR;

    struct timespec timestart, timeend;
    double timeduring = 0;

    ST_CUS_REPORT_HEAD stAck;
    time_t objTime = time(NULL);

    while(1)
    {
        memset(szMsg, 0x00, sizeof(szMsg));
        iConnFd = CTcpSocket::TcpConnect(szIP, u32Port, 5, szMsg);
        if(iConnFd < 0)
        {
            // c_log_error("TcpConnect[%s][%d] error![%s]", szIP, u32Port, szMsg);
            usleep(50 * 1000);
        }
        else
        {
            break;
        }

        if(time(NULL) - objTime > 60)
        {
            c_log_error("TcpConnect[%s][%d] error![%s]", szIP, u32Port, szMsg);
            SET_RET_AND_GOTO_EXIT(QOT_CLIENT_TCP_CONN_ERROR);
        }
    }

    clock_gettime(CLOCK_REALTIME, &timestart);
    //==========发送请求=============
    memset(szMsg, 0x00, sizeof(szMsg));
    iResult = CTcpSocket::TcpSend(&iConnFd, sizeof(ST_CUS_REPORT_HEAD), (const unsigned char *)pstReq, 30, szMsg);
    if(iResult < 0)
    {
        c_log_error("TcpSend(Data) ret [%d][%s]", iResult, szMsg);
        SET_RET_AND_GOTO_EXIT(QOT_CLIENT_TCP_SEND_ERROR);
    }

    // c_log_trace("Send Data[%d][%s]", sizeof(ST_CUS_REPORT_HEAD), CBaseFuncs::GetHexString((const unsigned char *)pstReq, sizeof(ST_CUS_REPORT_HEAD)).c_str());

    // 发送数据体
    memset(szMsg, 0x00, sizeof(szMsg));
    iResult = CTcpSocket::TcpSend(&iConnFd, ptohi(pstReq->u32PduLen), (const unsigned char *)pu8BodyData, 30, szMsg);
    if(iResult < 0)
    {
        c_log_error("TcpSend(Data) ret [%d][%s]", iResult, szMsg);
        SET_RET_AND_GOTO_EXIT(QOT_CLIENT_TCP_SEND_ERROR);
    }

    //============接受应答==========================
    memset(szMsg, 0x00, sizeof(szMsg));
    iResult = CTcpSocket::TcpRecv(&iConnFd, sizeof(ST_CUS_REPORT_HEAD), (unsigned char *)&stAck, 300, szMsg);
    if(iResult < 0)
    {
        c_log_error("TcpRecv(LEN) ret [%d][%s]", iResult, szMsg);
        SET_RET_AND_GOTO_EXIT(QOT_CLIENT_TCP_RECV_ERROR);
    }

    u32PduLen = ptohi(stAck.u32PduLen);

    memset(szMsg, 0x00, sizeof(szMsg));
    iResult = CTcpSocket::TcpRecv(&iConnFd, u32PduLen, pu8ResultData + sizeof(ST_CUS_REPORT_HEAD), 300, szMsg);
    if(iResult < 0)
    {
        c_log_error("TcpRecv(DATA) pduLen[%d] ret [%d][%s]", u32PduLen, iResult, szMsg);
        SET_RET_AND_GOTO_EXIT(QOT_CLIENT_TCP_RECV_ERROR);
    }

    clock_gettime(CLOCK_REALTIME, &timeend);

#if 0
    c_log_debug("===qot_client[%d] Finish===\n", u32Count);
    // 计算结果
    c_log_debug("time start at %ds %dns\n", timestart.tv_sec, timestart.tv_nsec);
    c_log_debug("time end at %ds %dns\n", timeend.tv_sec, timeend.tv_nsec);
    timeduring = ((double)timeend.tv_sec - (double)timestart.tv_sec) + ((double)timeend.tv_nsec - (double)timestart.tv_nsec) / 1000000000;

    timeDuringSum = timeDuringSum + timeduring;
    c_log_debug("----this test-[%d] --seconds[%.04lf]  ---seconds average[%.04lf]-------------\n", u32Count, timeduring, timeDuringSum / u32Count);
    u32Count++;
#endif
    timeduring = ((double)timeend.tv_sec - (double)timestart.tv_sec) + ((double)timeend.tv_nsec - (double)timestart.tv_nsec) / 1000000000;
    c_log_debug("----this --seconds[%.04lf]  - -------------", timeduring);

    /*------------出参赋值-----------*/
    memcpy(pu8ResultData, &stAck, sizeof(ST_CUS_REPORT_HEAD));
    *pu32DataLen = sizeof(ST_CUS_REPORT_HEAD) + u32PduLen;

    iRet = QOT_CLIENT_OK;
_Exit:
    if(iConnFd > 0)
    {
        // 关闭连接
        memset(szMsg, 0x00, sizeof(szMsg));
        CTcpSocket::TcpClose(&iConnFd, szMsg);
    }
    return iRet;
}

QOT_CLIENT_CODE qot_client_send(const QOT_SERVER_CONNET_MSG &st, const uint8_t *pu8Data0, const uint8_t *pu8Data1)
{
    qot_log_init();

    ST_CUS_REPORT_HEAD stReq;
    int iResult = -1;
    int iRet    = -1;

    Json::Value jsObj; // JSON
    unsigned int u32Len       = 0;
    unsigned char *pu8PduData = NULL;

    unsigned char aTemp[1025 * 1024] = {0};
    unsigned int u32TempLen          = 0;

    //  解析JSON
    Json::Value jsObj2;
    Json::Reader jsReader;
    std::string szTmp1;

    if(st.u32GroupCount > ROT_ONLINE_MAX_GROUP_COUNT || st.u32GroupLen > ROT_ONLINE_MAX_GROUP_LEN)
    {
        c_log_error("qot_client_send 参数错！u32GroupCount[%d] u32GroupLen[%d]", st.u32GroupCount, st.u32GroupLen);
        SET_RET_AND_GOTO_EXIT(-1);
    }

    u32Len                   = st.u32GroupCount * st.u32GroupLen;
    jsObj["msg_id"]          = st.u32MsgID;
    jsObj["peer_bob_qot_id"] = st.u32PeerQotID;
    jsObj["group_count"]     = st.u32GroupCount;
    jsObj["group_len"]       = st.u32GroupLen;
    jsObj["m0_content"]      = CBaseFuncs::GetHexString(pu8Data0, u32Len);
    jsObj["m1_content"]      = CBaseFuncs::GetHexString(pu8Data1, u32Len);

    szTmp1 = jsObj.toStyledString();

    u32Len     = szTmp1.length();
    pu8PduData = (unsigned char *)malloc(u32Len);
    memcpy(pu8PduData, szTmp1.data(), u32Len);

    // 头部信息赋值
    memset(&stReq, 0x00, sizeof(ST_CUS_REPORT_HEAD));
    stReq.u8Version = (unsigned char)QOT_CUS_VERSION;
    stReq.u64MsgID  = htopl(g_u64MsgID++);
    stReq.u32SendID = htopi(st.u32ServerID);
    stReq.u32RecvID = htopi(st.u32ServerID);
    stReq.u8AppID   = (unsigned char)QOT_APP_ID_A0;
    stReq.u8Type    = (unsigned char)QOT_ALICE_ROT_REQ_A0_B3;
    stReq.u32PduLen = htopi(u32Len);

    c_log_debug("pdu head content:[%s]", CBaseFuncs::GetHexString((const unsigned char *)&stReq, sizeof(ST_CUS_REPORT_HEAD)).c_str());
    c_log_debug("pdu json content:\n%s\n", szTmp1.c_str());

    // memset(aTemp, 0x00, sizeof(aTemp));
    iResult = qot_client_common(st.szIP, st.u32Port, &stReq, pu8PduData, aTemp, &u32TempLen);
    // c_log_imp("qot_client_common iResult[%d]", iResult);
    if(iResult)
    {
        SET_RET_AND_GOTO_EXIT(iResult);
    }

    c_log_debug("result content:[%s]", CBaseFuncs::GetHexString((const unsigned char *)aTemp, u32TempLen).c_str());

    // 解析应答
    if(jsReader.parse(std::string((const char *)aTemp + sizeof(ST_CUS_REPORT_HEAD)), jsObj2))
    {
        c_log_debug("json content:\n%s\n", jsObj2.toStyledString().c_str());
        if(!jsObj2["success"].asBool())
        {
            SET_RET_AND_GOTO_EXIT(QOT_CLIENT_RESULT_ERROR);
        }
    }

    iRet = QOT_CLIENT_OK;
_Exit:
    FREE_THEN_NULL(pu8PduData);
    return iRet;
}

QOT_CLIENT_CODE qot_client_recv(const QOT_SERVER_CONNET_MSG &st, const uint8_t *au8SelectByte, uint8_t *au8Msg)
{
    qot_log_init();

    ST_CUS_REPORT_HEAD stReq;
    int iResult = -1;
    int iRet    = -1;

    Json::Value jsObj; // JSON
    unsigned int u32Len       = 0;
    unsigned char *pu8PduData = NULL;

    unsigned char aTemp[1025 * 1024] = {0};
    unsigned int u32TempLen          = 0;

    //  解析JSON
    Json::Value jsObj2;
    Json::Reader jsReader;
    std::string szTmp1;

    if(st.u32GroupCount > ROT_ONLINE_MAX_GROUP_COUNT || st.u32GroupLen > ROT_ONLINE_MAX_GROUP_LEN)
    {
        c_log_error("qot_client_recv 参数错！u32GroupCount[%d] u32GroupLen[%d]", st.u32GroupCount, st.u32GroupLen);
        SET_RET_AND_GOTO_EXIT(-1);
    }

    u32Len                     = st.u32GroupCount * st.u32GroupLen;
    jsObj["msg_id"]            = st.u32MsgID;
    jsObj["peer_alice_qot_id"] = st.u32PeerQotID;
    jsObj["group_count"]       = st.u32GroupCount;
    jsObj["group_len"]         = st.u32GroupLen;
    jsObj["select_content"]    = CBaseFuncs::GetHexString(au8SelectByte, st.u32GroupCount);

    szTmp1 = jsObj.toStyledString();

    u32TempLen = szTmp1.length();
    pu8PduData = (unsigned char *)malloc(u32TempLen);
    memcpy(pu8PduData, szTmp1.data(), u32TempLen);

    // 头部信息赋值
    memset(&stReq, 0x00, sizeof(ST_CUS_REPORT_HEAD));
    stReq.u8Version = (unsigned char)QOT_CUS_VERSION;
    stReq.u64MsgID  = htopl(g_u64MsgID++);
    stReq.u32SendID = htopi(st.u32ServerID);
    stReq.u32RecvID = htopi(st.u32ServerID);
    stReq.u8AppID   = (unsigned char)QOT_APP_ID_A0;
    stReq.u8Type    = (unsigned char)QOT_BOB_ROT_REQ_A0_B4;
    stReq.u32PduLen = htopi(u32TempLen);

    c_log_debug("pdu head content:[%s]", CBaseFuncs::GetHexString((const unsigned char *)&stReq, sizeof(ST_CUS_REPORT_HEAD)).c_str());
    c_log_debug("pdu json content:\n%s\n", szTmp1.c_str());

    memset(aTemp, 0x00, sizeof(aTemp));
    iResult = qot_client_common(st.szIP, st.u32Port, &stReq, pu8PduData, aTemp, &u32TempLen);
    // c_log_imp("qot_client_common iResult[%d]", iResult);
    if(iResult)
    {
        SET_RET_AND_GOTO_EXIT(iResult);
    }

    c_log_debug("result content:[%s]", CBaseFuncs::GetHexString((const unsigned char *)aTemp, u32TempLen).c_str());

    // 解析应答
    if(jsReader.parse(std::string((const char *)aTemp + sizeof(ST_CUS_REPORT_HEAD)), jsObj2))
    {
        c_log_debug("json content:\n%s\n", jsObj2.toStyledString().c_str());
        if(!jsObj2["success"].asBool())
        {
            SET_RET_AND_GOTO_EXIT(QOT_CLIENT_RESULT_ERROR);
        }

        CBaseFuncs::Char2Byte(jsObj2["data"]["select_result"].asCString(), au8Msg, u32Len);
    }

    iRet = QOT_CLIENT_OK;
_Exit:
    FREE_THEN_NULL(pu8PduData);
    return iRet;
}
