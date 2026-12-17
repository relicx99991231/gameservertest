#include "stdafx.h"


bool OnDBRequestLoadInitializeData(IDBInterface* pIDBInterface, pvoid pvData, ushort usDataSize)
{
	ASSERT(usDataSize == sizeof(DBReqLoadInitializeData));

	PDBReqLoadInitializeData pReq = (PDBReqLoadInitializeData)pvData;

	try
	{
		pIDBInterface->ResetParameter();

		pIDBInterface->AddParameter(TEXT("@usServerId"), pReq->uServerId);

		int nRet = pIDBInterface->ExecuteProcess(TEXT("DBRequest_GateServer_LoadConfig"));

		if (nRet != DB_Success)
		{
			DBRepError rep;

			pIDBInterface->GetValueString(TEXT("ErrorDescribe"), rep.sErrMsg, DBErrMsgLen);

			DBEngine->SendDBResponse(DBResponse_LoadInitializeDataFailure, &rep, sizeof(rep));
		}
		else
		{
			DBRepLoadInitializeDataSuccess rep = { 0 };

			pIDBInterface->GetValueString(TEXT("ServerIP"), rep.runtimeCfg.sCenterIP, IPLen);
			rep.runtimeCfg.usCenterPort = pIDBInterface->GetValueUShort(TEXT("ServerPort"));

			DBEngine->SendDBResponse(DBResponse_LoadInitializeDataSuccess, &rep, sizeof(rep));
		}
	}
	catch (IDBException * e)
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
	}

	if (pfnCall) bRet = pfnCall(pIDBInterface, pvData, usDataSize);

	return bRet;
}
