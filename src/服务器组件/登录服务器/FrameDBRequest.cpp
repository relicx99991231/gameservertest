#include "stdafx.h"



uint OnDBRequestLoadUserDataEx(IDBInterface* pIDBInterface, PConnInfo pConnInfo)
{
	DBRepUserLoginSuccess LoginSuccess;
	ZeroMemory(&LoginSuccess.userInfo, sizeof(LoginSuccess.userInfo));

	LoginSuccess.userInfo.uUserId = pIDBInterface->GetValueUInt(TEXT("UserId"));
	LoginSuccess.userInfo.uPlatformId = pIDBInterface->GetValueUInt(TEXT("PlatformId"));
	pIDBInterface->GetValueString(TEXT("Account"), LoginSuccess.userInfo.sAccount, AccountLen);
	pIDBInterface->GetValueString(TEXT("PhoneNum"), LoginSuccess.userInfo.sPhoneNum, PhoneNumLen);
	pIDBInterface->GetValueString(TEXT("Password"), LoginSuccess.userInfo.sPassword, PasswordLen);
	pIDBInterface->GetValueString(TEXT("NickName"), LoginSuccess.userInfo.sNickName, NickNameLen);
	LoginSuccess.userInfo.uFaceId = pIDBInterface->GetValueUInt(TEXT("FaceId"));
	pIDBInterface->GetValueString(TEXT("MachineId"), LoginSuccess.userInfo.sMachineId, MachineIdLen);
	LoginSuccess.userInfo.cbForbidLogin = pIDBInterface->GetValueByte(TEXT("ForbidLogin"));
	LoginSuccess.userInfo.cbRobot = pIDBInterface->GetValueByte(TEXT("IsRobot"));
	LoginSuccess.userInfo.lGameScore = pIDBInterface->GetValueInt64(TEXT("GameScore"));
	LoginSuccess.userInfo.lGameDiamond = pIDBInterface->GetValueInt64(TEXT("GameDiamond"));

	if (pConnInfo != NULL)
	{
		LoginSuccess.connInfo = *pConnInfo;
		LoginSuccess.connInfo.uUserId = LoginSuccess.userInfo.uUserId;
	}
	else
	{
		ZeroMemory(&LoginSuccess.connInfo, sizeof(LoginSuccess.connInfo));
	}
	
	DBEngine->SendDBResponse(DBResponse_UserLoginSuccess, &LoginSuccess, sizeof(LoginSuccess));

	return LoginSuccess.userInfo.uUserId;
}

bool OnDBRequestLoadInitializeData(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqLoadInitializeData));

	PDBReqLoadInitializeData pReq = (PDBReqLoadInitializeData)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));

	try
	{
		//加载平台玩家信息
#define QueryCountMax				(1000)

		std::list<uint> userIdList;

		ConnInfo connInfo = { 0 };

		uint uIndex = 0;

		while (true)
		{
			try
			{
				pIDBInterface->ResetParameter();

				pIDBInterface->AddParameter(TEXT("@uIndex"), uIndex);
				pIDBInterface->AddParameter(TEXT("@uCount"), QueryCountMax);

				pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_LoadUserList"));

				if (pIDBInterface->GetRecordCount() == 0) break;

				while (pIDBInterface->IsRecordSetEnd() == false)
				{
					uint uUserId = OnDBRequestLoadUserDataEx(pIDBInterface, &connInfo);

					userIdList.push_back(uUserId);

					pIDBInterface->MoveToNext();
				}
			}
			catch (IDBException* e)
			{
				swprintf_s(dbErr.sErrMsg, TEXT("加载玩家列表失败，数据库异常."));
				ErrorLog(TEXT("%s"), e->GetExceptionDesc());
				DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &dbErr, sizeof(dbErr));
				return true;
			}

			uIndex += QueryCountMax;
		}

		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uServerId"), pReq->uServerId);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_LoadConfig"));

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
			rep.runtimeCfg.usCenterPort = pIDBInterface->GetValueUShort(TEXT("CenterListenPort"));

			pIDBInterface->GetValueString(TEXT("Name"), rep.runtimeCfg.sName, NameLen);
			rep.runtimeCfg.usListenPort = pIDBInterface->GetValueUShort(TEXT("ListenPort"));
			rep.runtimeCfg.usListenLimit = pIDBInterface->GetValueUShort(TEXT("ListenLimit"));
			rep.runtimeCfg.usGateListenPort = pIDBInterface->GetValueUShort(TEXT("GateListenPort"));
			rep.runtimeCfg.usGateListenLimit = pIDBInterface->GetValueUShort(TEXT("GateListenLimit"));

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

