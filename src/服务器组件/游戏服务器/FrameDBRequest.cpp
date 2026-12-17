#include "stdafx.h"


bool OnDBRequestLoadInitializeData(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqLoadInitializeData));

	PDBReqLoadInitializeData pReq = (PDBReqLoadInitializeData)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uServerId"), pReq->uServerId);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_GS_LoadConfig"));

		if (nRet != DB_Success)
		{
			pIDBInterface->GetValueString(TEXT("ErrorDescribe"), dbErr.sErrMsg, DBErrMsgLen);

			DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &dbErr, sizeof(dbErr));
		}
		else
		{
			DBRepLoadInitializeDataSuccess rep;
			ZeroMemory(&rep, sizeof(rep));

			pIDBInterface->GetValueString(TEXT("CenterIP"), rep.runtimeCfg.sCenterIP, IPLen);
			rep.runtimeCfg.usCenterPort = pIDBInterface->GetValueUShort(TEXT("CenterPort"));

			pIDBInterface->GetValueString(TEXT("Name"), rep.runtimeCfg.sName, NameLen);
			rep.runtimeCfg.usListenPort = pIDBInterface->GetValueUShort(TEXT("ListenPort"));
			rep.runtimeCfg.usListenLimit = pIDBInterface->GetValueUShort(TEXT("ListenLimit"));
			rep.runtimeCfg.usGateListenPort = pIDBInterface->GetValueUShort(TEXT("GateListenPort"));
			rep.runtimeCfg.usGateListenLimit = pIDBInterface->GetValueUShort(TEXT("GateListenLimit"));


			rep.serverRule.uServerId = pReq->uServerId;
			rep.serverRule.usKindId = pIDBInterface->GetValueUShort(TEXT("KindId"));

			pIDBInterface->GetValueString(TEXT("KindName"), rep.serverRule.sKindName, NameLen);
			pIDBInterface->GetValueString(TEXT("ModuleName"), rep.serverRule.sModuleName, NameLen);

			rep.serverRule.usTableCount = pIDBInterface->GetValueUShort(TEXT("TableCount"));
			rep.serverRule.usTableUserCount = pIDBInterface->GetValueUShort(TEXT("TableUserCount"));
			rep.serverRule.cbNoticeUsers = pIDBInterface->GetValueByte(TEXT("NoticeUsers"));

			rep.serverRule.lCellScore = pIDBInterface->GetValueInt64(TEXT("CellScore"));

			DBEngine->SendDBResponse(DBResponse_LoadInitializeDataSuccess, &rep, sizeof(rep));
		}
	}
	catch (IDBException * e)
	{
		swprintf_s(dbErr.sErrMsg, TEXT("加载初始化数据失败，数据库异常."));
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &dbErr, sizeof(dbErr));
		return true;
	}

	return true;
}




bool OnDBRequestUserLogin(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqUserLogin));

	PDBReqUserLogin pReq = (PDBReqUserLogin)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));
	dbErr.connInfo = pReq->connInfo;

	
	try
	{
		wchar sIPAddress[IPLen] = { 0 };
		ConvertIpAddress(pReq->uIPAddress, sIPAddress);


		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uUserId"), pReq->uUserId);
		pIDBInterface->AddParameter(TEXT("@uPlatformId"), pReq->uPlatformId);
		pIDBInterface->AddParameter(TEXT("@usKindId"), pReq->usKindId);
		pIDBInterface->AddParameter(TEXT("@uServerId"), pReq->uServerId);
		pIDBInterface->AddParameter(TEXT("@sIPAddress"), sIPAddress);
		pIDBInterface->AddParameter(TEXT("@sMachineId"), pReq->sMachineId);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_GS_UserLogin"));

		if (nRet != DB_Success)
		{
			pIDBInterface->GetValueString(TEXT("ErrorDescribe"), dbErr.sErrMsg, DBErrMsgLen);

			DBEngine->SendDBResponse(DBResponse_UserLoginFailure, &dbErr, sizeof(dbErr));
		}
		else
		{
			DBRepUserLoginSuccess Rep;
			ZeroMemory(&Rep, sizeof(Rep));
			Rep.connInfo = pReq->connInfo;

			Rep.info.uUserId = pIDBInterface->GetValueUInt(TEXT("UserId"));
			Rep.info.uPlatformId = pReq->uPlatformId;

			wcsncpy_s(Rep.info.sMachineId, pReq->sMachineId, MachineIdLen);

			pIDBInterface->GetValueString(TEXT("NickName"), Rep.info.sNickName, NickNameLen);
			Rep.info.uFaceId = pIDBInterface->GetValueUInt(TEXT("FaceId"));

			Rep.info.cbRobot = pIDBInterface->GetValueByte(TEXT("IsRobot"));

			Rep.info.lGameScore = pIDBInterface->GetValueInt64(TEXT("GameScore"));
			Rep.info.lGameDiamond = pIDBInterface->GetValueInt64(TEXT("GameDiamond"));

			DBEngine->SendDBResponse(DBResponse_UserLoginSuccess, &Rep, sizeof(Rep));
		}
	}
	catch (IDBException* e)
	{
		swprintf_s(dbErr.sErrMsg, TEXT("数据库异常，请稍后再试."));
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		DBEngine->SendDBResponse(DBResponse_UserLoginFailure, &dbErr, sizeof(dbErr));
		return false;
	}

	return true;
}


