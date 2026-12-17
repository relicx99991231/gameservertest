/*****************************************************************
* File Name		: GameRole.h
* Description	: 
* Author		: 
* Date			: 2021-09-09 11:05:18
*****************************************************************/
#ifndef GameRole_H_2021_09_09_11_05_18
#define GameRole_H_2021_09_09_11_05_18

enum DataLoadStatus
{
	DLS_None,
	DLS_Loading,
	DLS_LoadFailure,
	DLS_LoadSuccess
};

enum DataSaveStatus
{
	DSS_None,
	DSS_Saving,
	DSS_SaveFailure,
	DSS_SaveSuccess
};


/*
 * 角色创建时，状态为None.
 * 
 */
enum RoleSceneStatus
{
	RSS_None,
	RSS_WaitingEnter,
	RSS_Entering,
	RSS_EnterFailure,
	RSS_EnterSuccess
};

typedef struct RoleDataStatus
{
	byte								cbHasRoleData;

	byte								cbLoadStatus;
	uint64								u64LoadTick;

	byte								cbSaveStatus;
	uint64								u64SaveTick;
}*PRoleDataStatus;



class GameRole : public GameUnit
{
private:
	RoleDataStatus						m_RoleDataStatus;
	
	//玩家连接信息
	ConnInfo							m_ConnInfo;
	ConnInfo							m_ConnInfoScene;

private:
	uint								m_uRoleId;
	RoleGameDataInfo					m_RoleGameData;

public:
	GameRole();
	~GameRole();

public:
	virtual void Release();
	virtual uint GetUnitKind() { return UnitKind_Role; }

//初始化
public:
	bool InitFromCreate(wchar* sRoleName);
	bool InitFromSaveData(byte* cbRoleData);
	void MakeRoleSaveData(byte* cbRoleData);

	byte HasRoleData() { return this->m_cbHasRoleData; }

	//数据相关接口
public:
	void SetDataLoadStatus(DataLoadStatus eStatus) {
		this->m_cbDataLoadStatus = eStatus;
		this->m_u64DataLoadTick = GetTickCount64R();
	}
	bool IsDataReady() { return (this->m_cbDataLoadStatus == DLS_LoadSuccess); }
	bool IsDataLoading() { return this->m_cbDataLoadStatus == DLS_Loading; }
	uint64 GetDataLoadTick() { return this->m_u64DataLoadTick; }

	//连接相关接口
public:
	inline bool IsOnline() { return this->m_ConnInfo.uGateSocket != 0; }
	inline bool IsSceneOnline() { return this->m_ConnInfoScene.uGateSocket != 0; }

	inline PConnInfo GetConnInfo() { return &this->m_ConnInfo; }
	inline PConnInfo GetConnInfoScene() { return &this->m_ConnInfoScene; }

	void UpdateConnInfo(PConnInfo pConnInfo);
	void UpdateConnInfoScene(PConnInfo pConnInfo);

	inline bool CheckConnInfo(PConnInfo pConnInfo)
	{
		if (this->m_ConnInfo.uUserId != 0 &&
			this->m_ConnInfo.uUserId == pConnInfo->uUserId &&
			this->m_ConnInfo.uGateSocket == pConnInfo->uGateSocket &&
			this->m_ConnInfo.uUserSocket == pConnInfo->uUserSocket)
		{
			return true;
		}

		return false;
	}

	bool OnOnline(PConnInfo pConnInfo);
	void OnOffline();


	//场景消息通知
public:
	void NoticeSceneOnline();
	void NoticeSceneOffline();




	//场景
public:
	bool JoinScene();

	//背包
public:
	uint GetPackageIdleSpace()
	{
		uint uIdleSpace = 0;

		for (uint i = 0; i < this->m_RoleGameData.uBagUnlockSize; i++)
		{
			if (this->m_pBag[i] != NULL) continue;

			uIdleSpace++;
		}

		return uIdleSpace;
	}

