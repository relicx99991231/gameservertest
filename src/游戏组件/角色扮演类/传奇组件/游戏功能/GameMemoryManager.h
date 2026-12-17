/*****************************************************************
* File Name		: GameMemoryManager.h
* Description	: 
* Author		: 
* Date			: 2022-11-24 10:46:32
*****************************************************************/
#ifndef GameMemoryManager_H_2022_11_24_10_46_32
#define GameMemoryManager_H_2022_11_24_10_46_32

typedef struct SceneObjectList
{
	ListHead								listunits;
	ListHead								listgoods;
}*PSceneObjectList;

typedef HashTable<uint64, PListHead>		SceneObjectListMap;

class GameMemoryManager
{
	/*
	 * 单位相关
	 */
private:
	Locker									m_lockerIdleRole;								//空闲角色数据锁
	ListHead								m_lhIdleRole;									//空闲角色数据链表
	
	Locker									m_lockerIdleMonster;							//空闲怪物数据锁
	ListHead								m_lhIdleMonster;								//空闲怪物数据链表

	/*
	 * 物品相关
	 */
private:
	Locker									m_lockerIdleGoods;
	ListHead								m_lhIdleGoods;

	/*
	 * 场景相关
	 */
private:
	Locker									m_lockerScene;									//场景内存锁

	uint									m_uBatchIdIndex;								//场景批次ID

	ListHead								m_lhSceneIdle;									//场景空闲列表
	SceneObjectListMap						m_mapSceneObjectList;							//场景坐标单位数据



public:
	GameMemoryManager();
	~GameMemoryManager();

	static GameMemoryManager* GetInstance();

	//初始化
public:
	bool Initialize();


	 
	//单位内存
public:
	GameRole* NewRole();
	GameRole* AllocIdleRole();
	void ReleaseIdleRole(GameRole* pRole);

	GameMonster* AllocIdleMonster();
	void ReleaseIdleMonster(GameMonster* pMonster);


	//物品内存
public:
	GoodsItemInfo * NewGoods();
	GoodsItemInfo * AllocIdleGoods()
	{
		GoodsItemInfo* pGds = NULL;

		this->m_lockerIdleGoods.Lock();

		PListHead plhTemp = this->m_lhIdleGoods.Next;

		if (plhTemp != &this->m_lhIdleGoods)
		{
			pGds = ListEntry(plhTemp, GoodsItemInfo, list);

			ListDel(plhTemp);
		}

		this->m_lockerIdleGoods.UnLock();

		if (pGds == NULL)
		{
			pGds = this->NewGoods();
		}

		return pGds;
	}

	void ReleaseIdleGoods(GoodsItemInfo* pGoods)
	{
		this->m_lockerIdleGoods.Lock();

		ListAddTail(&pGoods->list, &this->m_lhIdleGoods);

		this->m_lockerIdleGoods.UnLock();
	}


	//场景内存
public:
	GameScene* NewScene(uint uSceneId, uint64 u64RepId);
	GameScene* AllocScene(uint uSceneId, uint64 u64RepId);
	void ReleaseScene(GameScene* pScene);

	PListHead GetSceneObjectList(uint uWidth, uint uHeight);
	PSceneObjectList AllocSceneObjectList(int nWidth, int nHeight);
	void ReleaseSceneObjectList(int nWidth, int nHeight, PSceneObjectList pInfo);

	PSceneEvent AllocSceneEvent();
	void ReleaseSceneEvent(PSceneEvent pEvent);

};













#endif
