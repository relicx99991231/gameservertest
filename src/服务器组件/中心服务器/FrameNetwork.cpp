#include "stdafx.h"

PBindParameter FrameService::GetBindParameter(uint uSocketId, bool bIsBinded)
{
	UseRoundId(uSocketId);
	UseConnectionId(uSocketId);
	UseListenerId(uSocketId);

	if (uSocketId == 0)
	{
		ErrorLog(L"获取BindParameter异常，ID[%lu]不正确", uSocketId);
		return NULL;
	}

	if (ListenerId >= ListenerMax_Center)
	{
		ErrorLog(L"获取BindParameter异常，索引[%d]不正确", ListenerId);
		return NULL;
	}

	if (ConnectionId >= ConnectionMax_Center)
	{
		ErrorLog(L"获取BindParameter异常，连接ID[%d]超出范围", ConnectionId);
		return NULL;
	}

	if (bIsBinded)
	{
		if (this->m_BindParameters[ListenerId][ConnectionId].uSocketId == 0)
		{
			ErrorLog(L"获取BindParameter异常，连接[%lu]尚未绑定", uSocketId);
			return NULL;
		}

		if (this->m_BindParameters[ListenerId][ConnectionId].IsSameLink(uSocketId) == false)
		{
			ErrorLog(L"获取BindParameter异常，连接[%lu]不是同一连接", uSocketId);
			return NULL;
		}
	}
	else
	{
		if (this->m_BindParameters[ListenerId][ConnectionId].uSocketId != 0)
		{
			ErrorLog(L"获取BindParameter异常，连接[%lu]已经绑定", uSocketId);
			return NULL;
		}
	}

	return &this->m_BindParameters[ListenerId][ConnectionId];
}



bool FrameService::OnNetworkBindEvent(uint uSocketId, uint uRemoteAddr, ushort usRemotePort)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, false);

	if (pBindParameter == NULL)
	{
		return false;
	}

	UseConnectionId(uSocketId);
	UseListenerId(uSocketId);

	pBindParameter->OnLink(uSocketId, ListenerId, ConnectionId, uRemoteAddr, usRemotePort);

	wchar sIP[IPLen];
	ConvertIpAddress(uRemoteAddr, sIP);

	return true;
}

void FrameService::OnNetworkShutEvent(uint uSocketId, uint nReason, uint uErrCode)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL)
	{
		return;
	}

	if (pBindParameter->HasLogin())
	{
		ServerBase* pServer = (ServerBase*)pBindParameter->pvBindData;

		pServer->OnShut();
	}

	wchar sIP[IPLen];
	ConvertIpAddress(pBindParameter->uRemoteAddr, sIP);

	pBindParameter->OnShut();
}

bool FrameService::OnNetworkReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL)
	{
		return false;
	}

	bool bRet = false;

	byte cbServerKind = SK_None;

	try
	{
		if (pBindParameter->HasLogin() == false)
		{
			if (usMainId != MainId_CS_Register)
			{
				throw Error_UnRegistered;
			}
			else
			{
				bRet = this->OnNetworkRegister(usSubId, pvData, usDataSize, pBindParameter);
			}
		}
		else
		{
			ServerBase* pServer = (ServerBase*)pBindParameter->pvBindData;

			cbServerKind = pServer->GetServerKind();

			bRet = pServer->OnNetworkMessage(usMainId, usSubId, pvData, usDataSize);
		}
	}
	catch (int nError)
	{
		switch (nError)
		{
		case Error_UnRegistered:
			{
				Warn3Log(TEXT("警告：尚未注册的客户端，发送了非注册消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
			}
			break;
		case Error_UnHandle:
			{
				Warn3Log(TEXT("警告：服务器类型[%d] 消息未处理：[%d-%d] 大小：%d！"), cbServerKind, usMainId, usSubId, usDataSize);
			}
			break;
		default:
			{
				FatalLog(TEXT("警告：服务器类型[%d] 未知异常[%d]，消息：[%d-%d] 大小：%d！"), cbServerKind, nError, usMainId, usSubId, usDataSize);
			}
		}

		bRet = true;
	}
	catch (...)
	{
		FatalLog(TEXT("警告：消息处理出现异常，请检查代码，服务器类型[%d] 消息：[%d-%d] 大小：%d！"), cbServerKind, usMainId, usSubId, usDataSize);
		bRet = true;
	}

	if (bRet == false)
	{
		ErrorLog(TEXT("警告：消息处理 return false, 请检查代码，服务器类型[%d] 消息：[%d-%d] 大小：%d！"), cbServerKind, usMainId, usSubId, usDataSize);
	}

	return true;
}


bool FrameService::OnSocketBindEvent(uint uSocketId)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, false);

	if (pBindParameter == NULL)
	{
		return false;
	}

	UseConnectionId(uSocketId);
	UseListenerId(uSocketId);

	pBindParameter->OnLink(uSocketId, ListenerId, ConnectionId, 0, 0);

	return true;
}

