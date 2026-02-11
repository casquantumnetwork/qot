
/*Copyright (C), 2023, 国科量子
 *@file    tcp_socket.h
 *@brief   
 *@date    2023年5月6日
 */

/*--------------------------------------------------------------------------*/

#pragma once

#ifndef _TCP_SOCKET_H_
#define _TCP_SOCKET_H_

#include     <string>

 

using namespace std;


class CTcpSocket
{
    public:
        CTcpSocket();
        CTcpSocket(const char *pcIp,unsigned short m_u16Port);
        virtual  ~CTcpSocket();

        unsigned short m_u16Port; //连接端口
        string       m_sIp; //连接IP
        int          m_i32Sockfd;//连接句柄

        char  m_sErrorMessage[1024];//存储错误信息

    private:
        unsigned int m_u32ConnetTimeOut;
        unsigned int m_u32SendTimeOut;
        unsigned int m_u32RecvTimeOut;

    private:


    public: 
        int     SetSocketBuff(unsigned int u32SendBufLen,unsigned int u32RecvBufLen);
        int     SetTimeOut(unsigned int u32ConnetTimeOut,unsigned int u32SendTimeOut,unsigned int u32RecvTimeOut);
        int     Connect();
        int     Close();
        int     Send(unsigned int u32SendLen,const unsigned char *pu8SendBuffer);
        int     Recv(unsigned int u32RecvLen, unsigned char *pu8RecvBuffer);
        string  ToString();
        

    public:/*----静态函数相关定义---*/
         static int  TcpGetErrorMsg(const char *pcOperateType, unsigned int u32ErrorCode,char *pcErrorMsg); 
         static int  TcpSocket(int i32Type,unsigned char u8NeedTimeWaitFlag,char *pcErrorMsg);
         static int  TcpSetSocketBuff(int *pi32SockFd,unsigned int u32SendBufLen,unsigned int u32RecvBufLen,char *pcErrorMsg);
         static int  TcpConnect(const char* pcIp,unsigned short u16Port,unsigned int u32ConnetTimeOut,char *pcErrorMsg);
         static int  TcpSend(int *pi32SockFd,unsigned int u32SendLen,const unsigned char *pu8SendBuffer,unsigned int u32SendTimeOut,char *pcErrorMsg);
         static int  TcpRecv(int *pi32SockFd,unsigned int u32RecvLen, unsigned char *pu8RecvBuffer,unsigned int u32RecvTimeOut,char *pcErrorMsg);
         static int  TcpClose(int *pi32SockFd,char *pcErrorMsg);
         static int  TcpAccept(int *pi32SockFd,char *pcClnIp,unsigned short &u16ClnPort,char *pcErrorMsg);
         static int  TcpListen(unsigned short u16ServerPort,char *pcErrorMsg,int i32NonBlockFlag=0);
         static int  TcpLocalConnectClose(unsigned short u16Port);
};


#endif
