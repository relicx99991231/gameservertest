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

typedef struct DBReqBase
{
	DBReqBase()
	{
	}
}*PDBReqBase;

typedef struct DBRepBase
{
	DBRepBase()
	{
	}
}*PDBRepBase;

typedef struct DBRepError : public DBRepBase
{
	wchar						sErrMsg[DBErrMsgLen];
}*PDBRepError;


/*
 * 初始化数据
 */
typedef struct DBReqLoadInitializeData : public DBReqBase
{
	ushort						usKindId;
}*PDBReqLoadInitializeData;


typedef struct SMSConfig
{
	wchar									sMonYunAPIKey[PathNameLen];
}*PSMSConfig;

typedef struct DBRepLoadInitializeDataSuccess : public DBRepBase
{
	GameRuntimeConfig			runtimeCfg;
	SMSConfig					smsCfg;
}*PDBRepLoadInitializeDataSuccess;



#endif
