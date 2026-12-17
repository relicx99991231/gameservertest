#include "BasesIncludes.h"



BOOL IsDataSectionNeeded( const WCHAR* pModuleName )
{
	if(pModuleName == 0)
	{
		return FALSE;
	}

#pragma warning(disable:4996)
	WCHAR szFileName[_MAX_FNAME] = L"";
	_wsplitpath(pModuleName, NULL, NULL, szFileName, NULL);
#pragma warning(default:4996)

	if(_wcsicmp(szFileName, L"ntdll") == 0)
		return TRUE;



	return FALSE;
}

BOOL CALLBACK MiniDumpCallback( PVOID pParam, const PMINIDUMP_CALLBACK_INPUT pInput, PMINIDUMP_CALLBACK_OUTPUT pOutput )
{
	if(pInput == 0 || pOutput == 0)
		return FALSE;

	switch(pInput->CallbackType)
	{
	case ModuleCallback:
		if(pOutput->ModuleWriteFlags & ModuleWriteDataSeg)
			if(!IsDataSectionNeeded(pInput->Module.FullPath))
				pOutput->ModuleWriteFlags &= (~ModuleWriteDataSeg);
	case IncludeModuleCallback:
	case IncludeThreadCallback:
	case ThreadCallback:
	case ThreadExCallback:
		return TRUE;
	default:;
	}

	return FALSE;
}

void CreateMiniDump( PEXCEPTION_POINTERS pep, LPCTSTR strFileName )
{
	HANDLE hFile = CreateFile(strFileName, GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if((hFile != NULL) && (hFile != INVALID_HANDLE_VALUE))
	{
		MINIDUMP_EXCEPTION_INFORMATION mdei;
		mdei.ThreadId           = GetCurrentThreadId();
		mdei.ExceptionPointers  = pep;
		mdei.ClientPointers     = NULL;

		MINIDUMP_CALLBACK_INFORMATION mci;
		mci.CallbackRoutine     = (MINIDUMP_CALLBACK_ROUTINE)MiniDumpCallback;
		mci.CallbackParam       = 0;

#define DUMP_TYPE MiniDumpWithFullMemory | MiniDumpWithDataSegs | MiniDumpWithHandleData \
	| MiniDumpWithProcessThreadData | MiniDumpScanMemory | MiniDumpWithIndirectlyReferencedMemory | MiniDumpWithoutOptionalData

		if(!::MiniDumpWriteDump(::GetCurrentProcess(), ::GetCurrentProcessId(), hFile, static_cast<MINIDUMP_TYPE>(DUMP_TYPE), (pep != 0) ? &mdei : 0, NULL, &mci))
		{
			uint uResult = GetLastError();

			
			int nResult = HRESULT_CODE(uResult);
			char sBuffer[1024];
			sprintf_s(sBuffer, "Error: %d", nResult);
		}

		CloseHandle(hFile);
	}
}


inline bool AdjustPrivileges() {
	HANDLE hToken;
	TOKEN_PRIVILEGES tp;
	TOKEN_PRIVILEGES oldtp;
	DWORD dwSize = sizeof(TOKEN_PRIVILEGES);
	LUID luid;

	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken)) {
		if (GetLastError() == ERROR_CALL_NOT_IMPLEMENTED) return true;
		else return false;
	}
	if (!LookupPrivilegeValue(NULL, SE_DEBUG_NAME, &luid)) {
		CloseHandle(hToken);
		return false;
	}
	ZeroMemory(&tp, sizeof(tp));
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Luid = luid;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
	/* Adjust Token Privileges */
	if (!AdjustTokenPrivileges(hToken, FALSE, &tp, sizeof(TOKEN_PRIVILEGES), &oldtp, &dwSize)) {
		CloseHandle(hToken);
		return false;
	}
	// close handles
	CloseHandle(hToken);
	return true;
}
inline BOOL HackWriteProcessMemory(HANDLE hProc, void * pDest, void * pSource, SIZE_T nSize, SIZE_T * pWritten) {
	MEMORY_BASIC_INFORMATION mbi;

	if (!WriteProcessMemory(hProc, pDest, pSource, nSize, pWritten)) {
		VirtualQueryEx(hProc, pDest, &mbi, sizeof(mbi));

		if (VirtualProtectEx(hProc, mbi.BaseAddress, mbi.RegionSize, PAGE_READWRITE, &mbi.Protect)) {
			if (!WriteProcessMemory(hProc, pDest, pSource, nSize, pWritten)) {
				return FALSE;
			}
			else {
				return TRUE;
			}
		}
		else {
			return FALSE;
		}
	}
	return TRUE;
}

