
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <sstream>

#include "tcp_socket.h"
#include "tcp_socket_const.h"

CTcpSocket::CTcpSocket()
{
    m_sIp       = "";
    m_u16Port   = 0;
    m_i32Sockfd = -1;

    m_u32ConnetTimeOut = 5;
    m_u32SendTimeOut   = 5;
    m_u32RecvTimeOut   = 5;
}

CTcpSocket::CTcpSocket(const char *pcIp, unsigned short u16Port)
{
    m_sIp     = pcIp;
    m_u16Port = u16Port;

    m_i32Sockfd = -1;

    m_u32ConnetTimeOut = 5;
    m_u32SendTimeOut   = 5;
    m_u32RecvTimeOut   = 5;
}

CTcpSocket::~CTcpSocket() { close(m_i32Sockfd); }

/*------------------------------------------------------------------------
函数功能：设置发送区和缓冲区大小
返回值说明:成功返回1，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::SetSocketBuff(unsigned int u32SendBufLen, unsigned int u32RecvBufLen)
{
    memset(m_sErrorMessage, 0x00, sizeof(m_sErrorMessage));
    return TcpSetSocketBuff(&m_i32Sockfd, u32SendBufLen, u32RecvBufLen, m_sErrorMessage);
}

/*------------------------------------------------------------------------
函数功能：设置超时时间
返回值说明：返回1
---------------------------------------------------------------*/
int CTcpSocket::SetTimeOut(unsigned int u32ConnetTimeOut, unsigned int u32SendTimeOut, unsigned int u32RecvTimeOut)
{
    m_u32ConnetTimeOut = u32ConnetTimeOut;
    m_u32SendTimeOut   = u32SendTimeOut;
    m_u32RecvTimeOut   = u32RecvTimeOut;

    return 1;
}

