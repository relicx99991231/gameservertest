#include "stdafx.h"


LoginServer::LoginServer()
{
	this->m_cbServerKind = SK_LoginServer;

	wcsncpy_s(this->m_sServerKindName, TEXT("登录服务器"), NameLen);
}

LoginServer::~LoginServer()
{

}

bool LoginServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = false;

	switch (usMainId)
	{
	case MainId_CS_SMSLoginMessage:
		{
			bSuccess = PFrameService->BroadcastSMSServerMessage(usMainId, usSubId, pvData, usDataSize);
		}
		break;
	case MainId_CS_GameLoginMessage:
		{
			if (usDataSize < sizeof(SubCSGameLoginMessageBase))
			{
				ErrorLog(TEXT("登录-游戏消息[%d-%d]错误，消息大小[%d]不正确"), usMainId, usSubId, usDataSize);
				bSuccess = false;
			}
			else
			{
				PSubCSGameLoginMessageBase pBase = (PSubCSGameLoginMessageBase)pvData;

				bSuccess = PFrameService->BroadcastGameServerMessage(pBase->usKindId, pBase->uServerId, usMainId, usSubId, pvData, usDataSize);
			}
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}
