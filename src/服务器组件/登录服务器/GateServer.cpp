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

	InfoLog(TEXT("[登录网关:[%s-%d]] 连接成功"), this->m_sAddress, this->m_usGateId);
}

void GateServer::OnShut()
{
	InfoLog(TEXT("[登录网关:[%s-%d]] 断开连接"), this->m_sAddress, this->m_usGateId);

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

	SubGateRegisterRep_RegisterSuccess rep = {0};
	rep.cbMasterType = MasterType_LoginServer;
	rep.usListenPort = PFrameService->m_GameRuntimeConfig.usGateListenPort;
	rep.usListenLimit = PFrameService->m_GameRuntimeConfig.usGateListenLimit;
	wcsncpy_s(rep.sMasterName, PFrameService->m_GameRuntimeConfig.sName, sizeof(rep.sMasterName));

	this->SendMessage(MainId_Gate_Register, SubId_Gate_Register_Rep_RegisterSuccess, &rep, sizeof(rep));

	NetworkEngine->SetBatchEnable(pBindParameter->uSocketId, BatchId_LoginGates, 1);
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

			GameUser* pGameUser = GameUserManager::GetInstance()->FindUserId(pNetworkShut->uUserId);

			if (pGameUser != NULL)
			{
				ConnInfo connInfo;
				connInfo.uGateSocket = this->m_pBindParameter->uSocketId;
				connInfo.uUserId = pNetworkShut->uUserId;
				connInfo.uUserSocket = pNetworkShut->uNetSocketId;

				if (pGameUser->IsSameConn(&connInfo))
				{
					pGameUser->OnOffline();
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

			pvoid pUserMessageData = NULL;

			if (pMessage->usDataSize > 0)
			{
				pUserMessageData = pMessage + 1;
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

			return this->OnGateNetUserMessage(pMessage->usMainId, pMessage->usSubId, pUserMessageData, pMessage->usDataSize, &connInfo);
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
		if (usMainId == MainId_LS_Login)
		{
			bRet = this->OnGateNetUserLogin(usSubId, pvData, usDataSize, pConnInfo);
		}
		else
		{
			if (usMainId == MainId_LS_UserService)
			{
				GameUser* pGameUser = GameUserManager::GetInstance()->FindUserId(pConnInfo->uUserId);

				if (pGameUser == NULL)
				{
					Debug1Log(TEXT("网关消息[%d-%d]：错误的消息请求，玩家[%d]当前已经离线"), usMainId, usSubId, pConnInfo->uUserId);
					return true;
				}

				if (pGameUser->IsSameConn(pConnInfo) == false)
				{
					Debug1Log(TEXT("网关消息[%d-%d]：错误的消息请求，玩家[%d]当前当前已经离线或者在其他地方登录"), usMainId, usSubId, pConnInfo->uUserId);
					return true;
				}

				switch (usMainId)
				{
				case MainId_LS_UserService:
					{
						bRet = OnGateNetUserService(usSubId, pvData, usDataSize, pGameUser);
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
	case SubId_LS_Login_Req_PhoneCode:
		{
			return this->OnGateNetUserLoginReqPhoneCode(pvData, usDataSize, pConnInfo);
		}
		break;
	case SubId_LS_Login_Req_Register:
		{
			return this->OnGateNetUserLoginReqRegister(pvData, usDataSize, pConnInfo);
		}
		break;
	case SubId_LS_Login_Req_Login:
		{
			return this->OnGateNetUserLoginReqLogin(pvData, usDataSize, pConnInfo);
		}
		break;
	case SubId_LS_Login_Req_Logout:
		{
			return this->OnGateNetUserLoginReqLogout(pvData, usDataSize, pConnInfo);
		}
		break;
	}

	return false;
}

bool GateServer::OnGateNetUserService(ushort usSubId, pvoid pvData, ushort usDataSize, GameUser * pUser)
{
	switch (usSubId)
	{
	case SubId_LS_UserService_Req_KindList:
		{
			return this->OnGateNetUserServiceReqKindList(pvData, usDataSize, pUser);
		}
		break;
	case SubId_LS_UserService_Req_GameServerList:
		{
			return this->OnGateNetUserServiceReqServerList(pvData, usDataSize, pUser);
		}
		break;
	}

	return false;
}



bool GateServer::OnGateNetUserLoginReqPhoneCode(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	if (usDataSize != sizeof(SubLSLoginReq_PhoneCode))
	{
		DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_PhoneCode, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
		return true;
	}

	PSubLSLoginReq_PhoneCode pReq = (PSubLSLoginReq_PhoneCode)pvData;

	SubCSSMSLoginMessageL2S_PhoneCode req = { 0 };
	req.uIPAddress = pConnInfo->uUserAddress;
	req.uServerId = PFrameService->m_StartConfig.uServerId;

	pReq->Create();

	if (pReq->sPhoneNum[0] == 0)
	{
		//在线玩家获取验证码
		GameUser* pGameUser = GameUserManager::GetInstance()->FindUserId(pConnInfo->uUserId);

		if (pGameUser == NULL)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_PhoneCode, TEXT("您当前已经断线或在其他地方登录，请退出游戏重新登录！"), pConnInfo);
			return true;
		}

		if (pGameUser->IsSameConn(pConnInfo) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_PhoneCode, TEXT("您当前已经断线或在其他地方登录，请退出游戏重新登录！"), pConnInfo);
			return true;
		}

		pGameUser->GetPhoneNum(req.sPhoneNum);

		if (NString::IsValidPhoneNum(req.sPhoneNum) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_PhoneCode, TEXT("您尚未绑定手机号码！"), pConnInfo);
			return true;
		}
	}
	else
	{
		if (NString::IsValidPhoneNum((wchar *)pReq->sPhoneNum) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_PhoneCode, TEXT("手机号码输入错误，请重新输入！"), pConnInfo);
			return true;
		}

		wcsncpy_s(req.sPhoneNum, (wchar*)pReq->sPhoneNum, PhoneNumLen - 1);
	}

	PFrameService->SendCenterMessage(MainId_CS_SMSLoginMessage, SubId_CS_SMSLoginMessage_L2S_PhoneCode, &req, sizeof(req));

	PFrameService->SendUserMessage(MainId_LS_Login, SubId_LS_Login_Rep_PhoneCode, NULL, 0, pConnInfo);

	return true;
}

bool GateServer::OnGateNetUserLoginReqRegister(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	if (usDataSize < sizeof(LSRegisterReqBase))
	{
		DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
		return true;
	}

	PLSRegisterReqBase pReqBase = (PLSRegisterReqBase)pvData;

	DBReqUserRegister req;
	ZeroMemory(&req, sizeof(req));

	if (pReqBase->cbRegType == RegType_Account)
	{
		if (usDataSize != sizeof(SubLSLoginReq_RegisterAccount))
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		PSubLSLoginReq_RegisterAccount pReq = (PSubLSLoginReq_RegisterAccount)pReqBase;

		pReq->Create();

		if (pReq->uPlatformId == 0 ||
			NString::IsValidMachineId((wchar*)pReq->sMachineId) == false ||
			NString::IsValidAccount((wchar*)pReq->sAccount) == false ||
			NString::IsValidPassword((wchar*)pReq->sPassword) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		GameUser* pGameUser = GameUserManager::GetInstance()->FindUserAccount((wchar *)pReq->sAccount);

		if (pGameUser != NULL)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("该账号已经注册，请勿重复注册！"), pConnInfo);
			return true;
		}

		req.cbType = pReq->cbRegType;
		req.uPlatformId = pReq->uPlatformId;
		ConvertIpAddress(pConnInfo->uUserAddress, req.sIPAddress);
		wcsncpy_s(req.sMachineId, (wchar*)pReq->sMachineId, MachineIdLen);

		wcsncpy_s(req.sAccount, (wchar*)pReq->sAccount, AccountLen);
		wcsncpy_s(req.sPassword, (wchar*)pReq->sPassword, PasswordLen);
	}
	else if (pReqBase->cbRegType == RegType_PhoneNum)
	{
		if (usDataSize != sizeof(SubLSLoginReq_RegisterPhoneNum))
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		PSubLSLoginReq_RegisterPhoneNum pReq = (PSubLSLoginReq_RegisterPhoneNum)pReqBase;

		pReq->Create();

		if (pReq->uPlatformId == 0 ||
			NString::IsValidMachineId((wchar*)pReq->sMachineId) == false ||
			NString::IsValidPhoneNum((wchar*)pReq->sPhoneNum) == false ||
			NString::IsValidPassword((wchar*)pReq->sPassword) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		if (PhoneCodes::IsValidPhoneCode((wchar *)pReq->sPhoneNum, pReq->uCode) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("验证码错误，请重新输入！"), pConnInfo);
			return true;
		}

		GameUser* pGameUser = GameUserManager::GetInstance()->FindUserPhoneNum((wchar*)pReq->sPhoneNum);

		if (pGameUser != NULL)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("该账号已经注册，请勿重复注册！"), pConnInfo);
			return true;
		}


		req.cbType = pReq->cbRegType;
		req.uPlatformId = pReq->uPlatformId;
		ConvertIpAddress(pConnInfo->uUserAddress, req.sIPAddress);
		wcsncpy_s(req.sMachineId, (wchar*)pReq->sMachineId, MachineIdLen);

		wcsncpy_s(req.sPhoneNum, (wchar*)pReq->sPhoneNum, PhoneNumLen);
		wcsncpy_s(req.sPassword, (wchar*)pReq->sPassword, PasswordLen);
	}
	else
	{
		DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_Register, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
		return true;
	}
	
	PFrameService->SendConnDBRequest(DBRequest_UserRegister, &req, sizeof(req), pConnInfo);

	return true;
}

