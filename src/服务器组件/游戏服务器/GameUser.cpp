#include "stdafx.h"

#pragma warning(disable: 4996)

GameUser::GameUser()
{
	this->Reset();
}

GameUser::~GameUser()
{

}

void GameUser::Reset()
{
	ZeroMemory(&this->m_UserInfo, sizeof(this->m_UserInfo));
	ZeroMemory(&this->m_ConnInfo, sizeof(this->m_ConnInfo));
	ZeroMemory(&this->m_GameInfo, sizeof(this->m_GameInfo));

	this->m_GameInfo.usTableId = InvalidTableId;
	this->m_GameInfo.usChairId = InvalidChairId;

	this->m_u64TickLogin = 0;
	this->m_u64TickHeart = 0;
}

bool GameUser::IsSameConn(PConnInfo pConnInfo)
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

void GameUser::UpdateUserInfo(PUserInfo pUserInfo)
{
	this->m_UserInfo = *pUserInfo;
}

void GameUser::UpdateConnInfo(PConnInfo pConnInfo)
{
	if (pConnInfo)
	{
		this->m_ConnInfo = *pConnInfo;
		this->m_ConnInfo.uUserId = this->GetUserId();
	}
	else
	{
		ZeroMemory(&this->m_ConnInfo, sizeof(this->m_ConnInfo));
	}
}

void GameUser::UpdateMachineId(wchar* sMachineId)
{
	wcsncpy_s(this->m_UserInfo.sMachineId, sMachineId, MachineIdLen);
}

void GameUser::UpdateGameData(pvoid pData)
{
	CopyMemory(this->m_GameInfo.cbGameData, pData, GameDataSizeMax);
}

void GameUser::OnOnline(ConnInfo* pConnInfo)
{
	bool bNeedInsertGate = true;
	bool bHasOnline = false;

	if (this->m_ConnInfo.uUserId != 0)
	{
		if (this->m_ConnInfo.uGateSocket != pConnInfo->uGateSocket ||
			this->m_ConnInfo.uUserSocket != pConnInfo->uUserSocket)
		{
			wchar sAddress[IPLen] = { 0 };
			ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
			Debug1Log(TEXT("玩家[%d - %s] 相同机器多SOCKET连接"), this->m_ConnInfo.uUserId, sAddress);

			PFrameService->SendUserMessage(MainId_GS_Login, SubId_GS_Login_Rep_LoginOtherPlace, NULL, 0, &this->m_ConnInfo);

			PFrameService->RemoveGateUser(pConnInfo->uGateSocket, this);
		}
		else
		{
			//证明该玩家重复登录，不需要再加入
			wchar sAddress[IPLen] = { 0 };
			ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
			Warn3Log(TEXT("客户端可能存在异常，玩家[%d - %s]重复登录"), this->m_ConnInfo.uUserId, sAddress);

			bNeedInsertGate = false;
		}

		bHasOnline = true;
	}

	this->UpdateConnInfo(pConnInfo);

	wchar sAddress[IPLen] = { 0 };
	ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
	Debug1Log(TEXT("玩家[%d - %s] 上线."), this->m_ConnInfo.uUserId, sAddress);

	//发送登录成功
	SubGSLoginRep_LoginSuccess Rep;
	ZeroMemory(&Rep, sizeof(Rep));

	PFrameService->SendUserMessage(MainId_GS_Login, SubId_GS_Login_Rep_LoginSuccess, &Rep, sizeof(Rep), &this->m_ConnInfo);

	if (bNeedInsertGate)
	{
		PFrameService->InsertGateUser(pConnInfo->uGateSocket, this);
	}

	this->ResetHeartBeatTime();

	ushort usTableId = this->GetTableId();

	if (IsValidTableId(usTableId))
	{
		TableFrame* pTable = TableFrameManager::GetInstance()->FindTable(usTableId);

		if (pTable == NULL)
		{
			ErrorLog(TEXT("严重异常，玩家数据存在桌子[%d]，但未找到桌子信息"), usTableId);
			this->SetTableId(InvalidTableId);
			return;
		}

		pTable->OnUserOnline(this);
	}
}

void GameUser::OnOffline(bool bClearGateInfo /*= true*/)
{
	//设置状态为离线，超过一定时间，定时器回收玩家缓存。

	if (bClearGateInfo)
	{
		PFrameService->RemoveGateUser(this->m_ConnInfo.uGateSocket, this);
	}

	wchar sAddress[IPLen] = { 0 };
	ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
	Debug1Log(TEXT("玩家[%d - %s] 离线."), this->m_ConnInfo.uUserId, sAddress);

	this->UpdateConnInfo(NULL);

	ushort usTableId = this->GetTableId();

	TableFrame* pTableFrame = NULL;

	if (IsValidTableId(usTableId))
	{
		pTableFrame = TableFrameManager::GetInstance()->FindTable(usTableId);

		if (pTableFrame == NULL)
		{
			ErrorLog(TEXT("玩家数据异常，存在桌子信息，但是未找到桌子[%d]"), usTableId);
			this->SetTableId(InvalidTableId);
			return;
		}

		pTableFrame->OnUserOffline(this);
	}
}