bool OnDBRequestLoadCommands(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	try
	{
		pIDBInterface->ResetParameter();
		pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_LoadCommands"));

		DBRepLoadCommands rep;
		ZeroMemory(&rep, sizeof(rep));

		if (pIDBInterface->GetRecordCount() != 0)
		{
			while (pIDBInterface->IsRecordSetEnd() == false)
			{
				if (rep.usCount >= UserCommandInfoCount)
				{
					DBEngine->SendDBResponse(DBResponse_LoadCommands, &rep, sizeof(rep));
					ZeroMemory(&rep, sizeof(rep));
				}

				PUserCommandInfo pInfo = &rep.cmd[rep.usCount];

				pInfo->uUserId = pIDBInterface->GetValueUInt(TEXT("UserId"));
				pInfo->uCommand = pIDBInterface->GetValueUInt(TEXT("Cmd"));
				pIDBInterface->GetValueString(TEXT("PhoneNum"), pInfo->sPhoneNum, PhoneNumLen);

				rep.usCount++;

				pIDBInterface->MoveToNext();
			}
		}

		if (rep.usCount > 0)
		{
			DBEngine->SendDBResponse(DBResponse_LoadGameKinds, &rep, sizeof(rep));
		}
	}
	catch (IDBException* e)
	{
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		return true;
	}

	return true;
}

bool OnDBRequestLoadGameKinds(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	try
	{
		pIDBInterface->ResetParameter();
		pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_LoadGameKinds"));

		DBRepLoadGameKinds rep;
		ZeroMemory(&rep, sizeof(rep));

		rep.cbType = ListInsertType_Begin;

		if (pIDBInterface->GetRecordCount() != 0)
		{
			while (pIDBInterface->IsRecordSetEnd() == false)
			{
				if (rep.usCount >= GameKindListCountMax)
				{
					rep.cbType |= ListInsertType_Insert;

					DBEngine->SendDBResponse(DBResponse_LoadGameKinds, &rep, sizeof(rep));
					ZeroMemory(&rep, sizeof(rep));
					rep.cbType |= ListInsertType_Insert;
				}

				PGameKindInfo pInfo = &rep.infos[rep.usCount];

				pInfo->usKindId = pIDBInterface->GetValueUShort(TEXT("KindId"));
				pIDBInterface->GetValueString(TEXT("KindName"), pInfo->sName, NameLen);
				
				rep.usCount++;

				pIDBInterface->MoveToNext();
			}
		}

		if (rep.usCount > 0)
		{
			rep.cbType |= ListInsertType_Insert;
		}

		rep.cbType |= ListInsertType_End;
		DBEngine->SendDBResponse(DBResponse_LoadGameKinds, &rep, sizeof(rep));
		
	}
	catch (IDBException* e)
	{
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		return true;
	}

	return true;
}


bool OnDBRequestLoadUserData(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqLoadUserData));

	PDBReqLoadUserData pReq = (PDBReqLoadUserData)pvData;

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uUserId"), pReq->uUserId);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserRegisterAccount"));

		if (nRet == DB_Success)
		{
			OnDBRequestLoadUserDataEx(pIDBInterface, NULL);

			return true;
		}
	}
	catch (IDBException* e)
	{
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		return false;
	}

	return true;
}