/*------------------------------------------------------------------------
函数功能：建立连接
返回值说明：成功返回连接句柄，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::Connect()
{
    memset(m_sErrorMessage, 0x00, sizeof(m_sErrorMessage));
    int iRet = TcpConnect(m_sIp.c_str(), m_u16Port, m_u32ConnetTimeOut, m_sErrorMessage);
    if(iRet > 0)
    {
        m_i32Sockfd = iRet;
    }

    return iRet;
}

/*------------------------------------------------------------------------
函数功能：关闭socket句柄
返回值说明：成功返回1，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::Close()
{
    memset(m_sErrorMessage, 0x00, sizeof(m_sErrorMessage));
    return TcpClose(&m_i32Sockfd, m_sErrorMessage);
}

/*------------------------------------------------------------------------
函数功能：向已建立的连接发送数据
返回值说明：成功返回1，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::Send(unsigned int u32SendLen, const unsigned char *pu8SendBuffer) { return TcpSend(&m_i32Sockfd, u32SendLen, pu8SendBuffer, m_u32SendTimeOut, m_sErrorMessage); }

/*------------------------------------------------------------------------
函数功能：从已建立的连接接收数据
返回值说明：成功返回接收的长度，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::Recv(unsigned int u32RecvLen, unsigned char *pu8RecvBuffer)
{
    memset(m_sErrorMessage, 0x00, sizeof(m_sErrorMessage));
    return TcpRecv(&m_i32Sockfd, u32RecvLen, pu8RecvBuffer, m_u32RecvTimeOut, m_sErrorMessage);
}

string CTcpSocket::ToString()
{
    ostringstream strRet;
    strRet << "CTcpSocket: ip = " << m_sIp << ", port " << m_u16Port;
    strRet << ", ConnetTimeOut = " << m_u32ConnetTimeOut;
    strRet << ", SendTimeOut = " << m_u32SendTimeOut;
    strRet << ", RecvTimeOut = " << m_u32RecvTimeOut;
    return strRet.str();
}

/*------------------------------------------------------------------------
函数功能：得到自定义的错误码，设置对应错误码
返回值说明:返回自定义错误代码
---------------------------------------------------------------*/
int CTcpSocket::TcpGetErrorMsg(const char *pcOperateType, unsigned int u32ErrorCode, char *pcErrorMsg)
{
    int i32TcpErrorCode;
    ostringstream strRet;

    switch(u32ErrorCode)
    {
    case EALREADY:
        i32TcpErrorCode = TCP_ERROR_EALREADY;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EALREADY";
        break;
    case ENOTSOCK:
        i32TcpErrorCode = TCP_ERROR_ENOTSOCK;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENOTSOCK";
        break;
    case ENOBUFS:
        i32TcpErrorCode = TCP_ERROR_ENOBUFS;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENOBUFS";
        break;
    case EMSGSIZE:
        i32TcpErrorCode = TCP_ERROR_EMSGSIZE;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EMSGSIZE";
        break;
    case ENOTCONN:
        i32TcpErrorCode = TCP_ERROR_ENOTCONN;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENOTCONN";
        break;
    case EISCONN:
        i32TcpErrorCode = TCP_ERROR_EISCONN;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EISCONN";
        break;
    case ECONNABORTED:
        i32TcpErrorCode = TCP_ERROR_ECONNABORTED;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ECONNABORTED";
        break;
    case ECONNREFUSED:
        i32TcpErrorCode = TCP_ERROR_ECONNREFUSED;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ECONNREFUSED";
        break;
    case ECONNRESET:
        i32TcpErrorCode = TCP_ERROR_ECONNRESET;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ECONNRESET";
        break;
    case ETIMEDOUT:
        i32TcpErrorCode = TCP_ERROR_ETIMEDOUT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ETIMEDOUT";
        break;
    case ENETDOWN:
        i32TcpErrorCode = TCP_ERROR_ENETDOWN;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENETDOWN";
        break;
    case ENETUNREACH:
        i32TcpErrorCode = TCP_ERROR_ENETUNREACH;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENETUNREACH";
        break;
    case EIO:
        i32TcpErrorCode = TCP_ERROR_EIO;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EIO";
        break;
    case EBADF:
        i32TcpErrorCode = TCP_ERROR_EBADF;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EBADF";
        break;
    case EHOSTUNREACH:
        i32TcpErrorCode = TCP_ERROR_EHOSTUNREACH;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EHOSTUNREACH";
        break;
    case EHOSTDOWN:
        i32TcpErrorCode = TCP_ERROR_EHOSTDOWN;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EHOSTDOWN";
        break;
    case EADDRINUSE:
        i32TcpErrorCode = TCP_ERROR_EADDRINUSE;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EADDRINUSE";
        break;
    case EWOULDBLOCK:
        i32TcpErrorCode = TCP_ERROR_EWOULDBLOCK;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EWOULDBLOCK";
        break;
    case EACCES:
        i32TcpErrorCode = TCP_ERROR_EACCES;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EACCES";
        break;
    case EFAULT:
        i32TcpErrorCode = TCP_ERROR_EFAULT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EFAULT";
        break;
    case EINVAL:
        i32TcpErrorCode = TCP_ERROR_EINVAL;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EINVAL";
        break;
    case EMFILE:
        i32TcpErrorCode = TCP_ERROR_EMFILE;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EMFILE";
        break;
    case EINPROGRESS:
        i32TcpErrorCode = TCP_ERROR_EINPROGRESS;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EINPROGRESS";
        break;
    case EDESTADDRREQ:
        i32TcpErrorCode = TCP_ERROR_EDESTADDRREQ;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EDESTADDRREQ ";
        break;
    case EPROTOTYPE:
        i32TcpErrorCode = TCP_ERROR_EPROTOTYPE;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EPROTOTYPE";
        break;
    case ENOPROTOOPT:
        i32TcpErrorCode = TCP_ERROR_ENOPROTOOPT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENOPROTOOPT";
        break;
    case EPROTONOSUPPORT:
        i32TcpErrorCode = TCP_ERROR_EPROTONOSUPPORT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EPROTONOSUPPORT";
        break;
    case ESOCKTNOSUPPORT:
        i32TcpErrorCode = TCP_ERROR_ESOCKTNOSUPPORT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ESOCKTNOSUPPORT";
        break;
    case EOPNOTSUPP:
        i32TcpErrorCode = TCP_ERROR_EOPNOTSUPP;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EOPNOTSUPP";
        break;
    case EPFNOSUPPORT:
        i32TcpErrorCode = TCP_ERROR_EPFNOSUPPORT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EPFNOSUPPORT";
        break;
    case EAFNOSUPPORT:
        i32TcpErrorCode = TCP_ERROR_EAFNOSUPPORT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EAFNOSUPPORT";
        break;
    case EADDRNOTAVAIL:
        i32TcpErrorCode = TCP_ERROR_EADDRNOTAVAIL;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EADDRNOTAVAIL";
        break;
    case ENFILE:
        i32TcpErrorCode = TCP_ERROR_ENFILE;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENFILE";
        break;
    case ENOMEM:
        i32TcpErrorCode = TCP_ERROR_ENOMEM;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_ENOMEM";
        break;
    case EINTR:
        i32TcpErrorCode = TCP_ERROR_EINTR;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_EINTR";
        break;
    default:
        i32TcpErrorCode = TCP_ERROR_DEFAULT;
        strRet << pcOperateType << ":"
               << "TCP_ERROR_DEFAULT " << u32ErrorCode;
        break;
    }

    // 错误信息赋值
    strcpy(pcErrorMsg, strRet.str().c_str());

    return i32TcpErrorCode;
}

