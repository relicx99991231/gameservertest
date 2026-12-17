/*****************************************************************
* File Name		: DllLoaderEngine.h
* Description	: 
* Author		: 
* Date			: 2021-03-04 14:54:57
*****************************************************************/
#ifndef DllLoaderEngine_H_2021_03_04_14_54_57
#define DllLoaderEngine_H_2021_03_04_14_54_57






class DllLoaderEngine : public IDllLoaderEngine
{
public:
	DllLoaderEngine(){}
	~DllLoaderEngine(){}

public:
	virtual bool Start() { return true; }

	virtual void Stop() { }

public:
	void Initialize();

	virtual HINSTANCE NLoadLibraryF(LPCTSTR sPath, BOOL bCallEntry, BOOL bFromFile = FALSE);
	virtual HINSTANCE NLoadLibraryEx(LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry, BOOL bFromFile = FALSE);
	virtual FARPROC NGetProcAddress(HINSTANCE hInstance, LPCSTR sProcName);
	virtual void NFreeLibraryEx(HINSTANCE hInstance);
};




#endif