bool OnDBRequestUserRegister(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqUserRegister));

	PDBReqUserRegister pReq = (PDBReqUserRegister)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));
	dbErr.connInfo = pReq->connInfo;

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uPlatformId"), pReq->uPlatformId);

		pIDBInterface->AddParameter(TEXT("@sPassword"), pReq->sPassword);
		pIDBInterface->AddParameter(TEXT("@sIPAddress"), pReq->sIPAddress);
		pIDBInterface->AddParameter(TEXT("@sMachineId"), pReq->sMachineId);

		int nRet = -1;

		switch (pReq->cbType)
		{
		case RegType_Account:
			pIDBInterface->AddParameter(TEXT("@sAccount"), pReq->sAccount);
			nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserRegisterAccount"));
			break;
		case RegType_PhoneNum:
			pIDBInterface->AddParameter(TEXT("@sPhoneNum"), pReq->sPhoneNum);
			nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserRegisterPhoneNum"));
			break;
		}

		if (nRet != DB_Success)
		{
			pIDBInterface->GetValueString(TEXT("ErrorDescribe"), dbErr.sErrMsg, DBErrMsgLen);

			DBEngine->SendDBResponse(DBResponse_UserRegisterFailure, &dbErr, sizeof(dbErr));
		}
		else
		{
			DBRepUserRegisterSuccess rep;
			ZeroMemory(&rep, sizeof(rep));

			rep.connInfo = pReq->connInfo;

			DBEngine->SendDBResponse(DBResponse_UserRegisterSuccess, &rep, sizeof(rep));

			return true;
		}
	}
	catch (IDBException* e)
	{
		swprintf_s(dbErr.sErrMsg, TEXT("数据库异常，请稍后再试."));
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		DBEngine->SendDBResponse(DBResponse_UserRegisterFailure, &dbErr, sizeof(dbErr));
		return false;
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
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uPlatformId"), pReq->uPlatformId);
		pIDBInterface->AddParameter(TEXT("@cbDeviceType"), pReq->cbDeviceType);
		pIDBInterface->AddParameter(TEXT("@sMachineId"), pReq->sMachineId);
		pIDBInterface->AddParameter(TEXT("@sIPAddress"), pReq->sIPAddress);
		pIDBInterface->AddParameter(TEXT("@sPassword"), pReq->sPassword);
		
		int nRet = -1;

		switch (pReq->cbType)
		{
		case LoginType_Account:
			pIDBInterface->AddParameter(TEXT("@sAccount"), pReq->sAccount);
			nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserLoginAccount"));
			break;
		case LoginType_PhoneNum:
			pIDBInterface->AddParameter(TEXT("@sPhoneNum"), pReq->sPhoneNum);
			nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserLoginPhoneNum"));
			break;
		}

		if (nRet != DB_Success)
		{
			pIDBInterface->GetValueString(TEXT("ErrorDescribe"), dbErr.sErrMsg, DBErrMsgLen);

			DBEngine->SendDBResponse(DBResponse_UserLoginFailure, &dbErr, sizeof(dbErr));
		}
		else
		{
			OnDBRequestLoadUserDataEx(pIDBInterface, &pReq->connInfo);

			return true;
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


bool OnDBRequestUserOnline(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqUserOnline));

	PDBReqUserOnline pReq = (PDBReqUserOnline)pvData;

	try
	{
		wchar sIPAddress[IPLen] = { 0 };
		ConvertIpAddress(pReq->uIPAddress, sIPAddress);

		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uUserId"), pReq->connInfo.uUserId);
		pIDBInterface->AddParameter(TEXT("@uPlatformId"), pReq->uPlatformId);
		pIDBInterface->AddParameter(TEXT("@sIPAddress"), sIPAddress);
		pIDBInterface->AddParameter(TEXT("@sMachineId"), pReq->sMachineId);

		int nRet = -1;

		if (pReq->cbOnline == 0)
		{
			nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserOffline"));
		}
		else
		{
			nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_LS_UserOnline"));
		}
	}
	catch (IDBException* e)
	{
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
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
	case DBRequest_LoadCommands:
		{
			pfnCall = OnDBRequestLoadCommands;
		}
		break;
	case DBRequest_LoadGameKinds:
		{
			pfnCall = OnDBRequestLoadGameKinds;
		}
		break;
	case DBRequest_LoadUserData:
		{
			pfnCall = OnDBRequestLoadUserData;
		}
		break;
	case DBRequest_UserRegister:
		{
			pfnCall = OnDBRequestUserRegister;
		}
		break;
	case DBRequest_UserLogin:
		{
			pfnCall = OnDBRequestUserLogin;
		}
		break;
	case DBRequest_UserOnline:
		{
			pfnCall = OnDBRequestUserOnline;
		}
		break;
	}

	if(pfnCall) bRet = pfnCall(pIDBInterface, pvData, usDataSize);
	
	return bRet;
}
