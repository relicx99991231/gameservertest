#include "stdafx.h"


GameUserManager* g_pGameUserManager = NULL;

GameUserManager::GameUserManager()
{
	g_pGameUserManager = this;
}

GameUserManager::~GameUserManager()
{
	for (auto iter = this->m_listUsers.begin(); iter != this->m_listUsers.end(); iter++)
	{
		GameUser* pGameUser = *iter;

		SafeDelete(pGameUser);
	}

	this->m_listUsers.clear();

	g_pGameUserManager = NULL;
}

GameUserManager* GameUserManager::GetInstance()
{
	return g_pGameUserManager;
}

GameUser* GameUserManager::FindUser(uint uUserId)
{
	auto iter = this->m_mapUserId.find(uUserId);

	if (iter == this->m_mapUserId.end())
	{
		return NULL;
	}

	return iter->second;
}

void GameUserManager::CheckOnlineUsers()
{
	uint64 u64TickCurrent = GetTickCount64();

	TableFrameManager* pTableFrameManager = TableFrameManager::GetInstance();

	for (auto iter = this->m_mapUserId.begin(); iter != this->m_mapUserId.end();)
	{
		GameUser* pGameUser = iter->second;

		ushort usTableId = pGameUser->GetTableId();

		if (pGameUser->IsOnline())
		{
			if (pGameUser->CheckHeartBeat(u64TickCurrent) == false)
			{
				Debug1Log(TEXT("玩家[%d]心跳超时，断开连接"), pGameUser->GetUserId());
				iter++;

				PConnInfo pConnInfo = pGameUser->GetConnInfo();

				SubGateNotice_NetworkShut Req;
				Req.uNetSocketId = pConnInfo->uUserSocket;
				Req.uUserId = pConnInfo->uUserId;

				PFrameService->SendMessage(pConnInfo->uGateSocket, MainId_Gate_Notice, SubId_Gate_Notice_NetworkShut, &Req, sizeof(Req));

				pGameUser->OnOffline(true);
				continue;
			}

			if (IsValidTableId(usTableId) == false)
			{
				pTableFrameManager->OnDispatchUser(pGameUser);
			}

			if (pGameUser->IsNeedSaveData())
			{
				pGameUser->CheckDataSaveStatus();
			}
		}
		else
		{
			if (IsValidTableId(usTableId) == false)
			{
				iter++;

				if (pGameUser->IsNeedSaveData())
				{
					pGameUser->CheckDataSaveStatus();
				}
				else
				{
					this->RemoveUser(pGameUser->GetUserId());

					
					DBReqUserLogout Req;
					ZeroMemory(&Req, sizeof(Req));

					Req.uUserId = pGameUser->GetUserId();
					Req.uServerId = PFrameService->m_GameServerRule.uServerId;
					Req.usKindId = PFrameService->m_GameServerRule.usKindId;
					Req.uOnlineTime = 0;// pGameUser->GetOnlineTime();

					PFrameService->SendConnDBRequest(DBRequest_UserLogout, &Req, sizeof(Req), NULL);

					this->Release(pGameUser);
				}

				continue;
			}
			else
			{
				TableFrame* pTableFrame = pTableFrameManager->FindTable(usTableId);

				if (pTableFrame)
				{
					pTableFrame->OnUserLeave(pGameUser);
				}
			}
		}

		iter++;
	}
}
