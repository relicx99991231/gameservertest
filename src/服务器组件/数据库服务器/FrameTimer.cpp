#include "stdafx.h"

bool FrameService::OnTimerEvent(ushort usId, pvoid pvData, ushort usDataSize)
{
	bool bRet = true;

	switch (usId)
	{
	case TimerId_UpdateKernelInfo:
		{
			NetworkEngine->QueryListenerInfo(1, &FrameConnInfo);
		}
		break;
	case TimerId_Initialize:
		{
			InfoLog(TEXT("正在加载启动数据..."));

			DBReqLoadInitializeData Req;
			Req.usKindId = this->m_StartConfig.usKindId;

			bRet = DBEngine->SendDBRequest(DBRequest_LoadInitializeData, &Req, sizeof(Req));
		}
		break;
	case TimerId_ConnectCenter:
		{
			InfoLog(TEXT("正在连接中心服务器..."));

			if (NetworkEngine->Connect(this->m_GameRuntimeConfig.sCenterIP, this->m_GameRuntimeConfig.usCenterPort, DefaultConnectionIdCenter) == false)
			{
				ErrorLog(TEXT("连接中心服务器失败，稍后将进行重连..."));
				bRet = TimerEngine->SetTimer(TimerId_ConnectCenter, TimerTime_ReConnectCenter, 1);
			}
		}
		break;
	}

	return bRet;
}