int CTcpSocket::TcpSocket(int i32Type, unsigned char u8NeedTimeWaitFlag, char *pcErrorMsg)
{
    int iSockFd = socket(AF_INET, i32Type, 0);

    if(iSockFd < 0)
    {
        return TcpGetErrorMsg("socket", errno, pcErrorMsg);
    }

    int iRtn;
    int i32On  = 1;
    int i32Off = 0;

    switch(u8NeedTimeWaitFlag)
    {
    case 0: /* close() 强制关闭，不经历 TIME_WAIT */
        iRtn = setsockopt(iSockFd, SOL_SOCKET, SO_LINGER, (char *)&i32Off, sizeof(i32Off));
        break;

    case 1: /*  close()后，经历 TIME_WAIT ，可重用*/
        iRtn = setsockopt(iSockFd, SOL_SOCKET, SO_REUSEADDR, (char *)&i32On, sizeof(i32On));
        break;

    default:
        iRtn = 0;
        break;
    }

    if(iRtn != 0)
    {
        return TcpGetErrorMsg("setsockopt.timeWait", errno, pcErrorMsg);
    }

    return iSockFd;
}

/*------------------------------------------------------------------------
函数功能：设置发送区和缓冲区大小
返回值说明:成功返回1，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::TcpSetSocketBuff(int *pi32SockFd, unsigned int u32SendBufLen, unsigned int u32RecvBufLen, char *pcErrorMsg)
{
    int iRtn1, iRtn2;
    unsigned int u32SendBufLenTemp = u32SendBufLen;
    unsigned int u32RecvBufLenTemp = u32RecvBufLen;

    iRtn1 = setsockopt(*pi32SockFd, SOL_SOCKET, SO_SNDBUF, (char *)&u32SendBufLenTemp, sizeof(u32SendBufLenTemp));
    iRtn2 = setsockopt(*pi32SockFd, SOL_SOCKET, SO_RCVBUF, (char *)&u32RecvBufLenTemp, sizeof(u32RecvBufLenTemp));
    if(0 == iRtn1 && 0 == iRtn2)
    {
        return 1;
    }
    else
    {
        return TcpGetErrorMsg("setsockopt.buffer", errno, pcErrorMsg);
    }
}

int CTcpSocket::TcpConnect(const char *pcIp, unsigned short u16Port, unsigned int u32ConnetTimeOut, char *pcErrorMsg)
{
    int iRtn, iSocketFd, iErrno;
    char arrMsg[100];

    /*-------创建socket句柄------------*/
    iSocketFd = TcpSocket(SOCK_STREAM, 1, pcErrorMsg);
    if(iSocketFd < 0)
    {
        return iSocketFd;
    }

    /*------设置服务器的IP和端口-------*/
    struct sockaddr_in stServerAddr;
    memset(&stServerAddr, 0x00, sizeof(stServerAddr));
    stServerAddr.sin_family      = AF_INET;
    stServerAddr.sin_addr.s_addr = inet_addr(pcIp);
    stServerAddr.sin_port        = htons(u16Port);

    /*--获得socket阻塞标志---*/
    int iFlags = fcntl(iSocketFd, F_GETFL, 0);

    iRtn = TcpSetSocketBuff(&iSocketFd, SEND_BUFFER_LENGTH, RECV_BUFFER_LENGTH, pcErrorMsg); /*--设置缓冲区--*/
    if(iRtn < 0)                                                                             /*--设置失败--*/
    {
        close(iSocketFd);
        return iRtn;
    }

    fcntl(iSocketFd, F_SETFL, iFlags | O_NONBLOCK); /*-----设置为非阻塞SOCKET-----*/

    int iError = 0;
    int iErrorLen;
    iRtn   = connect(iSocketFd, (struct sockaddr *)&stServerAddr, sizeof(stServerAddr));
    iError = errno;
    if(iRtn < 0) /*-----连接失败---*/
    {
        memset(arrMsg, 0x00, sizeof(arrMsg));
        sprintf(arrMsg, "conect ([%s][%d])", pcIp, u16Port);
        iRtn = TcpGetErrorMsg(arrMsg, iError, pcErrorMsg);
        if(iRtn != TCP_ERROR_EINPROGRESS) /*--因设置成非阻塞导致连接不能立即完成-*/
        {
            close(iSocketFd);
            return iRtn;
        }
    }

    struct pollfd stPfd[1];
    while(1)
    {
        if(0 == iRtn) /*--连接立即完成--*/
        {
            break;
        }

        /*----给连接设置超时-------*/
        stPfd[0].fd     = iSocketFd;
        stPfd[0].events = POLLOUT | POLLHUP | POLLNVAL;

        iRtn   = poll(stPfd, 1, u32ConnetTimeOut * 1000);
        iErrno = errno;
        if(0 == iRtn) /*---连接超时------*/
        {
            errno = ETIMEDOUT;
            memset(arrMsg, 0x00, sizeof(arrMsg));
            sprintf(arrMsg, "conect ([%s][%d] timeout)", pcIp, u16Port);

            iRtn = TcpGetErrorMsg(arrMsg, iErrno, pcErrorMsg);
            close(iSocketFd);
            return iRtn;
        }
        else if(1 == iRtn) /*-------poll成功--------*/
        {
            iErrorLen = sizeof(iError);
            if(getsockopt(iSocketFd, SOL_SOCKET, SO_ERROR, &iError, (socklen_t *)&iErrorLen) < 0)
            {
                memset(arrMsg, 0x00, sizeof(arrMsg));
                sprintf(arrMsg, "conect(getsockopt) ([%s][%d]),socktf[%d] ", pcIp, u16Port, iSocketFd);

                iRtn = TcpGetErrorMsg(arrMsg, iErrno, pcErrorMsg);
                close(iSocketFd);
                return iRtn;
            }
        }
        else /*-------poll出错--------*/
        {
            memset(arrMsg, 0x00, sizeof(arrMsg));
            sprintf(arrMsg, "conect(poll) ([%s][%d]),socktf[%d] ", pcIp, u16Port, iSocketFd);

            iRtn = TcpGetErrorMsg(arrMsg, iErrno, pcErrorMsg);
            close(iSocketFd);
            return iRtn;
        }

        break;
    }

    fcntl(iSocketFd, F_SETFL, iFlags); /*-----重新设置为阻塞SOCKET-----*/

    if(iError)
    {
        memset(arrMsg, 0x00, sizeof(arrMsg));
        sprintf(arrMsg, "conect(done) ([%s][%d]),socktf[%d] ", pcIp, u16Port, iSocketFd);

        iRtn = TcpGetErrorMsg(arrMsg, iError, pcErrorMsg);
        close(iSocketFd);
        return iRtn;
    }

    return iSocketFd;
}

