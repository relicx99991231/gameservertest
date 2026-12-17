#include "stdafx.h"












































































bool FrameService::OnDBResponseEvent(ushort usId, pvoid pvData, ushort usDataSize)
{
	bool bRet = true;

	switch (usId)
	{
	case DBResponse_LoadInitializeDataSuccess:
		{
			InfoLog(TEXT("启动数据加载成功..."));

			PDBRepLoadInitializeDataSuccess pRep = (PDBRepLoadInitializeDataSuccess)pvData;

			this->m_GameRuntimeConfig = pRep->runtimeCfg;
			this->m_SMSConfig = pRep->smsCfg;

			TimerEngine->SetTimer(TimerId_UpdateKernelInfo, TimerTime_UpdateKernelInfo, -1);
			TimerEngine->SetTimer(TimerId_ConnectCenter, TimerTime_ConnectCenter, 1);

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
	default:
		bRet = false;
	}

	return bRet;
}
