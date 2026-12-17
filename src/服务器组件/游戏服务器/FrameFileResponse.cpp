#include "stdafx.h"



bool OnFileResponseLoadUserDataSuccess(pvoid pData, uint uDataSize)
{
	if (uDataSize != sizeof(FileRepLoadUserDataSuccess))
	{
		return false;
	}

	PFileRepLoadUserDataSuccess pRep = (PFileRepLoadUserDataSuccess)pData;


	UserInfo userInfo = { 0 };

	userInfo = pRep->info;

	GameUser* pGameUser = GameUserManager::GetInstance()->FindUser(userInfo.uUserId);

	if (pGameUser == NULL)
	{
		pGameUser = GameUserManager::GetInstance()->Allocate();

		if (pGameUser == NULL)
		{
			ErrorLog(TEXT("玩家登录失败，玩家信息分配失败，请检查内存是否足够。"));
			return true;
		}

		pGameUser->Reset();
		pGameUser->UpdateUserInfo(&userInfo);
		pGameUser->UpdateGameData(pRep->cbUserData);

		GameUserManager::GetInstance()->InsertUser(userInfo.uUserId, pGameUser);
	}

	pGameUser->OnOnline(&pRep->connInfo);

	return true;
}
































bool FrameService::OnFileResponseEvent(uint uId, pvoid pvData, uint uDataSize)
{
	bool bRet = true;

	switch (uId)
	{
	case FileResponse_InitializeSuccess:
		{
			InfoLog(TEXT("所有数据初始化成功..."));

			TimerEngine->SetTimer(TimerId_UpdateKernelInfo, TimerTime_UpdateKernelInfo, -1);
			TimerEngine->SetTimer(TimerId_ConnectCenter, TimerTime_ConnectCenter, 1);

			if (NetworkEngine->StartListener(DefaultListenIdGame, this->m_GameRuntimeConfig.usListenPort, this->m_GameRuntimeConfig.usListenLimit) == false)
			{
				ErrorLog(TEXT("网络端口监听失败..."));
			}
			else
			{
				InfoLog(TEXT("网络端口监听成功..."));
			}

			this->UpdateWindowName();
		}
		break;
	case FileResponse_InitializeFailure:
		{
			ASSERT(uDataSize == sizeof(FileRepError));

			PFileRepError pRep = (PFileRepError)pvData;

			ErrorLog(TEXT("初始化失败，%s"), pRep->sErrMsg);
		}
		break;
	case FileResponse_LoadUserDataSuccess:
		{
			bRet = OnFileResponseLoadUserDataSuccess(pvData, uDataSize);
		}
		break;
	case FileResponse_LoadUserDataFailure:
		{

		}
		break;
	default:
		bRet = false;
	}

	return bRet;
}
