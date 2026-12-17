#include "pch.h"

#define ErrorLog(sFormat, ...)			WriteLog(sFormat, __VA_ARGS__)

MemoryPoolManager * g_pMemoryPoolManager = NULL;
PFNWriteLog g_pfLog = NULL;

thread_local ThreadMemoryPool * g_pMemoryThreadPool = NULL;

void WriteLog(const tchar* sFormat, ...)
{
#define LogBufferSize (1024)
	wchar sLogBuffer[LogBufferSize];

	va_list vArgs;
	//_crt_va_start(vArgs, sFormat);
	va_start(vArgs, sFormat);
	_vswprintf_c_l(sLogBuffer, LogBufferSize - 1, sFormat, NULL, vArgs);
	va_end(vArgs);
	//_crt_va_end(vArgs);

	g_pfLog(sLogBuffer);
}

MemoryPoolManager::MemoryPoolManager()
{
	InitListHead(&this->m_lhMemoryCacheIdle);
	InitListHead(&this->m_lhMemoryCacheRelease);

	this->m_pMemoryPoolThread = NULL;
}

MemoryPoolManager::~MemoryPoolManager()
{

}

MemoryPoolManager * MemoryPoolManager::GetInstance()
{
	return g_pMemoryPoolManager;
}

bool MemoryPoolManager::OnStart()
{
	this->m_pMemoryPoolThread = GNew std::thread(&MemoryPoolManager::Thread, this);

	if (this->m_pMemoryPoolThread == NULL)
	{
		ErrorLog(L"异常：启动内存池管理线程失败.");
		return false;
	}

	g_pMemoryPoolManager = this;

	return true;
}

bool MemoryPoolManager::OnStop()
{
	g_pMemoryPoolManager = NULL;

	this->m_pMemoryPoolThread->join();
	SafeDelete(this->m_pMemoryPoolThread);

	this->ReleaseCache(true);

	return true;
}

//如果所有内存块都已经释放，则返回true，否则返回false
bool MemoryPoolManager::ReleaseBlock(PMemoryCache pCache, bool bForceRelease)
{
	PListHead plhBlockTemp = pCache->lhCacheBlock.Next;

	uint64 u64TickCurr = GetTickCount64R();

	while (plhBlockTemp != &pCache->lhCacheBlock)
	{
		PListHead plhMemoryBlock = plhBlockTemp;

		plhBlockTemp = plhBlockTemp->Next;

		PMemoryBlock pMemoryBlock = ListEntry(plhMemoryBlock, MemoryBlock, lhCacheBlock);

		if (pMemoryBlock->bReleased == false)
		{
			if (bForceRelease)
			{
				ErrorLog(L"异常：存在内存泄漏，内存分配源(%s:%d)", pMemoryBlock->sFileAlloc, pMemoryBlock->nLineAlloc);
			}
			else
			{
				if (u64TickCurr > (pMemoryBlock->u64TickAlloc + 60000))
				{
					ErrorLog(L"警告，某个内存使用时间[%lld]太长，内存分配源(%s:%d)", (u64TickCurr - pMemoryBlock->u64TickAlloc) / 1000, pMemoryBlock->sFileAlloc, pMemoryBlock->nLineAlloc);
				}

				return false;
			}
		}

		ListDel(plhMemoryBlock);
	}

	return true;
}

PMemoryCache MemoryPoolManager::Allocate(uint uSize)
{
	this->m_locker.Lock();

	PListHead plhTemp = this->m_lhMemoryCacheIdle.Next;

	if (plhTemp != &this->m_lhMemoryCacheIdle)
	{
		PMemoryCache pCache = ListEntry(plhTemp, MemoryCache, lhCache);

		if (pCache->uSizeIdle >= uSize)
		{
			ListDel(plhTemp);

			return pCache;
		}

		plhTemp = plhTemp->Next;
	}

	this->m_locker.UnLock();

	uint uSizeAlloc = ((uSize / MemoryCacheAllocSizeMin) + 1) * MemoryCacheAllocSizeMin;

	PMemoryCache pCache = (PMemoryCache)malloc(uSizeAlloc);

	if (pCache == NULL)
	{
		ErrorLog(L"异常：内存分配失败，内存不足、操作系统错误或者堆错误.");
		return NULL;
	}

	pCache->pAddressAlloc = pCache + 1;
	InitListHead(&pCache->lhCacheBlock);
	pCache->uSizeIdle = uSizeAlloc - sizeof(MemoryCache);
	pCache->uSizeTotal = uSizeAlloc;

	return pCache;
}

void MemoryPoolManager::Release(PMemoryCache pMemoryCache)
{
	this->m_locker.Lock();

	ListAddTail(&pMemoryCache->lhCache, &this->m_lhMemoryCacheRelease);

	this->m_locker.UnLock();
}

void MemoryPoolManager::ReleaseCache(bool bForceRelease /*= false*/)
{
	PListHead plhTemp = this->m_lhMemoryCacheRelease.Next;

	while (plhTemp != &this->m_lhMemoryCacheRelease)
	{
		PListHead plhCache = plhTemp;
		plhTemp = plhTemp->Next;

		PMemoryCache pCacheRelease = ListEntry(plhCache, MemoryCache, lhCache);

		if (this->ReleaseBlock(pCacheRelease, bForceRelease))
		{
			this->m_locker.Lock();
			ListDel(plhCache);
			ListAddTail(plhCache, &this->m_lhMemoryCacheIdle);
			this->m_locker.UnLock();
		}
	}

	if (bForceRelease)
	{
		//释放内存
		PListHead plhReleaseTemp = this->m_lhMemoryCacheIdle.Next;

		while (plhReleaseTemp != &this->m_lhMemoryCacheIdle)
		{
			PListHead plhRelease = plhReleaseTemp;
			plhReleaseTemp = plhReleaseTemp->Next;

			PMemoryCache pCacheRelease = ListEntry(plhRelease, MemoryCache, lhCache);

			ListDel(plhRelease);

			free(pCacheRelease);
		}
	}
}