bool GateServer::OnGateNetUserLoginReqLogin(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	if (usDataSize < sizeof(LSLoginReqBase))
	{
		DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
		return true;
	}

	PLSLoginReqBase pReqBase = (PLSLoginReqBase)pvData;

	if (pReqBase->uPlatformId == 0 ||
		(pReqBase->cbDeviceType < DeviceType_IOS || pReqBase->cbDeviceType > DeviceType_PC) ||
		(pReqBase->cbLoginType != LoginType_PhoneNum && pReqBase->cbLoginType != LoginType_Account)
		)
	{
		DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
		return true;
	}

	if (pReqBase->cbLoginType == LoginType_Account)
	{
		if (usDataSize != sizeof(SubLSLoginReq_LoginAccount))
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		PSubLSLoginReq_LoginAccount pReq = (PSubLSLoginReq_LoginAccount)pvData;

		pReq->Create();

		if (NString::IsValidMachineId((wchar*)pReq->sMachineId) == false ||
			NString::IsValidAccount((wchar*)pReq->sAccount) == false ||
			NString::IsValidPassword((wchar*)pReq->sPassword) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		//查找玩家是否存在
		GameUser* pGameUser = GameUserManager::GetInstance()->FindUserAccount((wchar *)pReq->sAccount);

		if (pGameUser != NULL)
		{
			if (pGameUser->IsSameEncryptedPassword((wchar *)pReq->sPassword, pReq->nRandCode) == true)
			{
				if (pGameUser->IsForbidLogin())
				{
					DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("您的账号已被封停，请联系客服！"), pConnInfo);
				}
				else
				{
					//直接登录
					pGameUser->UpdateMachineId((wchar *)pReq->sMachineId);
					pGameUser->OnOnline(pConnInfo);
				}
			}
			else
			{
				DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("账号或者密码不正确，请重新输入！"), pConnInfo);
			}
		}
		else
		{
			DBReqUserLogin Login;
			ZeroMemory(&Login, sizeof(Login));

			Login.cbType = pReq->cbLoginType;
			Login.cbDeviceType = pReq->cbDeviceType;
			Login.uPlatformId = pReq->uPlatformId;

			wcsncpy_s(Login.sAccount, (wchar *)pReq->sAccount, AccountLen);
			wcsncpy_s(Login.sPassword, (wchar*)pReq->sPassword, PasswordLen);
			wcsncpy_s(Login.sMachineId, (wchar*)pReq->sMachineId, MachineIdLen);
			wcsncpy_s(Login.sIPAddress, (wchar*)pReq->sIPAddress, IPLen);
			
			PFrameService->SendConnDBRequest(DBRequest_UserLogin, &Login, sizeof(Login), pConnInfo);
		}
	}
	else if (pReqBase->cbLoginType == LoginType_PhoneNum)
	{
		if (usDataSize != sizeof(SubLSLoginReq_LoginPhoneNum))
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		PSubLSLoginReq_LoginPhoneNum pReq = (PSubLSLoginReq_LoginPhoneNum)pvData;

		pReq->Create();

		if (NString::IsValidMachineId((wchar*)pReq->sMachineId) == false ||
			NString::IsValidPhoneNum((wchar*)pReq->sPhoneNum) == false ||
			NString::IsValidPassword((wchar*)pReq->sPassword) == false)
		{
			DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pConnInfo);
			return true;
		}

		//查找玩家是否存在
		GameUser* pGameUser = GameUserManager::GetInstance()->FindUserPhoneNum((wchar*)pReq->sPhoneNum);

		if (pGameUser != NULL)
		{
			if (pGameUser->IsSameEncryptedPassword((wchar *)pReq->sPassword, pReq->nRandCode) == true)
			{
				if (pGameUser->IsForbidLogin())
				{
					DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("您的账号已被封停，请联系客服！"), pConnInfo);
				}
				else
				{
					//直接登录
					pGameUser->UpdateMachineId((wchar *)pReq->sMachineId);
					pGameUser->OnOnline(pConnInfo);
				}
			}
			else
			{
				DebugRequest(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, TEXT("账号或者密码不正确，请重新输入！"), pConnInfo);
			}
		}
		else
		{
			DBReqUserLogin Login;
			ZeroMemory(&Login, sizeof(Login));

			Login.cbType = pReq->cbLoginType;
			Login.cbDeviceType = pReq->cbDeviceType;
			Login.uPlatformId = pReq->uPlatformId;

			wcsncpy_s(Login.sPhoneNum, (wchar*)pReq->sPhoneNum, PhoneNumLen);
			wcsncpy_s(Login.sPassword, (wchar*)pReq->sPassword, PasswordLen);
			wcsncpy_s(Login.sMachineId, (wchar*)pReq->sMachineId, MachineIdLen);
			wcsncpy_s(Login.sIPAddress, (wchar*)pReq->sIPAddress, IPLen);

			PFrameService->SendConnDBRequest(DBRequest_UserLogin, &Login, sizeof(Login), pConnInfo);

			return true;
		}
	}

	return true;
}

