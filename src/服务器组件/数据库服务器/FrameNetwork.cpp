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

	return false;
}

void FrameService::OnNetworkShutEvent(uint uSocketId, uint nReason, uint uErrCode)
{
	PBindParameter pBindParameter = this->GetBindParameter(uSocketId, true);

	if (pBindParameter == NULL)
	{
		return;
	}

	return;
}

bool FrameService::OnNetworkReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex)
{
	return false;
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

		SubCSRegisterReq_RegisterSMS req;
		ZeroMemory(&req, sizeof(req));

		req.cbServerKind = SK_SMSServer;
		_tcsncpy_s(req.sServerName, this->m_GameRuntimeConfig.sName, sizeof(req.sServerName));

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
			InfoLog(TEXT("短信服务器注册成功..."));

			this->m_CenterServer.OnRegisterSuccess(pBindParameter);
		}
		break;
	case SubId_CS_Register_Rep_RegisterFailure:
		{
			PSubCSRegisterRep_RegisterFailure pRep = (PSubCSRegisterRep_RegisterFailure)pvData;

			ErrorLog(TEXT("短信服务器注册失败[%s]..."), pRep->sErrMsg);
		}
		break;
	}

	return true;
}

bool FrameService::SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return NetworkEngine->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize);
}

bool FrameService::SendCenterMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return this->m_CenterServer.SendMessage(usMainId, usSubId, pvData, usDataSize);
}