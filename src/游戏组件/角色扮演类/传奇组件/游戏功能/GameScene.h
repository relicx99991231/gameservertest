/*****************************************************************
* File Name		: GameScene.h
* Description	: 
* Author		: 
* Date			: 2021-09-15 17:18:34
*****************************************************************/
#ifndef GameScene_H_2021_09_15_17_18_34
#define GameScene_H_2021_09_15_17_18_34




class GameScene
{
public:
	ListHead									list;

	//核心数据
private:
	SceneContextInfo							m_ctxInfo;

	uint										m_uBatchId;

	//场景数据
private:
	uint										m_uSceneId;
	uint64										m_u64RepId;

	uint64										m_u64ActiveTick;

	PSceneConfig								m_pSceneConfig;
	PSceneBlockInfo								m_pSceneBlockInfo;

public:
	ListHead									m_lhUnitList;
	ListHead									m_lhGoodsList;
	PSceneObjectList							m_pObjectList;

	uint64										m_u64TimerTick;
	int											m_nOnlineRoleCount;

public:
	GameScene(uint uBatchId);

	~GameScene();

public:
	inline uint GetSceneId() { return this->m_uSceneId; }
	inline uint64 GetRepId() { return this->m_u64RepId; }
	inline int GetSceneWidth() { return this->m_pSceneBlockInfo->nWidth; }
	inline int GetSceneHeight() { return this->m_pSceneBlockInfo->nHeight; }
	inline PSceneConfig GetSceneConfig() { return this->m_pSceneConfig; }
	inline uint GetSceneGroup() { return this->m_pSceneConfig->uSceneGroup; }

	void OnActive() { this->m_u64ActiveTick = GetTickCount64R(); }

	bool Active(uint uSceneId, uint64 u64RepId);
	void Release();

	bool HasOnlineRole()
	{
		if (this->m_nOnlineRoleCount > 0) return true;

		return false;
	}

	bool IsNeedRelease()
	{
		if (this->m_lhUnitList.Next == &this->m_lhUnitList)
		{
			if ((this->m_u64ActiveTick + 300000) < GetTickCount64R())
			{
				return true;
			}
		}

		return false;
	}

	/*坐标接口*/
private:
	//基础坐标接口
	__forceinline bool PointToPos(int x, int y, int& pos);
	__forceinline int PointToPosForce(int x, int y);
	__forceinline bool IsPosHasAliveUnit(int pos);
	__forceinline bool IsPosCanPlaceUnit(int nPos, bool bCrossAble);
	__forceinline GameVec2 GetRandPos();
	__forceinline GameVec2 GetRangePos(int x, int y, int r);
	__forceinline void DirectionInc(int& x, int& y, uint uDir, uint uStep);
	__forceinline uint PosDistance(PGameVec2 pA, PGameVec2 pB);
	__forceinline uint GetTargetDirection(PGameVec2 pFrom, PGameVec2 pTo);

	//单位物品坐标接口
	__forceinline void PosAddGoods(GoodsItemInfo* pGds, int nPosX, int nPosY);
	__forceinline void PosDelGoods(GoodsItemInfo* pGds, int nPosX, int nPosY);
	__forceinline void PosAddUnit(GameUnit* pUnit, int nPosX, int nPosY);
	__forceinline void PosDelUnit(GameUnit* pUnit, int nPosX, int nPosY);
	__forceinline void UpdateUnitPos(GameUnit* pUnit, PGameVec2 pOldPos, PGameVec2 pNewPos);

	//单位移动接口
	bool UnitTryStepMove(PGameVec2 pOldPos, PGameVec2 pNewPos, int nStep, Directions eDir, bool bNeedMoveAll);



	/*刷怪逻辑*/
private:
	void LogicMonGen();



	/*AI逻辑*/
private:
	GameUnit* GetNearestCanAttackUnitAllMap(GameUnit* pSkipUnit, uint uKind, uint uForceRange);
	GameUnit* GetNearestCanAttackUnit(int x, int y, int r, uint uKind);

	void OnSceneUnitAILogic();

	void OnMonsterAI(GameMonster* pMon);

	void RefreshMonster(GameMonster* pMon);
	bool GenerateMonster(uint uMonDBId, wchar* sName, int nX, int nY, int nR, std::function<void(GameMonster*)> pfOnGen);

private:
	/*
	 * 
	 */
	bool InsertUnit(GameUnit * pUnit, int nX, int nY, int nR)
	{

	}

	bool InsertMonster(uint uMonId, int nX, int nY, int nR)
	{
		/*
		 * 刷怪：
		 *		1.创建地图，刷新怪物
		 *		2.怪物死亡，刷新怪物
		 *		3.脚本命令，刷新怪物
		 * 
		 *		创建地图，刷新一个已经死亡的怪物
		 *		脚本命令，刷新一个已经死亡的怪物
		 * 
		 * 
		 *		整个逻辑为：
		 *			首先将怪物加入场景（已死亡），如果怪物存在，那么跳过该步骤
		 *			然后更新怪物刷新参数，设置为多久刷新，剩余多少次，坐标，范围等
		 *			最后等待刷新模块进行怪物刷新。
		 * 
		 *		怪物刷新模块：
		 *			如果怪物死亡，那么判断是否还有剩余刷新次数，如果没有，那么将怪物回收。
		 * 
		 */




		GameVec2 vecPos;

		if (this->GetRandPos(&vecPos, false) == false)
		{
			ErrorLog(TEXT("添加怪物异常，获取随机坐标失败，随机生成一个坐标."));
		}

		GameMemoryManager* pGMM = GameMemoryManager::GetInstance();

		//使用内存管理模块分配怪物
		GameMonster* pMonster = pGMM->AllocIdleMonster();

		if (pMonster == NULL)
		{
			return false;
		}
		
		PMonDBInfo pMonDB = NULL;// GameGlobalData::GetInstance()->GetMonsterGroupDBInfo(uGroupId);

		if (pMonster->ReBuildMonster(pMonDB->uId) == false)
		{
			ErrorLog(TEXT("添加怪物失败，构建怪物数据失败."));
			return false;
		}
		
		SceneEventUnitEnter enter;
		enter.uUnitId = pMonster->GetUnitId();
		enter.uUnitKind = pMonster->GetUnitKind();
		enter.vecEnterPos.x = nX;
		enter.vecEnterPos.y = nY;
		enter.vecEnterPos.z = nR;

		if (this->OnUnitEnterEvent(&enter) == false)
		{
			ErrorLog(TEXT("添加怪物失败，进入场景失败."));
			return false;
		}

		return true;
	}

