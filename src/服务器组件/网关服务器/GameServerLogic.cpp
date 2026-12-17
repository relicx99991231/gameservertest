#include "stdafx.h"

bool FrameService::OnGameServerNetMessage(PBindParameter pBindParameter, PSubGateNetMessage_Message pMessage)
{
	if (pMessage->uBatchId == 0)
	{
		PBindParameter pBindParameter = this->GetBindParameter(pMessage->uNetSocketId, true);

		if (pBindParameter == NULL)
		{
			return false;
		}

		if (pMessage->usMainId == MainId_GS_Login && pMessage->usSubId == SubId_GS_Login_Rep_LoginSuccess)
		{
			if (pBindParameter->HasLogin())
			{
				Warn1Log(TEXT("玩家[%d]重复登录，新玩家Id[%d]"), pBindParameter->uUserId, pMessage->uUserId);
			}

			pBindParameter->OnLoginSuccess(NULL, pMessage->uUserId);

			this->DelWaitAuthenSocket(pBindParameter->uSocketId);
		}

		if (pMessage->usMainId == MainId_GS_Login &&
			(pMessage->usSubId == SubId_GS_Login_Rep_LoginFailure ||
				pMessage->usSubId == SubId_GS_Login_Rep_AuthInvalidate))
		{
			pBindParameter->OnLoginFailure();
		}

		if (pMessage->uUserId != pBindParameter->uUserId)
		{
			Warn1Log(TEXT("网络消息失败3，消息[%d][%d] 已经不是同一玩家[%d-%d]"), pMessage->usMainId, pMessage->usSubId, pBindParameter->uUserId, pMessage->uUserId);
			return false;
		}

		if (pMessage->usDataSize > 0)
		{
			NetworkEngine->SendData(pBindParameter->uSocketId, pMessage->usMainId, pMessage->usSubId, pMessage + 1, pMessage->usDataSize);
		}
		else
		{
			NetworkEngine->SendData(pBindParameter->uSocketId, pMessage->usMainId, pMessage->usSubId, NULL, 0);
		}

		if (pMessage->usMainId == MainId_GS_Login && 
			pMessage->usSubId == SubId_GS_Login_Rep_LoginOtherPlace)
		{
			NetworkEngine->Disconnect(pBindParameter->uSocketId);
		}

		if (pMessage->usMainId == MainId_GS_Login &&
			pMessage->usSubId == SubId_GS_Login_Rep_AuthInvalidate)
		{
			NetworkEngine->Disconnect(pBindParameter->uSocketId);
		}

		if (pMessage->usMainId == MainId_GS_Login && pMessage->usSubId == SubId_GS_Login_Rep_RoleLogout)
		{
			NetworkEngine->Disconnect(pBindParameter->uSocketId);
		}
	}
	else
	{
		uint uBatchSocketId = MakeBatchSocketId(DefaultListenIdGate);

		if (pMessage->usDataSize > 0)
		{
			NetworkEngine->SendData(uBatchSocketId, pMessage->usMainId, pMessage->usSubId, pMessage + 1, pMessage->usDataSize, pMessage->uBatchId);
		}
		else
		{
			NetworkEngine->SendData(uBatchSocketId, pMessage->usMainId, pMessage->usSubId, NULL, 0, pMessage->uBatchId);
		}
	}

	return true;
}

bool FrameService::OnUserNetworkMessageGame(PBindParameter pBindParameter, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	if (pBindParameter->HasLogin() == false)
	{
		//尚未登录
		if (usMainId != MainId_GS_Login)
		{
			return false;
		}

		if (pBindParameter->IsLogining() && usSubId == SubId_GS_Login_Req_Login)
		{
			Warn3Log(TEXT("检测到重复登录，忽略本次登录消息！"));
			return true;
		}

		if (usSubId == SubId_GS_Login_Req_Login)
		{
			pBindParameter->OnLogining();
		}

		if (usSubId == SubId_GS_Login_Req_Logout)
		{
			//尚未登录，不能请求注销
			this->SendLoginFailure(pBindParameter->uSocketId, this->m_cbMasterType, TEXT("检测到未登录注销，请关闭客户端重新打开！"));
			return false;
		}
	}
	else
	{
		//已经登录
		if (usMainId == MainId_GS_Login && usSubId == SubId_GS_Login_Req_Login)
		{
			this->SendLoginFailure(pBindParameter->uSocketId, this->m_cbMasterType, TEXT("检测到重复登录，请关闭客户端重新打开！"));

			return false;
		}
	}

	return this->SendMasterMessage(usMainId, usSubId, pvData, usDataSize, pBindParameter);
}