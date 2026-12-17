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
			Req.usServerId = this->m_StartConfig.usServerId;

			bRet = PFrameService->SendDBRequest(DBRequest_LoadInitializeData, &Req, sizeof(Req));
		}
		break;
	case TimerId_RobotLogic:
		{
			RobotManager::GetInstance()->OnRobotTimer();
		}
		break;
	}

	return bRet;
}
