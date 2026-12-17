#include "stdafx.h"

bool FrameService::OnTimerEvent(uint uId, pvoid pvData, ushort usDataSize)
{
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
			DBReqLoadInitializeData req;

			InfoLog(TEXT("正在加载启动数据..."));

			bRet = DBEngine->SendDBRequest(DBRequest_LoadInitializeData, &req, sizeof(req));
		}
		break;
	case TimerId_NoticeGameServers:
		{
			this->BroadcastGameServers(0);
		}
		break;
	}

	return bRet;
}
