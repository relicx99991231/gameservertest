/*****************************************************************
* File Name		: CMD_Login.h
* Description	: 
* Author		: 
* Date			: 2021-08-12 00:00:38
*****************************************************************/
#ifndef CMD_Login_H_2021_08_12_00_00_38
#define CMD_Login_H_2021_08_12_00_00_38




#pragma pack(push, 1)

enum MainId_LoginServer
{
	MainId_LS_Login													= 0x0001,					//登录主消息
	MainId_LS_UserService											= 0x0002,					//用户服务消息
};


enum SubId_LS_Login
{
	SubId_LS_Login_Req_PhoneCode									= 0x0001,					//请求手机码
	SubId_LS_Login_Req_Register										= 0x0002,					//注册账号
	SubId_LS_Login_Req_Login										= 0x0003,					//登录
	SubId_LS_Login_Req_Logout										= 0x0004,					//请求注销（无需回复）

	SubId_LS_Login_Rep_PhoneCode									= 0x1011,					//请求手机码回复（数据大小为0则为成功，非0为字符串错误提示）
	SubId_LS_Login_Rep_Register										= 0x1021,					//注册账号回复（数据大小为0则为成功，非0为字符串错误提示）

	SubId_LS_Login_Rep_LoginSuccess									= 0x1031,					//登录成功
	SubId_LS_Login_Rep_LoginFailure									= 0x1032,					//登录失败
	SubId_LS_Login_Rep_LoginOtherPlace								= 0x1033,					//其他地方登录
	SubId_LS_Login_Rep_Logout										= 0x1041,					//注销
};

//请求验证码结构
typedef struct SubLSLoginReq_PhoneCode
{
	nchar									sPhoneNum[PhoneNumLen];								//手机号码

	void Create()
	{
		sPhoneNum[PhoneNumLen - 1] = 0;
	}
}*PSubLSLoginReq_PhoneCode;

//注册消息结构
typedef struct LSRegisterReqBase
{
#define RegType_Account						1
#define RegType_PhoneNum					2

	byte									cbRegType;
	uint									uPlatformId;										//平台Id
	nchar									sMachineId[MachineIdLen];							//机器码
	nchar									sNickName[NameLen];									//昵称
}*PLSRegisterReqBase;

typedef struct SubLSLoginReq_RegisterPhoneNum : public LSRegisterReqBase
{
	uint									uCode;												//验证码

	nchar									sPhoneNum[PhoneNumLen];								//手机号码
	nchar									sPassword[PasswordLen];								//密码

	void Create()
	{
		sPhoneNum[PhoneNumLen - 1] = 0;
		sPassword[PasswordLen - 1] = 0;
		sMachineId[MachineIdLen - 1] = 0;
		sNickName[NameLen - 1] = 0;
	}
}*PSubLSLoginReq_RegisterPhoneNum;

typedef struct SubLSLoginReq_RegisterAccount : public LSRegisterReqBase
{
	uint									uCode;												//验证码

	nchar									sAccount[AccountLen];								//手机号码
	nchar									sPassword[PasswordLen];								//密码

	void Create()
	{
		sAccount[AccountLen - 1] = 0;
		sPassword[PasswordLen - 1] = 0;
		sMachineId[MachineIdLen - 1] = 0;
		sNickName[NameLen - 1] = 0;
	}
}*PSubLSLoginReq_RegisterAccount;

//登录消息结构
typedef struct LSLoginReqBase
{
	uint									uPlatformId;										//平台Id

#define DeviceType_IOS						1													//IOS
#define DeviceType_Android					2													//安卓
#define DeviceType_PC						3													//PC

	byte									cbDeviceType;										//设备类型 1ios 2Android 3pc

#define LoginType_Account					1													//账号密码登录
#define LoginType_PhoneNum					2													//手机号码登录

	byte									cbLoginType;										//登录类型

	nchar									sMachineId[MachineIdLen];							//机器码
	nchar									sIPAddress[IPLen];									//IP地址

	int										nRandCode;											//随机时间戳
}*PLSLoginReqBase;