void MemoryPoolManager::Thread()
{
	ThreadMemoryPoolInit();

	ModuleThreadBegin();

	this->ReleaseCache();

	Waiting(1000);
	
	ModuleThreadEnd();

	ThreadMemoryPoolUnInit();
}





ThreadMemoryPool::ThreadMemoryPool()
{
	InitListHead(&this->m_lhMemoryCache);
}

ThreadMemoryPool::~ThreadMemoryPool()
{
	PListHead plhTemp = this->m_lhMemoryCache.Next;

	while (plhTemp != &this->m_lhMemoryCache)
	{
		PMemoryCache pCache = ListEntry(plhTemp, MemoryCache, lhCache);

		plhTemp = plhTemp->Next;

		ListDel(&pCache->lhCache);

		g_pMemoryPoolManager->Release(pCache);
	}
}

PMemoryCache ThreadMemoryPool::FindMemoryCache(uint uSize)
{
	PListHead plhTemp = this->m_lhMemoryCache.Next;

	while (plhTemp != &this->m_lhMemoryCache)
	{
		PMemoryCache pCache = ListEntry(plhTemp, MemoryCache, lhCache);

		if (pCache->uSizeIdle >= uSize)
		{
			return pCache;
		}

		plhTemp = plhTemp->Next;
	}

	PMemoryCache pCache = g_pMemoryPoolManager->Allocate(uSize);

	if (pCache == NULL)
	{
		return NULL;
	}

	ListAddTail(&pCache->lhCache, &this->m_lhMemoryCache);

	return pCache;
}

void ThreadMemoryPool::CheckMemoryCache(PMemoryCache pCache)
{
	if (pCache->uSizeIdle < MemoryCacheIdleSizeMin)
	{
		ListDel(&pCache->lhCache);
		g_pMemoryPoolManager->Release(pCache);
	}
}

pvoid ThreadMemoryPool::Allocate(uint uSize, const wchar * sFile, int nLine)
{
	uint uTotalSize = sizeof(MemoryBlock) + uSize;

	PMemoryCache pCache = this->FindMemoryCache(uTotalSize);

	if (pCache == NULL)
	{
		return NULL;
	}

	PMemoryBlock pBlock = (PMemoryBlock)pCache->pAddressAlloc;
	
	pCache->pAddressAlloc = (pvoid)((pbyte)(pCache->pAddressAlloc) + uTotalSize);

	pCache->uSizeIdle -= uTotalSize;

	pBlock->bReleased = false;

	pBlock->sFileAlloc = sFile;
	pBlock->nLineAlloc = nLine;

	pBlock->pBlockAddress = pBlock;
	pBlock->u64TickAlloc = GetTickCount64R();

	pCache->InsertBlock(pBlock);

	this->CheckMemoryCache(pCache);

	return (pBlock + 1);
}


void ThreadMemoryPool::Release(pvoid pvData, const wchar * sFile, int nLine)
{
	if ((uint64)pvData <= sizeof(MemoryBlock))
	{
		ErrorLog(L"异常：内存释放异常, 无效内存地址. 释放源：(%s:%d)", sFile, nLine);
		return;
	}

	PMemoryBlock pBlock = (PMemoryBlock)((uint64)pvData - sizeof(MemoryBlock));

	if (pBlock->pBlockAddress != pBlock)
	{
		ErrorLog(L"异常：内存释放异常, 内存地址校验异常. 释放源：(%s:%d)", sFile, nLine);
		return;
	}

	pBlock->bReleased = true;
}

bool MemoryPoolInit(PFNWriteLog pfWriteLog)
{
	g_pfLog = pfWriteLog;

	if (g_pMemoryPoolManager == NULL)
	{
		g_pMemoryPoolManager = GNew MemoryPoolManager();

		if (g_pMemoryPoolManager == NULL)
		{
			return false;
		}
	}

	return g_pMemoryPoolManager->Start();
}

void MemoryPoolUnInit()
{
	if (g_pMemoryPoolManager != NULL)
	{
		g_pMemoryPoolManager->Stop();

		SafeDelete(g_pMemoryPoolManager);
	}
}

bool ThreadMemoryPoolRun()
{
	if (g_pMemoryThreadPool == NULL)
	{
		g_pMemoryThreadPool = GNew ThreadMemoryPool();

		if (g_pMemoryThreadPool == NULL)
		{
			ErrorLog(TEXT("线程初始化失败，内存池分配失败！"));
			return false;
		}
	}

	return true;
}

void ThreadMemoryPoolStop()
{
	if (g_pMemoryThreadPool != NULL)
	{
		SafeDelete(g_pMemoryThreadPool);
	}
}

void * operator new(size_t size, const wchar * sFile, int nLine)
{
	pvoid pvMemory = g_pMemoryThreadPool->Allocate((uint)size, sFile, nLine);

	return pvMemory;
}

void * operator new[](size_t size, const wchar * sFile, int nLine)
{
	pvoid pvMemory = g_pMemoryThreadPool->Allocate((uint)size, sFile, nLine);

	return pvMemory;
}

void operator delete(void * ptr, const wchar * sFile, int nLine)
{
	g_pMemoryThreadPool->Release(ptr, sFile, nLine);
}

void operator delete[](void * ptr, const wchar * sFile, int nLine)
{
	g_pMemoryThreadPool->Release(ptr, sFile, nLine);
}
