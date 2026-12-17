/*****************************************************************
* File Name		: FrameDBPacket.h
* Description	: 
* Author		: 
* Date			: 2021-08-23 17:32:56
*****************************************************************/
#ifndef FrameDBPacket_H_2021_08_23_17_32_56
#define FrameDBPacket_H_2021_08_23_17_32_56





enum DBRequestId
{
	DBRequest_LoadInitializeData					= 0x0001,									//加载游戏初始化数据





	DBResponse_LoadInitializeDataSuccess			= 0x0001,									//加载初始数据成功
	DBResponse_LoadInitializeDataFailure,														//加载初始数据失败
};

typedef struct DBRepError
{
	wchar						sErrMsg[DBErrMsgLen];
}*PDBRepError;


typedef struct DBReqLoadInitializeData
{
	uint						uServerId;
}*PDBReqLoadInitializeData;


typedef struct DBRepLoadInitializeDataSuccess
{
	GameRuntimeConfig			runtimeCfg;
}*PDBRepLoadInitializeDataSuccess;







#endif
