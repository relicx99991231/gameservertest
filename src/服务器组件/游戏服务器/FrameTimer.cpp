#include "stdafx.h"

bool FrameService::OnTimerEvent(uint uId, pvoid pvData, ushort usDataSize)
{
	if (uId > TimerId_TableFrameBase)
	{
		uint uTimerIdTable = uId - TimerId_TableFrameBase;

		ushort usTableTimerId = (ushort)uTimerIdTable % TimerId_TableFrameRange;
		ushort usTableId = (ushort)uTimerIdTable / TimerId_TableFrameRange;

		TableFrame* pTableFrame = TableFrameManager::GetInstance()->FindTable(usTableId);

		if (pTableFrame == NULL)
		{
			return false;
		}

		return pTableFrame->OnGameTimer(usTableTimerId);
	}

	bool bRet = true;

	switch (uId)
	{
	case TimerId_UpdateKernelInfo:
		{
			NetworkEngine->QueryListenerInfo(1, &FrameConnInfo);
		}
		break;
	case TimerId_Initialize:
		{
			InfoLog(TEXT("正在加载启动数据..."));

			DBReqLoadInitializeData req;
			ZeroMemory(&req, sizeof(req));

			req.uServerId = this->m_StartConfig.uServerId;

			bRet = PFrameService->SendConnDBRequest(DBRequest_LoadInitializeData, &req, sizeof(req), NULL);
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
