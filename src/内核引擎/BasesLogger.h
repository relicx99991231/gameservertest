/*****************************************************************
* File Name		: BasesLogger.h
* Description	: 日志模块 负责向控制台输出日志 控制台必须为CRichEditCtrl.
* Author		: 
* Date			: 2015-6-10 10:40:34
*****************************************************************/

#ifndef BasesLogger_H_2015_6_10_10_40_34
#define BasesLogger_H_2015_6_10_10_40_34

#pragma once

#define LogBufferSize								(0x200)					//日志缓冲区大小
#define FileSizeLimit								(0x40000000)			//日志文件大小限制

#define FatalLog(sFormat, ...)						Logger::WriteLog(false, LL_Fatal, LogType_None, LogColor_Fatal, NULL, 0, sFormat, ##__VA_ARGS__)
#define ErrorLog(sFormat, ...)						Logger::WriteLog(false, LL_Error, LogType_None, LogColor_Error, NULL, 0, sFormat, ##__VA_ARGS__)
#define InfoLog(sFormat, ...)						Logger::WriteLog(false, LL_Info, LogType_None, LogColor_Info, NULL, 0, sFormat, ##__VA_ARGS__)
#define NormalLog(type, sFormat, ...)				Logger::WriteLog(false, LL_Normal, type, LogColor_Normal, NULL, 0, sFormat, ##__VA_ARGS__)
#define Warn1Log(sFormat, ...)						Logger::WriteLog(false, LL_Warn1, LogType_None, LogColor_Warn, NULL, 0, sFormat, ##__VA_ARGS__)
#define Warn2Log(sFormat, ...)						Logger::WriteLog(false, LL_Warn2, LogType_None, LogColor_Warn, NULL, 0, sFormat, ##__VA_ARGS__)
#define Warn3Log(sFormat, ...)						Logger::WriteLog(false, LL_Warn3, LogType_None, LogColor_Warn, NULL, 0, sFormat, ##__VA_ARGS__)
#define Debug1Log(sFormat, ...)						Logger::WriteLog(false, LL_Debug1, LogType_None, LogColor_Debug, NULL, 0, sFormat, ##__VA_ARGS__)
#define Debug2Log(sFormat, ...)						Logger::WriteLog(false, LL_Debug2, LogType_None, LogColor_Debug, NULL, 0, sFormat, ##__VA_ARGS__)
#define Debug3Log(sFormat, ...)						Logger::WriteLog(false, LL_Debug3, LogType_None, LogColor_Debug, NULL, 0, sFormat, ##__VA_ARGS__)
#define Debug4Log(sFormat, ...)						Logger::WriteLog(false, LL_Debug4, LogType_None, LogColor_Debug, NULL, 0, sFormat, ##__VA_ARGS__)



/*
 * 日志信息结构
 */
typedef struct tagLogInfo
{
	ListHead										lhLogInfo;

	uint											uLogLevel;				//日志等级，日志输出时确定输出目标
	COLORREF										clrLogColor;			//日志颜色
	wchar											sLogText[LogBufferSize];//日志内容，文本格式
}LogInfo, *PLogInfo;


/*
 * 日志模块类
 */
class Logger : public Module
{
public:
	Logger();

	~Logger();

	//静态接口
public:
	//获取日志模块实例
	static Logger * GetInstance();

	//注册控制台输出 如果为空，则默认输出到stdout
	static void RegisterConsole(CRichEditCtrl * pRichEdit = NULL);

	//初始化日志记录
	static bool InitializeLogger(wchar* sAppName);

	static void ChangeLogLevel(uint uFileLogLevel, uint uConsoleLogLevel, pbyte cbLogOpened);
	static pbyte GetLogOpened();

	//注销日志记录
	static void UnInitializeLogger();

	//写日志
	static void WriteLog(bool bWriteImmediate, uint uLogLevel, uint uLogType, COLORREF clrLogColor, const wchar * sFile, int nLine, const wchar * sFormat, ...);

	//基础模块接口
private:
	//+模块主动调用接口
	bool OnStart();

	bool OnStop();
	//-模块主动调用接口


	//私有接口
private:
	//日志工作线程
	void WorkerThread();

	//获取日志信息空闲内存
	PLogInfo AllocateLogInfo();

	//插入日志信息空闲内存
	void ReleaseLogInfo(PLogInfo pLogInfo);

	//清空日志信息空闲内存
	void ClearLogInfo();
	void WriteLogInfo(PLogInfo pLogInfo);

	//插入日志缓存信息
	void InsertLog(PLogInfo pLogInfo);
	//获取日志缓存信息
	PListHead GetLogs();


	//日志文件接口
private:
	bool WriteLogFile(PLogInfo pLogInfo);

	//日志控制台接口
private:
	static void WriteToConsole(COLORREF color, wchar * sText);


	//成员信息
private:
	std::thread *				m_pThreadLogWorker;						//日志工作线程

	ListHead					m_lhLogInfoCache;						//空闲日志信息内存块
	Locker						m_lkLogInfoCache;						//空闲日志信息内存块锁

	ListHead					m_lhLogs;								//使用中日志信息内存块
	Locker						m_lkLogs;								//使用中日志信息内存块锁
};



#endif