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

	DBRequest_UserLogin,																		//登录
	DBRequest_UserLogout,																		//登出
	DBRequest_WriteGameScore,																	//写分



	DBResponse_LoadInitializeDataSuccess			= 0x0001,									//加载初始数据成功
	DBResponse_LoadInitializeDataFailure,														//加载初始数据失败

	DBResponse_UserLoginSuccess,																//登录成功
	DBResponse_UserLoginFailure,																//登录失败

	DBResponse_WriteGameScore,																	//写分结果
};

typedef struct DBReqBase
{
	ConnInfo					connInfo;

	DBReqBase()
	{
		ZeroMemory(&connInfo, sizeof(connInfo));
	}
}*PDBReqBase;

typedef struct DBRepBase
{
	ConnInfo					connInfo;

	DBRepBase()
	{
		ZeroMemory(&connInfo, sizeof(connInfo));
	}
}*PDBRepBase;

typedef struct DBRepError : public DBRepBase
{
	wchar						sErrMsg[DBErrMsgLen];
}*PDBRepError;


//初始化数据
typedef struct DBReqLoadInitializeData : public DBReqBase
{
	uint						uServerId;
}*PDBReqLoadInitializeData;


typedef struct DBRepLoadInitializeDataSuccess : public DBRepBase
{
	GameRuntimeConfig			runtimeCfg;
	ServerRule					serverRule;
}*PDBRepLoadInitializeDataSuccess;



//登录
typedef struct DBReqUserLogin : public DBReqBase
{
	uint						uUserId;
	uint						uPlatformId;
	ushort						usKindId;
	uint						uServerId;
	uint						uIPAddress;
	wchar						sMachineId[MachineIdLen];
}*PDBReqUserLogin;

typedef struct DBRepUserLoginSuccess : public DBRepBase
{
	UserInfo					info;
}*PDBRepUserLoginSuccess;

typedef struct DBRepUserLoginFailure : public DBRepBase
{
	ushort						usKindId;										//当前游戏类型
	uint						uServerId;										//当前游戏服务器
	wchar						sErrMsg[DBErrMsgLen];							//错误消息
}*PDBRepUserLoginFailure;


//登出
typedef struct DBReqUserLogout : public DBReqBase
{
	uint						uUserId;
	ushort						usKindId;
	uint						uServerId;
	uint						uOnlineTime;
}*PDBReqUserLogout;





//修改分数
typedef struct DBReqWriteGameScore : public DBReqBase
{
	uint						uUserId;									//玩家Id
	uint						uServerId;
	ushort						usKindId;
	ushort						usTableId;

	SCORE						lGameScoreChange;							//实际修改
	SCORE						lGameDiamondChange;							//实际修改
}*PDBReqWriteGameScore;


typedef struct DBRepWriteGameScore : public DBRepBase
{
	uint						uUserId;										//玩家Id

	SCORE						lGameScore;										//游戏分数
	SCORE						lGameDiamond;									//游戏钻石

	byte						cbChangeFailure;								//是否修改
}*PDBRepWriteGameScore;




#endif
