#include "BasesIncludes.h"

void DllLoaderEngine::Initialize()
{
	DllLoader::Initialize();
}

HINSTANCE DllLoaderEngine::NLoadLibraryF(LPCTSTR sPath, BOOL bCallEntry, BOOL bFromFile)
{
	pbyte pBuffer = NULL;
	uint64 u64Size = 0;
	HINSTANCE hInst = NULL;

	FileSystem::File f;


	if (f.OpenFile(sPath, TEXT("rb")))
	{
		if (f.GetFileSize(u64Size))
		{
			pBuffer = GNew byte[u64Size];

			if (pBuffer != NULL)
			{
				if (f.Read(pBuffer, 0, u64Size, true))
				{
					LPVOID lpBuffer = pBuffer;
					DWORD dwSize = (DWORD)u64Size;

					hInst = this->NLoadLibraryEx(lpBuffer, dwSize, bCallEntry, bFromFile);
				}

				SafeDeleteArray(pBuffer);
			}
		}

		f.CloseFile();
	}

	return hInst;
}

HINSTANCE DllLoaderEngine::NLoadLibraryEx(LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry, BOOL bFromFile /*= FALSE*/)
{
	return DllLoader::NLoadLibraryEx(lpMemoryBuffer, dwSize, bCallEntry, bFromFile);
}

FARPROC DllLoaderEngine::NGetProcAddress(HINSTANCE hInstance, LPCSTR sProcName)
{
	return DllLoader::NGetProcAddress(hInstance, sProcName);
}

void DllLoaderEngine::NFreeLibraryEx(HINSTANCE hInstance)
{
	return DllLoader::NFreeLibraryEx(hInstance);
}