bool GameUser::CheckHeartBeat(uint64 u64TickCurrent)
{
#define HeartBeatTimeout			30000
	if ((u64TickCurrent - HeartBeatTimeout) > this->m_u64TickHeart)
	{
		return false;
	}

	return true;
}

void GameUser::ResetHeartBeatTime()
{
	this->m_u64TickHeart = GetTickCount64();
}

void GameUser::SendUserLoginSuccess()
{
	SubGSLoginRep_LoginSuccess Rep;

	PFrameService->SendUserMessage(MainId_GS_Login, SubId_GS_Login_Rep_LoginSuccess, &Rep, sizeof(Rep), this);
}

void GameUser::OnDBWriteGameScore(SCORE lGameScore, SCORE lGameDiamond)
{
	this->m_UserInfo.lGameScore = lGameScore;
	this->m_UserInfo.lGameDiamond = lGameDiamond;

	ushort usTableId = this->GetTableId();

	if (IsValidTableId(usTableId))
	{
		TableFrame* pTable = TableFrameManager::GetInstance()->FindTable(usTableId);

		if (pTable == NULL)
		{
			ErrorLog(TEXT("严重异常，玩家数据存在桌子[%d]，但未找到桌子信息"), usTableId);
			this->SetTableId(InvalidTableId);
			return;
		}

		pTable->OnUserScoreChange(this);
	}
	else
	{
		SubGSFrameRep_UserScore UserScore = { 0 };
		this->FillUserScoreMessage(&UserScore);

		this->SendFrameMessage(SubId_GS_Frame_Rep_UserScore, &UserScore, sizeof(UserScore));
	}
}

void GameUser::SetUserData(void* pData, uint uDataSize)
{
	if (uDataSize == 0 || uDataSize > GameDataSizeMax)
	{
		ErrorLog(TEXT("玩家[%d]数据缓存异常，数据大小[%d]不正确"), this->m_UserInfo.uUserId, uDataSize);
		return;
	}

#define GameDataSaveTime			(5*60*1000)			//如果玩家数据未改变5分钟，则开始保存，如果玩家退出，则立即保存

	CopyMemory(this->m_GameInfo.cbGameData, pData, uDataSize);
	this->m_GameInfo.uGameDataSize = uDataSize;

	this->m_GameInfo.cbNeedSave = 1;
	this->m_GameInfo.u64GameDataSaveTick = GetTickCount64() + GameDataSaveTime;
}

void GameUser::GetUserData(void* pData, uint uDataSize)
{
	if (uDataSize != this->m_GameInfo.uGameDataSize) return;

	if (this->m_GameInfo.uGameDataSize == 0)
	{
		return;
	}

	CopyMemory(pData, this->m_GameInfo.cbGameData, uDataSize);
}

void GameUser::ChangeGameScore(SCORE lScoreChange, SCORE lDiamondChange, bool bSet /*= false*/)
{
	if (bSet)
	{
		this->m_UserInfo.lGameScore = lScoreChange;
		this->m_UserInfo.lGameDiamond = lDiamondChange;
	}
	else
	{
		this->m_UserInfo.lGameScore += lScoreChange;
		this->m_UserInfo.lGameDiamond += lDiamondChange;
	}

	//发送写分请求
	if (bSet == false)
	{
		DBReqWriteGameScore WriteGameScore;
		WriteGameScore.uUserId = this->GetUserId();

		WriteGameScore.uServerId = PFrameService->m_GameServerRule.uServerId;
		WriteGameScore.usKindId = PFrameService->m_GameServerRule.usKindId;
		WriteGameScore.usTableId = this->GetTableId();

		WriteGameScore.lGameScoreChange = lScoreChange;
		WriteGameScore.lGameDiamondChange = lDiamondChange;

		PFrameService->SendConnDBRequest(DBRequest_WriteGameScore, &WriteGameScore, sizeof(WriteGameScore), NULL);
	}
}

void GameUser::WriteUserLog(wchar * sFormat, ...)
{
#define LogBufferLen	4096
	wchar sLogBuffer[LogBufferLen];

	va_list args;
	va_start(args, sFormat);
	_vsntprintf_s(sLogBuffer, CountArray(sLogBuffer), sFormat, args);
	va_end(args);

	wchar sTempBuffer[LogBufferLen];
	SYSTEMTIME SystemTime;
	GetLocalTime(&SystemTime);
	_sntprintf_s(sTempBuffer, CountArray(sTempBuffer), TEXT("【%04d-%02d-%02d %02d:%02d:%02d】%s\r\n"), SystemTime.wYear, SystemTime.wMonth, SystemTime.wDay, SystemTime.wHour, SystemTime.wMinute, SystemTime.wSecond, sLogBuffer);

	//GameLogger::GetInstance()->WriteUserLog(this, sTempBuffer);
}

