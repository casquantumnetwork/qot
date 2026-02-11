
#include "base_log.h"
#ifdef LINUX
#include <sys/syscall.h>
#include <unistd.h>
#endif

#define LOG_PRINT_USE 0 // 设置日志是否屏幕打印输出，0 不打印；1 打印
static const char *cc_level_strings[] = {"[TRACE]", "[DEBUG]", "[INFO] ", "[WARN] ", "[ERROR]", "[FATAL]", "[IMP]  "};

static NSLog::MyLog gs_clLog;
NSLog::MyLog *NSLog::MyLog::GetIns() { return &gs_clLog; }

void NSLog::MyLog::cc_stdout_callback(cc_log_Event *ev)
{
    fprintf((FILE *)ev->udata, "%s %-5s [%u] %s:%d    ", ev->timeLog, cc_level_strings[ev->level], ThrdID(), strrchr(ev->file, '/') + 1, ev->line);
    vfprintf((FILE *)ev->udata, ev->fmt, ev->ap);
    fprintf((FILE *)ev->udata, "\n");
    fflush((FILE *)ev->udata);
}

void NSLog::MyLog::cc_file_callback(cc_log_Event *ev)
{
    fprintf((FILE *)ev->udata, "%s %-5s [%u] %s:%d    ", ev->timeLog, cc_level_strings[ev->level], ThrdID(), strrchr(ev->file, '/') + 1, ev->line);
    vfprintf((FILE *)ev->udata, ev->fmt, ev->ap);
    fprintf((FILE *)ev->udata, "\n");
    fflush((FILE *)ev->udata);
}

unsigned int NSLog::MyLog::ThrdID()
{
#ifdef WINDOWS
    return GetCurrentThreadId();
#endif
#ifdef LINUX
    return syscall(SYS_gettid);
#endif
}

void NSLog::MyLog::cc_lock(void)
{
    if(CL.lock)
    {
        CL.lock(true, CL.udata);
    }
}

void NSLog::MyLog::cc_unlock(void)
{
    if(CL.lock)
    {
        CL.lock(false, CL.udata);
    }
}

const char *NSLog::MyLog::cc_log_level_string(int level) { return cc_level_strings[level]; }

void NSLog::MyLog::cc_log_set_lock(cc_log_LockFn fn, void *udata)
{
    CL.lock  = fn;
    CL.udata = udata;
}

void NSLog::MyLog::cc_log_set_level(int level) { CL.level = level; }

void NSLog::MyLog::cc_log_set_quiet(bool enable) { CL.quiet = enable; }

int NSLog::MyLog::cc_log_add_callback(cc_log_LogFn fn, void *udata, int level)
{
    for(int i = 0; i < C_MAX_CALLBACKS; i++)
    {
        if(!CL.callbacks[i].fn)
        {
            CL.callbacks[i] = (STC_Callback){fn, udata, level};
            return 0;
        }
    }
    return -1;
}

int NSLog::MyLog::cc_log_add_fp(FILE *fp, int level) { return cc_log_add_callback(cc_file_callback, fp, level); }

void NSLog::MyLog::cc_init_event(cc_log_Event *ev, void *udata)
{
    if(!ev->time)
    {
        // 毫秒
        struct timeval objTimeval;
        gettimeofday(&objTimeval, NULL);

        struct tm newtm;
        ev->time = localtime_r(&objTimeval.tv_sec, &newtm);
        memset(ev->timeLog, 0x00, sizeof(ev->timeLog));

        sprintf(ev->timeLog, "%04d-%02d-%02d %02d:%02d:%02d.%03ld", (newtm.tm_year + 1900), (newtm.tm_mon + 1), newtm.tm_mday, newtm.tm_hour, newtm.tm_min, newtm.tm_sec, objTimeval.tv_usec / 1000);
    }

    ev->udata = udata;
}

