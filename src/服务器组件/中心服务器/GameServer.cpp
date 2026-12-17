#include "stdafx.h"


GameServer::GameServer()
{
	this->m_cbServerKind = SK_GameServer;

	wcsncpy_s(this->m_sServerKindName, TEXT("游戏服务器"), NameLen);
}

GameServer::~GameServer()
{

}

void GameServer::FillGameInfoMessage(PSubCSGameList_Notice_GameInfo pMsg)
{
	ZeroMemory(pMsg, sizeof(SubCSGameList_Notice_GameInfo));

	pMsg->usKindId = this->m_usGameKind;
	pMsg->uServerId = this->m_uServerId;
	pMsg->usListenPort = this->m_usListenPort;
	_tcsncpy_s(pMsg->sName, this->m_sServerName, NameLen);

	pMsg->uOnlineCount = this->m_uOnlineCount;
	pMsg->uOnlineLimit = this->m_uOnlineLimit;
}

bool GameServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = false;

	switch (usMainId)
	{
	case MainId_CS_GameLoginMessage:
		{
			if (usDataSize < sizeof(SubCSGameLoginMessageBase))
			{
				ErrorLog(TEXT("游戏-登录 消息[%d-%d]错误，消息大小[%d]不正确"), usMainId, usSubId, usDataSize);
				bSuccess = false;
			}
			else
			{
				PSubCSGameLoginMessageBase pBase = (PSubCSGameLoginMessageBase)pvData;

				bSuccess = PFrameService->BroadcastLoginServerMessage(pBase->uServerId, usMainId, usSubId, pvData, usDataSize);
			}
		}
		break;
	case MainId_CS_GameCenterMessage:
		{
			bSuccess = this->OnGameCenterMessage(usSubId, pvData, usDataSize);
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}

bool GameServer::OnGameCenterMessage(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = true;

	switch (usSubId)
	{
	case SubId_CS_GameCenterMessage_G2C_GameServerInfo:
		{
			if (usDataSize != sizeof(SubCSGameCenterMessageG2C_GameServerInfo))
			{
				ErrorLog(TEXT("游戏-中心 消息[%d] 内容错误，消息大小[%d]不正确"), usSubId, usDataSize);
				return false;
			}

			PSubCSGameCenterMessageG2C_GameServerInfo pInfo = (PSubCSGameCenterMessageG2C_GameServerInfo)pvData;

			this->m_uOnlineCount = pInfo->uOnlineCount;
			this->m_uOnlineLimit = pInfo->uOnlineLimit;
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}
