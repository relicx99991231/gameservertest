// Paker.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include "pch.h"

#pragma warning(disable: 4996)


#define Log_Err								1
#define Log_Run								2

#define ErrLog(format, ...)					ShowConsoleMsg(Log_Err, (const pwchar)format, ##__VA_ARGS__)
#define RunLog(format, ...)					ShowConsoleMsg(Log_Run, (const pwchar)format, ##__VA_ARGS__)

pbyte g_cbTempBuffer = NULL;
uint64 g_u64TempBufferSize = 0;

void ShowConsoleMsg(uint uLogType, const pwchar sFormat, ...)
{
#define LogBufferSize		512
	wchar sLogBuffer[LogBufferSize];

	va_list vArgs;
	//_crt_va_start(vArgs, sFormat);
	va_start(vArgs, sFormat);
	_vswprintf_c_l(sLogBuffer, LogBufferSize - 1, sFormat, NULL, vArgs);
	va_end(vArgs);

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	bool bHasSetColor = false;

	switch (uLogType)
	{
	case Log_Err:
		{
			SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);
			bHasSetColor = true;
		}
		break;
	case Log_Run:
		{
		}
		break;
	}

	wprintf(L"%s\r\n", sLogBuffer);

	if(bHasSetColor) SetConsoleTextAttribute(hConsole, FOREGROUND_INTENSITY);
}

typedef std::function<void(
	std::wstring sFullPath,			// x:/x/x/x/xxx/xxxx/xxx.xxx
	std::wstring sFileName			// xxx.xxx
	)> 
	PFNOnFileItem;

void EnumDirectoryFiles(std::wstring sDirectory, PFNOnFileItem pfnOnFileItem)
{
	CFileFind fileFinder;

	CString sFindArg = sDirectory.c_str();
	sFindArg += L"\\*.*";

	BOOL bFinding = fileFinder.FindFile(sFindArg);

	//GetFileName xxxx.xxxx
	//GetFileTitile xxxx
	//GetFilePath x:\\xxxx\\xxxx.xxxx

	while (bFinding)
	{
		bFinding = fileFinder.FindNextFile();

		if (fileFinder.IsDots()) continue;

		CString sPath = fileFinder.GetFilePath();
		CString sName = fileFinder.GetFileName();

		std::wstring sFullPath = sPath.GetBuffer();
		std::wstring sFileName = sName.GetBuffer();

		sPath.ReleaseBuffer();
		sName.ReleaseBuffer();

		if (fileFinder.IsDirectory() == false)
		{
			pfnOnFileItem(sFullPath, sFileName);
		}
	}
}

/*

void ParseScriptFiles()
{
	wchar sScriptDir[PathNameLen] = { 0 };

	GetPrivateProfileString(TEXT("Config"), TEXT("ScriptPath"), TEXT(""), sScriptDir, PathNameLen, TEXT("./ScriptTestor.ini"));

	if (sScriptDir[0] == 0)
	{
		ErrLog(TEXT("Get script dir failed."));
		return;
	}

	EnumDirectoryFiles(sScriptDir, [](std::wstring sFullPath, std::wstring sFileName) {

		FileSystem::File file;
		if (file.OpenFile(sFullPath.c_str(), T("rb+")) == false)
		{
			ErrLog(L"script file(%s) load failed, file open failed, err: %d", sFullPath.c_str(), file.Error());
			return false;
		}

		uint64 u64FileSize = 0;

		if (file.GetFileSize(u64FileSize) == false)
		{
			ErrLog(L"script file(%s) load failed, get size failed, err: %d", sFullPath.c_str(), file.Error());
			return false;
		}

		if (g_u64TempBufferSize < u64FileSize)
		{
			SafeDeleteArray(g_cbTempBuffer);
			g_u64TempBufferSize = 0;

			g_cbTempBuffer = GNew byte[u64FileSize];

			if (g_cbTempBuffer == NULL)
			{
				ErrLog(L"script file(%s) load failed, alloc buffer failed", sFullPath.c_str());
				return false;
			}

			ZeroMemory(g_cbTempBuffer, u64FileSize);

			g_u64TempBufferSize = u64FileSize;
		}

		uint64 u64NeedRead = u64FileSize;

		if (file.Read(g_cbTempBuffer, 0, u64NeedRead, true) == false)
		{
			ErrLog(L"script file(%s) load failed, read file failed, err: %d", sFullPath.c_str(), file.Error());
			return false;
		}

		file.CloseFile();

		if (g_cbTempBuffer[0] != 0xFF || g_cbTempBuffer[1] != 0xFE) {
			ErrLog(L"script file(%s) load failed, read file failed, err: %d", sFullPath.c_str(), file.Error());
			return false;
		}

		memmove(g_cbTempBuffer, &g_cbTempBuffer[2], u64NeedRead - 2);
		g_cbTempBuffer[u64NeedRead - 2] = 0;
		g_cbTempBuffer[u64NeedRead - 1] = 0;

		if (u64NeedRead > 0xffffffffULL)
		{
			ErrLog(L"script file(%s) load failed, file too large", sFullPath.c_str());
			return false;
		}

		uint uLength = (u64NeedRead - 2) / sizeof(tchar);
		SimpleScript::LexInfo lex = SimpleScript::Lexer::Parse((tchar *)g_cbTempBuffer, uLength);

		if (lex.uErrorCode != 0)
		{
			ErrLog(L"parse script file(%s) failed. row:%d line:%d", sFullPath.c_str(), lex.uErrorRow, lex.uErrorCol);
			return false;
		}

		for (uint i = 0; i < lex.uTokenCount; i++) {
			if (lex.pToken[i].sValue != NULL) {
				RunLog(L"token:%d, type:%d, value:%s", i, lex.pToken[i].uType, lex.pToken[i].sValue);
			}
			else {
				RunLog(L"token:%d, type:%d", i, lex.pToken[i].uType);
			}
		}

		RunLog(L"parse script file(%s) successed.", sFullPath.c_str());

		return true;
	});
}

*/

int main(int argc, char * argv)
{
	_wsetlocale(LC_ALL, L"chs");

	//ParseScriptFiles();


	system("pause");
	return 0;
}