void NSLog::MyLog::cc_log_log(int level, const char *file, int line, const char *fmt, ...)
{
    cc_lock();

    cc_log_handle();

    cc_log_Event ev;
    memset(&ev, 0x00, sizeof(cc_log_Event));
    ev.fmt   = fmt;
    ev.file  = file;
    ev.line  = line;
    ev.level = level;
    ev.udata = NULL;

#if LOG_PRINT_USE == 1
    if(!CL.quiet && level >= CL.level)
    {
        cc_init_event(&ev, stderr);
        va_start(ev.ap, fmt);
        cc_stdout_callback(&ev);
        va_end(ev.ap);
    }
#endif

    for(int i = 0; i < C_MAX_CALLBACKS && CL.callbacks[i].fn; i++)
    {
        STC_Callback *cb = &CL.callbacks[i];
        if(level >= cb->level)
        {
            // cc_init_event(&ev, cb->udata);
            cc_init_event(&ev, _pstFile);
            va_start(ev.ap, fmt);
            cb->fn(&ev);
            va_end(ev.ap);
        }
    }

    cc_unlock();
}

void NSLog::MyLog::cc_log_lock_back(bool bLock, void *pvLock)
{
    pthread_mutex_t *pmtxLock = (pthread_mutex_t *)pvLock;
    if(bLock)
    {
        pthread_mutex_lock(pmtxLock);
    }
    else
    {
        pthread_mutex_unlock(pmtxLock);
    }
}

int NSLog::MyLog::GetLocalDateTime(char *pcBuffer)
{
    time_t objLongTime;
    struct tm stNewTime;

    time(&objLongTime);
    memset(&stNewTime, 0x00, sizeof(stNewTime));
    localtime_r(&objLongTime, &stNewTime);
    sprintf(pcBuffer, "%04d%02d%02d", (stNewTime.tm_year + 1900), (stNewTime.tm_mon + 1), stNewTime.tm_mday);

    return 1;
}

int NSLog::MyLog::DeleteOverDaysFileInDir(const char *pszDir, int iLimitDays)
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

        if(strstr(pDirp->d_name, _szBaseName) == NULL) // 当前文件不包含目标文件名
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

int NSLog::MyLog::cc_log_handle()
{
    /*---------获取当日--*/
    char aTempDay[9] = {0};
    char aNewFileName[768];
    GetLocalDateTime(aTempDay);
    if(strcmp(aTempDay, _szLogCurDate) != 0)
    {
        memset(_szLogCurDate, 0x00, sizeof(_szLogCurDate));
        strcpy(_szLogCurDate, aTempDay);
        memset(aNewFileName, 0x00, sizeof(aNewFileName));
        sprintf(aNewFileName, "%s%s_%s", _szLogPath, _szLogCurDate, _szBaseName);

        if(_pstFile)
        {
            fflush(_pstFile);
            fclose(_pstFile);
            _pstFile = NULL;
        }

        DeleteOverDaysFileInDir(_szLogPath, _u32LogKeepDays);
        _pstFile = fopen(aNewFileName, "a");
    }

    if(NULL == _pstFile) return -4; // 文件错误;

    return 0;
}

int NSLog::MyLog::cc_init_log(const char *pszFileName, unsigned int u32LogLevel, const char *pszLogPath, unsigned int u32LogKeepDays)
{
    static int iIsInit = 0;

    if(iIsInit) return 1;

    memset(_szLogPath, 0x00, sizeof(_szLogPath));
    strcpy(_szLogPath, pszLogPath);
    _u32LogKeepDays = u32LogKeepDays;

    memset(_szLogCurDate, 0x00, sizeof(_szLogCurDate));
    GetLocalDateTime(_szLogCurDate);

    memset(_szBaseName, 0x00, sizeof(_szBaseName));
    strcpy(_szBaseName, pszFileName);
    char aNewFileName[768] = {0};
    sprintf(aNewFileName, "%s%s_%s", _szLogPath, _szLogCurDate, _szBaseName);
    // printf(aNewFileName);

    _pstFile = fopen(aNewFileName, "a");
    if(NULL == _pstFile) return -4; // 文件错误;

    cc_log_add_fp(_pstFile, u32LogLevel);
    cc_log_set_lock(cc_log_lock_back, &_mtx_log);

    c_log_info("LOG INFO: logPath[%s],logBaseName[%s], LogKeepDays[%d]", _szLogPath, _szBaseName, _u32LogKeepDays);

    iIsInit = 1;
    return 0;
}
