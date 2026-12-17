#include "stdafx.h"


bool OnLoadRobotAccounts(IDBInterface* pIDBInterface, uint uLoadCount)
{
	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@uLoadCount"), uLoadCount);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_Robot_LoadRobotAccounts"));

		if (pIDBInterface->GetRecordCount() != 0)
		{
			while (pIDBInterface->IsRecordSetEnd() == false)
			{
				DBRepRobotAccount Account;
				ZeroMemory(&Account, sizeof(Account));

				pIDBInterface->GetValueString(TEXT("Account"), Account.sAccount, AccountLen);
				pIDBInterface->GetValueString(TEXT("Password"), Account.sPassword, PasswordLen);

				DBEngine->SendDBResponse(DBResponse_RobotAccount, &Account, sizeof(Account));

				pIDBInterface->MoveToNext();
			}
		}
	}
	catch (IDBException* e)
	{
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		return false;
	}

	return true;
}

void OnDBLoadMachineId(PRobotConfig pRobotCfg)
{
	wchar sMachineId[MachineIdLen] = { 0 };

	GetPrivateProfileString(TEXT("RobotCfg"), TEXT("MachineId"), TEXT(""), sMachineId, MachineIdLen, TEXT("./Config.ini"));

	if (sMachineId[0] == 0)
	{
		uint64 u64TickCurrent = GetTickCount64R();

		MD5::Context ctx;
		MD5::Reset(&ctx);
		MD5::Update(&ctx, (pbyte)&u64TickCurrent, sizeof(u64TickCurrent));
		MD5::Final(&ctx);

		wcsncpy_s(sMachineId, (wchar *)ctx.sHashLower, MachineIdLen);

		WritePrivateProfileString(TEXT("RobotCfg"), TEXT("MachineId"), sMachineId, TEXT("./Config.ini"));
	}

	wcsncpy_s(pRobotCfg->sMachineId, sMachineId, MachineIdLen);
}

bool OnDBRequestLoadInitializeData(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqLoadInitializeData));

	PDBReqLoadInitializeData pReq = (PDBReqLoadInitializeData)pvData;

	DBRepError dbErr;
	ZeroMemory(&dbErr, sizeof(dbErr));

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@usKindId"), pReq->usKindId);
		pIDBInterface->AddParameter(TEXT("@usServerId"), pReq->usServerId);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_Robot_LoadConfig"));

		if (nRet != DB_Success)
		{
			pIDBInterface->GetValueString(TEXT("ErrorDescribe"), dbErr.sErrMsg, DBErrMsgLen);

			DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &dbErr, sizeof(dbErr));
		}
		else
		{
			DBRepInitializeData rep;
			ZeroMemory(&rep, sizeof(rep));
			
			pIDBInterface->GetValueString(TEXT("ServerIP"), rep.runtimeCfg.sCenterIP, IPLen);
			rep.runtimeCfg.usCenterPort = pIDBInterface->GetValueUShort(TEXT("ServerPort"));

			pIDBInterface->GetValueString(TEXT("Name"), rep.runtimeCfg.sName, NameLen);

			rep.robotCfg.uRobotCount = pIDBInterface->GetValueUInt(TEXT("RobotCount"));
			OnDBLoadMachineId(&rep.robotCfg);

			DBEngine->SendDBResponse(DBResponse_InitializeData, &rep, sizeof(rep));

			if (OnLoadRobotAccounts(pIDBInterface, rep.robotCfg.uRobotCount) == false)
			{
				pIDBInterface->GetValueString(TEXT("ErrorDescribe"), dbErr.sErrMsg, DBErrMsgLen);

				DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &dbErr, sizeof(dbErr));
			}
			else
			{
				DBEngine->SendDBResponse(DBResponse_LoadInitializeDataSuccess, NULL, 0);
			}
		}
	}
	catch (IDBException* e)
	{
		swprintf_s(dbErr.sErrMsg, TEXT("加载初始化数据失败，数据库异常."));
		ErrorLog(TEXT("%s"), e->GetExceptionDesc());
		DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &dbErr, sizeof(dbErr));
		return true;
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

bool FrameService::SendDBRequest(ushort usId, pvoid pvData, ushort usDataSize)
{
	return DBEngine->SendDBRequest(usId, pvData, usDataSize);
}

bool FrameService::OnDBRequestEvent(uint uThreadId, ushort usId, pvoid pvData, ushort usDataSize)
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

	switch (usId)
	{
	case DBRequest_LoadInitializeData:
		{
			pfnCall = OnDBRequestLoadInitializeData;
		}
		break;
	}

	if(pfnCall) bRet = pfnCall(pIDBInterface, pvData, usDataSize);
	
	return bRet;
}
