#include "stdafx.h"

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
			this->m_GameServerRule = pRep->serverRule;

			TableFrameManager* pTableFrameManager = GNew TableFrameManager();
			GameUserManager* pGameUserManager = GNew GameUserManager();
			GameUserDB* pGameUserDB = GNew GameUserDB();

			if (pTableFrameManager->Initialize() &&
				pGameUserDB->Initialize())
			{
				FileReqInitialize Req;

				FileEngine->SendFileRequest(FileRequest_Initialize, &Req, sizeof(Req));
			}
		}
		break;
	case DBResponse_LoadInitializeDataFailure:
		{
			ASSERT(usDataSize == sizeof(DBRepError));

			PDBRepError pRep = (PDBRepError)pvData;

			ErrorLog(TEXT("启动数据加载失败，%s"), pRep->sErrMsg);
		}
		break;
	case DBResponse_UserLoginSuccess:
		{
			ASSERT(usDataSize == sizeof(DBRepUserLoginSuccess));

			PDBRepUserLoginSuccess pRep = (PDBRepUserLoginSuccess)pvData;


			//请求加载玩家数据
			FileReqLoadUserData Req;
			ZeroMemory(&Req, sizeof(Req));

			Req.connInfo = pRep->connInfo;
			Req.info = pRep->info;

			FileEngine->SendFileRequest(FileRequest_LoadUserData, &Req, sizeof(Req));
		}
		break;
	case DBResponse_UserLoginFailure:
		{

		}
		break;
	case DBResponse_WriteGameScore:
		{

		}
		break;
	default:
		bRet = false;
	}

	return bRet;
}
