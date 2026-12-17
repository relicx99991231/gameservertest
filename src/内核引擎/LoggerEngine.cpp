#include "BasesIncludes.h"

bool LoggerEngine::Start()
{
	ModuleEngineStart(Logger, L"ÈÕÖ¾Ä£¿é", false);

	return true;
}

void LoggerEngine::Stop()
{
	ModuleEngineStop(Logger);
}

void LoggerEngine::InitLogCtrl(CRichEditCtrl* pCtrl)
{
	Logger::RegisterConsole(pCtrl);
}

bool LoggerEngine::InitLogFile(wchar* sAppName)
{
	return Logger::InitializeLogger(sAppName);
}

void LoggerEngine::ChangeLogLevel(uint uFileLogLevel, uint uConsoleLogLevel, pbyte cbLogOpened)
{
	return Logger::ChangeLogLevel(uFileLogLevel, uConsoleLogLevel, cbLogOpened);
}

void LoggerEngine::WriteLog(uint uLevel, uint uLogType, COLORREF clr, const wchar* sFile, int nLine, const wchar* sFormat, ...)
{
	wchar sLogBuffer[LogBufferSize];

	va_list vArgs;
	//_crt_va_start(vArgs, sFormat);
	va_start(vArgs, sFormat);
	_vswprintf_c_l(sLogBuffer, LogBufferSize - 1, sFormat, NULL, vArgs);
	va_end(vArgs);
	//_crt_va_end(vArgs);

	Logger::WriteLog(false, uLevel, uLogType, clr, sFile, nLine, sLogBuffer);
}