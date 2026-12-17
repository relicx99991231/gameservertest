#include "stdafx.h"



GateServer::GateServer()
{
	this->m_pBindParameter = NULL;
	this->m_usGateId = 0;
	ZeroMemory(this->m_sAddress, sizeof(this->m_sAddress));

	this->SetConnectionStatus(CS_Invalid);
}

GateServer::~GateServer()
{

}

void GateServer::OnLink(PBindParameter pBindParameter)
{
	this->m_pBindParameter = pBindParameter;

	this->SetConnectionStatus(CS_Online);

	pBindParameter->OnLoginSuccess(this);

	InfoLog(TEXT("[游戏网关:[%s-%d]] 连接成功"), this->m_sAddress, this->m_usGateId);
}

void GateServer::OnShut()
{
	InfoLog(TEXT("[游戏网关:[%s-%d]] 断开连接"), this->m_sAddress, this->m_usGateId);

	this->m_pBindParameter = NULL;

	this->SetConnectionStatus(CS_Offline);

	for (auto iter = this->m_mapUsers.begin(); iter != this->m_mapUsers.end(); iter++)
	{
		iter->second->OnOffline(false);
	}

	this->m_mapUsers.clear();

	this->m_usGateId = 0;
	ZeroMemory(this->m_sAddress, sizeof(this->m_sAddress));
}

void GateServer::OnRegister(PSubGateRegisterReq_Register pRegister, PBindParameter pBindParameter)
{
	this->m_usGateId = pRegister->usGateId;

	wcsncpy_s(this->m_sAddress, pRegister->sAddress, IPLen);

	this->OnLink(pBindParameter);

	SubGateRegisterRep_RegisterSuccess rep = { 0 };
	rep.cbMasterType = MasterType_GameServer;
	rep.usListenPort = PFrameService->m_GameRuntimeConfig.usGateListenPort;
	rep.usListenLimit = PFrameService->m_GameRuntimeConfig.usGateListenLimit;
	wcsncpy_s(rep.sMasterName, PFrameService->m_GameRuntimeConfig.sName, sizeof(rep.sMasterName));

	this->SendMessage(MainId_Gate_Register, SubId_Gate_Register_Rep_RegisterSuccess, &rep, sizeof(rep));
}

bool GateServer::SendMessage(ushort usMainId, ushort usSubId, pvoid pvData/* = NULL*/, ushort usDataSize/* = 0*/)
{
	if (this->IsOnline())
	{
		return PFrameService->SendMessage(this->m_pBindParameter->uSocketId, usMainId, usSubId, pvData, usDataSize);
	}

	return false;
}


bool GateServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = true;

	switch (usMainId)
	{
	case MainId_Gate_Notice:
		{
			bSuccess = this->OnGateNotice(usSubId, pvData, usDataSize);
		}
		break;
	case MainId_Gate_NetMessage:
		{
			bSuccess = this->OnGateNetMessage(usSubId, pvData, usDataSize);
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}

bool GateServer::OnGateNotice(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_Gate_Notice_NetworkShut:
		{
			if (usDataSize < sizeof(SubGateNotice_NetworkShut))
			{
				return false;
			}

			PSubGateNotice_NetworkShut pNetworkShut = (PSubGateNotice_NetworkShut)pvData;

			GameUser * pUser = GameUserManager::GetInstance()->FindUser(pNetworkShut->uUserId);

			if (pUser != NULL)
			{
				ConnInfo connInfo;
				connInfo.uGateSocket = this->m_pBindParameter->uSocketId;
				connInfo.uUserId = pNetworkShut->uUserId;
				connInfo.uUserSocket = pNetworkShut->uNetSocketId;

				if (pUser->IsSameConn(&connInfo))
				{
					pUser->OnOffline();
				}
			}
		}
		break;
	default:
		return false;
	}

	return true;
}


