#include "BasesIncludes.h"


typedef struct tagLoggerInfo
{
	CRichEditCtrl*						pRichEditCtrl;

	wchar								sLogDirectory[PathNameLen];
	bool								bUseLogFile;
	FILE*								pLogFile;
	uint								uLogFileSize;

	uint								uFileLogLevel;
	uint								uConsoleLogLevel;
	byte								cbLogOpened[LogType_Max];
}LoggerInfo, * PLoggerInfo;



Logger *		g_pLogger = NULL;
LoggerInfo		g_LoggerInfo = { 0 };
wchar			g_LogTextLast[LogBufferSize] = { 0 };
uint			g_uLogTextLastCount = 0;


//直接输出
#define BasesImmediateLog(sFormat, ...)				Logger::WriteLog(true, LL_Fatal, LogType_None, LogColor_Fatal, __FUNCTIONW__, __LINE__, sFormat, ##__VA_ARGS__)


Logger::Logger()
{
	this->m_pThreadLogWorker = NULL;

	InitListHead(&this->m_lhLogInfoCache);
	InitListHead(&this->m_lhLogs);

	g_LoggerInfo.uFileLogLevel = LL_Error;
	g_LoggerInfo.uConsoleLogLevel = LL_Debug4;
}

Logger::~Logger()
{

}

Logger * Logger::GetInstance()
{
	return g_pLogger;
}

void Logger::RegisterConsole(CRichEditCtrl * pRichEdit /*= NULL*/)
{
	PLoggerInfo pInfo = &g_LoggerInfo;

	pInfo->pRichEditCtrl = pRichEdit;

	if (pInfo->pRichEditCtrl)
	{
		COLORREF crf;
		crf = RGB(0, 0, 0);
		pInfo->pRichEditCtrl->SetBackgroundColor(FALSE, crf);

		CHARFORMAT cf;						//定义字体格式结构体变量
		pInfo->pRichEditCtrl->GetDefaultCharFormat(cf);
		cf.dwMask = CFM_FACE | CFM_SIZE;
		cf.yHeight = 174;
		wcscpy_s(cf.szFaceName, L"宋体");//设置字体
		pInfo->pRichEditCtrl->SetDefaultCharFormat(cf);
	}
}

bool Logger::InitializeLogger(wchar* sAppName)
{
	PLoggerInfo pInfo = &g_LoggerInfo;

	wchar sTemp[PathNameLen];
	ZeroMemory(sTemp, sizeof(wchar) * PathNameLen);

	if (_wgetcwd(sTemp, PathNameLen) == NULL)
	{
		ErrorLog(L"获取当前工作路径失败.");
		return false;
	}

	if (wcscmp(sTemp, L"") == 0)
	{
		ErrorLog(L"工作路径无效.");
		return false;
	}

	uint uLen = (uint)wcsnlen(sTemp, PathNameLen);

	if (sTemp[uLen - 1] != L'/' &&
		sTemp[uLen - 1] != L'\\')
	{
		wcsncat_s(sTemp, L"/", PathNameLen);
	}

	wcsncat_s(sTemp, L"log", PathNameLen);

	sTemp[PathNameLen - 1] = 0;

	_snwprintf_s(pInfo->sLogDirectory, PathNameLen, L"%s/%s", sTemp, sAppName);

	pInfo->sLogDirectory[PathNameLen - 1] = 0;

	if (!FileSystem::DirectoryExists(pInfo->sLogDirectory))
	{
		if (!FileSystem::CreateDirectory(pInfo->sLogDirectory))
		{
			ErrorLog(L"日志路径(%s) 创建失败. 错误码:%d", pInfo->sLogDirectory, errno);
			return false;
		}
	}

	pInfo->bUseLogFile = true;

	return true;
}

void Logger::ChangeLogLevel(uint uFileLogLevel, uint uConsoleLogLevel, pbyte cbLogOpened)
{
	g_LoggerInfo.uFileLogLevel = uFileLogLevel;
	g_LoggerInfo.uConsoleLogLevel = uConsoleLogLevel;

	for (int i = 0; i < LogType_Max; i++)
	{
		g_LoggerInfo.cbLogOpened[i] = cbLogOpened[i];
	}
}

pbyte Logger::GetLogOpened()
{
	return g_LoggerInfo.cbLogOpened;
}

void Logger::UnInitializeLogger()
{
	g_LoggerInfo.bUseLogFile = false;
}

