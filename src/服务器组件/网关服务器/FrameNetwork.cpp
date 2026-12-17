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

	if (ListenerId >= ListenerMax_Gate)
	{
		ErrorLog(L"获取BindParameter异常，索引[%d]不正确", ListenerId);
		return NULL;
	}

	if (ConnectionId >= ConnectionMax_Gate)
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

uint FrameService::GetMasterSocketId()
{
	return this->m_BindParameters[0][DefaultConnectionIdCenter].uSocketId;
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

	this->AddWaitAuthenSocket(uSocketId);

	return true;
}

void FrameService::OnNetworkShutEvent(uint uSocketId, uint nReason, uint uErrCode)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL)
	{
		return;
	}

	wchar sIP[IPLen];
	ConvertIpAddress(pBindParameter->uRemoteAddr, sIP);

	if (pBindParameter->HasLogin())
	{
		//通知玩家下线
		SubGateNotice_NetworkShut networkShut;
		networkShut.uNetSocketId = pBindParameter->uSocketId;
		networkShut.uUserId = pBindParameter->uUserId;

		this->SendMasterMessage(MainId_Gate_Notice, SubId_Gate_Notice_NetworkShut, &networkShut, sizeof(networkShut), NULL);
	}

	this->DelWaitAuthenSocket(pBindParameter->uSocketId);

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
		if (this->m_cbMasterType == MasterType_LoginServer)
		{
			bRet = OnUserNetworkMessageLogin(pBindParameter, usMainId, usSubId, pvData, usDataSize);
		}
		else if (this->m_cbMasterType == MasterType_GameServer)
		{
			bRet = OnUserNetworkMessageGame(pBindParameter, usMainId, usSubId, pvData, usDataSize);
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
		InfoLog(TEXT("主服务器连接成功..."));

		SubGateRegisterReq_Register req;
		ZeroMemory(&req, sizeof(req));

		req.usGateId = this->m_StartConfig.usGateId;
		_tcsncpy_s(req.sAddress, this->m_StartConfig.sAddress, sizeof(req.sAddress));

		pBindParameter->OnLink(uSocketId, ListenerId, ConnectionId, 0, 0);

		this->SendMasterMessage(MainId_Gate_Register, SubId_Gate_Register_Req_Register, &req, sizeof(req), NULL);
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
		if (this->m_cbMasterType != 0)
		{
			TimerEngine->KillTimer(TimerId_CheckAuthConnection);
			//this->ShutAllConnetion();
			NetworkEngine->StopListener(DefaultListenIdGate);
		}
		
		this->m_cbMasterType = 0;

		if (this->m_bService)
		{
			//重新连接
			TimerEngine->SetTimer(TimerId_ConnectCenter, TimerTime_ReConnectCenter, 1);
			
			//错误提示
			if (bHasBind)
			{
				ErrorLog(TEXT("主服务器连接中断，稍后将会再次尝试..."));
			}
			else
			{
				ErrorLog(TEXT("连接主服务器失败，稍后将进行重连..."));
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
		bool bRet = false;

		try
		{
			switch (usMainId)
			{
			case MainId_Gate_Register:
				{
					bRet = this->OnSocketRegisterMessage(pBindParameter, usSubId, pvData, usDataSize);
				}
				break;
			case MainId_Gate_Notice:
				{
					bRet = this->OnSocketNoticeMessage(pBindParameter, usSubId, pvData, usDataSize);
				}
				break;
			case MainId_Gate_NetMessage:
				{
					bRet = this->OnSocketNetMessage(pBindParameter, usSubId, pvData, usDataSize);
				}
				break;
			}
		}
		catch (int nError)
		{
			switch (nError)
			{
			case Error_UnRegistered:
				{
					Warn3Log(TEXT("警告：主服务器尚未注册，发送了非注册消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
				}
				break;
			case Error_UnHandle:
				{
					Warn3Log(TEXT("警告：主服务器消息未处理：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
				}
				break;
			default:
				{
					FatalLog(TEXT("警告：主服务器未知异常[%d]，消息：[%d-%d] 大小：%d！"), nError, usMainId, usSubId, usDataSize);
				}
			}

			bRet = true;
		}
		catch (...)
		{
			FatalLog(TEXT("警告：主服务器消息处理出现异常，请检查代码，消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
			bRet = true;
		}

		if (bRet == false)
		{
			ErrorLog(TEXT("警告：主服务器消息处理 return false, 请检查代码，消息：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
		}

		return true;
	}

	return false;
}


bool FrameService::OnSocketRegisterMessage(PBindParameter pBindParameter, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	if (pBindParameter->HasLogin())
	{
		ErrorLog(TEXT("网关已经注册，重复收到注册成功消息！"));
		return false;
	}

	switch (usSubId)
	{
	case SubId_Gate_Register_Rep_RegisterSuccess:
		{
			if (usDataSize != sizeof(SubGateRegisterRep_RegisterSuccess))
			{
				ErrorLog(TEXT("网关注册失败，回复消息大小不正确！"));
				return false;
			}

			PSubGateRegisterRep_RegisterSuccess pRegister = (PSubGateRegisterRep_RegisterSuccess)pvData;

			this->m_cbMasterType = pRegister->cbMasterType;

			this->m_GameRuntimeConfig.usGateListenLimit = pRegister->usListenLimit;
			this->m_GameRuntimeConfig.usGateListenPort = pRegister->usListenPort;

			switch (this->m_cbMasterType)
			{
			case MasterType_LoginServer:
				{
					_snwprintf_s(this->m_GameRuntimeConfig.sName, NameLen, TEXT("登录 %s[%d:%d]"), pRegister->sMasterName, pRegister->usListenPort, this->m_StartConfig.usGateId);
				}
				break;
			case MasterType_GameServer:
				{
					_snwprintf_s(this->m_GameRuntimeConfig.sName, NameLen, TEXT("游戏 %s[%d:%d]"), pRegister->sMasterName, pRegister->usListenPort, this->m_StartConfig.usGateId);
				}
				break;
			}

			pBindParameter->OnLoginSuccess(NULL, 1);

			NetworkEngine->StartListener(DefaultListenIdGate, this->m_GameRuntimeConfig.usGateListenPort, this->m_GameRuntimeConfig.usGateListenLimit);
			TimerEngine->SetTimer(TimerId_CheckAuthConnection, TimerTime_CheckAuthConnection, -1);

			this->UpdateWindowName();

			InfoLog(TEXT("主服务器[%s]注册成功"), pRegister->sMasterName);
		}
		break;
	case SubId_Gate_Register_Rep_RegisterFailure:
		{
			if (usDataSize != sizeof(SubGateRegisterRep_RegisterFailure))
			{
				ErrorLog(TEXT("网关注册失败，回复消息大小不正确！"));
				return false;
			}

			auto pRegister = (PSubGateRegisterRep_RegisterFailure)pvData;

			ErrorLog(TEXT("网关注册失败，%s"), pRegister->sErrMsg);
		}
		break;
	default:
		{
			return false;
		}
	}

	return true;
}


bool FrameService::OnSocketNoticeMessage(PBindParameter pBindParameter, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_Gate_Notice_NetworkShut:
		{
			if (usDataSize != sizeof(SubGateNotice_NetworkShut))
			{
				ErrorLog(TEXT("网络消息失败，消息大小不一致"));
				return false;
			}

			PSubGateNotice_NetworkShut pNetworkShut = (PSubGateNotice_NetworkShut)pvData;

			PBindParameter pBindParameter = this->GetBindParameter(pNetworkShut->uNetSocketId, true);

			if (pBindParameter == NULL)
			{
				return false;
			}

			NetworkEngine->Disconnect(pBindParameter->uSocketId);
		}
		break;
	case SubId_Gate_Notice_NetBatchId:
		{
			if (usDataSize != sizeof(SubGateNotice_NetBatchId))
			{
				ErrorLog(TEXT("网络消息失败，消息大小不一致"));
				return false;
			}

			PSubGateNotice_NetBatchId pNetBatchId = (PSubGateNotice_NetBatchId)pvData;

			PBindParameter pBindParameter = this->GetBindParameter(pNetBatchId->uNetSocketId, true);

			if (pBindParameter == NULL)
			{
				return false;
			}

			NetworkEngine->SetBatchEnable(pBindParameter->uSocketId, pNetBatchId->uBatchId, pNetBatchId->cbEnable);
		}
		break;
	}
	return true;
}

bool FrameService::OnSocketNetMessage(PBindParameter pBindParameter, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_Gate_NetMessage_Message:
		{
			if (usDataSize < sizeof(SubGateNetMessage_Message))
			{
				ErrorLog(TEXT("网络消息失败，消息大小不一致"));
				return false;
			}

			PSubGateNetMessage_Message pMessage = (PSubGateNetMessage_Message)pvData;

			if (usDataSize != (sizeof(SubGateNetMessage_Message) + pMessage->usDataSize))
			{
				ErrorLog(TEXT("网络消息失败1，消息[%d][%d]大小不一致"), pMessage->usMainId, pMessage->usSubId);
				return false;
			}

			switch (this->m_cbMasterType)
			{
			case MasterType_LoginServer:
				this->OnLoginServerNetMessage(pBindParameter, pMessage);
				break;
			case MasterType_GameServer:
				this->OnGameServerNetMessage(pBindParameter, pMessage);
				break;
			}
		}
		break;
	default:
		return false;
	}

	return true;
}



bool FrameService::SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return NetworkEngine->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize);
}

void FrameService::AddWaitAuthenSocket(uint uSocketId)
{
	UseConnectionId(uSocketId);

	auto iter = this->m_mapWaitingAuth.find(ConnectionId);

	if (iter == this->m_mapWaitingAuth.end())
	{
		this->m_mapWaitingAuth[ConnectionId] = uSocketId;
	}
}

void FrameService::DelWaitAuthenSocket(uint uSocketId)
{
	UseConnectionId(uSocketId);

	auto iter = this->m_mapWaitingAuth.find(ConnectionId);

	if (iter != this->m_mapWaitingAuth.end())
	{
		this->m_mapWaitingAuth.erase(ConnectionId);
	}
}

void FrameService::RefreshWaitAuthenSocket()
{
	auto iterTemp = this->m_mapWaitingAuth.begin();

	uint64 u64TickCurrnet = GetTickCount64R();

	for (auto iter = this->m_mapWaitingAuth.begin(); iter != this->m_mapWaitingAuth.end();)
	{
		iterTemp = iter;
		iter++;

		PBindParameter pBindParameter = GetBindParameter(iterTemp->second, true);

		if (pBindParameter == NULL)
		{
			ErrorLog(TEXT("严重的程序BUG，检查等待认证连接异常，连接已经无效"));
			this->m_mapWaitingAuth.erase(iterTemp);
		}
		else
		{
			if ((u64TickCurrnet - pBindParameter->u64LinkTick) >= 60000)
			{
				NetworkEngine->Disconnect(iterTemp->second);
				this->m_mapWaitingAuth.erase(iterTemp);
			}
		}
	}
}

void FrameService::SendLoginFailure(uint uSocketId, byte cbMasterType, wchar * sMessage)
{
	if (cbMasterType == MasterType_LoginServer)
	{
		wchar sErrMessage[ErrMsgLen] = { 0 };
		wcsncpy_s(sErrMessage, sMessage, ErrMsgLen);
		NetworkEngine->SendData(uSocketId, MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, &sErrMessage, sizeof(sErrMessage));
	}
	else if (cbMasterType == MasterType_GameServer)
	{
		wchar sErrMessage[ErrMsgLen] = { 0 };
		wcsncpy_s(sErrMessage, sMessage, ErrMsgLen);
		NetworkEngine->SendData(uSocketId, MainId_GS_Login, SubId_GS_Login_Rep_LoginFailure, &sErrMessage, sizeof(sErrMessage));
	}
}

bool FrameService::SendMasterMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter)
{
	byte cbBuffer[MsgPacketSize];

	if (usDataSize > 7000)
	{
		ErrorLog(TEXT("消息[%d-%d-%d]发送失败，大小超过限制。"), usMainId, usSubId, usDataSize);
		return false;
	}

	uint uSocketId = this->GetMasterSocketId();

	if (uSocketId == 0)
	{
		ErrorLog(TEXT("消息[%d-%d-%d]发送失败，主服务器连接尚未绑定。"), usMainId, usSubId, usDataSize);
		return false;
	}

	if (pBindParameter == NULL)
	{
		return NetworkEngine->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize);
	}
	else
	{
		PSubGateNetMessage_Message pMessage = (PSubGateNetMessage_Message)cbBuffer;
		pMessage->uBatchId = 0;
		pMessage->uNetSocketId = pBindParameter->uSocketId;
		pMessage->uNetIP = pBindParameter->uRemoteAddr;
		pMessage->uUserId = pBindParameter->uUserId;
		pMessage->usMainId = usMainId;
		pMessage->usSubId = usSubId;
		pMessage->usDataSize = usDataSize;
		pMessage->uSendIndex = 0;
		pMessage->uRecvIndex = 0;

		if (pvData != NULL && usDataSize != 0)
		{
			CopyMemory(pMessage + 1, pvData, usDataSize);
		}

		return NetworkEngine->SendData(uSocketId, MainId_Gate_NetMessage, SubId_Gate_NetMessage_Message, pMessage, sizeof(SubGateNetMessage_Message) + usDataSize);
	}
}