bool GateServer::OnGateNetMessage(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_Gate_NetMessage_Message:
		{
			if (usDataSize < sizeof(SubGateNetMessage_Message))
			{
				return false;
			}

			PSubGateNetMessage_Message pMessage = (PSubGateNetMessage_Message)pvData;

			pvoid pRoleMessageData = NULL;

			if (pMessage->usDataSize > 0)
			{
				pRoleMessageData = pMessage + 1;
			}

			if (usDataSize != (pMessage->usDataSize + sizeof(SubGateNetMessage_Message)))
			{
				ErrorLog(TEXT("网关消息大小不正确"));
				return false;
			}

			ConnInfo connInfo;
			connInfo.uUserSocket = pMessage->uNetSocketId;
			connInfo.uUserAddress = pMessage->uNetIP;
			connInfo.uUserId = pMessage->uUserId;
			connInfo.uGateSocket = this->m_pBindParameter->uSocketId;

			return this->OnGateNetUserMessage(pMessage->usMainId, pMessage->usSubId, pRoleMessageData, pMessage->usDataSize, &connInfo);
		}
		break;
	default:
		return false;
	}

	return true;
}

bool GateServer::OnGateNetUserMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	bool bRet = false;

	try
	{
		if (usMainId == MainId_GS_Login)
		{
			bRet = this->OnGateNetUserLogin(usSubId, pvData, usDataSize, pConnInfo);
		}
		else
		{
			if (usMainId == MainId_GS_Frame || usMainId == MainId_GS_Game)
			{
				if (pConnInfo->uUserId == 0)
				{
					Debug1Log(TEXT("网关消息[%d-%d]：错误的消息请求，连接[%d]尚未登录"), usMainId, usSubId, pConnInfo->uUserSocket);
					return true;
				}

				GameUser* pUser = GameUserManager::GetInstance()->FindUser(pConnInfo->uUserId);

				if (pUser == NULL)
				{
					FatalLog(TEXT("网关消息[%d-%d]：错误的逻辑，玩家[%d]数据不存在"), usMainId, usSubId, pConnInfo->uUserId);
					return true;
				}

				if (pUser->IsSameConn(pConnInfo) == false)
				{
					Debug1Log(TEXT("网关消息[%d-%d]：错误的消息请求，玩家[%d]当前当前已经离线或者在其他地方登录"), usMainId, usSubId, pConnInfo->uUserId);
					return true;
				}

				switch (usMainId)
				{
				case MainId_GS_Frame:
					{
						bRet = OnGateNetUserFrame(usSubId, pvData, usDataSize, pUser);
					}
					break;
				case MainId_GS_Game:
					{
						bRet = OnGateNetUserGame(usSubId, pvData, usDataSize, pUser);
					}
					break;
				}
			}
		}
	}
	catch (...)
	{
		ErrorLog(TEXT("网关消息[%d-%d-%d] 消息处理异常"), usMainId, usSubId, usDataSize);
		bRet = true;
	}

	if (bRet == false)
	{
		ErrorLog(TEXT("网关消息[%d-%d-%d] 消息处理失败"), usMainId, usSubId, usDataSize);
	}

	return true;
}

void GateServer::InsertUser(GameUser* pUser)
{
	uint uUserId = pUser->GetUserId();

	auto iter = this->m_mapUsers.find(uUserId);

	if (iter != this->m_mapUsers.end())
	{
		ErrorLog(TEXT("增加玩家在线异常，玩家[%d]已经在统计列表"), uUserId);
		return;
	}

	this->m_mapUsers[uUserId] = pUser;
}

void GateServer::RemoveUser(GameUser* pUser)
{
	uint uUserId = pUser->GetUserId();

	auto iter = this->m_mapUsers.find(uUserId);

	if (iter == this->m_mapUsers.end())
	{
		ErrorLog(TEXT("删除玩家在线异常，玩家[%d]尚未在统计列表"), uUserId);
		return;
	}

	this->m_mapUsers.erase(iter);
}

bool GateServer::OnGateNetUserLogin(ushort usSubId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	switch (usSubId)
	{
	case SubId_GS_Login_Req_Login:
		{
			return this->OnGateNetLoginReqLogin(pvData, usDataSize, pConnInfo);
		}
		break;
	case SubId_GS_Login_Req_Logout:
		{
			return this->OnGateNetLoginReqLogout(pvData, usDataSize, pConnInfo);
		}
		break;
	}

	return false;
}

