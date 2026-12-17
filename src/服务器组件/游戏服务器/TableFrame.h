/*****************************************************************
* File Name		: TableFrame.h
* Description	: 
* Author		: 
* Date			: 2023-04-08 06:04:01
*****************************************************************/
#ifndef TableFrame_H_2023_04_08_06_04_01
#define TableFrame_H_2023_04_08_06_04_01

#define TimerId_TableFrameRange				10000
#define TimerId_TableFrameSinkRange			9000
#define TimerId_TableFrameBase				10000

#define CommandId_TableFrameRange			10000
#define CommandId_TableFrameSinkRange		9000
#define CommandId_TableFrameBase			10000

#define BatchId_TableFrameRange				100
#define BatchId_TableFrameSinkRange			9000
#define BatchId_TableFrameBase				10000


enum GameStatus
{
	GS_Idle							= 0x00,
	GS_Waiting						= 0x01,
	GS_Gaming						= 0x02
};



class TableFrame : public ITableFrame
{
public:
	ushort							m_usTableId;
	ushort							m_usMaxChairId;

	ITableFrameSink *				m_pITableFrameSink;

	GameStatus						m_eGameStatus;
	GameUser *						m_pGameUsers[ChairIdMax];

	SCORE							m_lCellScore;
	uint64							m_u64NextRoundTime;

public:
	TableFrame(ITableFrameSink* pTableFrameSink, ushort usTableId, ushort usMaxChairId)
	{
		this->m_usTableId = usTableId;
		this->m_usMaxChairId = usMaxChairId;
		
		this->m_pITableFrameSink = pTableFrameSink;

		this->Reset();
	}

	~TableFrame()
	{

	}

	void Reset()
	{
		this->m_eGameStatus = GS_Idle;
		ZeroMemory(this->m_pGameUsers, sizeof(this->m_pGameUsers));

		this->m_lCellScore = PFrameService->m_GameServerRule.lCellScore;

		this->m_u64NextRoundTime = 0;
	}

	bool CanEnter()
	{
		ushort usChairId = InvalidChairId;

		for (ushort i = 0; i < this->m_usMaxChairId; i++)
		{
			if (this->m_pGameUsers[i] != NULL) continue;

			usChairId = i;

			break;
		}

		if (IsValidChairId(usChairId, this->m_usMaxChairId) == false) return false;

		if (this->m_pITableFrameSink->CanEnter() == false) return false;

		return true;
	}

	bool OnUserEnter(GameUser* pGameUser)
	{
		ushort usChairId = InvalidChairId;

		for (ushort i = 0; i < this->m_usMaxChairId; i++)
		{
			if (this->m_pGameUsers[i] != NULL) continue;

			usChairId = i;

			break;
		}

		if (IsValidChairId(usChairId, this->m_usMaxChairId) == false) return false;

		if (this->m_pITableFrameSink->OnUserEnter(pGameUser, usChairId) == false) return false;

		this->m_pGameUsers[usChairId] = pGameUser;
		this->m_pGameUsers[usChairId]->SetChairId(usChairId);
		this->m_pGameUsers[usChairId]->SetTableId(this->m_usTableId);

		this->m_pGameUsers[usChairId]->SetUserStatus(US_Sit, NULL);

		this->SetTableBatch(pGameUser->GetConnInfo(), this->GetTableId(), 1);

		this->BroadcastUserEnter(this->m_pGameUsers[usChairId], false);

		//如果桌子是空闲状态，那么设置为等待状态
		if (this->m_eGameStatus == GS_Idle) this->m_eGameStatus = GS_Waiting;

		return true;
	}

	bool OnUserLeave(GameUser * pGameUser)
	{
		ushort usChairId = pGameUser->GetChairId();
		uint uUserId = pGameUser->GetUserId();

		if (IsValidChairId(usChairId, this->m_usMaxChairId) == false)
		{
			NormalLog(Log_TableFrameError, TEXT("异常错误：玩家[%d]离开桌子，无效椅子Id[%d]"), uUserId, usChairId);
			return true;
		}

		if (this->m_pITableFrameSink->OnUserLeave(pGameUser) == false) return false;

		this->SetTableBatch(pGameUser->GetConnInfo(), this->GetTableId(), 0);

		this->BroadcastUserLeave(pGameUser);

		this->m_pGameUsers[usChairId] = NULL;
		pGameUser->SetChairId(InvalidChairId);
		pGameUser->SetTableId(InvalidTableId);
		pGameUser->SetUserStatus(US_Idle, NULL);

		/*
		//如果所有玩家都已经离开了，那么需要重置桌子
		if (this->GetTableUserCount() == 0)
		{
			this->Reset();
			//所有玩家离开，清空场景信息
			this->m_pITableFrameSink->ResetTable(true);
		}
		*/

		return true;
	}

