#include "stdafx.h"

ClientLogin::ClientLogin()
{
	this->m_uConnId = 0;
	this->m_pBindParameter = NULL;

	ZeroMemory(this->m_sRemoteAddress, sizeof(this->m_sRemoteAddress));
	this->m_usLoginGatePort = 0;
	this->m_usGameGatePort = 0;

	ZeroMemory(this->m_sMachineId, sizeof(this->m_sMachineId));
	ZeroMemory(this->m_sAccount, sizeof(this->m_sAccount));
	ZeroMemory(this->m_sPassword, sizeof(this->m_sPassword));

	this->m_uRoleId = 0;
	ZeroMemory(&this->m_GameKey, sizeof(this->m_GameKey));
}

ClientLogin::~ClientLogin()
{

}

void ClientLogin::Init(uint uConnId, wchar* sRemoteAddress, ushort usRemotePort, wchar* sAccounts, wchar* sPassword, wchar* sMachineId)
{
	this->m_uConnId = uConnId;

	wcsncpy_s(this->m_sRemoteAddress, sRemoteAddress, IPLen);
	this->m_usLoginGatePort = usRemotePort;

	wcsncpy_s(this->m_sMachineId, sMachineId, MachineIdLen);
	wcsncpy_s(this->m_sAccount, sAccounts, AccountLen);
	wcsncpy_s(this->m_sPassword, sPassword, PasswordLen);

	//查找账号GameKey
	SubLSUserServiceRep_GameKey key = { 0 };
	//GetPrivateProfileStruct(TEXT("Keys"), this->m_sAccount, &key, sizeof(key), TEXT("./RobotKeys.ini"));
	this->m_GameKey = key;


	
	this->InitConnEvent();
	this->InitLoginEvent();
	this->InitServerListEvent();
	this->InitGameKeyEvent();
}