int CTcpSocket::TcpSend(int *pi32SockFd, unsigned int u32SendLen, const unsigned char *pu8SendBuffer, unsigned int u32SendTimeOut, char *pcErrorMsg)
{
    int iNoSendBytes;
    int iThisSendBytes;
    int iRtn;

    iNoSendBytes = (int)u32SendLen;

    /*-----------设置超时----------------*/
    struct timeval stTimeOut;
    stTimeOut.tv_sec  = u32SendTimeOut;
    stTimeOut.tv_usec = 0;
    if(setsockopt(*pi32SockFd, SOL_SOCKET, SO_SNDTIMEO, (char *)&stTimeOut, sizeof(stTimeOut)) != 0)
    {
        return TcpGetErrorMsg("send(set timeout)", errno, pcErrorMsg);
    }

    iRtn = 1;
    /*--------循环调用send函数,知道发送所有字节或者发送失败------------*/
    while(iNoSendBytes > 0)
    {
        iThisSendBytes = send(*pi32SockFd, pu8SendBuffer, iNoSendBytes, MSG_NOSIGNAL);
        if(iThisSendBytes < 0) /*-------发送失败设置错误码-----*/
        {
            iRtn = TcpGetErrorMsg("send", errno, pcErrorMsg);
            break;
        }
        else
        {
            iNoSendBytes = iNoSendBytes - iThisSendBytes;
            if(iNoSendBytes != 0)
            {
                pu8SendBuffer = pu8SendBuffer + iThisSendBytes;
            }
        }
    }

    /*-----设置禁止超时-----------*/
    stTimeOut.tv_sec  = 0;
    stTimeOut.tv_usec = 0;
    if(setsockopt(*pi32SockFd, SOL_SOCKET, SO_SNDTIMEO, (char *)&stTimeOut, sizeof(stTimeOut)) != 0)
    {
        return TcpGetErrorMsg("send(set no timeout)", errno, pcErrorMsg);
    }

    return iRtn;
}