void Logger::WriteLog(bool bWriteImmediate, uint uLogLevel, uint uLogType, COLORREF clrLogColor, const wchar * sFile, int nLine, const wchar * sFormat, ...)
{
	if (uLogLevel > g_LoggerInfo.uConsoleLogLevel && uLogLevel > g_LoggerInfo.uFileLogLevel) return;

	if (uLogType != 0)
	{
		if (g_LoggerInfo.cbLogOpened[uLogType] == 0) return;
	}

	wchar sLogBuffer[LogBufferSize];

	va_list vArgs;
	//_crt_va_start(vArgs, sFormat);
	va_start(vArgs, sFormat);
	_vswprintf_c_l(sLogBuffer, LogBufferSize - 1, sFormat, NULL, vArgs);
	va_end(vArgs);
	//_crt_va_end(vArgs);

	TimeInfo ti;
	Timer::GetTimeCurrent(ti);

	if (g_pLogger == NULL || bWriteImmediate == true)
	{
		if (uLogLevel > g_LoggerInfo.uConsoleLogLevel) return;

		wchar sLogText[LogBufferSize];

		if (sFile == NULL)
		{
			swprintf_s(sLogText, L"[%04d/%02d/%02d %02d:%02d:%02d]: %s\n",
				ti.usYear, ti.btMonth, ti.btDay, ti.btHour, ti.btMinute, ti.btSecond,
				sLogBuffer);
		}
		else
		{
			swprintf_s(sLogText, L"[%04d/%02d/%02d %02d:%02d:%02d] %s(%d): %s\n",
				ti.usYear, ti.btMonth, ti.btDay, ti.btHour, ti.btMinute, ti.btSecond,
				sFile, nLine, sLogBuffer);
		}

		//写入控制台
		Logger::WriteToConsole(clrLogColor, sLogText);
	}
	else
	{
		PLogInfo pLogInfo = g_pLogger->AllocateLogInfo();

		if (pLogInfo == NULL)
		{
			BasesImmediateLog(L"分配日志信息内存失败");
			return;
		}

		if (sFile == NULL)
		{
			swprintf_s(pLogInfo->sLogText, L"[%04d/%02d/%02d %02d:%02d:%02d]: %s\n",
				ti.usYear, ti.btMonth, ti.btDay, ti.btHour, ti.btMinute, ti.btSecond,
				sLogBuffer);
		}
		else
		{
			swprintf_s(pLogInfo->sLogText, L"[%04d/%02d/%02d %02d:%02d:%02d] %s(%d): %s\n",
				ti.usYear, ti.btMonth, ti.btDay, ti.btHour, ti.btMinute, ti.btSecond,
				sFile, nLine, sLogBuffer);
		}

		pLogInfo->uLogLevel = uLogLevel;
		pLogInfo->clrLogColor = clrLogColor;

		g_pLogger->m_lkLogs.Lock();

		g_pLogger->InsertLog(pLogInfo);

		g_pLogger->m_lkLogs.UnLock();
	}
}

bool Logger::OnStart()
{
	this->m_pThreadLogWorker = GNew std::thread(&Logger::WorkerThread, this);

	if (this->m_pThreadLogWorker == NULL)
	{
		ErrorLog(0, L"异常：启动日志工作线程失败.");
		return false;
	}

	g_pLogger = this;

	return true;
}

bool Logger::OnStop()
{
	g_pLogger = NULL;

	this->m_pThreadLogWorker->join();
	SafeDelete(this->m_pThreadLogWorker);

	PListHead plhLogInfoList = this->GetLogs();

	while (plhLogInfoList)
	{
		PListHead plhLogInfo = plhLogInfoList;
		plhLogInfoList = plhLogInfoList->Next;

		if (plhLogInfo == plhLogInfoList)
		{
			plhLogInfoList = NULL;
		}
		else
		{
			ListDel(plhLogInfo);
		}

		PLogInfo pLogInfo = ListEntry(plhLogInfo, LogInfo, lhLogInfo);

		this->WriteLogInfo(pLogInfo);

		this->ReleaseLogInfo(pLogInfo);
	}

	if (g_LoggerInfo.pLogFile)
	{
		//首先关闭文件
		fclose(g_LoggerInfo.pLogFile);
		g_LoggerInfo.pLogFile = NULL;
	}

	this->ClearLogInfo();

	return true;
}

