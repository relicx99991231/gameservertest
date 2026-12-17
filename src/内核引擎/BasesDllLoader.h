/*****************************************************************
* File Name		: BasesDllLoader.h
* Description	: 
* Author		: 
* Date			: 2021-03-04 14:40:36
*****************************************************************/
#ifndef BasesDllLoader_H_2021_03_04_14_40_36
#define BasesDllLoader_H_2021_03_04_14_40_36

typedef struct tagMemoryLibHandle
{
	bool					bFromFile;
	HINSTANCE				hInstance;

	LPVOID					lpAllocAddress;
	DWORD					dwImageSize;

	BOOL					bCallEntry;

	DWORD					dwErrorCode;
}MemoryLibHandle, * PMemoryLibHandle;


class DllLoader
{
public:
	static void Initialize();

	static HINSTANCE NLoadLibraryEx(LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry, BOOL bFromFile = FALSE);
	static FARPROC NGetProcAddress(HINSTANCE hInstance, LPCSTR sProcName);
	static void NFreeLibraryEx(HINSTANCE hInstance);
};



#endif
