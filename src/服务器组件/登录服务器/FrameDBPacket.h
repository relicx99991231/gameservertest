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
	DBRequest_LoadCommands,
	DBRequest_LoadGameKinds,
	DBRequest_LoadUserData,																		//加载玩家数据

	DBRequest_UserRegister,																		//注册账号
	DBRequest_UserLogin,																		//登录
	DBRequest_UserOnline,																		//玩家上线/离线



	DBResponse_LoadInitializeDataSuccess			= 0x0001,									//加载初始数据成功
	DBResponse_LoadInitializeDataFailure,														//加载初始数据失败

	DBResponse_LoadCommands,
	DBResponse_LoadGameKinds,

	DBResponse_UserRegisterSuccess,																//注册成功
	DBResponse_UserRegisterFailure,																//注册失败

	DBResponse_UserLoginSuccess,																//登录成功
	DBResponse_UserLoginFailure,																//登录失败
};

typedef struct DBReqBase
{
	ConnInfo				connInfo;

	DBReqBase()
	{
		ZeroMemory(&connInfo, sizeof(connInfo));
	}
}*PDBReqBase;

typedef struct DBRepBase
{
	ConnInfo				connInfo;

	DBRepBase()
	{
		ZeroMemory(&connInfo, sizeof(connInfo));
	}
}*PDBRepBase;

typedef struct DBRepError : public DBRepBase
{
	wchar					sErrMsg[DBErrMsgLen];
}*PDBRepError;


/*
 * 初始化数据
 */
typedef struct DBReqLoadInitializeData : public DBReqBase
{
	uint						uServerId;
}*PDBReqLoadInitializeData;


typedef struct DBRepLoadInitializeDataSuccess : public DBRepBase
{
	GameRuntimeConfig			runtimeCfg;
}*PDBRepLoadInitializeDataSuccess;



/*
 * 加载命令
 */
typedef struct DBReqLoadCommands : public DBReqBase
{

}*PDBReqLoadCommands;


typedef struct UserCommandInfo
{
	uint						uUserId;
	uint						uCommand;
	wchar						sPhoneNum[PhoneNumLen];
}*PUserCommandInfo;

typedef struct DBRepLoadCommands : public DBRepBase
{
#define UserCommandInfoCount			(50)

#define CommandType_UpdateUserInfo		(1)
#define CommandType_ChangeBindPhone		(2)
#define CommandType_ChangePassword		(3)


	ushort								usCount;
	UserCommandInfo						cmd[UserCommandInfoCount];
}*PDBRepLoadCommands;

/*
 * 加载游戏类型列表
 */
typedef struct DBReqLoadGameKinds : public DBReqBase
{

}*PDBReqLoadGameKinds;



typedef struct DBRepLoadGameKinds : public DBRepBase
{
	byte						cbType;
	ushort						usCount;
	GameKindInfo				infos[GameKindListCountMax];
}*PDBRepLoadGameKinds;


/*
 * 加载玩家数据
 */
typedef struct DBReqLoadUserData : public DBReqBase
{
	uint						uUserId;
}*PDBReqLoadUserData;


/*
 * 玩家注册
 */
typedef struct DBReqUserRegister : public DBReqBase
{
	byte						cbType;

	uint						uPlatformId;
	wchar						sAccount[AccountLen];
	wchar						sPhoneNum[PhoneNumLen];
	wchar						sPassword[PasswordLen];
	wchar						sMachineId[MachineIdLen];
	wchar						sIPAddress[IPLen];
}*PDBReqUserRegister;

typedef struct DBRepUserRegisterSuccess : public DBRepBase
{

}*PDBRepUserRegisterSuccess;


/*
 * 玩家登录
 */
typedef struct DBReqUserLogin : public DBReqBase
{
	byte						cbType;
	byte						cbDeviceType;
	uint						uPlatformId;
	wchar						sAccount[AccountLen];
	wchar						sPhoneNum[PhoneNumLen];
	wchar						sPassword[PasswordLen];
	wchar						sMachineId[MachineIdLen];
	wchar						sIPAddress[IPLen];
}*PDBReqUserLogin;

typedef struct DBRepUserLoginSuccess : public DBRepBase
{
	UserInfo					userInfo;
}*PDBRepUserLoginSuccess;

/*
 * 玩家上线/离线
 */
typedef struct DBReqUserOnline : public DBReqBase
{
	uint						uPlatformId;
	uint						uIPAddress;
	wchar						sMachineId[MachineIdLen];
	byte						cbOnline;
}*PDBReqUserOnline;










#endif