	void RemoveMonster(GameUnit * pUnit)
	{
		UnitMapInfo mapOld = pUnit->GetMapInfo();

		this->UpdateUnitPos(pUnit, &mapOld.pos, NULL);

		this->BroadcastUnitLeave(pUnit);

		GameUnitManager::GetInstance()->ReleaseIdleMonster((GameMonster*)pUnit);
	}


public:
	uint64 OnSceneEvent();

	/*场景定时器*/
public:
	void OnSceneTimer();

	

	/*场景事件*/
private:
	__forceinline void PushSceneEvent(PSceneEvent pEvent);
	void BuildEventUnitEnter(uint uUnitId, uint uUnitKind, PGameVec3 vecPos);
	void BuildEventUnitLeave(uint uUnitId, uint uUnitKind, uint uNewSceneId, uint64 u64NewSceneRepId, PGameVec3 vecNewPos);
	void BuildEventUnitOnline(uint uUnitId, uint uUnitKind, byte cbHasOnline);
	void BuildEventUnitOffline(uint uUnitId, uint uUnitKind);
	void BuildEventUnitMove(uint uUnitId, uint uUnitKind, Directions eMoveDirection, MoveTypes eMoveType);

	void OnEventUnitEnter(PSceneEventUnitEnter pEvent);
	void OnEventUnitLeave(PSceneEventUnitLeave pEvent);
	void OnEventUnitOnline(PSceneEventUnitOnline pEvent);
	void OnEventUnitOffline(PSceneEventUnitOffline pEvent);
	void OnEventUnitMove(PSceneEventUnitMove pEvent);
	void OnEventUnitSkill(PSceneEventUnitSkill pEvent);
	void OnEventUnitCommand(PSceneEventUnitCommand pEvent);

	

	/*基础逻辑*/
private:
	__forceinline uint64 SpeedToActionTime(uint64 u64Speed);

	void OnUnitMove(GameUnit* pUnit, uint uMoveType, uint uDirection, PGameVec2 pOldPos, PGameVec2 pNewPos);
	void OnUnitAttack(GameUnit* pAttacker, GameUnit* pTarget);
	void OnUnitAlive(GameUnit* pUnit);
	void OnUnitDeath(GameUnit* pDieUnit, GameUnit* pAttackerUnit);
	void OnUnitHPChange(GameUnit* pUnit, int64 n64Change);
	void OnUnitRefresh(GameUnit* pUnit);






	void OnDropGoods(GameRole* pRole, int64 n64ExDropRateRatio, uint uDropTableId, PDropTable pDropTableBase = NULL, bool bUseChilds = true);

	

	void BroadcastUnitEnter(GameUnit* pEnterUnit, bool bBroadcastEnterUnit, bool bBroadcastOtherUnitToEnterUnit)
	{
		if (bBroadcastEnterUnit)
		{
			SubGSGameUnitNotice_UnitEnter notice;
			ZeroMemory(&notice, sizeof(notice));

			pEnterUnit->FillNoticeUnitEnter(&notice);

			this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_UnitEnter, &notice, sizeof(notice));
		}
		
		if (bBroadcastOtherUnitToEnterUnit)
		{
			if (pEnterUnit->GetUnitKind() == UnitKind_Role)
			{
				SubGSGameUnitNotice_UnitEnter notice;

				PListHead plhTemp = this->m_lhUnitList.Next;

				while (plhTemp != &this->m_lhUnitList)
				{
					ZeroMemory(&notice, sizeof(notice));

					GameUnit* pUnit = ListEntry(plhTemp, GameUnit, list);

					pUnit->FillNoticeUnitEnter(&notice);

					((GameRole*)pEnterUnit)->SceneSendMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_UnitEnter, &notice, sizeof(notice));

					plhTemp = plhTemp->Next;
				}
			}
		}
	}

	void BroadcastUnitLeave(GameUnit* pLeaveUnit)
	{
		SubGSGameUnitNotice_UnitLeave notice;
		ZeroMemory(&notice, sizeof(notice));

		pLeaveUnit->FillNoticeUnitBase(&notice);

		this->BroadcastMessage(MainId_GS_GameUnit, SubId_GS_GameUnit_Notice_UnitLeave, &notice, sizeof(notice));
	}


private:
	bool SendRoleMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, GameRole * pRole)
	{
		PConnInfo pConnInfo = pRole->GetConnInfoScene();

		return PFrameService->SendRoleMessage(usMainId, usSubId, pvData, usDataSize, pConnInfo);
	}

	bool BroadcastMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
	{
		if (this->HasOnlineRole() == false) return true;

		return PFrameService->BroadcastGateServerMessage(usMainId, usSubId, pvData, usDataSize, this->m_uBatchId);
	}
};











#endif
