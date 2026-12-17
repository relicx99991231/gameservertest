#include "stdafx.h"

bool OnDBResponseLoadCommands(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(DBRepLoadCommands))
	{
		return false;
	}

	PDBRepLoadCommands pRep = (PDBRepLoadCommands)pvData;

	for (ushort i = 0; i < pRep->usCount; i++)
	{
		switch (pRep->cmd[i].uCommand)
		{
		case CommandType_UpdateUserInfo:
			{
				DBReqLoadUserData Req;
				ZeroMemory(&Req, sizeof(Req));

				Req.uUserId = pRep->cmd[i].uUserId;
				
				PFrameService->SendConnDBRequest(DBRequest_LoadUserData, &Req, sizeof(Req), NULL);
			}
			break;
		}
	}

	return true;
}

bool OnDBResponseLoadGameKinds(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(DBRepLoadGameKinds))
	{
		return false;
	}

	PDBRepLoadGameKinds pRep = (PDBRepLoadGameKinds)pvData;

	if (pRep->cbType & ListInsertType_Begin)
	{
		for (auto iter = PFrameService->m_mapGameKinds.begin(); iter != PFrameService->m_mapGameKinds.end(); iter++)
		{
			iter->second.cbUpdating = 1;
		}
	}

	if (pRep->cbType & ListInsertType_Insert)
	{
		for (ushort i = 0; i < pRep->usCount; i++)
		{
			PGameKindInfo pInfo = &pRep->infos[i];

			auto iter = PFrameService->m_mapGameKinds.find(pInfo->usKindId);

			GameKindInfo info = { 0 };

			info.usKindId = pInfo->usKindId;
			wcsncpy_s(info.sName, pInfo->sName, NameLen);

			if (iter == PFrameService->m_mapGameKinds.end())
			{
				InfoLog(TEXT("增加游戏类型[%d: %s]"), pInfo->usKindId, pInfo->sName);
			}

			PFrameService->m_mapGameKinds[info.usKindId] = info;
		}
	}
	
	if (pRep->cbType & ListInsertType_Remove)
	{
		for (ushort i = 0; i < pRep->usCount; i++)
		{
			PGameKindInfo pInfo = &pRep->infos[i];

			auto iter = PFrameService->m_mapGameKinds.find(pInfo->usKindId);

			if (iter != PFrameService->m_mapGameKinds.end())
			{
				InfoLog(TEXT("删除游戏类型[%d: %s]"), pInfo->usKindId, pInfo->sName);

				PFrameService->m_mapGameKinds.erase(iter);
			}
		}
	}
	
	if (pRep->cbType & ListInsertType_End)
	{
		for (auto iter = PFrameService->m_mapGameKinds.begin(); iter != PFrameService->m_mapGameKinds.end();)
		{
			auto iterTemp = iter;
			iter++;
			if (iterTemp->second.cbUpdating == 1)
			{
				InfoLog(TEXT("删除游戏类型:%s"), iterTemp->second.sName);
				PFrameService->m_mapGameKinds.erase(iterTemp);
			}
		}
	}

	return true;
}




bool OnDBResponseError(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(DBRepError))
	{
		return false;
	}

	PDBRepError pRep = (PDBRepError)pvData;

	DebugRequest(usMainId, usSubId, pRep->sErrMsg, &pRep->connInfo);

	return true;
}

bool OnDBResponseUserRegisterSuccess(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(DBRepUserRegisterSuccess))
	{
		return false;
	}

	PDBRepUserRegisterSuccess pRep = (PDBRepUserRegisterSuccess)pvData;

	PFrameService->SendUserMessage(MainId_LS_Login, SubId_LS_Login_Rep_Register, NULL, 0, &pRep->connInfo);

	return true;
}

bool OnDBResponseUserRegisterFailure(pvoid pvData, ushort usDataSize)
{
	return OnDBResponseError(MainId_LS_Login, SubId_LS_Login_Rep_Register, pvData, usDataSize);
}

bool OnDBResponseUserLoginSuccess(pvoid pvData, ushort usDataSize)
{
	if (usDataSize != sizeof(DBRepUserLoginSuccess))
	{
		return false;
	}

	PDBRepUserLoginSuccess pRep = (PDBRepUserLoginSuccess)pvData;


	UserInfo userInfo = { 0 };

	userInfo = pRep->userInfo;

	GameUser* pGameUser = GameUserManager::GetInstance()->OnUserInfoUpdate(&userInfo);

	if (pGameUser == NULL)
	{
		return true;
	}

	if (pRep->connInfo.uGateSocket == 0 || pRep->connInfo.uUserId == 0 || pRep->connInfo.uUserSocket == 0)
	{
		//初始化加载|延迟加载
		return true;
	}

	pGameUser->UpdateMachineId(pRep->userInfo.sMachineId);
	pGameUser->OnOnline(&pRep->connInfo);

	return true;
}

bool OnDBResponseUserLoginFailure(pvoid pvData, ushort usDataSize)
{
	return OnDBResponseError(MainId_LS_Login, SubId_LS_Login_Rep_LoginFailure, pvData, usDataSize);
}












































































bool FrameService::OnDBResponseEvent(uint uId, pvoid pvData, ushort usDataSize)
{
	bool bRet = true;

	switch (uId)
	{
	case DBResponse_LoadInitializeDataSuccess:
		{
			ASSERT(usDataSize == sizeof(DBRepLoadInitializeDataSuccess));

			InfoLog(TEXT("启动数据加载成功..."));

			PDBRepLoadInitializeDataSuccess pRep = (PDBRepLoadInitializeDataSuccess)pvData;

			this->m_GameRuntimeConfig = pRep->runtimeCfg;

			TimerEngine->SetTimer(TimerId_UpdateKernelInfo, TimerTime_UpdateKernelInfo, -1);
			TimerEngine->SetTimer(TimerId_ConnectCenter, TimerTime_ConnectCenter, 1);
			TimerEngine->SetTimer(TimerId_LoadCommands, TimerTime_LoadCommands, -1);
			TimerEngine->SetTimer(TimerId_LoadGameKinds, TimerTime_LoadGameKinds, -1);

			if (NetworkEngine->StartListener(DefaultListenIdLogin, this->m_GameRuntimeConfig.usListenPort, this->m_GameRuntimeConfig.usListenLimit) == false)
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
	case DBResponse_LoadInitializeDataFailure:
		{
			ASSERT(usDataSize == sizeof(DBRepError));

			PDBRepError pRep = (PDBRepError)pvData;

			ErrorLog(TEXT("启动数据加载失败，%s"), pRep->sErrMsg);
		}
		break;
	case DBResponse_LoadCommands:
		{
			bRet = OnDBResponseLoadCommands(pvData, usDataSize);
		}
		break;
	case DBResponse_LoadGameKinds:
		{
			bRet = OnDBResponseLoadGameKinds(pvData, usDataSize);
		}
		break;
	case DBResponse_UserRegisterSuccess:
		{
			bRet = OnDBResponseUserRegisterSuccess(pvData, usDataSize);
		}
		break;
	case DBResponse_UserRegisterFailure:
		{
			bRet = OnDBResponseUserRegisterFailure(pvData, usDataSize);
		}
		break;
	case DBResponse_UserLoginSuccess:
		{
			bRet = OnDBResponseUserLoginSuccess(pvData, usDataSize);
		}
		break;
	case DBResponse_UserLoginFailure:
		{
			bRet = OnDBResponseUserLoginFailure(pvData, usDataSize);
		}
		break;
	default:
		bRet = false;
	}

	return bRet;
}
