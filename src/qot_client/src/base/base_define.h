
/*Copyright (C), 2023, 国科量子
 *@file    base_define.h
 *@brief    
 *@date    2023年4月13日
 */

/*--------------------------------------------------------------------------*/

#pragma once

#ifndef _BASE_DEFINE_H_
#define _BASE_DEFINE_H_

#include <bits/byteswap.h>
#include <bits/uintn-identity.h>

#define SET_VAR_AND_GOTO(varname,value,lable)  do{varname=(value);goto lable;} while (0)
#define SET_RET_AND_GOTO_EXIT(retvalue) SET_VAR_AND_GOTO(iRet,retvalue,_Exit)
#define GOTO_EXIT do{ goto _Exit; } while (0)   

#define FREE_THEN_NULL(p)			do{ if(p){free(p);p=NULL;} } while (0) 
#define DELETE_THEN_NULL(p)			do{ if(p){delete (p);p=NULL;} } while (0) 
#define DELETE_ARY_THEN_NULL(p)		do{ if(p){delete[] (p);p=NULL;}} while (0) 

typedef void *HANDLE;

#define PROTOCOl_BYTE_ORDER __BIG_ENDIAN//都默认使用大端序
 


# if __BYTE_ORDER == PROTOCOl_BYTE_ORDER 
    //协议字节序为与主机字节序相同 p为protocol缩写，h为host缩写，s为short，i为int，l为long。
#  define htops(x) __uint16_identity (x)
#  define ptohs(x) __uint16_identity (x)

#  define htopi(x) __uint32_identity (x)
#  define ptohi(x) __uint32_identity (x)

#  define htopl(x) __uint64_identity (x)
#  define ptohl(x) __uint64_identity (x)

# else

#  define htops(x) __bswap_16 (x)
#  define ptohs(x) __bswap_16 (x)

#  define htopi(x) __bswap_32 (x)
#  define ptohi(x) __bswap_32 (x)

#  define htopl(x) __bswap_64 (x)
#  define ptohl(x) __bswap_64 (x)
 
# endif

 


#endif