/*------------------------------------------------------------------------
函数功能：从已建立的连接接收数据
返回值说明：成功返回1，失败返回错误代码
---------------------------------------------------------------*/
int CTcpSocket::TcpRecv(int *pi32SockFd, unsigned int u32RecvLen, unsigned char *pu8RecvBuffer, unsigned int u32RecvTimeOut, char *pcErrorMsg)
{
    int iThisRecvBytes, iNoRecvBytes, iRtn;
    iNoRecvBytes = (int)u32RecvLen;
    int itemp;
    /*-----------设置超时----------------*/
    struct timeval stTimeOut;
    stTimeOut.tv_sec  = u32RecvTimeOut;
    stTimeOut.tv_usec = 0;
    if(setsockopt(*pi32SockFd, SOL_SOCKET, SO_RCVTIMEO, (char *)&stTimeOut, sizeof(stTimeOut)) != 0)
    {
        return TcpGetErrorMsg("recv(set timeout)", errno, pcErrorMsg);
    }
    iRtn = 1;
    while(iNoRecvBytes > 0)
    {
        iThisRecvBytes = recv(*pi32SockFd, pu8RecvBuffer, iNoRecvBytes, 0);
        if(iThisRecvBytes <= 0) /*-------发送失败设置错误码-----*/
        {
            iRtn = TcpGetErrorMsg("recv", errno, pcErrorMsg);
            break;
        }
        else
        {
            iNoRecvBytes  = iNoRecvBytes - iThisRecvBytes;
            pu8RecvBuffer = pu8RecvBuffer + iThisRecvBytes;
        }
        /*-------------设置TCP_QUICKACK-----------------------*/
        itemp = 1;
        setsockopt(*pi32SockFd, IPPROTO_TCP, TCP_QUICKACK, &itemp, sizeof(int));

    }

    /*-----设置禁止超时-----------*/
    stTimeOut.tv_sec  = 0;
    stTimeOut.tv_usec = 0;
    if(setsockopt(*pi32SockFd, SOL_SOCKET, SO_RCVTIMEO, (char *)&stTimeOut, sizeof(stTimeOut)) != 0)
    {
        return TcpGetErrorMsg("recv(set no timeout)", errno, pcErrorMsg);
    }

    return iRtn;
}

