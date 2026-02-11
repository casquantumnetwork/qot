#pragma once

#ifndef _BASE_LOG_H_
#define _BASE_LOG_H_

#include <dirent.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <time.h>

#define C_MAX_CALLBACKS  32
#define BASE_LOG_VERSION "v0.0.1c-20250102"

namespace NSLog
{
typedef struct
{
    va_list ap;
    const char *fmt;
    const char *file;
    struct tm *time;
    void *udata;
    int line;
    int level;
    char timeLog[128]; // 主要保存时间日志
} cc_log_Event;

typedef void (*cc_log_LogFn)(cc_log_Event *ev);
typedef void (*cc_log_LockFn)(bool lock, void *udata);

enum
{
    C_LOG_TRACE,
    C_LOG_DEBUG,
    C_LOG_INFO,
    C_LOG_WARN,
    C_LOG_ERROR,
    C_LOG_FATAL,
    C_LOG_IMP
};

typedef struct
{
    cc_log_LogFn fn;
    void *udata;
    int level;
} STC_Callback;

static struct
{
    void *udata;
    cc_log_LockFn lock;
    int level;
    bool quiet;
    STC_Callback callbacks[C_MAX_CALLBACKS];
} CL;

class MyLog
{
public:
    MyLog(/* args */){};
    ~MyLog(){};

    static MyLog *GetIns();

private:
    static void cc_stdout_callback(cc_log_Event *ev);

    static void cc_file_callback(cc_log_Event *ev);

    static unsigned int ThrdID();
    void cc_lock(void);

    void cc_unlock(void);

    const char *cc_log_level_string(int level);

    void cc_log_set_lock(cc_log_LockFn fn, void *udata);

    void cc_log_set_level(int level);

    void cc_log_set_quiet(bool enable);

    int cc_log_add_callback(cc_log_LogFn fn, void *udata, int level);

    int cc_log_add_fp(FILE *fp, int level);

    void cc_init_event(cc_log_Event *ev, void *udata);

    static void cc_log_lock_back(bool bLock, void *pvLock);

    int GetLocalDateTime(char *pcBuffer);
    int DeleteOverDaysFileInDir(const char *pszDir, int iLimitDays);
    int cc_log_handle();

public:
    int cc_init_log(const char *pszFileName, unsigned int u32LogLevel, const char *pszLogPath, unsigned int u32LogKeepDays);

    /*初始化日志
    返回值：0成功，1重复初始化，<0错误
    */
    void cc_log_log(int level, const char *file, int line, const char *fmt, ...);

private:
    /*----日志处理相关局部变量---*/

    FILE *_pstFile       = NULL;
    char _szLogPath[256] = {0};
    int _u32LogKeepDays  = 5;
    char _szLogCurDate[9]; // YYYYMMDD
    char _szBaseName[256]    = {0};
    pthread_mutex_t _mtx_log = PTHREAD_MUTEX_INITIALIZER;
};

} // namespace NSLog

#define c_log_trace(...) NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_TRACE, __FILE__, __LINE__, __VA_ARGS__)
#define c_log_debug(...) NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_DEBUG, __FILE__, __LINE__, __VA_ARGS__)
#define c_log_info(...)  NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_INFO, __FILE__, __LINE__, __VA_ARGS__)
#define c_log_warn(...)  NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_WARN, __FILE__, __LINE__, __VA_ARGS__)
#define c_log_error(...) NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_ERROR, __FILE__, __LINE__, __VA_ARGS__)
#define c_log_fatal(...) NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_FATAL, __FILE__, __LINE__, __VA_ARGS__)
#define c_log_imp(...)   NSLog::MyLog::GetIns()->cc_log_log(NSLog::C_LOG_IMP, __FILE__, __LINE__, __VA_ARGS__)

#define c_init_log(pszFileName, u32LogLevel, pszLogPath, u32LogKeepDays) NSLog::MyLog::GetIns()->cc_init_log(pszFileName, u32LogLevel, pszLogPath, u32LogKeepDays);

#endif