void FrameService::OnSocketShutEvent(uint uSocketId, uint nReason, uint uErrCode, bool bHasBind)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, bHasBind);

	if (pBindParameter == NULL)
	{
		return;
	}

	UseConnectionId(uSocketId);
	UseListenerId(uSocketId);

	pBindParameter->OnShut();
}

bool FrameService::OnSocketReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL)
	{
		return false;
	}

	UseConnectionId(uSocketId);

	
	return true;
}

bool FrameService::SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return NetworkEngine->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize);
}

bool FrameService::OnNetworkRegister(ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter)
{
	switch (usSubId)
	{
	case SubId_CS_Register_Req_Register:
		{
			if (usDataSize < sizeof(SubCSRegisterBase))
			{
				SubCSRegisterRep_RegisterFailure RF;
				ZeroMemory(&RF, sizeof(RF));

				_tcsncpy_s(RF.sErrMsg, TEXT("错误，非法的消息包"), CountArray(RF.sErrMsg));

				this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

				return true;
			}

			PSubCSRegisterBase pRegBase = (PSubCSRegisterBase)pvData;

			uint uServerId = pRegBase->uServerId;

			bool bValid = true;

			bValid = bValid && IsValidServerKind(pRegBase->cbServerKind);
			bValid = bValid && (pRegBase->cbServerKind == SK_GameServer ? (IsValidServerId(pRegBase->uServerId) && IsValidGameKind(pRegBase->usGameKind)) : true);
			bValid = bValid && (pRegBase->cbServerKind == SK_LoginServer ? (IsValidGameKind(pRegBase->usGameKind)) : true);
			bValid = bValid && (pRegBase->cbServerKind == SK_SMSServer ? (true) : true);

			if (bValid == false)
			{
				SubCSRegisterRep_RegisterFailure RF;
				ZeroMemory(&RF, sizeof(RF));

				_tcsncpy_s(RF.sErrMsg, TEXT("注册参数错误"), CountArray(RF.sErrMsg));

				this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

				return true;
			}

			if (pRegBase->cbServerKind == SK_LoginServer)
			{
				if (usDataSize != sizeof(SubCSRegisterReq_RegisterLogin))
				{
					SubCSRegisterRep_RegisterFailure RF;
					ZeroMemory(&RF, sizeof(RF));

					_tcsncpy_s(RF.sErrMsg, TEXT("错误，非法的消息包"), CountArray(RF.sErrMsg));

					this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

					return true;
				}

				PSubCSRegisterReq_RegisterLogin pRegLogin = (PSubCSRegisterReq_RegisterLogin)pvData;

				auto iter = this->m_mapLoginServers.find(uServerId);

				if (iter != this->m_mapLoginServers.end())
				{
					if (iter->second->IsOnline())
					{
						SubCSRegisterRep_RegisterFailure RF;
						ZeroMemory(&RF, sizeof(RF));

						_tcsncpy_s(RF.sErrMsg, TEXT("已经存在相同标识的登录服务器，登录服务器注册失败"), CountArray(RF.sErrMsg));

						this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

						return true;
					}
				}
				else
				{
					this->m_mapLoginServers[uServerId] = GNew LoginServer();
				}

				this->m_mapLoginServers[uServerId]->OnRegister(pRegLogin, pBindParameter);
			}
			else if (pRegBase->cbServerKind == SK_GameServer)
			{
				if (usDataSize != sizeof(SubCSRegisterReq_RegisterGame))
				{
					SubCSRegisterRep_RegisterFailure RF;
					ZeroMemory(&RF, sizeof(RF));

					_tcsncpy_s(RF.sErrMsg, TEXT("错误，非法的消息包"), CountArray(RF.sErrMsg));

					this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

					return true;
				}

				PSubCSRegisterReq_RegisterGame pRegGame = (PSubCSRegisterReq_RegisterGame)pvData;

				auto iter = this->m_mapGameServers.find(uServerId);

				if (iter != this->m_mapGameServers.end())
				{
					if (iter->second->IsOnline())
					{
						SubCSRegisterRep_RegisterFailure RF;
						ZeroMemory(&RF, sizeof(RF));

						_tcsncpy_s(RF.sErrMsg, TEXT("已经存在相同标识的游戏服务器，游戏服务器注册失败"), CountArray(RF.sErrMsg));

						this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

						return true;
					}
				}
				else
				{
					this->m_mapGameServers[uServerId] = GNew GameServer();
				}

				this->m_mapGameServers[uServerId]->OnRegister(pRegGame, pBindParameter);

				this->BroadcastGameServers(uServerId);
			}
			else if (pRegBase->cbServerKind == SK_SMSServer)
			{
				if (usDataSize != sizeof(SubCSRegisterReq_RegisterSMS))
				{
					SubCSRegisterRep_RegisterFailure RF;
					ZeroMemory(&RF, sizeof(RF));

					_tcsncpy_s(RF.sErrMsg, TEXT("错误，非法的消息包"), CountArray(RF.sErrMsg));

					this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

					return true;
				}

				PSubCSRegisterReq_RegisterSMS pRegSMS = (PSubCSRegisterReq_RegisterSMS)pvData;

				if (this->m_pSMSServer != NULL)
				{
					if (this->m_pSMSServer->IsOnline())
					{
						SubCSRegisterRep_RegisterFailure RF;
						ZeroMemory(&RF, sizeof(RF));

						_tcsncpy_s(RF.sErrMsg, TEXT("已经存在相同标识的短信服务器，短信服务器注册失败"), CountArray(RF.sErrMsg));

						this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

						return true;
					}
				}
				else
				{
					this->m_pSMSServer = GNew SMSServer();
				}

				this->m_pSMSServer->OnRegister(pRegSMS, pBindParameter);
			}
			else
			{
				SubCSRegisterRep_RegisterFailure RF;
				ZeroMemory(&RF, sizeof(RF));

				_tcsncpy_s(RF.sErrMsg, TEXT("无效类型，服务器注册失败"), CountArray(RF.sErrMsg));

				this->SendMessage(pBindParameter->uSocketId, MainId_CS_Register, SubId_CS_Register_Rep_RegisterFailure, &RF, sizeof(RF));

				return true;
			}

			return true;
		}
	}

	return false;
}

