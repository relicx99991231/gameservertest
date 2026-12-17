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
	DBRequest_LoadInitializeData					= 0x0001,									//加载游戏初始化数据																//加载机器人账号



	DBResponse_LoadInitializeDataSuccess			= 0x0001,									//加载初始数据成功
	DBResponse_LoadInitializeDataFailure,														//加载初始数据失败

	DBResponse_InitializeData,
	DBResponse_RobotAccount,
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
	ushort						usServerId;
}*PDBReqLoadInitializeData;


typedef struct RobotConfig
{
	wchar						sMachineId[MachineIdLen];
	uint						uRobotCount;
}*PRobotConfig;

/*
 * 基础数据
 */
typedef struct DBRepInitializeData
{
	GameRuntimeConfig			runtimeCfg;
	RobotConfig					robotCfg;
}*PDBRepInitializeData;

/*
 * 机器人账号
 */
typedef struct DBRepRobotAccount
{
	wchar						sAccount[AccountLen];
	wchar						sPassword[PasswordLen];
}*PDBRepRobotAccount;







#endif
