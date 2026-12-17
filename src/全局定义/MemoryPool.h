/*****************************************************************
* File Name		: MemoryPool.h
* Description	: 
* Author		: 
* Date			: 2021-10-19 16:37:24
*****************************************************************/
#ifndef MemoryPool_H_2021_10_19_16_37_24
#define MemoryPool_H_2021_10_19_16_37_24


#define ThreadMemoryPoolInit()					\
												if (ThreadMemoryPoolRun() == false) \
												{ \
													return; \
												}


#define ThreadMemoryPoolUnInit()				ThreadMemoryPoolStop()


#define PNew									new(__FUNCTIONW__, __LINE__)
#define PDelete(x)								operator delete(x, __FUNCTIONW__, __LINE__)
#define PDeleteArray(x)							operator delete [](x, __FUNCTIONW__, __LINE__)

#define SafePDelete(x)							{if(x) { PDelete(x); x = NULL; }}
#define SafePDeleteArray(x)						{if(x) { PDeleteArray(x); x = NULL; }}

typedef void (*PFNWriteLog)(const tchar* sInfo);

bool MemoryPoolInit(PFNWriteLog pfLog);
void MemoryPoolUnInit();

bool ThreadMemoryPoolRun();
void ThreadMemoryPoolStop();

void* operator new(size_t size, const wchar* sFile, int nLine);
void* operator new[](size_t size, const wchar* sFile, int nLine);
void operator delete(void* ptr, const wchar* sFile, int nLine);
void operator delete[](void* ptr, const wchar* sFile, int nLine);

#endif
