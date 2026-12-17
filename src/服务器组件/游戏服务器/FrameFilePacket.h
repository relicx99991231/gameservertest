/*****************************************************************
* File Name		: FrameFilePacket.h
* Description	: 
* Author		: 
* Date			: 2021-09-09 09:48:07
*****************************************************************/
#ifndef FrameFilePacket_H_2021_09_09_09_48_07
#define FrameFilePacket_H_2021_09_09_09_48_07



enum FileRequestId
{
	FileRequest_Initialize										= 0x0001,				//初始化

	FileRequest_LoadUserData,															//加载玩家数据
	FileRequest_SaveUserData,															//保存玩家数据

	FileResponse_InitializeSuccess								= 0x0001,				//初始化成功
	FileResponse_InitializeFailure,														//初始化失败

	FileResponse_LoadUserDataSuccess,													//加载玩家数据成功
	FileResponse_LoadUserDataFailure,													//加载玩家数据失败
	FileResponse_SaveUserDataSuccess,													//保存玩家数据成功
	FileResponse_SaveUserDataFailure,													//保存玩家数据失败
};




typedef struct FileReqBase
{
	ConnInfo					connInfo;

	FileReqBase()
	{
		ZeroMemory(&connInfo, sizeof(connInfo));
	}
}*PFileReqBase;

typedef struct FileRepBase
{
	ConnInfo					connInfo;

	FileRepBase()
	{
		ZeroMemory(&connInfo, sizeof(connInfo));
	}
}*PFileRepBase;

typedef struct FileRepError : public FileRepBase
{
	wchar						sErrMsg[DBErrMsgLen];
}*PFileRepError;


typedef struct FileReqInitialize : public FileReqBase
{

}*PFileReqInitialize;



typedef struct FileRepInitializeSuccess : public FileRepBase
{

}*PFileRepInitializeSuccess;







typedef struct FileReqLoadUserData : public FileReqBase
{
	UserInfo					info;
}*PFileReqLoadUserData;



typedef struct FileRepLoadUserDataSuccess : public FileRepBase
{
	UserInfo					info;

	byte						cbUserData[GameDataSizeMax];
	uint						uDataSize;
}*PFileRepLoadUserDataSuccess;

typedef struct FileRepLoadUserDataFailure : public FileRepError
{
	UserInfo					info;
}*PFileRepLoadUserDataFailure;




typedef struct FileReqSaveUserData : public FileReqBase
{
	uint						uUserId;
	byte						cbUserData[GameDataSizeMax];
}*PFileReqSaveUserData;

typedef struct FileRepSaveUserDataSuccess : public FileRepBase
{
	uint						uUserId;
}*PFileRepSaveUserDataSuccess;

typedef struct FileRepSaveUserDataFailure : public FileRepError
{
	UserInfo					info;
}*PFileRepSaveUserDataFailure;


#endif
