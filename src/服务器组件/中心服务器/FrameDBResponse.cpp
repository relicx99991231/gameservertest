#include "stdafx.h"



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

			if (NetworkEngine->StartListener(DefaultListenIdCenter, this->m_GameRuntimeConfig.usListenPort, this->m_GameRuntimeConfig.usListenLimit) == false)
			{
				ErrorLog(TEXT("网络端口监听失败..."));
			}
			else
			{
				InfoLog(TEXT("网络端口监听成功..."));
			}

			TimerEngine->SetTimer(TimerId_NoticeGameServers, TimerTime_NoticeGameServers, -1);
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
