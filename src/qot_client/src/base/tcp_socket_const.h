
/*Copyright (C), 2023, 国科量子
 *@file    tco_socket_const.h
 *@brief   
 *@date    2023年5月6日
 */

/*--------------------------------------------------------------------------*/

#pragma once


#ifndef _TCP_SOCKET_CONST_H_
#define _TCP_SOCKET_CONST_H_

#define SEND_BUFFER_LENGTH 1024*1024 //发送缓冲区大小
#define RECV_BUFFER_LENGTH 1024*1024 //接收缓冲区大小


//socket错误代码描述[
#define TCP_ERROR_BASE              -1000 
#define TCP_ERROR_DEFAULT           (TCP_ERROR_BASE - 0)
#define TCP_ERROR_EALREADY          (TCP_ERROR_BASE - 1) 
#define TCP_ERROR_ENOTSOCK          (TCP_ERROR_BASE - 2) 
#define TCP_ERROR_ENOBUFS           (TCP_ERROR_BASE - 3) 
#define TCP_ERROR_EMSGSIZE          (TCP_ERROR_BASE - 4) 
#define TCP_ERROR_ENOTCONN          (TCP_ERROR_BASE - 5) 
#define TCP_ERROR_EISCONN           (TCP_ERROR_BASE - 6) 
#define TCP_ERROR_ECONNABORTED      (TCP_ERROR_BASE - 7) 
#define TCP_ERROR_ECONNREFUSED      (TCP_ERROR_BASE - 8) 
#define TCP_ERROR_ECONNRESET        (TCP_ERROR_BASE - 9) 
#define TCP_ERROR_ETIMEDOUT         (TCP_ERROR_BASE - 10) 
#define TCP_ERROR_ENETDOWN          (TCP_ERROR_BASE - 11) 
#define TCP_ERROR_ENETUNREACH       (TCP_ERROR_BASE - 12) 
#define TCP_ERROR_EIO               (TCP_ERROR_BASE - 13) 
#define TCP_ERROR_EBADF             (TCP_ERROR_BASE - 14) 
#define TCP_ERROR_EHOSTUNREACH      (TCP_ERROR_BASE - 15) 
#define TCP_ERROR_EHOSTDOWN         (TCP_ERROR_BASE - 16) 
#define TCP_ERROR_EADDRINUSE        (TCP_ERROR_BASE - 17) 
#define TCP_ERROR_EWOULDBLOCK       (TCP_ERROR_BASE - 18) 
#define TCP_ERROR_EACCES            (TCP_ERROR_BASE - 19) 
#define TCP_ERROR_EFAULT            (TCP_ERROR_BASE - 20)
#define TCP_ERROR_EINVAL            (TCP_ERROR_BASE - 21)
#define TCP_ERROR_EMFILE            (TCP_ERROR_BASE - 22)
#define TCP_ERROR_EINPROGRESS       (TCP_ERROR_BASE - 23)
#define TCP_ERROR_EDESTADDRREQ      (TCP_ERROR_BASE - 24)
#define TCP_ERROR_EPROTOTYPE        (TCP_ERROR_BASE - 25)
#define TCP_ERROR_ENOPROTOOPT       (TCP_ERROR_BASE - 26)
#define TCP_ERROR_EPROTONOSUPPORT   (TCP_ERROR_BASE - 27)
#define TCP_ERROR_ESOCKTNOSUPPORT   (TCP_ERROR_BASE - 28)
#define TCP_ERROR_EOPNOTSUPP        (TCP_ERROR_BASE - 29)
#define TCP_ERROR_EPFNOSUPPORT      (TCP_ERROR_BASE - 30)
#define TCP_ERROR_EAFNOSUPPORT      (TCP_ERROR_BASE - 31)
#define TCP_ERROR_EADDRNOTAVAIL     (TCP_ERROR_BASE - 32)
#define TCP_ERROR_ENFILE            (TCP_ERROR_BASE - 33)
#define TCP_ERROR_ENOMEM            (TCP_ERROR_BASE - 34)
#define TCP_ERROR_EINTR             (TCP_ERROR_BASE - 35)

//]


 







#endif