bool OnDBRequestUserLogout(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqUserLogout));

	PDBReqUserLogout pReq = (PDBReqUserLogout)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));
	dbErr.connInfo = pReq->connInfo;

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uUserId"), pReq->uUserId);
		pIDBInterface->AddParameter(TEXT("@usKindId"), pReq->usKindId);
		pIDBInterface->AddParameter(TEXT("@uServerId"), pReq->uServerId);

		pIDBInterface->ExecuteProcess(TEXT("DBRequest_GS_UserLogout"));
	}
	catch (IDBException* e)
	{
		swprintf_s(dbErr.sErrMsg, TEXT("数据库异常，请稍后再试."));
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		return false;
	}

	return true;
}


bool OnDBRequestWriteGameScore(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqWriteGameScore));

	PDBReqWriteGameScore pReq = (PDBReqWriteGameScore)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));
	dbErr.connInfo = pReq->connInfo;

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uUserId"), pReq->uUserId);

		pIDBInterface->AddParameter(TEXT("@uServerId"), pReq->uServerId);
		pIDBInterface->AddParameter(TEXT("@usKindId"), pReq->usKindId);
		pIDBInterface->AddParameter(TEXT("@usTableId"), pReq->usTableId);

		pIDBInterface->AddParameter(TEXT("@lGameScoreChange"), pReq->lGameScoreChange);
		pIDBInterface->AddParameter(TEXT("@lGameDiamondChange"), pReq->lGameDiamondChange);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_GS_WriteGameScore"));

		if (nRet == DB_Success)
		{
			DBRepWriteGameScore Rep;
			ZeroMemory(&Rep, sizeof(Rep));
			Rep.uUserId = pReq->uUserId;
			Rep.lGameScore = pIDBInterface->GetValueInt64(TEXT("GameScore"));
			Rep.lGameDiamond = pIDBInterface->GetValueInt64(TEXT("GameDiamond"));
			Rep.cbChangeFailure = pIDBInterface->GetValueByte(TEXT("ChangeFailure"));

			DBEngine->SendDBResponse(DBResponse_WriteGameScore, &Rep, sizeof(Rep));
		}
	}
	catch (IDBException* e)
	{
		swprintf_s(dbErr.sErrMsg, TEXT("数据库异常，请稍后再试."));
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		DBEngine->SendDBResponse(DBResponse_UserLoginFailure, &dbErr, sizeof(dbErr));
		return false;
	}

	return true;
}

bool FrameService::InitDatabase()
{
	if (PFrameService->m_GameAllConfig.kdbConfig.bDBOrderedThread)
	{
		IDBInterface* pIDBInterface = DBEngine->GetDBInterface(0);

		if (pIDBInterface == NULL)
		{
			return false;
		}
		
		PGameDBConfig pCfg = &PFrameService->m_GameAllConfig.dbConfig;

		if (pIDBInterface->Init(pCfg->sDBAddr, pCfg->usDBPort, pCfg->sDBUser, pCfg->sDBPass, pCfg->sDBName) == false)
		{
			return false;
		}
	}

	uint uThreadCount = PFrameService->m_GameAllConfig.kdbConfig.usDBUnOrderedThreadCount;

	for (uint i = 1; i < uThreadCount; i++)
	{
		IDBInterface* pIDBInterface = DBEngine->GetDBInterface(i);

		if (pIDBInterface == NULL)
		{
			return false;
		}

		PGameDBConfig pCfg = &PFrameService->m_GameAllConfig.dbConfig;

		if (pIDBInterface->Init(pCfg->sDBAddr, pCfg->usDBPort, pCfg->sDBUser, pCfg->sDBPass, pCfg->sDBName) == false)
		{
			return false;
		}
	}


	try
	{
		if (PFrameService->m_GameAllConfig.kdbConfig.bDBOrderedThread)
		{
			IDBInterface* pIDBInterface = DBEngine->GetDBInterface(0);

			if (pIDBInterface == NULL)
			{
				return false;
			}

			pIDBInterface->OpenConnection();
		}

		uint uThreadCount = PFrameService->m_GameAllConfig.kdbConfig.usDBUnOrderedThreadCount;

		for (uint i = 1; i < uThreadCount; i++)
		{
			IDBInterface* pIDBInterface = DBEngine->GetDBInterface(i);

			if (pIDBInterface == NULL)
			{
				return false;
			}

			pIDBInterface->OpenConnection();
		}
	}
	catch (IDBException* e)
	{
		ErrorLog(TEXT("初始化数据库连接异常，%s"), e->GetExceptionDesc());
	}
	
	return true;
}

bool FrameService::SendConnDBRequest(uint uId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo)
{
	if (pConnInfo)
	{
		((PDBReqBase)pvData)->connInfo = *pConnInfo;
	}
	
	return DBEngine->SendDBRequest(uId, pvData, usDataSize);
}

bool FrameService::OnDBRequestEvent(uint uThreadId, uint uId, pvoid pvData, ushort usDataSize)
{
	bool bRet = false;

	IDBInterface* pIDBInterface = DBEngine->GetDBInterface(uThreadId);

	if (pIDBInterface == NULL)
	{
		ErrorLog(TEXT("处理数据库请求异常，未找到数据库连接[%d]."), uThreadId);
		return false;
	}

	typedef bool (*PFNOnDBRequest)(IDBInterface*, pvoid, ushort);

	PFNOnDBRequest pfnCall = NULL;

	switch (uId)
	{
	case DBRequest_LoadInitializeData:
		{
			pfnCall = OnDBRequestLoadInitializeData;
		}
		break;
	case DBRequest_UserLogin:
		{
			pfnCall = OnDBRequestUserLogin;
		}
		break;
	case DBRequest_UserLogout:
		{
			pfnCall = OnDBRequestUserLogout;
		}
		break;
	case DBRequest_WriteGameScore:
		{
			pfnCall = OnDBRequestWriteGameScore;
		}
		break;
	}

	if(pfnCall) bRet = pfnCall(pIDBInterface, pvData, usDataSize);
	
	return bRet;
}