bool GateServer::OnGateNetUserLoginReqLogout(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	return false;
}





bool GateServer::OnGateNetUserServiceReqKindList(pvoid pvData, ushort usDataSize, GameUser* pUser)
{
	if (usDataSize != sizeof(SubLSUserServiceReq_GameKindList))
	{
		DebugRequest(MainId_LS_UserService, SubId_LS_UserService_Rep_KindListFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pUser);
		return true;
	}

	PSubLSUserServiceReq_GameKindList pReq = (PSubLSUserServiceReq_GameKindList)pvData;

	SubLSUserServiceRep_GameKindList rep;
	ZeroMemory(&rep, sizeof(rep));

	rep.cbType = ListInsertType_Begin;

	FrameService* pFrameService = PFrameService;

	for (auto iter = pFrameService->m_mapGameKinds.begin(); iter != pFrameService->m_mapGameKinds.end(); iter++)
	{
		if (rep.usCount >= GameKindListCountMax)
		{
			rep.cbType |= ListInsertType_Insert;

			pFrameService->SendUserMessage(MainId_LS_UserService, SubId_LS_UserService_Rep_KindListSuccess, &rep, sizeof(rep), pUser);
			ZeroMemory(&rep, sizeof(rep));
			rep.cbType |= ListInsertType_Insert;
		}

		if (pReq->usKindId == 0 || pReq->usKindId == iter->first)
		{
			PSubLSUserServiceGameKindInfo pInfo = &rep.infos[rep.usCount];
			PGameKindInfo pKindInfo = &iter->second;

			pInfo->usKindId = pKindInfo->usKindId;
#pragma warning(disable: 4996)
			wcsncpy((wchar*)pInfo->sName, pKindInfo->sName, NameLen);
#pragma warning(default: 4996)

			rep.usCount++;
		}
	}

	if (rep.usCount > 0)
	{
		rep.cbType |= ListInsertType_Insert;
	}

	rep.cbType |= ListInsertType_End;
	pFrameService->SendUserMessage(MainId_LS_UserService, SubId_LS_UserService_Rep_KindListSuccess, &rep, sizeof(rep), pUser);

	return true;
}