bool GateServer::OnGateNetUserFrame(ushort usSubId, pvoid pvData, ushort usDataSize, GameUser * pUser)
{
	ushort usTableId = pUser->GetTableId();

	TableFrame * pTableFrame = NULL;

	if (IsValidTableId(usTableId))
	{
		pTableFrame = TableFrameManager::GetInstance()->FindTable(usTableId);
	}

	switch (usSubId)
	{
	case SubId_GS_Frame_Req_Sit:
		{
			//暂未实现
		}
		break;
	case SubId_GS_Frame_Req_Ready:
		{
			if (pTableFrame == NULL)
			{
				DebugRequest(MainId_GS_Frame, SubId_GS_Frame_Rep_Error, TEXT("请求失败，请检查客户端版本完整性！"), pUser);
				return true;
			}

			pTableFrame->OnUserReady(pUser);
		}
		break;
	case SubId_GS_Frame_Req_Leave:
		{
			if (pTableFrame == NULL)
			{
				DebugRequest(MainId_GS_Frame, SubId_GS_Frame_Rep_Error, TEXT("请求失败，请检查客户端版本完整性！"), pUser);
				return true;
			}

			pTableFrame->OnUserLeave(pUser);
		}
		break;
	case SubId_GS_Frame_Req_Scene:
		{
			//请求场景，判断玩家是否在桌子上

			if (pTableFrame == NULL)
			{
				DebugRequest(MainId_GS_Frame, SubId_GS_Frame_Rep_Error, TEXT("请求失败，请检查客户端版本完整性！"), pUser);
				return true;
			}

			pTableFrame->OnGameScene(pUser);
		}
		break;
	case SubId_GS_Frame_Req_HeartBeat:
		{
			PSubGSFrameReq_HeartBeat pHeartBeat = (PSubGSFrameReq_HeartBeat)pvData;

			SubGSFrameRep_HeartBeat HeartBeat;
			HeartBeat.u64Tick = pHeartBeat->u64Tick;

			pUser->SendFrameMessage(SubId_GS_Frame_Rep_HeartBeat, &HeartBeat, sizeof(HeartBeat));
		}
		break;
	}

	return false;
}

bool GateServer::OnGateNetUserGame(ushort usSubId, pvoid pvData, ushort usDataSize, GameUser* pUser)
{
	ushort usTableId = pUser->GetTableId();

	TableFrame* pTableFrame = NULL;

	if (IsValidTableId(usTableId))
	{
		pTableFrame = TableFrameManager::GetInstance()->FindTable(usTableId);
	}

	if (pTableFrame == NULL)
	{
		DebugRequest(MainId_GS_Frame, SubId_GS_Frame_Rep_Error, TEXT("请求失败，请检查客户端版本完整性！"), pUser);
		return true;
	}

	return pTableFrame->OnGameMessage(usSubId, pvData, usDataSize, pUser);
}


bool GateServer::OnGateNetLoginReqLogin(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	if (usDataSize != sizeof(SubGSLoginReq_Login))
	{
		DebugRequest(MainId_GS_Login, SubId_GS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
		return true;
	}

	PSubGSLoginReq_Login pReq = (PSubGSLoginReq_Login)pvData;

	pReq->Create();

	uint uEncKey = MakeGameKey(pReq->uUserId);

	GameAuthInfo auth;
	ZeroMemory(&auth, sizeof(auth));

	auth.base.uUserId = pReq->uUserId;
	memcpy(auth.base.sMachineId, pReq->sMachineId, MachineIdLen - 1);
	auth.base.u64OutOfDate = pReq->u64OutOfDate;

	SHA1::HMACSha1((pbyte)&auth.base, sizeof(auth.base), (pbyte)&uEncKey, sizeof(uEncKey), auth.cbGameKey);

	if (memcmp(auth.cbGameKey, pReq->cbGameKey, GameKeyLength) != 0)
	{
		DebugRequest(MainId_GS_Login, SubId_GS_Login_Rep_AuthInvalidate, TEXT("玩家认证信息已经失效，请重新登录！"), pConnInfo);
		return true;
	}

	GameUser* pUser = GameUserManager::GetInstance()->FindUser(pReq->uUserId);

	if (pUser != NULL)
	{
		pUser->OnOnline(pConnInfo);
		return true;
	}

	DBReqUserLogin Login;
	Login.uUserId = pReq->uUserId;
	Login.uPlatformId = pReq->uPlatformId;
	Login.usKindId = PFrameService->m_GameServerRule.usKindId;
	Login.uServerId = PFrameService->m_GameServerRule.uServerId;

	PFrameService->SendConnDBRequest(DBRequest_UserLogin, &Login, sizeof(Login), pConnInfo);

	return true;
}

bool GateServer::OnGateNetLoginReqLogout(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	return false;
}