	void OnUserOnline(GameUser * pGameUser)
	{
		this->m_pITableFrameSink->OnUserOnline(pGameUser);

		this->SetTableBatch(pGameUser->GetConnInfo(), this->GetTableId(), 1);

		this->BroadcastUserStatus(pGameUser);

		this->BroadcastUserEnter(pGameUser, true);
	}

	void OnUserOffline(GameUser * pGameUser)
	{
		this->m_pITableFrameSink->OnUserOffline(pGameUser);

		this->BroadcastUserStatus(pGameUser);
	}

	void OnUserScoreChange(GameUser* pGameUser)
	{
		this->BroadcastUserScore(pGameUser);
	}

public:
	void TryStartGame()
	{
		//判断所有玩家是否已经准备好
		ushort usReadyCount = 0;

		bool bAllReady = true;

		for (ushort i = 0; i < this->m_usMaxChairId; i++)
		{
			if (this->m_pGameUsers[i] == NULL) continue;
			
			//如果玩家准备
			if (this->m_pGameUsers[i]->GetUserStatus() == US_Ready)
			{
				usReadyCount++;
			}
			else
			{
				bAllReady = false;
			}
		}

		if (this->m_pITableFrameSink->CanStartGame(usReadyCount, bAllReady) == false)
		{
			return;
		}

		this->StartGame();
	}

	void StartGame()
	{
		this->m_eGameStatus = GS_Gaming;

		bool bAutoStartNextRound = this->m_pITableFrameSink->IsAutoStartNextRound();

		for (ushort i = 0; i < this->m_usMaxChairId; i++)
		{
			if (this->m_pGameUsers[i] == NULL) continue;

			if (this->m_pGameUsers[i]->GetUserStatus() == US_Ready || bAutoStartNextRound)
			{
				this->m_pGameUsers[i]->SetUserStatus(US_Gaming, this);
			}	
		}

		this->m_pITableFrameSink->OnGameStart();
	}

public:
	bool OnGameMessage(ushort usMsgId, pvoid pvData, ushort usDataSize, GameUser * pGameUser)
	{
		return this->m_pITableFrameSink->OnGameMessage(usMsgId, pvData, usDataSize, pGameUser);
	}

	void OnGameScene(GameUser * pGameUser)
	{
		return this->m_pITableFrameSink->OnGameScene(pGameUser);
	}

	bool OnUserReady(GameUser * pGameUser)
	{
		if(pGameUser->GetUserStatus() < US_Ready)
		{
			pGameUser->SetUserStatus(US_Ready, this);
		}

		return true;
	}

public:
	bool OnGameTimer(uint uTimerId)
	{
		if (uTimerId < TimerId_TableFrameSinkRange)
		{
			return this->m_pITableFrameSink->OnGameTimer(uTimerId);
		}

		return false;
	}

	bool OnGameCommand(uint uCommandId, pvoid pData, ushort usDataSize)
	{
		if (uCommandId < CommandId_TableFrameSinkRange)
		{
			return this->m_pITableFrameSink->OnGameCommand(uCommandId, pData, usDataSize);
		}

		return false;
	}

	void BroadcastUserEnter(GameUser * pGameUser, bool bReconnect)
	{
		SubGSFrameRep_UserEnter UserEnter = { 0 };
		SubGSFrameRep_UserEnter UserEnterOther = { 0 };

		pGameUser->FillUserEnterMessage(&UserEnter);

		if (PFrameService->m_GameServerRule.cbNoticeUsers != 0)
		{
			if (bReconnect == false)
			{
				this->BroadcastFrameMessage(SubId_GS_Frame_Rep_UserEnter, &UserEnter, sizeof(UserEnter), this->m_usTableId);
			}
			else
			{
				for (ushort i = 0; i < this->m_usMaxChairId; i++)
				{
					if (this->m_pGameUsers[i] == NULL) continue;

					this->m_pGameUsers[i]->FillUserEnterMessage(&UserEnterOther);
					pGameUser->SendFrameMessage(SubId_GS_Frame_Rep_UserEnter, &UserEnterOther, sizeof(UserEnterOther));
				}
			}
		}
		else
		{
			pGameUser->SendFrameMessage(SubId_GS_Frame_Rep_UserEnter, &UserEnter, sizeof(UserEnter));
		}
	}

