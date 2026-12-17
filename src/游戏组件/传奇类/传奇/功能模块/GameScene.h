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
	Locker										m_locker;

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

	void Lock() {
		this->m_locker.Lock();
	}

	void UnLock() {
		this->m_locker.UnLock();
	}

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
	bool PointToPos(int x, int y, int& pos);
	int PointToPosForce(int x, int y);
	bool IsPosHasAliveUnit(int pos);
	bool IsPosCanPlaceUnit(int nPos, bool bCrossAble);
	GameVec2 GetRandPos();
	GameVec2 GetRangePos(int x, int y, int r);
	void DirectionInc(int& x, int& y, uint uDir, uint uStep);
	uint PosDistance(PGameVec2 pA, PGameVec2 pB);
	uint GetTargetDirection(PGameVec2 pFrom, PGameVec2 pTo);

	//单位物品坐标接口
	void PosAddGoods(GoodsItem* pGds, int nPosX, int nPosY);
	void PosDelGoods(GoodsItem* pGds, int nPosX, int nPosY);
	void PosAddUnit(GameUnit* pUnit, int nPosX, int nPosY);
	void PosDelUnit(GameUnit* pUnit, int nPosX, int nPosY);
	void UpdateUnitPos(GameUnit* pUnit, PGameVec2 pOldPos, PGameVec2 pNewPos);

	//单位移动接口
	bool UnitTryStepMove(PGameVec2 pOldPos, PGameVec2 pNewPos, int nStep, Directions eDir, bool bNeedMoveAll);





	/*逻辑接口*/
public:
	void OnSceneLogic()
	{
		this->Lock();
		this->LogicMonGen();
		this->Lock();
	}

	/*刷怪逻辑*/
private:
	void LogicMonGen();



	/*AI逻辑*/
private:
	GameUnit* GetNearestCanAttackUnitAllMap(GameUnit* pSkipUnit, uint uKind, uint uForceRange);
	GameUnit* GetNearestCanAttackUnit(int x, int y, int r, uint uKind);

	void OnSceneUnitAILogic();

	void OnMonsterAI(GameUnit* pUnit);

	void RefreshMonster(GameUnit* pUnit);
	bool GenerateMonster(uint uMonDBId, wchar* sName, GameVec3 vecPos, std::function<void(GameUnit*)> pfOnGen);

public:
	uint64 OnSceneEvent();

	/*场景定时器*/
public:
	void OnSceneTimer();


	/*场景单位接口*/
public:
	
	

	/*场景事件*/
private:
	void PushSceneEvent(PSceneEvent pEvent);
	void BuildEventUnitEnter(uint uUnitId, uint uUnitKind, PGameVec3 vecPos);
	void BuildEventUnitLeave(uint uUnitId, uint uUnitKind, uint uNewSceneId, uint64 u64NewSceneRepId, PGameVec3 vecNewPos);
	void BuildEventUnitOnline(uint uUnitId, uint uUnitKind, byte cbHasOnline, PGameController pController);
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
	uint64 SpeedToActionTime(uint64 u64Speed);


public:
	void OnUnitEnter(GameUnit* pUnit, GameVec3 vecPos);
	void OnUnitLeave(GameUnit* pUnit, uint uNewSceneId, uint64 u64NewRepId, GameVec3 vecNewPos);
	void OnUnitOnline(GameUnit* pUnit, PGameController pController, bool bHasOnline);
	void OnUnitOffline(GameUnit* pUnit);


private:
	void OnUnitMove(GameUnit* pUnit, uint uMoveType, uint uDirection, PGameVec2 pOldPos, PGameVec2 pNewPos);
	void OnUnitAttack(GameUnit* pAttacker, GameUnit* pTarget);
	void OnUnitAlive(GameUnit* pUnit);
	void OnUnitDeath(GameUnit* pDieUnit, GameUnit* pAttackerUnit);
	void OnUnitHPChange(GameUnit* pUnit, int64 n64Change);
	void OnUnitRefresh(GameUnit* pUnit);


#if 0
	void OnDropGoods(GameRole* pRole, int64 n64ExDropRateRatio, uint uDropTableId, PDropTable pDropTableBase = NULL, bool bUseChilds = true);
#endif
	






	/*消息广播*/
private:
	void BroadcastUnitEnter(GameUnit* pEnterUnit, bool bBroadcastEnterUnit, bool bBroadcastOtherUnitToEnterUnit)
	{
		if (bBroadcastEnterUnit)
		{
			CMDRepGameUnitEnter rep;
			ZeroMemory(&rep, sizeof(rep));

			pEnterUnit->MakeMsgUnitEnter(&rep);

			this->BroadcastMessage(CMD_S_GameUnitEnter, &rep, sizeof(rep));
		}

		if (bBroadcastOtherUnitToEnterUnit)
		{
			if (pEnterUnit->GetController()->IsOnline() == false) return;

			PConnInfo pConnInfo = &pEnterUnit->GetController()->conn;

			CMDRepGameUnitEnter rep;

			PListHead plhTemp = this->m_lhUnitList.Next;

			while (plhTemp != &this->m_lhUnitList)
			{
				ZeroMemory(&rep, sizeof(rep));

				GameUnit* pUnit = ListEntry(plhTemp, GameUnit, list);

				pUnit->MakeMsgUnitEnter(&rep);

				this->SendConnMessage(CMD_S_GameUnitEnter, &rep, sizeof(rep), pConnInfo);

				plhTemp = plhTemp->Next;
			}
		}
	}

	void BroadcastUnitLeave(GameUnit* pLeaveUnit)
	{
		CMDRepGameUnitLeave rep;
		ZeroMemory(&rep, sizeof(rep));

		pLeaveUnit->MakeMsgUnitLeave(&rep);

		this->BroadcastMessage(CMD_S_GameUnitLeave, &rep, sizeof(rep));
	}


private:
	void SendConnMessage(ushort usCmdId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);

	void BroadcastMessage(ushort usCmdId, pvoid pvData, ushort usDataSize);
};











#endif
