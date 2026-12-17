#include "stdafx.h"



GameUser::GameUser()
{
	ZeroMemory(&this->m_UserInfo, sizeof(this->m_UserInfo));
	ZeroMemory(&this->m_ConnInfo, sizeof(this->m_ConnInfo));

	this->m_u64TickLogin = 0;
}

GameUser::~GameUser()
{

}

bool GameUser::IsSameEncryptedPassword(wchar* sPassword, int nKey)
{
	wchar sPasswordTemp[64] = { 0 };

	swprintf_s(sPasswordTemp, TEXT("%s%d"), this->m_UserInfo.sPassword, nKey);

	uint uLen = (uint)wcsnlen(sPasswordTemp, 64);

	uLen *= sizeof(wchar);

	MD5::Context ctx;
	MD5::Reset(&ctx);
	MD5::Update(&ctx, (pbyte)sPasswordTemp, uLen);
	MD5::Final(&ctx);


	return (wcsncmp((wchar *)(ctx.sHashLower), sPassword, PasswordLen - 1) == 0);
}

void GameUser::OnOnline(ConnInfo* pConnInfo)
{
	bool bSetLoginTime = true;
	bool bInsertGateUser = true;

	if (this->m_ConnInfo.uUserId != 0)
	{
		if (this->m_ConnInfo.uGateSocket != pConnInfo->uGateSocket ||
			this->m_ConnInfo.uUserSocket != pConnInfo->uUserSocket)
		{
			wchar sAddress[IPLen] = { 0 };
			ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
			Debug1Log(TEXT("玩家[%d - %s] 被挤离线"), this->m_ConnInfo.uUserId, sAddress);


			PFrameService->OnUserLoginOtherPlace(this);
		}
		else
		{
			bInsertGateUser = false;
			//证明该玩家重复登录，不需要再加入
			wchar sAddress[IPLen] = { 0 };
			ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
			Debug1Log(TEXT("客户端可能存在异常，玩家[%d - %s]重复登录"), this->m_ConnInfo.uUserId, sAddress);
		}

		bSetLoginTime = false;
	}

	if (bSetLoginTime)
	{
		this->m_u64TickLogin = GetTickCount64R();
	}

	//增加网关统计
	if (bInsertGateUser)
	{
		PFrameService->InsertGateUser(pConnInfo->uGateSocket, this);
	}

	this->UpdateConnInfo(pConnInfo);

	wchar sAddress[IPLen] = { 0 };
	ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
	Debug1Log(TEXT("玩家[%d - %s] 上线."), this->m_ConnInfo.uUserId, sAddress);

	DBReqUserOnline req;
	ZeroMemory(&req, sizeof(req));

	req.uPlatformId = this->m_UserInfo.uPlatformId;
	req.uIPAddress = this->m_ConnInfo.uUserAddress;
	this->GetMachineId(req.sMachineId);
	req.cbOnline = 1;

	PFrameService->SendConnDBRequest(DBRequest_UserOnline, &req, sizeof(req), pConnInfo);

	this->SendUserLoginSuccess();
}

void GameUser::OnOffline(bool bClearGateInfo /*= true*/)
{
	uint64 u64OnlineTime = this->GetOnlineTime();

	DBReqUserOnline req;
	ZeroMemory(&req, sizeof(req));

	req.uPlatformId = this->m_UserInfo.uPlatformId;
	req.uIPAddress = this->m_ConnInfo.uUserAddress;
	this->GetMachineId(req.sMachineId);
	req.cbOnline = 0;

	PFrameService->SendConnDBRequest(DBRequest_UserOnline, &req, sizeof(req), &this->m_ConnInfo);

	if (bClearGateInfo)
	{
		PFrameService->RemoveGateUser(this->m_ConnInfo.uGateSocket, this);
	}

	wchar sAddress[IPLen] = { 0 };
	ConvertIpAddress(this->m_ConnInfo.uUserAddress, sAddress);
	Debug1Log(TEXT("玩家[%d - %s] 离线."), this->m_ConnInfo.uUserId, sAddress);

	this->UpdateConnInfo(NULL);
}

void GameUser::SendUserLoginSuccess()
{
	SubLSLoginRep_LoginSuccess Rep;

	Rep.uAccountId = this->m_UserInfo.uUserId;
#pragma warning(disable: 4996)
	wcsncpy((wchar *)Rep.sNickName, this->m_UserInfo.sNickName, NickNameLen);
#pragma warning(default: 4996)

	Rep.lGameScore = this->m_UserInfo.lGameScore;
	Rep.lGameDiamond = this->m_UserInfo.lGameDiamond;


	uint uEncKey = MakeGameKey(this->GetUserId());

	GameAuthInfo auth;
	ZeroMemory(&auth, sizeof(auth));

	auth.base.uUserId = this->GetUserId();
	this->GetMachineId((wchar*)auth.base.sMachineId);
	auth.base.u64OutOfDate = GetTimeCurrentR() + KeyOutOfDateTime + (RandS() % 1000);

	SHA1::HMACSha1((pbyte)&auth.base, sizeof(auth.base), (pbyte)&uEncKey, sizeof(uEncKey), auth.cbGameKey);

	Rep.u64OutOfDate = auth.base.u64OutOfDate;
	CopyMemory(Rep.cbGameKey, auth.cbGameKey, GameKeyLength);

	PFrameService->SendUserMessage(MainId_LS_Login, SubId_LS_Login_Rep_LoginSuccess, &Rep, sizeof(Rep), this);
}



