void ClientLogin::InitConnEvent()
{
	//初始化连接功能
	auto pfnRequest = [=]() {
		InfoLog(TEXT("机器人[%s] 正在连接登录网关[%s:%d]"), this->m_sAccount, this->m_sRemoteAddress, this->m_usLoginGatePort);

		if (NetworkEngine->Connect(this->m_sRemoteAddress, this->m_usLoginGatePort, this->m_uConnId) == false)
		{
			return false;
		}

		return true;
	};

	auto pfnResponse = [=](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {

		if (usMainId == 1)
		{
			this->m_pBindParameter = (PBindParameter)pvData;

			ErrorLog(TEXT("机器人[%s] 连接登录网关成功"), this->m_sAccount);

			this->m_connEventModule.OnRequestSuccess();
			this->m_loginEventModule.Reset();
			this->m_serverEventModule.Reset();
			this->m_gamekeyEventModule.Reset();
			ZeroMemory(&this->m_GameKey, sizeof(this->m_GameKey));
		}
		else
		{
			if (this->m_connEventModule.IsNeedReRequest())
			{
				ErrorLog(TEXT("机器人[%s] 与登录网关[%s:%d]的连接中断，稍后将进行重连..."), this->m_sAccount, this->m_sRemoteAddress, this->m_usLoginGatePort);
			}
			else
			{
				ErrorLog(TEXT("机器人[%s] 与登录网关[%s:%d]的连接中断..."), this->m_sAccount, this->m_sRemoteAddress, this->m_usLoginGatePort);
			}

			this->m_connEventModule.OnRequestFailure();
		}

		return true;
	};

	this->m_connEventModule.Init(TEXT("登录连接模块"), pfnRequest, pfnResponse, true, StatusTime_ReConnect);
}

void ClientLogin::InitLoginEvent()
{
	//初始化登录功能
	auto pfnRequest = [=]() {
		SubLSLoginReq_LoginAccount Req;
		ZeroMemory(&Req, sizeof(Req));

		Req.uPlatformId = 99999999;
		Req.cbDeviceType = DeviceType_PC;
		Req.cbLoginType = LoginType_Account;
		Req.nRandCode = NetworkEngine->GetRandCode(this->m_pBindParameter->uSocketId);

#pragma warning(disable: 4996)
		wcsncpy((wchar*)(Req.sMachineId), this->m_sMachineId, MachineIdLen);

		wcsncpy((wchar*)(Req.sAccount), this->m_sAccount, AccountLen);

		wchar sPasswordTemp[64] = { 0 };

		swprintf_s(sPasswordTemp, TEXT("%s%d"), this->m_sPassword, Req.nRandCode);

		uint uLen = (uint)wcsnlen(sPasswordTemp, 64);

		uLen *= sizeof(wchar);

		MD5::Context ctx;
		MD5::Reset(&ctx);
		MD5::Update(&ctx, (pbyte)sPasswordTemp, uLen);
		MD5::Final(&ctx);

		wcsncpy((wchar*)(Req.sPassword), (wchar *)ctx.sHashLower, PasswordLen);

#pragma warning(default: 4996)

		Debug2Log(TEXT("机器人[%s] 正在请求登录"), this->m_sAccount);

		return this->SendData(MainId_LS_Login, SubId_LS_Login_Req_Login, &Req, sizeof(Req));
	};

	auto pfnResponse = [=](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {
		
		if (usMainId != MainId_LS_Login) return false;


		bool bRet = false;

		switch (usSubId)
		{
		case SubId_LS_Login_Rep_LoginSuccess:
			{
				bRet = this->OnLoginMessageLoginSuccess(pvData, usDataSize);
			}
			break;
		case SubId_LS_Login_Rep_LoginFailure:
			{
				bRet = this->OnLoginMessageLoginFailure(pvData, usDataSize);
			}
			break;
		case SubId_LS_Login_Rep_LoginOtherPlace:
			{
				bRet = this->OnLoginMessageLoginOtherPlace(pvData, usDataSize);
			}
			break;
		case SubId_LS_Login_Rep_Logout:
			{
				bRet = this->OnLoginMessageLogout(pvData, usDataSize);
			}
			break;
		}

		return bRet;
	};

	this->m_loginEventModule.Init(TEXT("登录登录模块"), pfnRequest, pfnResponse);
}

void ClientLogin::InitServerListEvent()
{
	//初始化登录功能
	auto pfnRequest = [=]() {
		SubLSUserServiceReq_GameServerList Req = { 0 };

		Req.usKindId = PFrameService->m_StartConfig.usKindId;

		Debug2Log(TEXT("机器人[%s] 请求服务器列表"), this->m_sAccount);

		return this->SendData(MainId_LS_UserService, SubId_LS_UserService_Req_GameServerList, &Req, sizeof(Req));
	};

	auto pfnResponse = [=](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {

		if (usMainId != MainId_LS_UserService) return false;

		bool bRet = false;

		switch (usSubId)
		{
		case SubId_LS_UserService_Rep_GameServerListSuccess:
			{
				bRet = this->OnUserServiceGameServerListSuccess(pvData, usDataSize);
			}
			break;
		case SubId_LS_UserService_Rep_GameServerListFailure:
			{
				bRet = this->OnUserServiceGameServerListFailure(pvData, usDataSize);
			}
			break;
		}

		return bRet;
	};

	this->m_serverEventModule.Init(TEXT("登录游戏列表模块"), pfnRequest, pfnResponse, true, StatusTime_ReGetServerList);
}

void ClientLogin::InitGameKeyEvent()
{
	//初始化登录功能
	auto pfnRequest = [=]() {

		ushort usKindId = PFrameService->m_StartConfig.usKindId;
		ushort usServerId = PFrameService->m_StartConfig.usServerId;

		SubLSUserServiceReq_GameKey Req = { 0 };
		Req.usKindId = usKindId;
		Req.usServerId = usServerId;
		
		Debug2Log(TEXT("机器人[%s] 请求游戏密钥"), this->m_sAccount);

		return this->SendData(MainId_LS_UserService, SubId_LS_UserService_Req_GameKey, &Req, sizeof(Req));
	};

	auto pfnResponse = [=](ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) {

		if (usMainId != MainId_LS_UserService) return false;

		bool bRet = false;

		switch (usSubId)
		{
		case SubId_LS_UserService_Rep_GameKeySuccess:
			{
				bRet = this->OnUserServiceGameKeySuccess(pvData, usDataSize);
			}
			break;
		case SubId_LS_UserService_Rep_GameKeyFailure:
			{
				bRet = this->OnUserServiceGameKeyFailure(pvData, usDataSize);
			}
			break;
		}

		return bRet;
	};

	this->m_gamekeyEventModule.Init(TEXT("登录游戏密钥模块"), pfnRequest, pfnResponse, true, StatusTime_ReGetGameKey);
}







void ClientLogin::OnConnect(PBindParameter pBindParameter)
{
	this->m_connEventModule.OnEvent(1, 0, pBindParameter, 0);
}

void ClientLogin::OnDisconnect()
{
	this->m_connEventModule.OnEvent(0, 0, NULL, 0);
}

void ClientLogin::OnTimerTick()
{
	if (this->m_connEventModule.IsOk() == false)
	{
		this->m_connEventModule.TimerPulse();
		return;
	}

	int nRandCode = NetworkEngine->GetRandCode(this->m_pBindParameter->uSocketId);

	if (nRandCode == 0) return;

	if (this->m_loginEventModule.IsOk() == false)
	{
		this->m_loginEventModule.TimerPulse();
		return;
	}

	if (this->m_serverEventModule.IsOk() == false)
	{
		this->m_serverEventModule.TimerPulse();
		return;
	}

	if (this->IsGameKeyValid() == false)
	{
		if (this->m_gamekeyEventModule.IsOk() == false)
		{
			this->m_gamekeyEventModule.TimerPulse();
			return;
		}
	}
}

bool ClientLogin::OnMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bRet = false;

	if (this->m_loginEventModule.OnEvent(usMainId, usSubId, pvData, usDataSize)) return true;
	if (this->m_serverEventModule.OnEvent(usMainId, usSubId, pvData, usDataSize)) return true;
	if (this->m_gamekeyEventModule.OnEvent(usMainId, usSubId, pvData, usDataSize)) return true;

	if (bRet == false)
	{
		ErrorLog(TEXT("机器人[%s] 消息[%d-%d-%d] return false"), this->m_sAccount, usMainId, usSubId, usDataSize);
	}

	return bRet;
}


bool ClientLogin::OnLoginMessageLoginSuccess(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(SubLSLoginRep_LoginSuccess))
	{
		ErrorLog(TEXT("机器人[%s] 登录成功消息错误，消息大小[%d]不正确"), this->m_sAccount, usDataSize);
		return false;
	}

	PSubLSLoginRep_LoginSuccess pRep = (PSubLSLoginRep_LoginSuccess)pvData;

	this->m_uRoleId = pRep->uAccountId;

	this->m_loginEventModule.OnRequestSuccess();

	Debug2Log(TEXT("机器人[%s] 登录成功"), this->m_sAccount);

	return true;
}

bool ClientLogin::OnLoginMessageLoginFailure(pvoid pvData, ushort usDataSize)
{
	wchar sErrMsg[ErrMsgLen] = { 0 };
	ushort usLen = usDataSize / 2;

	if (usLen > ErrMsgLen) usLen = ErrMsgLen;

	wcsncpy_s(sErrMsg, (wchar*)pvData, usLen);

	ErrorLog(TEXT("机器人[%s] 登录失败:%s"), this->m_sAccount, sErrMsg);

	this->Disconnect();

	return true;
}

bool ClientLogin::OnLoginMessageLoginOtherPlace(pvoid pvData, ushort usDataSize)
{
	ErrorLog(TEXT("机器人[%s] 在其他地方登录"), this->m_sAccount);

	this->Disconnect();

	return true;
}

bool ClientLogin::OnLoginMessageLogout(pvoid pvData, ushort usDataSize)
{
	ErrorLog(TEXT("机器人[%s] 登出"), this->m_sAccount);

	this->Disconnect();

	return true;
}


bool ClientLogin::OnUserServiceKindListSuccess(pvoid pvData, ushort usDataSize)
{
	return false;
}

bool ClientLogin::OnUserServiceKindListFailure(pvoid pvData, ushort usDataSize)
{
	return false;
}

bool ClientLogin::OnUserServiceGameServerListSuccess(pvoid pvData, ushort usDataSize)
{
	PSubLSUserServiceRep_GameServerList pRep = (PSubLSUserServiceRep_GameServerList)pvData;

	if (pRep->cbType & ListInsertType_Begin)
	{
		this->m_mapGameServers.clear();
	}

	if (pRep->cbType & ListInsertType_Insert)
	{
		for (auto i = 0; i < pRep->usCount; i++)
		{
			Debug2Log(TEXT("收到游戏房间：%s %d %d"), pRep->infos[i].sName, pRep->infos[i].usKindId, pRep->infos[i].uServerId);

			if (pRep->infos[i].usKindId != PFrameService->m_StartConfig.usKindId)
			{
				continue;
			}

			this->m_mapGameServers.push_back(pRep->infos[i]);
		}
	}

	if (pRep->cbType & ListInsertType_End)
	{
		//加载完成
		if (this->IsGameServerExists() == false)
		{
			this->m_serverEventModule.OnRequestFailure();
			Debug2Log(TEXT("机器人[%s] 未找到游戏服务器，稍后重新请求。"), this->m_sAccount);
		}
		else
		{
			this->m_serverEventModule.OnRequestSuccess();
			Debug2Log(TEXT("机器人[%s] 请求游戏列表成功"), this->m_sAccount);
		}
	}

	return true;
}

bool ClientLogin::OnUserServiceGameServerListFailure(pvoid pvData, ushort usDataSize)
{
	this->m_serverEventModule.OnRequestFailure();

	Debug2Log(TEXT("机器人[%s] 请求游戏列表失败"), this->m_sAccount);

	return true;
}

bool ClientLogin::OnUserServiceGameKeySuccess(pvoid pvData, ushort usDataSize)
{
	PSubLSUserServiceRep_GameKey pRep = (PSubLSUserServiceRep_GameKey)pvData;

	this->m_GameKey = *pRep;

	if (this->IsGameKeyValid())
	{
		this->m_gamekeyEventModule.OnRequestSuccess();
		Debug2Log(TEXT("机器人[%s] 请求游戏密钥成功"), this->m_sAccount);

		SubLSUserServiceRep_GameKey key = this->m_GameKey;
		WritePrivateProfileStruct(TEXT("Keys"), this->m_sAccount, &key, sizeof(key), TEXT("./RobotKeys.ini"));
	}
	else
	{
		this->m_gamekeyEventModule.OnRequestFailure();
		ErrorLog(TEXT("机器人[%s] 请求游戏密钥失败，无效密钥"), this->m_sAccount);
	}

	

	return true;
}

bool ClientLogin::OnUserServiceGameKeyFailure(pvoid pvData, ushort usDataSize)
{
	this->m_gamekeyEventModule.OnRequestFailure();

	Debug2Log(TEXT("机器人[%s] 请求游戏密钥失败"), this->m_sAccount);

	return true;
}

bool ClientLogin::IsGameServerExists()
{
	ushort usKindId = PFrameService->m_StartConfig.usKindId;
	uint uServerId = PFrameService->m_StartConfig.usServerId;

	for (auto iter = this->m_mapGameServers.begin(); iter != this->m_mapGameServers.end(); iter++)
	{
		if (iter->uServerId != uServerId ||
			iter->usKindId != usKindId) continue;

		this->m_usGameGatePort = iter->usPort;

		return true;
	}

	return false;
}

bool ClientLogin::IsGameKeyValid()
{
	uint64 u64Tick = GetTickCount64R();

	ushort usKindId = PFrameService->m_StartConfig.usKindId;
	ushort usServerId = PFrameService->m_StartConfig.usServerId;

	if (this->m_GameKey.u64OutOfDate < u64Tick ||
		this->m_GameKey.usKindId != usKindId ||
		this->m_GameKey.usServerId != usServerId)
	{
		return false;
	}

	return true;
}

bool ClientLogin::IsReadyToEnterGame()
{
	if (this->m_connEventModule.IsOk() &&
		this->m_loginEventModule.IsOk() &&
		this->m_serverEventModule.IsOk() &&
		this->IsGameKeyValid()) return true;

	return false;
}