void Logger::WorkerThread()
{
	ThreadMemoryPoolInit();

	TimeInfo tiLast;
	TimeInfo tiCurrent;
	ZeroMemory(&tiLast, sizeof(tiLast));
	ZeroMemory(&tiCurrent, sizeof(tiCurrent));
	uint64 u64TickLast = 0;
	uint64 u64TickCurrent = 0;

	ModuleThreadBegin();

	u64TickLast = GetTickCount64R();

	Timer::GetTimeCurrent(tiCurrent);

	bool bHasLog = false;

	PLoggerInfo pLoggerInfo = &g_LoggerInfo;

	if (pLoggerInfo->bUseLogFile == false)
	{
		if (pLoggerInfo->pLogFile != NULL)
		{
			//首先关闭文件
			fclose(pLoggerInfo->pLogFile);
			pLoggerInfo->pLogFile = NULL;
		}
	}
	else
	{
		if (tiCurrent.btDay != tiLast.btDay ||
			pLoggerInfo->uLogFileSize >= FileSizeLimit ||
			pLoggerInfo->pLogFile == NULL)
		{
			tiLast = tiCurrent;

			//跨过一天|日志文件大小超过上限|日志文件未打开, 需要打开新的日志文件

			if (pLoggerInfo->pLogFile)
			{
				//首先关闭文件
				fclose(pLoggerInfo->pLogFile);
				pLoggerInfo->pLogFile = NULL;
			}

			wchar sLogFile[PathNameLen];

			swprintf_s(sLogFile, L"%s/%04d_%02d_%02d_%02d_%02d_%02d.log", pLoggerInfo->sLogDirectory,
				tiCurrent.usYear, tiCurrent.btMonth, tiCurrent.btDay, tiCurrent.btHour, tiCurrent.btMinute, tiCurrent.btSecond);

#pragma warning(disable:4996)
			pLoggerInfo->pLogFile = _wfopen(sLogFile, L"ab+");
#pragma warning(default:4996)

			if (pLoggerInfo->pLogFile == NULL)
			{
				//错误信息，输出到控制台.
				BasesImmediateLog(L"打开日志文件(%s)失败.", sLogFile);
			}
			else
			{
				byte cbUnicodeFileHead[2] = { 0xFF, 0xFE };
				fwrite(cbUnicodeFileHead, sizeof(byte), sizeof(cbUnicodeFileHead), pLoggerInfo->pLogFile);
			}
		}
	}

	PListHead plhLogInfoList = this->GetLogs();

	if (plhLogInfoList != NULL) bHasLog = true;

	while (plhLogInfoList)
	{
		PListHead plhLogInfo = plhLogInfoList;
		plhLogInfoList = plhLogInfoList->Next;

		if (plhLogInfo == plhLogInfoList)
		{
			plhLogInfoList = NULL;
		}
		else
		{
			ListDel(plhLogInfo);
		}

		PLogInfo pLogInfo = ListEntry(plhLogInfo, LogInfo, lhLogInfo);

		if (GlobalLoggerHackCheck() == false) this->WriteLogInfo(pLogInfo);

		this->ReleaseLogInfo(pLogInfo);
	}

	if (bHasLog)
	{
		uint64 u64TickCurrent = GetTickCount64R();

		uint64 uSleepTime = u64TickCurrent > u64TickLast ? (u64TickCurrent - u64TickLast) : 100;

		if (uSleepTime < 100)
		{
			Waiting(100 - uSleepTime);
		}
		else
		{
			Waiting(0);
		}
	}
	else
	{
		Waiting(200);
	}
	
	ModuleThreadEnd();

	ThreadMemoryPoolUnInit();
}

PLogInfo Logger::AllocateLogInfo()
{
	PLogInfo pLogInfo = NULL;

	this->m_lkLogInfoCache.Lock();

	if (this->m_lhLogInfoCache.Next == &this->m_lhLogInfoCache)
	{
		this->m_lkLogInfoCache.UnLock();

		pLogInfo = GNew LogInfo();
	}
	else
	{
		PListHead plhLogInfo = this->m_lhLogInfoCache.Next;

		ListDel(plhLogInfo);

		this->m_lkLogInfoCache.UnLock();

		pLogInfo = ListEntry(plhLogInfo, LogInfo, lhLogInfo);
	}

	return pLogInfo;
}

void Logger::ReleaseLogInfo(PLogInfo pLogInfo)
{
	this->m_lkLogInfoCache.Lock();

	ListAddTail(&pLogInfo->lhLogInfo, &this->m_lhLogInfoCache);

	this->m_lkLogInfoCache.UnLock();
}

void Logger::ClearLogInfo()
{
	this->m_lkLogInfoCache.Lock();

	while (this->m_lhLogInfoCache.Next != &this->m_lhLogInfoCache)
	{
		PListHead plhTemp = this->m_lhLogInfoCache.Next;
		ListDel(plhTemp);

		PLogInfo pLogInfo = ListEntry(plhTemp, LogInfo, lhLogInfo);

		SafeDelete(pLogInfo);
	}

	this->m_lkLogInfoCache.UnLock();
}

