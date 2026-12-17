/*****************************************************************
* File Name		: GameMemoryManager.h
* Description	: 
* Author		: 
* Date			: 2022-11-24 10:46:32
*****************************************************************/
#ifndef GameMemoryManager_H_2022_11_24_10_46_32
#define GameMemoryManager_H_2022_11_24_10_46_32



class GameMemoryManager
{
	/*
	 * 单位相关
	 */
private:
	Locker									m_lockerIdleUnit;								//空闲单位数据锁
	ListHead								m_lhIdleUnit;									//空闲单位数据链表
	uint									m_uIdleUnitCount;

	uint									m_uUnitIdIndex;									//单位Id索引

	/*
	 * 物品相关
	 */
private:
	Locker									m_lockerIdleGoods;
	ListHead								m_lhIdleGoods;
	uint									m_uIdleGoodsCount;

	/*
	 * 场景相关
	 */
private:
	Locker									m_lockerScene;									//场景内存锁

	uint									m_uBatchIdIndex;								//场景批次ID

	ListHead								m_lhSceneIdle;									//场景空闲列表
	SceneObjectListMap						m_mapSceneObjectList;							//场景坐标单位数据

	uint									m_uIdleSceneCount;

	Locker									m_lockerSceneEvent;								//空闲事件
	ListHead								m_lhSceneEventIdle[Event_Max];					//场景事件空闲列表

public:
	GameMemoryManager();
	~GameMemoryManager();

	static GameMemoryManager* GetInstance();

	//初始化
public:
	bool Initialize();

	void CheckIdleCount();
	 
	//单位内存
public:
	GameUnit* NewUnit();
	GameUnit* AllocIdleUnit();
	void ReleaseIdleUnit(GameUnit* pUnit);

	uint AllocUnitId(uint uKind);

	//物品内存
public:
	GoodsItem * NewGoods();
	GoodsItem * AllocIdleGoods();
	void ReleaseIdleGoods(GoodsItem* pGoods);

	//变量内存
public:

	//场景内存
public:
	GameScene* NewScene(uint uSceneId, uint64 u64RepId);
	GameScene* AllocScene(uint uSceneId, uint64 u64RepId);
	void ReleaseScene(GameScene* pScene);

	PListHead GetSceneObjectList(uint uWidth, uint uHeight);
	PSceneObjectList AllocSceneObjectList(int nWidth, int nHeight);
	void ReleaseSceneObjectList(int nWidth, int nHeight, PSceneObjectList pInfo);

	
};













#endif