	bool SceneAddGoodsToPackage(PGoodsItemInfo pGdsInfo)
	{
		bool bAdd = false;

		PGoodsDBInfo pGdsDB = GameGlobalData::GetInstance()->GetGoodsDBInfo(pGdsInfo->uId);

		if (pGdsDB != NULL)
		{
			if (pGdsDB->u64CountMax > 1)
			{
				for (uint i = 0; i < this->m_RoleGameData.uBagUnlockSize; i++)
				{
					PGoodsItemInfo pGdsInfoTemp = &(this->m_pBag[i]);

					if (pGdsInfoTemp->uId != pGdsInfo->uId) continue;

					if (pGdsInfoTemp->uLevel != pGdsInfo->uLevel) continue;

					if ((pGdsInfoTemp->u64Count + pGdsInfo->u64Count) > pGdsDB->u64CountMax) continue;

					pGdsInfoTemp->u64Count += pGdsInfo->u64Count;

					this->SceneNoticeRoleUpdateGoods(GoodsPosBagRangeMin + i, pGdsInfoTemp);

					bAdd = true;

					break;
				}
			}

			if (bAdd == false)
			{
				for (uint i = 0; i < this->m_RoleGameData.uBagUnlockSize; i++)
				{
					if (this->m_pBag[i].uId != 0) continue;

					this->m_pBag[i] = *pGdsInfo;

					this->SceneNoticeRoleUpdateGoods(GoodsPosBagRangeMin + i, pGdsInfo);

					bAdd = true;

					break;
				}
			}
		}

		return bAdd;
	}

	bool SceneDecGoodsFromPackage(uint uGdsId, uint64 u64Count, bool bTry = false)
	{
		uint64 u64LeftCount = u64Count;

		for (uint i = 0; i < this->m_RoleGameData.uBagUnlockSize; i++)
		{
			PGoodsItemInfo pGdsInfoTemp = &(this->m_pBag[i]);

			if (pGdsInfoTemp->uId == 0 || pGdsInfoTemp->uId != uGdsId) continue;

			if (pGdsInfoTemp->u64Count <= u64LeftCount)
			{
				u64LeftCount -= pGdsInfoTemp->u64Count;

				if (bTry == false)
				{
					ZeroMemory(pGdsInfoTemp, sizeof(GoodsItemInfo));

					this->SceneNoticeRoleUpdateGoods(GoodsPosBagRangeMin + i, pGdsInfoTemp);
				}
			}
			else
			{
				if (bTry == false)
				{
					pGdsInfoTemp->u64Count -= u64LeftCount;

					this->SceneNoticeRoleUpdateGoods(GoodsPosBagRangeMin + i, pGdsInfoTemp);
				}
				
				u64LeftCount = 0;
			}

			if (u64LeftCount == 0) break;
		}

		if (u64LeftCount == 0) return true;

		return false;
	}

	//变量
public:
// 	bool SceneChangeRoleVariable(uint uIndex, int64 n64Change)
// 	{
// 		if ((this->m_RoleGameData.n64RoleVar[uIndex - 1] + n64Change) < 0) return false;
// 
// 		this->m_RoleGameData.n64RoleVar[uIndex - 1] += n64Change;
// 
// 		this->SceneNoticeRoleVariables();
// 
// 		return true;
// 	}

	//物品回收
public:


	//消息通知
public:
	void SceneNoticeOnline();
	void SceneNoticeRoleBaseInfo();
	void SceneNoticeRoleLevelInfo();
	void SceneNoticeRoleSceneInfo();
	void SceneNoticeRoleGoods();
	void SceneNoticeRoleSkill();
	void SceneNoticeRoleAffixs();

	void SceneNoticeRoleUpdateGoods(uint uPos, PGoodsItemInfo pGdsInfo);



public:
	void SceneNoticeError(ushort usMainId, ushort usSubId, wchar* sErrMsg);
	void SceneSendMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
};



#endif
