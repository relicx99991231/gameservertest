// ALIAPI.cpp: 定义 DLL 的初始化例程。
//

#include "stdafx.h"

static AFX_EXTENSION_MODULE GameConfigureDLL = { NULL, NULL };
CDynLinkLibrary* g_pCDynLinkLibrary = NULL;

extern "C" BOOL APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// 如果使用 lpReserved，请将此移除
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		// 扩展 DLL 一次性初始化
		if (!AfxInitExtensionModule(GameConfigureDLL, hInstance))
			return FALSE;
		
		g_pCDynLinkLibrary = new CDynLinkLibrary(GameConfigureDLL);
	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		if (g_pCDynLinkLibrary != NULL) delete g_pCDynLinkLibrary;

		// 在调用析构函数之前终止该库
		AfxTermExtensionModule(GameConfigureDLL);
	}

	return TRUE;   // 确定
}


FILE * gStdLog = NULL;

void OpenLogFile()
{
#pragma warning(disable: 4996)
	gStdLog = fopen("./BaseAPI.log", "ab+");
#pragma warning(default: 4996)

	if (!gStdLog)
	{

	}
	else
	{
		DebugLog("Log Running");
	}
}

void CloseLogFile()
{
	if (gStdLog != NULL)
	{
		fclose(gStdLog);
		gStdLog = NULL;
	}
}

void WriteLog(const char *file, int line, const char *format, ...)
{
	if (!gStdLog) return;

#define LogBufferLen			4096
	char buffer[LogBufferLen];

	va_list args;
	va_start(args, format);
	vsprintf_s(buffer, format, args);
	va_end(args);

	char tempBuffer[LogBufferLen];

	SYSTEMTIME SystemTime;
	GetLocalTime(&SystemTime);
	sprintf_s(tempBuffer, TEXT("【%04d-%02d-%02d %02d:%02d:%02d】 %s\r\n"), SystemTime.wYear, SystemTime.wMonth, SystemTime.wDay, SystemTime.wHour, SystemTime.wMinute, SystemTime.wSecond, buffer);

	fwrite(tempBuffer, 1, strlen(tempBuffer), gStdLog);
	fflush(gStdLog);
}



std::string GetTime()
{
	SYSTEMTIME st;
	GetSystemTime(&st);

	char sResult[128] = { 0 };

	sprintf_s(sResult, "%04d-%02d-%02dT%02d:%02d:%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);

	return sResult;
}

std::default_random_engine g_engine;

std::string GetNonce()
{
	ULONGLONG ulRandA = g_engine();
	ULONGLONG ulRandB = g_engine();

	char sRand[128] = { 0 };

	sprintf_s(sRand, "%llu", ulRandA * ulRandB);

	return sRand;
}

std::string GetSignature(std::string sStringToSign, std::string sSecret)
{
	BYTE cbDigest[SHA1HashLen] = { 0 };

	SHA1::HMACSha1((pbyte)sStringToSign.c_str(),
		(uint)sStringToSign.length(),
		(pbyte)sSecret.c_str(),
		(uint)sSecret.length(),
		cbDigest);

	std::string sBase64Signature = Base64Encode(cbDigest, SHA1HashLen);

	return UrlEncode(sBase64Signature);
}

std::string UTF8ToGBK(std::string utf8)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, NULL, 0);

	unsigned short * wszGBK = new unsigned short[len + 1];

	memset(wszGBK, 0, len * 2 + 2);

	MultiByteToWideChar(CP_UTF8, 0, (LPCTSTR)utf8.c_str(), -1, (LPWSTR)wszGBK, len);

	len = WideCharToMultiByte(CP_OEMCP, 0, (LPWSTR)wszGBK, -1, NULL, 0, NULL, NULL);

	char *szGBK = new char[len + 1];

	memset(szGBK, 0, len + 1);

	WideCharToMultiByte(CP_OEMCP, 0, (LPWSTR)wszGBK, -1, szGBK, len, NULL, NULL);

	//strUTF8 = szGBK;

	std::string strTemp(szGBK);
	delete[]szGBK;
	delete[]wszGBK;

	return strTemp;
}

extern "C" _declspec(dllexport) void Initialize()
{
	g_engine.seed((uint)time(nullptr));
	OpenLogFile();
}

extern "C" _declspec(dllexport) void UnInitialize()
{
	CloseLogFile();
}