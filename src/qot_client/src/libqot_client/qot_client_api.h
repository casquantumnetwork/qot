/**
 *Copyright (C), 2024-, 国科量子通信网络有限公司
 *@file    qot_qkd_api.h.h
 *@brief
 *@date    2025年8月19日
 *@version v1.0.0
 *@note    v1.0.0 创建文件成功
 */

#ifndef _H_QOT_CLIENT_API_H_
#define _H_QOT_CLIENT_API_H_

#include <stdint.h>
#include <vector>
typedef int QOT_CLIENT_CODE;
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 错误码列表定义 QOT_CLIENT_
#define QOT_CLIENT_OK               0x00 // 执行成功
#define QOT_CLIENT_TCP_CONN_ERROR   0xF1 // TCP连接错误
#define QOT_CLIENT_TCP_SEND_ERROR   0xF2 // TCP发送错误
#define QOT_CLIENT_TCP_RECV_ERROR   0xF3 // TCP接收错误
#define QOT_CLIENT_SEND_LENTH_ERROR 0xE1 // 发送方数据长度错误
#define QOT_CLIENT_RESULT_ERROR     0xD1 // 接收应答解析结果错误
#define QOT_CLIENT_ERROR            0xFF // 执行失败

#define ROT_ONLINE_MAX_GROUP_COUNT 512
#define ROT_ONLINE_MAX_GROUP_LEN   1024

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct
{
    char szIP[16];          // 服务端IP
    uint32_t u32Port;       // 服务端端口
    uint32_t u32MsgID;      // 此次QOT协议的共同msgid。同一对直接不可重
    uint32_t u32PeerQotID;  // 要执行QOT协议的对端ID
    uint32_t u32GroupCount; // 要执行qot的组数
    uint32_t u32GroupLen;   // 要执行qot的每组数据长度
    uint32_t u32ServerID;   // 服务端ID
} QOT_SERVER_CONNET_MSG;

#define QOT_CLIENT_API_EXPORT __attribute__((visibility("default")))

#define QOT_CLIENT_API_VERSION "qot_client_api-V1.0.0C-20250821"

#ifdef __cplusplus
extern "C"
{
#endif

    /******************************************************
     *@function  qot_client_api_version()
     *@brief     获取版本信息）
     *@date      2024年7月12日
     *@param_in
     *@param_out
     *@return    0x00：成功
               非0x00：失败，详见错误码列表
     *@note      无
     ******************************************************/
    QOT_CLIENT_API_EXPORT const char *qot_client_api_version();

    /******************************************************
     *@function  qot_client_config_parse()
     *@brief     配置文件解析函数
     *@date      2025年8月19日
     *@param_in
     *@param_out
     *@return    0x00：成功
               非0x00：失败，详见错误码列表
     *@note    若pszConfigName 不为空，则按照 pszConfigName 解析配置文件，
                若pszConfigName 为空，该函数默认先寻找同级别目录下的qot_client_config_a.xml/qot_client_config_b.xml;
                然后再寻找qot_client_config.xml
     ******************************************************/
    QOT_CLIENT_API_EXPORT QOT_CLIENT_CODE qot_client_config_parse(char *pszConfigName,bool bIsAlice, char *pszIP, uint32_t *pu32Port, uint32_t *pu32ServeID);

    /******************************************************
     *@function  qot_client_send()
     *@brief     发送方调用（Alice，数据提供方调用）
     *@date      2024年7月12日
     *@param_in
     *@param_out
     *@return    0x00：成功
               非0x00：失败，详见错误码列表
     *@note      无
     ******************************************************/
    QOT_CLIENT_API_EXPORT QOT_CLIENT_CODE qot_client_send(const QOT_SERVER_CONNET_MSG &st, const uint8_t *pu8Data0, const uint8_t *pu8Data1);

    /******************************************************
     *@function  qot_client_recv()
     *@brief     接收方调用(Bob，数据选择方调用）
     *@date     2024年7月12日
     *@param_in
     *@param_out 无
     *@return    无
     *@note
     ******************************************************/
    QOT_CLIENT_API_EXPORT QOT_CLIENT_CODE qot_client_recv(const QOT_SERVER_CONNET_MSG &st, const uint8_t *au8SelectByte, uint8_t *au8Msg);

#ifdef __cplusplus
}
#endif

#endif //_H_QOT_CLIENT_API_H_
