/*****************************************************************
* File Name		: BasesMemoryDllLoader.h
* Description	: 
* Author		: 
* Date			: 2021-03-06 11:32:45
*****************************************************************/
#ifndef BasesMemoryDllLoader_H_2021_03_06_11_32_45
#define BasesMemoryDllLoader_H_2021_03_06_11_32_45

#define MemoryDll_Success					(0)
#define MemoryDll_AllocateFailed			(1)
#define MemoryDll_InvalidPEFormat			(2)
#define MemoryDll_InvalidImageSize			(3)
#define MemoryDll_VirtualAllocFailed		(4)
#define MemoryDll_VirtualProtectFailed		(5)
#define MemoryDll_VirtualFreeFailed			(6)
#define MemoryDll_InvalidRelocationBase		(7)
#define MemoryDll_ImportDepsModuleFailed	(8)
#define MemoryDll_InvalidEntryPoint			(9)


HINSTANCE AfxLoadLibraryMemory(LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry, DWORD& dwError);
FARPROC AfxGetProcAddressMemory(HINSTANCE hInstance, LPCSTR sProcName);
void AfxFreeLibraryMemory(HINSTANCE hInstance);


#endif