	void BroadcastUserLeave(GameUser * pGameUser)
	{
		SubGSFrameRep_UserLeave UserLeave = { 0 };

		pGameUser->FillUserLeaveMessage(&UserLeave);

		if (PFrameService->m_GameServerRule.cbNoticeUsers != 0)
		{
			this->BroadcastFrameMessage(SubId_GS_Frame_Rep_UserLeave, &UserLeave, sizeof(UserLeave), this->m_usTableId);
		}
		else
		{
			pGameUser->SendFrameMessage(SubId_GS_Frame_Rep_UserLeave, &UserLeave, sizeof(UserLeave));
		}
	}

	void BroadcastUserStatus(GameUser * pGameUser)
	{
		SubGSFrameRep_UserStatus UserStatus = { 0 };

		pGameUser->FillUserStatusMessage(&UserStatus);

		if (PFrameService->m_GameServerRule.cbNoticeUsers != 0)
		{
			this->BroadcastFrameMessage(SubId_GS_Frame_Rep_UserStatus, &UserStatus, sizeof(UserStatus), this->m_usTableId);
		}
		else
		{
			pGameUser->SendFrameMessage(SubId_GS_Frame_Rep_UserStatus, &UserStatus, sizeof(UserStatus));
		}
	}

	void BroadcastUserScore(GameUser* pGameUser)
	{
		SubGSFrameRep_UserScore UserScore = { 0 };
		
		pGameUser->FillUserScoreMessage(&UserScore);

		if (PFrameService->m_GameServerRule.cbNoticeUsers != 0)
		{
			this->BroadcastFrameMessage(SubId_GS_Frame_Rep_UserScore, &UserScore, sizeof(UserScore), this->m_usTableId);
		}
		else
		{
			pGameUser->SendFrameMessage(SubId_GS_Frame_Rep_UserScore, &UserScore, sizeof(UserScore));
		}
	}

	//基础信息接口
public:
	virtual int64 GetCellScore() { return this->m_lCellScore; }
	virtual ushort GetServerId() { return PFrameService->m_GameServerRule.uServerId; }
	virtual ushort GetTableId() { return this->m_usTableId; }
	virtual wchar* GetKindName() { return PFrameService->m_GameServerRule.sKindName; }
	virtual wchar* GetRoomName() { return PFrameService->m_GameRuntimeConfig.sName; }

	//桌子事件接口
public:
	/* 游戏结束回调事件 */
	virtual void OnGameEnd(GameScoreInfo ScoreInfo[], ushort usCount)
	{
		//游戏结束开始写分
		this->WriteTableScore(ScoreInfo, usCount);

		//设置游戏状态
		this->m_eGameStatus = GS_Waiting;

		//设置玩家状态
		for (ushort i = 0; i < this->m_usMaxChairId; i++)
		{
			GameUser * pGameUser = this->m_pGameUsers[i];

			if (pGameUser == NULL) continue;

			pGameUser->SetUserStatus(US_Sit, this);
		}

		//判断游戏是否自动开始下一局
		if (this->m_pITableFrameSink->IsAutoStartNextRound())
		{
			uint64 u64NextRoundTime = this->m_pITableFrameSink->GetNextRoundTime();

			//设置游戏结束开始下一局时间
			this->m_u64NextRoundTime = GetTickCount64() + u64NextRoundTime * 1000;
		}
		else
		{
			//下一次计时器，清空桌子，踢掉所有玩家
			this->m_u64NextRoundTime = 0;
		}

		this->m_pITableFrameSink->ResetTable(false);
	}

	/* 桌子写分*/
	void WriteTableScore(GameScoreInfo ScoreInfo[], ushort usCount)
	{
		//写分
		for (ushort i = 0; i < usCount; i++)
		{
			if (ScoreInfo[i].lScoreChange == 0) continue;

			if (this->m_pGameUsers[i] == NULL)
			{
				continue;
			}

			this->m_pGameUsers[i]->ChangeGameScore(
				ScoreInfo[i].lScoreChange,
				ScoreInfo[i].lDiamondChange);
		}
	}

	

	//定时器接口
public:
	virtual bool SetGameTimer(uint uTimerId, uint uInterval, uint uRepeat)
	{
		if (uTimerId <= 0 || uTimerId >= TimerId_TableFrameRange) return false;

		uint uGameTimer = TimerId_TableFrameBase + this->m_usTableId * TimerId_TableFrameRange + uTimerId;

		return TimerEngine->SetTimer(uGameTimer, uInterval, uRepeat);
	}

