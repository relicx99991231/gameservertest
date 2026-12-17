/*****************************************************************
* File Name		: GameSceneManager.h
* Description	: 
* Author		: 
* Date			: 2021-09-18 16:51:11
*****************************************************************/
#ifndef GameSceneManager_H_2021_09_18_16_51_11
#define GameSceneManager_H_2021_09_18_16_51_11




typedef struct SceneProcessInfo
{
	ListHead							lhScenes;
	PListHead							pIter;
	uint								uCount;
}*PSceneProcessInfo;


class GameSceneManager
{
private:
	Locker								m_locker;

	Thread *							m_pThreadsNormal[GameSceneThreadCountMax];
	Thread *							m_pThreadsGroup[GameSceneGroupCountMax];

	SceneMap							m_mapScenes[GameSceneIdMax];					//场景表
	SceneProcessInfo					m_ProcessInfo;									//场景处理队列
	SceneProcessInfo					m_ProcessInfoGroup[GameSceneGroupCountMax];		//场景分组处理队列
	

public:
	GameSceneManager();

	~GameSceneManager();

	static GameSceneManager* GetInstance();

public:
	bool InitHashTables();
	bool Initialize();


public:
	void PushProcessScene(PSceneProcessInfo pInfo, GameScene* pScene);
	void PushProcessScene(GameScene* pScene);
	GameScene* PopProcessScene(PSceneProcessInfo pInfo);

	GameScene* GetActiveScene(uint uSceneId, uint64 u64RepId);

	void SceneDealerThread(PSceneProcessInfo pInfo, bool bGroupScene);
};





#endif