/*------------------------------------------------------------------------
函数功能：关闭socket句柄
返回值说明：成功返回1，失败返回错误代码,并将 pi32SockFd 句柄置为-1
---------------------------------------------------------------*/
int CTcpSocket::TcpClose(int *pi32SockFd, char *pcErrorMsg)
{
    if(*pi32SockFd < 0)
    {
        *pi32SockFd = -1;
        return TcpGetErrorMsg("close", ENOTSOCK, pcErrorMsg);
    }

    int iRet = close(*pi32SockFd);
    if(0 != iRet)
    {
        *pi32SockFd = -1;
        /*------关闭SOCKET句柄失败返回错误代码-----------------*/
        return TcpGetErrorMsg("close", errno, pcErrorMsg);
    }
    else
    {
        *pi32SockFd = -1;
        return 1;
    }
}

int CTcpSocket::TcpAccept(int *pi32SockFd, char *pcClnIp, unsigned short &u16ClnPort, char *pcErrorMsg)
{
    int iSocketFd;
    struct sockaddr_in stClnAddr;
    socklen_t objClnLen;

    /*---------等到来自客户端的连接请求-----------------*/
    while(1)
    {
        memset(&stClnAddr, 0x00, sizeof(stClnAddr));
        objClnLen = sizeof(stClnAddr);
        iSocketFd = accept(*pi32SockFd, (struct sockaddr *)&stClnAddr, &objClnLen);
        if(iSocketFd < 0) /*-------接收信息失败---------*/
        {
            return TcpGetErrorMsg("accept", errno, pcErrorMsg);
        }
        else
        {
            /*--------客户端连接信息--------------------*/
            strcpy(pcClnIp, inet_ntoa(stClnAddr.sin_addr));
            u16ClnPort = htons(stClnAddr.sin_port);

            return iSocketFd;
        }
    }
}

int CTcpSocket::TcpListen(unsigned short u16ServerPort, char *pcErrorMsg, int i32NonBlockFlag)
{
    int iSocketFd, iRet;
    int iFlags;

    /*---------生产SOCKET句柄-----------------*/
    iSocketFd = TcpSocket(SOCK_STREAM, 1, pcErrorMsg);
    if(iSocketFd < 0)
    {
        return iSocketFd;
    }

    /*------------绑定端口------------------*/
    struct sockaddr_in stServerAddr;
    memset(&stServerAddr, 0x00, sizeof(stServerAddr));
    stServerAddr.sin_family      = AF_INET;
    stServerAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    stServerAddr.sin_port        = htons(u16ServerPort);

    iRet = bind(iSocketFd, (struct sockaddr *)&stServerAddr, sizeof(stServerAddr));
    if(iRet != 0)
    {
        iRet = TcpGetErrorMsg("bind", errno, pcErrorMsg);
        close(iSocketFd);
        return iRet;
    }

    /*----------设置发送和接收缓冲区---------*/
    iRet = TcpSetSocketBuff(&iSocketFd, SEND_BUFFER_LENGTH, RECV_BUFFER_LENGTH, pcErrorMsg); /*--设置缓冲区--*/
    if(iRet < 0)                                                                             /*--设置失败--*/
    {
        close(iSocketFd);
        return iRet;
    }

    /*----------侦听--------------*/
    iRet = listen(iSocketFd, 5);
    if(iRet < 0) /*--设置失败--*/
    {
        iRet = TcpGetErrorMsg("listen", errno, pcErrorMsg);
        close(iSocketFd);
        return iRet;
    }

    if(1 == i32NonBlockFlag) /*-----设置非阻塞-------------------*/
    {
        iFlags = fcntl(iSocketFd, F_GETFL, 0);
        fcntl(iSocketFd, F_SETFL, iFlags | O_NONBLOCK);
    }

    return iSocketFd;
}

int CTcpSocket::TcpLocalConnectClose(unsigned short u16Port)
{
    char szMsg[256] = {0};
    int sockfd      = TcpConnect("127.0.0.1", u16Port, 5, szMsg);
    if(sockfd > 0)
    {
        close(sockfd);
    }

    return 1;
}