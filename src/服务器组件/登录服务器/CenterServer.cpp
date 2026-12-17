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
	case MainId_CS_GameList:
		{
			bSuccess = this->OnCenterGameList(usSubId, pvData, usDataSize);
		}
		break;
	case MainId_CS_GameLoginMessage:
		{
			bSuccess = this->OnCenterGameLoginMessage(usSubId, pvData, usDataSize);
		}
		break;
	case MainId_CS_SMSLoginMessage:
		{
			bSuccess = this->OnCenterSMSLoginMessage(usSubId, pvData, usDataSize);
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}

bool CenterServer::OnCenterGameList(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_CS_GameList_Notice_GameInfo:
		{
			FrameService* pFrameService = PFrameService;

			//消息处理
			if (usDataSize != sizeof(SubCSGameList_Notice_GameInfo))
			{
				ErrorLog(TEXT("无效的游戏列表消息！！"));
				return false;
			}
			
			PSubCSGameList_Notice_GameInfo pReq = (PSubCSGameList_Notice_GameInfo)pvData;

			if (pReq->cbType == ListInsertType_Begin)
			{
				for (auto iter = pFrameService->m_mapGameServers.begin(); iter != pFrameService->m_mapGameServers.end(); iter++)
				{
					iter->second.cbUpdating = 1;
				}
			}
			else if (pReq->cbType == ListInsertType_Insert)
			{
				uint uServerId = pReq->uServerId;

				auto iter = pFrameService->m_mapGameServers.find(uServerId);

				GameServerInfo info = { 0 };

				info.usKindId = pReq->usKindId;
				info.uServerId = pReq->uServerId;
				info.usPort = pReq->usListenPort;
				wcsncpy_s(info.sName, pReq->sName, NameLen);

				if (iter == pFrameService->m_mapGameServers.end())
				{
					InfoLog(TEXT("增加游戏[%d]房间:%s-%d"), pReq->usKindId, pReq->sName, pReq->uServerId);
				}

				pFrameService->m_mapGameServers[uServerId] = info;
			}
			else if (pReq->cbType == ListInsertType_Remove)
			{
				uint uServerId = pReq->uServerId;

				auto iter = pFrameService->m_mapGameServers.find(uServerId);

				if (iter != pFrameService->m_mapGameServers.end())
				{
					InfoLog(TEXT("删除游戏房间:%s"), iter->second.sName);
					pFrameService->m_mapGameServers.erase(iter);
				}
			}
			else if (pReq->cbType == ListInsertType_End)
			{
				for (auto iter = pFrameService->m_mapGameServers.begin(); iter != pFrameService->m_mapGameServers.end();)
				{
					auto iterTemp = iter;
					iter++;
					if (iterTemp->second.cbUpdating == 1)
					{
						InfoLog(TEXT("删除游戏房间:%s"), iterTemp->second.sName);
						pFrameService->m_mapGameServers.erase(iterTemp);
					}
				}
			}
			else
			{

			}

			return true;
		}
	}
	return true;
}

bool CenterServer::OnCenterGameLoginMessage(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	return true;
}

bool CenterServer::OnCenterSMSLoginMessage(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_CS_SMSLoginMessage_S2L_PhoneCode:
		{
			if (usDataSize != sizeof(SubCSSMSLoginMessageS2L_PhoneCode))
			{
				ErrorLog(TEXT("无效的验证码消息！！"));
				return true;
			}

			PSubCSSMSLoginMessageS2L_PhoneCode pRep = (PSubCSSMSLoginMessageS2L_PhoneCode)pvData;

			PhoneCodes::UpdatePhoneCode(pRep->sPhoneNum, pRep->uCode);
		}
		break;
	default:
		break;
	}

	return true;
}