//手机号码登录
typedef struct SubLSLoginReq_LoginPhoneNum : public LSLoginReqBase
{
	nchar									sPhoneNum[PhoneNumLen];								//手机号码
	nchar									sPassword[PasswordLen];								//密码

	void Create()
	{
		sMachineId[MachineIdLen - 1] = 0;

		sPhoneNum[PhoneNumLen - 1] = 0;
		sPassword[PasswordLen - 1] = 0;
	}
}*PSubLSLoginReq_LoginPhoneNum;

//手机号码登录
typedef struct SubLSLoginReq_LoginAccount : public LSLoginReqBase
{
	nchar									sAccount[AccountLen];								//手机号码
	nchar									sPassword[PasswordLen];								//密码

	void Create()
	{
		sMachineId[MachineIdLen - 1] = 0;

		sAccount[AccountLen - 1] = 0;
		sPassword[PasswordLen - 1] = 0;
	}
}*PSubLSLoginReq_LoginAccount;

//注销账号
typedef struct SubLSLoginReq_Logout
{
	
}*PSubLSLoginReq_Logout;

//登录成功
typedef struct SubLSLoginRep_LoginSuccess
{
	uint									uAccountId;											//账号Id
	nchar									sNickName[NameLen];									//昵称

	SCORE									lGameScore;											//分数（游戏积分，游戏结算获得，类似吃鸡的金币）
	SCORE									lGameDiamond;										//钻石（货币，充值或者广告获取）

	uint64									u64OutOfDate;										//GameKey outofdate
	byte									cbGameKey[GameKeyLength];							//GameKey
}*PSubLSLoginRep_LoginSuccess;



enum SubId_LS_UserService
{
	SubId_LS_UserService_Req_KindList								= 0x0001,					//游戏类型列表
	SubId_LS_UserService_Req_GameServerList							= 0x0002,					//游戏服务器列表

	SubId_LS_UserService_Req_Heartbeat								= 0xF000,					//游戏心跳

	SubId_LS_UserService_Rep_KindListSuccess						= 0x1011,					//游戏类型列表回复
	SubId_LS_UserService_Rep_KindListFailure						= 0x1012,					//游戏类型列表
	SubId_LS_UserService_Rep_GameServerListSuccess					= 0x1021,					//游戏服务器列表
	SubId_LS_UserService_Rep_GameServerListFailure					= 0x1022,					//游戏服务器列表

	SubId_LS_UserService_Rep_HeartBeat								= 0xF000,					//心跳回复
};

//请求游戏类型列表
typedef struct SubLSUserServiceReq_GameKindList
{
	ushort									usKindId;											//游戏类型 如果设置为0，那么默认获取所有Kind游戏信息
}*PSubLSUserServiceReq_GameKindList;



//游戏类型信息
typedef struct SubLSUserServiceGameKindInfo
{
	ushort									usKindId;
	nchar									sName[NameLen];
}*PSubLSUserServiceGameKindInfo;

//游戏类型列表回复
typedef struct SubLSUserServiceRep_GameKindList
{
	byte									cbType;
	ushort									usCount;
	SubLSUserServiceGameKindInfo			infos[GameKindListCountMax];						//类型信息
}*PSubLSUserServiceRep_GameKindList;






//请求游戏服务器列表
typedef struct SubLSUserServiceReq_GameServerList
{
	ushort									usKindId;											//游戏类型
}*PSubLSUserServiceReq_GameServerList;


typedef struct SubLSUserServiceGameServerInfo
{
	ushort									usKindId;
	uint									uServerId;
	ushort									usPort;
	nchar									sName[NameLen];
}*PSubLSUserServiceGameServerInfo;

typedef struct SubLSUserServiceRep_GameServerList
{
	byte									cbType;
	ushort									usCount;
	SubLSUserServiceGameServerInfo			infos[GameServerListCountMax];						//类型信息
}*PSubLSUserServiceRep_GameServerList;




#pragma pack()

#endif