void GameUser::SetUserStatus(UserStatus eUserStatus, TableFrame* pTableFrame)
{
	this->m_GameInfo.eUserStatus = eUserStatus;

	if (pTableFrame != NULL)
	{
		pTableFrame->BroadcastUserStatus(this);
	}
}

void GameUser::FillUserEnterMessage(PSubGSFrameRep_UserEnter pEnter)
{
	pEnter->uUserId = this->GetUserId();
	pEnter->usTableId = this->GetTableId();
	pEnter->usChairId = this->GetChairId();
#pragma warning(disable: 4996)
	_tcsncpy((wchar*)pEnter->sNickName, this->GetNickName(), NickNameLen);
#pragma warning(default: 4996)
	pEnter->uFaceId = this->GetFaceId();

	pEnter->lGameScore = this->GetGameScore();
	pEnter->lGameDiamond = this->GetGameDiamond();

	pEnter->cbStatus = ((byte)this->GetUserStatus() | (this->IsOnline() ? 0 : UserStatus_Offline));
}

void GameUser::FillUserLeaveMessage(PSubGSFrameRep_UserLeave pLeave)
{
	pLeave->uUserId = this->GetUserId();
	pLeave->usTableId = this->GetTableId();
	pLeave->usChairId = this->GetChairId();
}

void GameUser::FillUserStatusMessage(PSubGSFrameRep_UserStatus pStatus)
{
	pStatus->uUserId = this->GetUserId();
	pStatus->usTableId = this->GetTableId();
	pStatus->usChairId = this->GetChairId();

	pStatus->cbStatus = ((byte)this->GetUserStatus() | (this->IsOnline() ? 0 : UserStatus_Offline));
}

void GameUser::FillUserScoreMessage(PSubGSFrameRep_UserScore pScore)
{
	pScore->uUserId = this->GetUserId();
	pScore->usTableId = this->GetTableId();
	pScore->usChairId = this->GetChairId();

	pScore->lGameScore = this->GetGameScore();
	pScore->lGameDiamond = this->GetGameDiamond();
}

void GameUser::SendFrameMessage(ushort usSubId, pvoid pData, ushort usDataSize)
{
	PFrameService->SendUserMessage(MainId_GS_Frame, usSubId, pData, usDataSize, this);
}

void GameUser::SendGameMessage(ushort usSubId, pvoid pData, ushort usDataSize)
{
	PFrameService->SendUserMessage(MainId_GS_Game, usSubId, pData, usDataSize, this);
}

bool GameUser::IsNeedSaveData()
{
	if (this->m_GameInfo.cbNeedSave == 0 && this->m_GameInfo.eGameDataSaveStatus == DSS_None)
	{
		return false;
	}

	return true;
}

void GameUser::CheckDataSaveStatus()
{
	switch (this->m_GameInfo.eGameDataSaveStatus)
	{
	case DSS_None:
		{
			uint64 u64TickCurrent = GetTickCount64();

			if (u64TickCurrent < this->m_GameInfo.u64GameDataSaveTick) return;

			if (this->m_GameInfo.cbNeedSave == 0) return;

			FileReqSaveUserData Req;
			ZeroMemory(&Req, sizeof(Req));

			Req.uUserId = this->GetUserId();
			CopyMemory(Req.cbUserData, this->m_GameInfo.cbGameData, this->m_GameInfo.uGameDataSize);

			if (FileEngine->SendFileRequest(FileRequest_SaveUserData, &Req, sizeof(Req)))
			{
				this->m_GameInfo.eGameDataSaveStatus = DSS_Saving;
				this->m_GameInfo.cbNeedSave = 0;
			}
		}
		break;
	case DSS_Saving:
		{

		}
		break;
	case DSS_SaveFailure:
		{
#define GameDataSaveTimeFailed			(30*1000)				//保存数据失败等待时间

			this->m_GameInfo.eGameDataSaveStatus = DSS_None;
			this->m_GameInfo.cbNeedSave = 1;
			this->m_GameInfo.u64GameDataSaveTick = GetTickCount64() + GameDataSaveTimeFailed;
		}
		break;
	case DSS_SaveSuccess:
		{
			this->m_GameInfo.eGameDataSaveStatus = DSS_None;

			this->m_GameInfo.u64GameDataSaveTick = GetTickCount64() + GameDataSaveTime;
		}
		break;
	}
}

