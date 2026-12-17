/*****************************************************************
* File Name		: LoggerEngine.h
* Description	: 
* Author		: 
* Date			: 2020-05-25 09:26:23
*****************************************************************/
#ifndef LoggerEngine_H_2020_05_25_09_26_23
#define LoggerEngine_H_2020_05_25_09_26_23




class LoggerEngine : public ILoggerEngine
{
public:
	virtual bool Start();

	virtual void Stop();

public:
	virtual void InitLogCtrl(CRichEditCtrl* pCtrl);

	virtual bool InitLogFile(wchar* sAppName);
	virtual void ChangeLogLevel(uint uFileLogLevel, uint uConsoleLogLevel, pbyte cbLogOpened);

	virtual void WriteLog(uint uLevel, uint uLogType, COLORREF clr, const wchar* sFile, int nLine, const wchar* sFormat, ...);
};

#endif
