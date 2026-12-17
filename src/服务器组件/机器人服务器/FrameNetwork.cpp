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

	if (ListenerId != 0)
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

	pBindParameter->OnLink(uSocketId, ListenerId, ConnectionId, 0, 0);

	uint uRobotId = RobotManager::GetInstance()->ConnIdToRobotId(ConnectionId);

	Robot* pRobot = RobotManager::GetInstance()->GetRobot(uRobotId);

	pRobot->OnConnect(ConnectionId, pBindParameter);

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

	uint uRobotId = RobotManager::GetInstance()->ConnIdToRobotId(ConnectionId);

	Robot* pRobot = RobotManager::GetInstance()->GetRobot(uRobotId);

	pRobot->OnDisconnect(ConnectionId);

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

	try
	{
		uint uRobotId = RobotManager::GetInstance()->ConnIdToRobotId(ConnectionId);

		Robot* pRobot = RobotManager::GetInstance()->GetRobot(uRobotId);

		bRet = pRobot->OnMessage(ConnectionId, usMainId, usSubId, pvData, usDataSize);
	}
	catch (int nError)
	{
		switch (nError)
		{
		case Error_UnHandle:
			{
				Warn3Log(TEXT("警告：服务器消息未处理：[%d-%d] 大小：%d！"), usMainId, usSubId, usDataSize);
			}
			break;
		default:
			{
				FatalLog(TEXT("警告：服务器未知异常[%d]，消息：[%d-%d] 大小：%d！"), nError, usMainId, usSubId, usDataSize);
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

bool FrameService::SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return NetworkEngine->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize);
}