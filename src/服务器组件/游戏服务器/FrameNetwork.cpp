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

	if (ListenerId >= ListenerMax_Login)
	{
		ErrorLog(L"获取BindParameter异常，索引[%d]不正确", ListenerId);
		return NULL;
	}

	if (ConnectionId >= ConnectionMax_Login)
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
		GateServer* pServer = (GateServer*)pBindParameter->pvBindData;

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

	try
	{
		if (pBindParameter->HasLogin() == false)
		{
			if (usMainId != MainId_Gate_Register)
			{
				throw Error_UnRegistered;
			}
			else
			{
				bRet = this->OnNetworkGateRegister(usSubId, pvData, usDataSize, pBindParameter);
			}
		}
		else
		{
			GateServer * pServer = (GateServer*)pBindParameter->pvBindData;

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
				Warn3Log(TEXT("警告：网关消息未处理：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
			}
			break;
		default:
			{
				FatalLog(TEXT("警告：网关未知异常[%d]，消息：[%d-%d] 大小：%d！"), nError, usMainId, usSubId, usDataSize);
			}
		}

		bRet = true;
	}
	catch (...)
	{
		FatalLog(TEXT("警告：消息处理出现异常，请检查代码，消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
		bRet = true;
	}

	if (bRet == false)
	{
		ErrorLog(TEXT("警告：消息处理 return false, 请检查代码，消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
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

	if (ConnectionId == DefaultConnectionIdCenter)
	{
		if (this->m_CenterServer.IsOnline())
		{
			//异常
			ErrorLog(TEXT("中心服务器连接异常，已经在线，但是再次收到在线消息。"));
			return false;
		}

		InfoLog(TEXT("中心服务器连接成功..."));

		SubCSRegisterReq_RegisterGame req;
		ZeroMemory(&req, sizeof(req));

		req.cbServerKind = SK_GameServer;
		_tcsncpy_s(req.sServerName, this->m_GameRuntimeConfig.sName, sizeof(req.sServerName));
		req.usGameKind = this->m_GameServerRule.usKindId;
		req.uServerId = this->m_GameServerRule.uServerId;

		req.uOnlineCount = 0;
		req.uOnlineLimit = this->m_GameRuntimeConfig.usGateListenLimit;
		req.usListenPort = this->m_GameRuntimeConfig.usGateListenPort;

		this->SendMessage(uSocketId, MainId_CS_Register, SubId_CS_Register_Req_Register, &req, sizeof(req));

		pBindParameter->OnLink(uSocketId, ListenerId, ConnectionId, 0, 0);
	}
	else
	{
		return false;
	}
	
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

	if (ConnectionId == DefaultConnectionIdCenter)
	{
		this->m_CenterServer.OnShut();

		if (this->m_bService)
		{
			//重新连接
			TimerEngine->SetTimer(TimerId_ConnectCenter, TimerTime_ReConnectCenter, 1);

			//错误提示
			if (bHasBind)
			{
				ErrorLog(TEXT("中心服务器连接中断，稍后将会再次尝试..."));
			}
			else
			{
				ErrorLog(TEXT("连接中心服务器失败，稍后将进行重连..."));
			}
		}
	}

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

	bool bRet = false;

	if (ConnectionId == DefaultConnectionIdCenter)
	{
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
					bRet = this->OnSocketCenterRegister(usSubId, pvData, usDataSize, pBindParameter);
				}
			}
			else
			{
				CenterServer* pServer = (CenterServer*)pBindParameter->pvBindData;

				bRet = pServer->OnNetworkMessage(usMainId, usSubId, pvData, usDataSize);
			}
		}
		catch (int nError)
		{
			switch (nError)
			{
			case Error_UnRegistered:
				{
					Warn3Log(TEXT("警告：中心服务器尚未注册，发送了非注册消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
				}
				break;
			case Error_UnHandle:
				{
					Warn3Log(TEXT("警告：中心服务器消息未处理：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
				}
				break;
			default:
				{
					FatalLog(TEXT("警告：中心服务器未知异常[%d]，消息：[%d-%d] 大小：%d！"), nError, usMainId, usSubId, usDataSize);
				}
			}

			bRet = true;
		}
		catch (...)
		{
			FatalLog(TEXT("警告：中心服务器消息处理出现异常，请检查代码，消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
			bRet = true;
		}

		if (bRet == false)
		{
			ErrorLog(TEXT("警告：中心服务器消息处理 return false, 请检查代码，消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
		}

		return true;
	}

	return false;
}

bool FrameService::OnSocketCenterRegister(ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter)
{
	switch (usSubId)
	{
	case SubId_CS_Register_Rep_RegisterSuccess:
		{
			InfoLog(TEXT("游戏服务器注册成功..."));

			this->m_CenterServer.OnRegisterSuccess(pBindParameter);
		}
		break;
	case SubId_CS_Register_Rep_RegisterFailure:
		{
			PSubCSRegisterRep_RegisterFailure pRep = (PSubCSRegisterRep_RegisterFailure)pvData;

			ErrorLog(TEXT("游戏服务器注册失败[%s]..."), pRep->sErrMsg);
		}
		break;
	}

	return true;
}

bool FrameService::OnNetworkGateRegister(ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter)
{
	switch (usSubId)
	{
	case SubId_Gate_Register_Req_Register:
		{
			SubGateRegisterRep_RegisterFailure repErr;
			ZeroMemory(&repErr, sizeof(repErr));

			if (usDataSize != sizeof(SubGateRegisterReq_Register))
			{
				_tcsncpy_s(repErr.sErrMsg, TEXT("错误，非法的消息包"), CountArray(repErr.sErrMsg));

				this->SendMessage(pBindParameter->uSocketId, MainId_Gate_Register, SubId_Gate_Register_Rep_RegisterFailure, &repErr, sizeof(repErr));

				return true;
			}

			PSubGateRegisterReq_Register pReq = (PSubGateRegisterReq_Register)pvData;

			auto iter = this->m_mapGateServers.find(pReq->usGateId);

			if (iter != this->m_mapGateServers.end())
			{
				if (iter->second->IsOnline())
				{
					_tcsncpy_s(repErr.sErrMsg, TEXT("已经存在相同标识的网关服务器，注册失败！"), CountArray(repErr.sErrMsg));

					this->SendMessage(pBindParameter->uSocketId, MainId_Gate_Register, SubId_Gate_Register_Rep_RegisterFailure, &repErr, sizeof(repErr));

					return true;
				}
			}
			else
			{
				GateServer* pTemp = GNew GateServer();

				if (pTemp == NULL)
				{
					_tcsncpy_s(repErr.sErrMsg, TEXT("网关模块内存分配失败，注册失败"), CountArray(repErr.sErrMsg));

					this->SendMessage(pBindParameter->uSocketId, MainId_Gate_Register, SubId_Gate_Register_Rep_RegisterFailure, &repErr, sizeof(repErr));

					return true;
				}

				this->m_mapGateServers[pReq->usGateId] = pTemp;
			}

			this->m_mapGateServers[pReq->usGateId]->OnRegister(pReq, pBindParameter);

			return true;
		}
	}

	return false;
}

bool FrameService::SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return NetworkEngine->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize);
}

bool FrameService::SendUserMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo, byte cbBatch, uint uBatchId)
{
	byte cbBuffer[MsgPacketSize];

	if (usDataSize > 7000)
	{
		ErrorLog(TEXT("消息[%d-%d-%d]发送失败，大小超过限制。"), usMainId, usSubId, usDataSize);
		return false;
	}

	if (pConnInfo->uGateSocket == 0) return false;

	PSubGateNetMessage_Message pMessage = (PSubGateNetMessage_Message)cbBuffer;

	pMessage->uNetSocketId = pConnInfo->uUserSocket;
	pMessage->uNetIP = pConnInfo->uUserAddress;
	pMessage->uUserId = pConnInfo->uUserId;
	pMessage->uBatchId = uBatchId;															//广播Id
	pMessage->usMainId = usMainId;															//主Id
	pMessage->usSubId = usSubId;															//子Id
	pMessage->uSendIndex = 0;															//发送索引
	pMessage->uRecvIndex = 0;															//接收索引
	pMessage->usDataSize = usDataSize;															//消息大小

	if (usDataSize > 0)
	{
		CopyMemory(pMessage + 1, pvData, usDataSize);
	}

	this->SendMessage(pConnInfo->uGateSocket, MainId_Gate_NetMessage, SubId_Gate_NetMessage_Message, pMessage, usDataSize + sizeof(SubGateNetMessage_Message));

	return true;
}

bool FrameService::SendUserMessage(ushort usMainId, ushort usSubId, wchar* sMessage, PConnInfo pConnInfo)
{
	wchar sMessageTemp[512] = { 0 };

	wcsncpy_s(sMessageTemp, sMessage, 512);

	ushort usDataSize = (ushort)wcsnlen(sMessageTemp, 512) * 2;

	return this->SendUserMessage(usMainId, usSubId, (pvoid)sMessageTemp, usDataSize, pConnInfo);
}

bool FrameService::SendUserMessage(ushort usMainId, ushort usSubId, wchar* sMessage, GameUser* pUser)
{
	PConnInfo pConnInfo = pUser->GetConnInfo();

	return this->SendUserMessage(usMainId, usSubId, sMessage, pConnInfo);
}

bool FrameService::SendUserMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, GameUser* pUser)
{
	PConnInfo pConnInfo = pUser->GetConnInfo();

	return this->SendUserMessage(usMainId, usSubId, pvData, usDataSize, pConnInfo);
}

bool FrameService::SendCenterMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return this->m_CenterServer.SendMessage(usMainId, usSubId, pvData, usDataSize);
}

void FrameService::InsertGateUser(uint uSocketId, GameUser* pUser)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL || pBindParameter->HasLogin() == false)
	{
		ErrorLog(TEXT("获取网关连接信息异常，未找到连接信息."));
		return;
	}

	GateServer* pServer = (GateServer*)pBindParameter->pvBindData;

	pServer->InsertUser(pUser);
}

void FrameService::RemoveGateUser(uint uSocketId, GameUser* pUser)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL || pBindParameter->HasLogin() == false)
	{
		ErrorLog(TEXT("获取网关连接信息异常，未找到连接信息."));
		return;
	}

	GateServer* pServer = (GateServer*)pBindParameter->pvBindData;

	pServer->RemoveUser(pUser);
}

bool FrameService::BroadcastGateServerMessage(ushort usMainId, ushort usSubId, wchar * sMessage, uint uBatchId)
{
	wchar sMessageTemp[512] = { 0 };

	wcsncpy_s(sMessageTemp, sMessage, 512);

	ushort usDataSize = (ushort)wcsnlen(sMessageTemp, 512) * 2;

	return this->BroadcastGateServerMessage(usMainId, usSubId, (pvoid)sMessageTemp, usDataSize, uBatchId);
}

bool FrameService::BroadcastGateServerMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId)
{
	byte cbBuffer[MsgPacketSize];

	if (usDataSize > 7000)
	{
		ErrorLog(TEXT("消息[%d-%d-%d]发送失败，大小超过限制。"), usMainId, usSubId, usDataSize);
		return false;
	}

	uint uSocketId = MakeBatchSocketId(DefaultListenIdGame);

	PSubGateNetMessage_Message pMessage = (PSubGateNetMessage_Message)cbBuffer;

	pMessage->uNetSocketId = 0;
	pMessage->uNetIP = 0;
	pMessage->uUserId = 0;
	pMessage->uBatchId = uBatchId;														//广播Id
	pMessage->usMainId = usMainId;														//主Id
	pMessage->usSubId = usSubId;														//子Id
	pMessage->uSendIndex = 0;															//发送索引
	pMessage->uRecvIndex = 0;															//接收索引
	pMessage->usDataSize = usDataSize;															//消息大小

	if (usDataSize > 0)
	{
		CopyMemory(pMessage + 1, pvData, usDataSize);
	}

	return NetworkEngine->SendData(uSocketId, MainId_Gate_NetMessage, SubId_Gate_NetMessage_Message, pMessage, usDataSize + sizeof(SubGateNetMessage_Message), BatchIdAll);
}