GameUserManager* g_pGameUserManager = NULL;

GameUserManager::GameUserManager()
{
	g_pGameUserManager = this;
}

GameUserManager::~GameUserManager()
{
	g_pGameUserManager = NULL;
}

void GameUserManager::UpdateAccountTable(pwchar sAccount, GameUser* pUser)
{
	if (sAccount[0] == 0) return;

	auto iter = this->m_mapUsersAccount.find(sAccount);

	if (iter != this->m_mapUsersAccount.end())
	{
		if (pUser == NULL)
		{
			this->m_mapUsersAccount.erase(iter);
		}
		else
		{
			ErrorLog(TEXT("更新账号[账号表]异常，数据存在冲突，冲突账号Id[%d-%d]"), iter->second->GetUserId(), pUser->GetUserId());
		}
	}
	else
	{
		if (pUser != NULL)
		{
			this->m_mapUsersAccount[sAccount] = pUser;
		}
	}
}

void GameUserManager::UpdatePhoneNumTable(pwchar sPhoneNum, GameUser* pUser)
{
	if (sPhoneNum[0] == 0) return;

	auto iter = this->m_mapUsersPhoneNum.find(sPhoneNum);

	if (iter != this->m_mapUsersPhoneNum.end())
	{
		if (pUser == NULL)
		{
			this->m_mapUsersPhoneNum.erase(iter);
		}
		else
		{
			ErrorLog(TEXT("更新账号[手机号码]表异常，数据存在冲突，冲突账号Id[%d-%d]"), iter->second->GetUserId(), pUser->GetUserId());
		}
	}
	else
	{
		if (pUser != NULL)
		{
			this->m_mapUsersPhoneNum[sPhoneNum] = pUser;
		}
	}
}

GameUser* GameUserManager::OnUserInfoUpdate(PUserInfo pUserInfo)
{
	GameUser* pUser = this->FindUserId(pUserInfo->uUserId);

	if (pUser != NULL)
	{
		//check phone
		//check account

		PUserInfo pUserInfoTemp = pUser->GetUserInfo();

		if (wcsncmp(pUserInfoTemp->sAccount, pUserInfo->sAccount, NameLen) != 0)
		{
			this->UpdateAccountTable(pUserInfoTemp->sAccount, NULL);
			this->UpdateAccountTable(pUserInfo->sAccount, pUser);
		}

		if (wcsncmp(pUserInfoTemp->sPhoneNum, pUserInfo->sPhoneNum, PhoneNumLen) != 0)
		{
			this->UpdatePhoneNumTable(pUserInfoTemp->sPhoneNum, NULL);
			this->UpdatePhoneNumTable(pUserInfo->sPhoneNum, pUser);
		}
	}
	else
	{
		pUser = GNew GameUser();

		if (pUser == NULL)
		{
			ErrorLog(TEXT("添加账号信息异常，分配内存失败!"));
			return NULL;
		}

		pUser->UpdateUserInfo(pUserInfo);

		this->m_mapUsersId[pUserInfo->uUserId] = pUser;

		this->UpdateAccountTable(pUserInfo->sAccount, pUser);
		this->UpdatePhoneNumTable(pUserInfo->sPhoneNum, pUser);
	}

	return pUser;
}

GameUserManager* GameUserManager::GetInstance()
{
	return g_pGameUserManager;
}

bool GameUserManager::Initialize()
{
	uint uHashShift = 14;
	uint uHashSize = 0xffffffffU >> uHashShift;
	uint uAllocNum = 10;

	bool bRet = this->m_mapUsersId.Initialize(uHashSize, uHashShift, uAllocNum) &&
		this->m_mapUsersPhoneNum.Initialize(uHashSize, uHashShift, uAllocNum) &&
		this->m_mapUsersAccount.Initialize(uHashSize, uHashShift, uAllocNum);

	if (bRet == false)
	{
		ErrorLog(TEXT("玩家管理模块初始化失败，玩家表或者手机表或者账号表初始化错误"));
	}

	return bRet;
}

GameUser* GameUserManager::FindUserId(uint uUserId)
{
	GameUser* pUser = NULL;

	auto iter = this->m_mapUsersId.find(uUserId);

	if (iter != this->m_mapUsersId.end())
	{
		pUser = iter->second;
	}

	return pUser;
}

GameUser* GameUserManager::FindUserAccount(pwchar sAccount)
{
	GameUser* pUser = NULL;

	auto iter = this->m_mapUsersAccount.find(sAccount);

	if (iter != this->m_mapUsersAccount.end())
	{
		pUser = iter->second;
	}

	return pUser;
}

GameUser* GameUserManager::FindUserPhoneNum(pwchar sPhoneNum)
{
	GameUser* pUser = NULL;

	auto iter = this->m_mapUsersPhoneNum.find(sPhoneNum);

	if (iter != this->m_mapUsersPhoneNum.end())
	{
		pUser = iter->second;
	}

	return pUser;
}