void FrameService::BroadcastGameServers(uint uServerId)
{
	SubCSGameList_Notice_GameInfo rep = { 0 };

	if (IsValidServerId(uServerId) == false)
	{
		rep.cbType = ListInsertType_Begin;
		this->BroadcastLoginServerMessage(0, MainId_CS_GameList, SubId_CS_GameList_Notice_GameInfo, &rep, sizeof(rep));

		//广播所有
		for (auto iter = this->m_mapGameServers.begin(); iter != this->m_mapGameServers.end(); iter++)
		{
			GameServer* pGameServer = (GameServer *)(iter->second);

			if (pGameServer->IsOnline() == false) continue;

			pGameServer->FillGameInfoMessage(&rep);
			rep.cbType = ListInsertType_Insert;

			this->BroadcastLoginServerMessage(0, MainId_CS_GameList, SubId_CS_GameList_Notice_GameInfo, &rep, sizeof(rep));
		}

		ZeroMemory(&rep, sizeof(rep));
		rep.cbType = ListInsertType_End;

		this->BroadcastLoginServerMessage(0, MainId_CS_GameList, SubId_CS_GameList_Notice_GameInfo, &rep, sizeof(rep));
	}
	else
	{
		auto iter = this->m_mapGameServers.find(uServerId);

		if (iter != this->m_mapGameServers.end())
		{
			GameServer* pGameServer = (GameServer*)(iter->second);

			if (pGameServer->IsOnline())
			{
				pGameServer->FillGameInfoMessage(&rep);
				rep.cbType = ListInsertType_Insert;

				this->BroadcastLoginServerMessage(0, MainId_CS_GameList, SubId_CS_GameList_Notice_GameInfo, &rep, sizeof(rep));
				return;
			}
		}

		rep.cbType = ListInsertType_Remove;
		rep.usKindId = 0;
		rep.uServerId = uServerId;

		this->BroadcastLoginServerMessage(0, MainId_CS_GameList, SubId_CS_GameList_Notice_GameInfo, &rep, sizeof(rep));
	}
}

bool FrameService::BroadcastGameServerMessage(ushort usServerKind, uint uServerId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	if (IsValidServerId(uServerId))
	{
		auto iter = this->m_mapGameServers.find(uServerId);

		if (iter != this->m_mapGameServers.end())
		{
			return iter->second->SendMessage(usMainId, usSubId, pvData, usDataSize);
		}

		return false;
	}
	else
	{
		for (auto iter = this->m_mapGameServers.begin(); iter != this->m_mapGameServers.end(); iter++)
		{
			if (iter->second->IsOnline() == false) continue;

			if (IsValidGameKind(usServerKind) && iter->second->IsSameKind(usServerKind) == false) continue;
			
			iter->second->SendMessage(usMainId, usSubId, pvData, usDataSize);
		}
	}

	return true;
}

bool FrameService::BroadcastLoginServerMessage(uint uServerId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	if (IsValidServerId(uServerId))
	{
		auto iter = this->m_mapLoginServers.find(uServerId);

		if (iter != this->m_mapLoginServers.end())
		{
			return iter->second->SendMessage(usMainId, usSubId, pvData, usDataSize);
		}

		return false;
	}
	else
	{
		for (auto iter = this->m_mapLoginServers.begin(); iter != this->m_mapLoginServers.end(); iter++)
		{
			if (iter->second->IsOnline() == false) continue;

			iter->second->SendMessage(usMainId, usSubId, pvData, usDataSize);
		}
	}

	return true;
}

bool FrameService::BroadcastSMSServerMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	SMSServer* pSMSServer = this->GetSMSServer();

	if (pSMSServer == NULL || pSMSServer->IsOnline() == false)
	{
		ErrorLog(TEXT("发送短信失败，短信服务器不存在"));
		return false;
	}

	return pSMSServer->SendMessage(usMainId, usSubId, pvData, usDataSize);
}