#include "stdafx.h"



CenterServer::CenterServer()
{
	this->m_pBindParameter = NULL;
	this->SetConnectionStatus(CS_Invalid);
}

CenterServer::~CenterServer()
{

}

void CenterServer::OnLink(PBindParameter pBindParameter)
{
	this->m_pBindParameter = pBindParameter;

	this->SetConnectionStatus(CS_Online);

	pBindParameter->OnLoginSuccess(this);
}

void CenterServer::OnShut()
{
	this->m_pBindParameter = NULL;

	this->SetConnectionStatus(CS_Offline);
}

void CenterServer::OnRegisterSuccess(PBindParameter pBindParameter)
{
	this->OnLink(pBindParameter);
}

bool CenterServer::SendMessage(ushort usMainId, ushort usSubId, pvoid pvData/* = NULL*/, ushort usDataSize/* = 0*/)
{
	if (this->IsOnline())
	{
		return PFrameService->SendMessage(this->m_pBindParameter->uSocketId, usMainId, usSubId, pvData, usDataSize);
	}

	return false;
}

bool CenterServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = true;

	switch (usMainId)
	{
	case MainId_CS_GameLoginMessage:
		{
			bSuccess = this->OnCenterGameLoginMessage(usSubId, pvData, usDataSize);
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}

bool CenterServer::OnCenterGameLoginMessage(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
// 	case SubId_CS_GameLoginMessage_L2G_UserAuthInfo:
// 		{
// 			if (usDataSize != sizeof(SubCSGameLoginMessageL2G_UserAuthInfo))
// 			{
// 				ErrorLog(TEXT("登录-游戏消息[%d]错误，消息大小[%d]不正确！"), usSubId, usDataSize);
// 				return true;
// 			}
// 
// 			PSubCSGameLoginMessageL2G_UserAuthInfo pAuth = (PSubCSGameLoginMessageL2G_UserAuthInfo)pvData;
// 
// 			AuthInfo info = { 0 };
// 
// 			info.uRoleId = pAuth->authInfo.base.uUserId;
// 			info.cbForbidLogin = pAuth->authInfo.base.cbForbidLogin;
// 			CopyMemory(info.sMachineId, pAuth->authInfo.base.sMachineId, sizeof(info.sMachineId));
// 			CopyMemory(info.cbGameKey, pAuth->authInfo.cbGameKey, sizeof(info.cbGameKey));
// 			info.u64GameKeyOutOfDate = pAuth->authInfo.base.u64OutOfDate;
// 
// 			Debug2Log(TEXT("玩家[%d]请求更新认证信息."), info.uRoleId);
// 			//通知加载角色数据
// 			GameUnitManager::GetInstance()->OnRoleAuthUpdate(&info);
// 		}
// 		break;
	}

	return true;
}