// 此函数一旦成功调用，之后对 SetUnhandledExceptionFilter 的调用将无效
inline void DisableSetUnhandledExceptionFilter()
{
	if (AdjustPrivileges() == false)
	{
		return;
	}

	void* addr = (void*)GetProcAddress(AfxLoadLibrary(L"kernel32.dll"), "SetUnhandledExceptionFilter");

	if (addr == NULL)
	{
		return;
	}

	unsigned char code[16];
	SIZE_T size = 0;

	code[size++] = 0x33;
	code[size++] = 0xC0;
	code[size++] = 0xC2;
	code[size++] = 0x04;
	code[size++] = 0x00;

	HANDLE hPorcess = GetCurrentProcess();

	if (hPorcess == NULL)
	{
		return;
	}

	if (HackWriteProcessMemory(hPorcess, addr, code, size, NULL) == FALSE)
	{
		return;
	}

	return;


	DWORD dwOldFlag, dwTempFlag;
	if (VirtualProtect(addr, size, PAGE_READWRITE, &dwOldFlag) == FALSE)
	{
		return;
	}



	WriteProcessMemory(GetCurrentProcess(), addr, code, size, NULL);
	VirtualProtect(addr, size, dwOldFlag, &dwTempFlag);
}

LONG __stdcall MyUnhandledExceptionFilter( PEXCEPTION_POINTERS pExceptionInfo )
{
	SYSTEMTIME st;
	GetLocalTime(&st);

	wchar buf[1024];
	ZeroMemory(buf,1024);
	swprintf_s(buf,L"%d_%d_%d_%d_%d_%d_core.dmp",st.wYear,st.wMonth,st.wDay,st.wHour,st.wMinute,st.wSecond);

	CreateMiniDump(pExceptionInfo,(LPCTSTR)buf);

	return EXCEPTION_EXECUTE_HANDLER;//已经处理
}

int ExceptionDealer(LPEXCEPTION_POINTERS pExceptionInfo, const wchar * sFile, int nLine)
{
	ErrorLog(L"%s:%d 检测到异常，错误码:%x", sFile, nLine, pExceptionInfo->ExceptionRecord->ExceptionCode);

	MyUnhandledExceptionFilter(pExceptionInfo);

	return EXCEPTION_EXECUTE_HANDLER;
}

static bool g_bInitializedDump = false;



typedef PVOID(NTAPI* FnAddVectoredExceptionHandler)(ULONG, _EXCEPTION_POINTERS*);
FnAddVectoredExceptionHandler MyAddVectoredExceptionHandler = NULL;

LONG NTAPI VectExcepHandler(PEXCEPTION_POINTERS pExceptionInfo)
{
	ErrorLog(L"检测到异常，错误码:%x", pExceptionInfo->ExceptionRecord->ExceptionCode);


	return EXCEPTION_CONTINUE_SEARCH;
}

void InitMinidumpVEH()
{
	if (g_bInitializedDump) return;

	HMODULE hModule = GetModuleHandle(TEXT("Kernel32.dll"));
	MyAddVectoredExceptionHandler = (FnAddVectoredExceptionHandler)::GetProcAddress(hModule, "AddVectoredExceptionHandler");

	MyAddVectoredExceptionHandler(0, (_EXCEPTION_POINTERS*)&VectExcepHandler);
}

void InitMinidumpSEH()
{
	if (g_bInitializedDump) return;

	g_bInitializedDump = true;
	//注册异常处理函数
	SetUnhandledExceptionFilter(MyUnhandledExceptionFilter);

	DisableSetUnhandledExceptionFilter();
}


void InitMiniDump()
{
	//InitMinidumpVEH();

	InitMinidumpSEH();
}
