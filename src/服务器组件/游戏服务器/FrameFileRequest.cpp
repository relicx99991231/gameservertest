#include "stdafx.h"


bool OnFileRequestInitialize(uint uThreadId, pvoid pvData, uint uDataSize)
{
	FileRepError Err;
	ZeroMemory(&Err, sizeof(Err));

	try
	{
		FileRepInitializeSuccess Rep;
		ZeroMemory(&Rep, sizeof(Rep));

		



		FileEngine->SendFileResponse(FileResponse_InitializeSuccess, &Rep, sizeof(Rep));
	}
	catch (const wchar * sMessage)
	{
		wcsncpy_s(Err.sErrMsg, sMessage, DBErrMsgLen);

		FileEngine->SendFileResponse(FileResponse_InitializeFailure, &Err, sizeof(Err));
	}
	catch (...)
	{
		wcsncpy_s(Err.sErrMsg, TEXT("未知异常"), DBErrMsgLen);

		FileEngine->SendFileResponse(FileResponse_InitializeFailure, &Err, sizeof(Err));
	}

	return true;
}



bool OnFileRequestLoadUserData(uint uThreadId, pvoid pvData, uint uDataSize)
{
	ASSERT(uDataSize == sizeof(FileReqLoadUserData));

	PFileReqLoadUserData pReq = (PFileReqLoadUserData)pvData;

	FileRepLoadUserDataFailure Err;
	ZeroMemory(&Err, sizeof(Err));

	Err.connInfo = pReq->connInfo;
	Err.info = pReq->info;

	try
	{
		PFileRepLoadUserDataSuccess pRep = (PFileRepLoadUserDataSuccess)GetTemploryBuffer(sizeof(FileRepLoadUserDataSuccess));
		ZeroMemory(pRep, sizeof(FileRepLoadUserDataSuccess));

		pRep->connInfo = pReq->connInfo;
		pRep->info = pReq->info;

		pRep->uDataSize = PFrameService->m_ModuleRule.uDataSize;

		if (pRep->uDataSize > 0)
		{
			byte cbExist = 0;

			if (GameUserDB::GetInstance()->LoadUserData(pReq->info.uUserId, cbExist, pRep->cbUserData) == false)
			{
				throw TEXT("数据加载失败");
			}
		}

		FileEngine->SendFileResponse(FileResponse_LoadUserDataSuccess, pRep, sizeof(FileRepLoadUserDataSuccess));
	}
	catch (const wchar* sMessage)
	{
		wcsncpy_s(Err.sErrMsg, sMessage, DBErrMsgLen);

		FileEngine->SendFileResponse(FileResponse_LoadUserDataFailure, &Err, sizeof(Err));
	}
	catch (...)
	{
		wcsncpy_s(Err.sErrMsg, TEXT("未知异常"), DBErrMsgLen);

		FileEngine->SendFileResponse(FileResponse_LoadUserDataFailure, &Err, sizeof(Err));
	}

	return true;
}




bool FrameService::OnFileRequestEvent(uint uThreadId, uint uId, pvoid pvData, uint uDataSize)
{
	bool bRet = false;

	typedef bool (*PFNOnFileRequest)(uint, pvoid, uint);

	PFNOnFileRequest pfnCall = NULL;

	switch (uId)
	{
	case FileRequest_Initialize:
		{
			pfnCall = OnFileRequestInitialize;
		}
		break;
	case FileRequest_LoadUserData:
		{
			pfnCall = OnFileRequestLoadUserData;
		}
		break;
	}

	if (pfnCall) bRet = pfnCall(uThreadId, pvData, uDataSize);

	return bRet;
}