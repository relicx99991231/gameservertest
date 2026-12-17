#include "stdafx.h"












































































bool FrameService::OnDBResponseEvent(ushort usId, pvoid pvData, ushort usDataSize)
{
	bool bRet = true;

	switch (usId)
	{
	case DBResponse_LoadInitializeDataSuccess:
		{
			InfoLog(TEXT("启动数据加载成功..."));

			TimerEngine->SetTimer(TimerId_UpdateKernelInfo, TimerTime_UpdateKernelInfo, -1);
			TimerEngine->SetTimer(TimerId_RobotLogic, TimerTime_RobotLogic, -1);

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
	case DBResponse_InitializeData:
		{
			PDBRepInitializeData pRep = (PDBRepInitializeData)pvData;

			this->m_GameRuntimeConfig = pRep->runtimeCfg;
			this->m_RobotConfig = pRep->robotCfg;
		}
		break;
	case DBResponse_RobotAccount:
		{
			ASSERT(usDataSize == sizeof(DBRepRobotAccount));

			PDBRepRobotAccount pRep = (PDBRepRobotAccount)pvData;

			RobotManager::GetInstance()->OnLoadRobot(pRep->sAccount, pRep->sPassword);
		}
		break;
	default:
		bRet = false;
	}

	return bRet;
}