void Logger::WriteLogInfo(PLogInfo pLogInfo)
{
	PLogInfo pLogFile = NULL;
	PLogInfo pLogConsole = NULL;

	if (pLogInfo->uLogLevel <= g_LoggerInfo.uConsoleLogLevel)
	{
		pLogConsole = pLogInfo;
	}

	if (pLogInfo->uLogLevel <= g_LoggerInfo.uFileLogLevel)
	{
		pLogFile = pLogInfo;
	}

	//write to file.
	if (pLogFile)
	{
		//检查文件
		//输出日志
		if (g_LoggerInfo.pLogFile == NULL)
		{//文件未打开，直接输出到控制台
			pLogConsole = pLogFile;
		}
		else
		{
			uint uLen = (uint)wcsnlen(pLogFile->sLogText, LogBufferSize);
			fwrite(pLogFile->sLogText, sizeof(wchar), uLen, g_LoggerInfo.pLogFile);
		}
	}

	if (pLogConsole)
	{
		//输出到控制台
		WriteToConsole(pLogConsole->clrLogColor, pLogConsole->sLogText);
	}
}

void Logger::InsertLog(PLogInfo pLogInfo)
{
	this->m_lkLogs.Lock();

	ListAddTail(&pLogInfo->lhLogInfo, &this->m_lhLogs);
	
	this->m_lkLogs.UnLock();
}

PListHead Logger::GetLogs()
{
	this->m_lkLogs.Lock();

	ListHead * pLogs = ListRemoveAll(&this->m_lhLogs);

	this->m_lkLogs.UnLock();

	return pLogs;
}

bool Logger::WriteLogFile(PLogInfo pLogInfo)
{
	return false;
}

void Logger::WriteToConsole(COLORREF color, wchar * sText)
{
	if (g_LoggerInfo.pRichEditCtrl)
	{
		bool bRepeat = true;

		if (bRepeat == false)
		{
			ushort usLogLen = (ushort)_tcsnlen(sText, LogBufferSize);

			int nSelBegin = -1;
			int nSelEnd = -1;
			wchar* sTemp = sText;
			wchar sLogBufferTemp[LogBufferSize] = { 0 };
			COLORREF clrTemp = color;

			if (usLogLen > 21 && memcmp(&sText[21], &g_LogTextLast[21], (usLogLen - 21) * sizeof(wchar)) == 0)
			{
				int nControlTextLen = g_LoggerInfo.pRichEditCtrl->GetTextLength();
				int nLineCount = g_LoggerInfo.pRichEditCtrl->GetLineCount() - 1;

				int nCountLast = 0;
				int nCheck = g_uLogTextLastCount;

				if (g_uLogTextLastCount > 1)
				{
					for (; nCheck > 0; nCheck /= 10)
					{
						nCountLast++;
					}
				}

				if (nCountLast > 0)
				{
					nSelBegin = nControlTextLen - usLogLen - 2 - nCountLast - nLineCount;
					nSelEnd = nSelBegin + 2 + nCountLast;
				}
				else
				{
					nSelBegin = nControlTextLen - usLogLen - nLineCount;
					nSelEnd = nSelBegin;
				}

				if (nSelBegin >= 0)
				{
					g_uLogTextLastCount++;

					_stprintf_s(sLogBufferTemp, TEXT("(%d)"), g_uLogTextLastCount);
					sTemp = sLogBufferTemp;

					clrTemp = LogColor_Info;
				}
				else
				{
					nSelBegin = -1;
					nSelEnd = -1;
					memcpy(g_LogTextLast, sText, LogBufferSize);
					g_uLogTextLastCount = 1;
				}
			}
			else
			{
				memcpy(g_LogTextLast, sText, LogBufferSize);
				g_uLogTextLastCount = 1;
			}

			g_LoggerInfo.pRichEditCtrl->SetSel(nSelBegin, nSelEnd);						//插入点移动到最后

			CHARFORMAT cf;

			// Initialize character format structure
			cf.cbSize = sizeof(CHARFORMAT);
			cf.dwMask = CFM_COLOR;
			cf.dwEffects = 0;
			cf.crTextColor = clrTemp;

			g_LoggerInfo.pRichEditCtrl->SetSelectionCharFormat(cf);

			g_LoggerInfo.pRichEditCtrl->ReplaceSel(sTemp);					//插入文字

			g_LoggerInfo.pRichEditCtrl->SetSel(-1, -1);
		}
		else
		{
			CHARFORMAT cf;

			// Initialize character format structure
			cf.cbSize = sizeof(CHARFORMAT);
			cf.dwMask = CFM_COLOR;
			cf.dwEffects = 0;
			cf.crTextColor = color;

			g_LoggerInfo.pRichEditCtrl->SetSel(-1L, -1L);

			g_LoggerInfo.pRichEditCtrl->SetSelectionCharFormat(cf);

			g_LoggerInfo.pRichEditCtrl->ReplaceSel(sText);
		}
		

		
	}
	else
	{
		wprintf(sText);
	}
}
