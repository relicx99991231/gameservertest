/*****************************************************************
* File Name		: BasesMemoryPool.h
* Description	: Memory pool.
* Author		: 
* Date			: 2016-04-28 23:51:19
*****************************************************************/



#ifndef BasesMemoryPool_H_2016_04_28_23_51_19
#define BasesMemoryPool_H_2016_04_28_23_51_19

#define MemoryCacheAllocSizeMin	(0x2000)					// 缓存最小分配大小
#define MemoryCacheIdleSizeMin	(0x0400)					// 缓存最小空闲大小




//分配内存块信息
typedef struct tagMemoryBlock
{
	ListHead					lhCacheBlock;				//用于缓存未释放块链表

	bool						bReleased;					//是否已经释放
	pvoid						pBlockAddress;				//内存地址
	const wchar *				sFileAlloc;					//内存分配代码名
	int							nLineAlloc;					//内存分配代码行
	uint64						u64TickAlloc;				//内存分配时间
}MemoryBlock, *PMemoryBlock;

//内存缓存
typedef struct tagMemoryCache
{
	ListHead					lhCache;					//链表索引
	ListHead					lhCacheBlock;				//指向所有未释放的缓存块
	pvoid						pAddressAlloc;				//可分配内存地址
	uint						uSizeTotal;					//总大小(总内存大小,用于监测)
	uint						uSizeIdle;					//空闲大小(剩余内存大小)

	void InsertBlock(PMemoryBlock pBlock)
	{
		ListAddTail(&pBlock->lhCacheBlock, &this->lhCacheBlock);
	}
}MemoryCache, *PMemoryCache;




class ThreadMemoryPool
{
public:
	ThreadMemoryPool();

	~ThreadMemoryPool();

	//分配内存
	pvoid Allocate(uint uSize, const wchar* sFile, int nLine);

	//释放内存
	void Release(pvoid pvData, const wchar* sFile, int nLine);

	PMemoryCache FindMemoryCache(uint uSize);
	void CheckMemoryCache(PMemoryCache pCache);

private:
	ListHead					m_lhMemoryCache;			//内存缓存链表
	//PMemoryCache				m_pMemoryCache;				//当前内存缓存
};



class MemoryPoolManager : public Module
{
public:
	MemoryPoolManager();

	~MemoryPoolManager();

	static MemoryPoolManager * GetInstance();

	bool OnStart();

	bool OnStop();

	bool ReleaseBlock(PMemoryCache pCache, bool bForceRelease = false);

	PMemoryCache Allocate(uint uSize);

	void Release(PMemoryCache pMemoryCache);

	void ReleaseCache(bool bForceRelease = false);

private:
	void Thread();


private:
	Locker						m_locker;					//锁
	ListHead					m_lhMemoryCacheIdle;		//内存缓存-空闲
	ListHead					m_lhMemoryCacheRelease;		//内存缓存-正在释放

	std::thread *				m_pMemoryPoolThread;		//内存池处理线程
};





















#endif