	virtual bool KillGameTimer(uint uTimerId)
	{
		if (uTimerId <= 0 || uTimerId >= TimerId_TableFrameRange) return false;

		uint uGameTimer = TimerId_TableFrameBase + this->m_usTableId * TimerId_TableFrameRange + uTimerId;

		return TimerEngine->KillTimer(uGameTimer);
	}

	//命令接口
public:
	virtual bool SendGameCommand(uint uCommandId, pvoid pData, ushort usDataSize)
	{
		if (uCommandId <= 0 || uCommandId >= CommandId_TableFrameRange) return false;

		uint uGameCommand = CommandId_TableFrameBase + this->m_usTableId * CommandId_TableFrameRange + uCommandId;

		return CommandEngine->SendCommand(uGameCommand, pData, usDataSize);
	}

	//消息发送接口
public:
	virtual void SendGameMessage(PConnInfo pInfo, ushort usMsgId, pvoid pData, ushort usDataSize)
	{
		PFrameService->SendUserMessage(MainId_GS_Game, usMsgId, pData, usDataSize, pInfo);
	}

	virtual void SendFrameMessage(PConnInfo pInfo, ushort usMsgId, pvoid pData, ushort usDataSize)
	{
		PFrameService->SendUserMessage(MainId_GS_Frame, usMsgId, pData, usDataSize, pInfo);
	}

	virtual void BroadcastGameMessage(ushort usMsgId, pvoid pData, ushort usDataSize, uint uBatchId)
	{
		uint uBatchIdTemp = uBatchId;

		if (uBatchIdTemp != 0 && uBatchIdTemp != BatchIdAll)
		{
			uBatchIdTemp = BatchId_TableFrameBase + this->m_usTableId * BatchId_TableFrameRange + uBatchId;
		}

		PFrameService->BroadcastGateServerMessage(MainId_GS_Game, usMsgId, pData, usDataSize, uBatchIdTemp);
	}

	void BroadcastFrameMessage(ushort usMsgId, pvoid pData, ushort usDataSize, uint uBatchId)
	{
		PFrameService->BroadcastGateServerMessage(MainId_GS_Frame, usMsgId, pData, usDataSize, uBatchId);
	}

	virtual void SendGameScene(PConnInfo pInfo, pvoid pData, ushort usDataSize)
	{
		PFrameService->SendUserMessage(MainId_GS_Frame, SubId_GS_Frame_Rep_Scene, pData, usDataSize, pInfo);
	}

	//批次设置
public:
	virtual void SetTableBatch(PConnInfo pConnInfo, uint uBatchId, byte cbEnable)
	{
		//设置批次ID
		SubGateNotice_NetBatchId notice = { 0 };
		notice.uBatchId = uBatchId;
		notice.cbEnable = cbEnable;
		notice.uNetSocketId = pConnInfo->uUserSocket;
		notice.uUserId = pConnInfo->uUserId;
		notice.cbEnable = cbEnable;

		PFrameService->SendMessage(pConnInfo->uGateSocket, MainId_Gate_Notice, SubId_Gate_Notice_NetBatchId, &notice, sizeof(notice));
	}

	virtual void SetBatchEnable(PConnInfo pInfo, uint uBatchId, byte cbEnable)
	{
		uint uBatchIdTemp = BatchId_TableFrameBase + this->m_usTableId * BatchId_TableFrameRange + uBatchId;

		return this->SetTableBatch(pInfo, uBatchIdTemp, cbEnable);
	}

public:
	void CheckStart()
	{
		if (this->m_pITableFrameSink->IsNeedStart() == false) return;

		UINT64 u64TickCurrent = GetTickCount64();

		if (this->m_u64NextRoundTime != 0)
		{
			//判断时间是否已经到达，未到达，则直接跳过
			if (this->m_u64NextRoundTime > u64TickCurrent)
			{
				return;
			}
		}
		
		//如果桌子上没有任何玩家，则不开始
		if (this->m_eGameStatus == GS_Idle) return;

		if (this->m_eGameStatus != GS_Waiting) return;

		this->TryStartGame();
	}

	ushort GetTableUserCount()
	{
		ushort usCount = 0;

		for (ushort i = 0; i < this->m_usMaxChairId; i++)
		{
			if (this->m_pGameUsers[i] != NULL)
			{
				usCount++;
			}
		}

		return usCount;
	}
};




#endif