bool GateServer::OnGateNetUserServiceReqServerList(pvoid pvData, ushort usDataSize, GameUser* pUser)
{
	if (usDataSize != sizeof(SubLSUserServiceReq_GameServerList))
	{
		DebugRequest(MainId_LS_UserService, SubId_LS_UserService_Rep_GameServerListFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pUser);
		return true;
	}

	PSubLSUserServiceReq_GameServerList pReq = (PSubLSUserServiceReq_GameServerList)pvData;

	if (IsValidGameKind(pReq->usKindId) != true)
	{
		DebugRequest(MainId_LS_UserService, SubId_LS_UserService_Rep_GameServerListFailure, TEXT("请求失败，数据校验失败，请更新后再试！"), pUser);
		return true;
	}

	SubLSUserServiceRep_GameServerList rep;
	ZeroMemory(&rep, sizeof(rep));

	rep.cbType = ListInsertType_Begin;

	FrameService* pFrameService = PFrameService;

	for (auto iter = pFrameService->m_mapGameServers.begin(); iter != pFrameService->m_mapGameServers.end(); iter++)
	{
		if (rep.usCount >= GameServerListCountMax)
		{
			rep.cbType |= ListInsertType_Insert;

			pFrameService->SendUserMessage(MainId_LS_UserService, SubId_LS_UserService_Rep_GameServerListSuccess, &rep, sizeof(rep), pUser);
			ZeroMemory(&rep, sizeof(rep));
			rep.cbType |= ListInsertType_Insert;
		}

		if (pReq->usKindId == 0 || pReq->usKindId == iter->second.usKindId)
		{
			PSubLSUserServiceGameServerInfo pInfo = &rep.infos[rep.usCount];
			PGameServerInfo pServerInfo = &iter->second;

			pInfo->usKindId = pServerInfo->usKindId;
			pInfo->uServerId = pServerInfo->uServerId;
			pInfo->usPort = pServerInfo->usPort;
#pragma warning(disable: 4996)
			wcsncpy((wchar*)pInfo->sName, pServerInfo->sName, NameLen);
#pragma warning(default: 4996)

			rep.usCount++;
		}
	}

	if (rep.usCount > 0)
	{
		rep.cbType |= ListInsertType_Insert;
	}

	rep.cbType |= ListInsertType_End;
	pFrameService->SendUserMessage(MainId_LS_UserService, SubId_LS_UserService_Rep_GameServerListSuccess, &rep, sizeof(rep), pUser);

	return true;
}