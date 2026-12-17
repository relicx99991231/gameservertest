/*****************************************************************
* File Name		: CMD_Center.h
* Description	:
* Author		:
* Date			: 2018-12-26 19:25:36
*****************************************************************/




#ifndef CMD_Center_H_2018_12_26_19_25_36
#define CMD_Center_H_2018_12_26_19_25_36

#pragma pack(push, 1)

enum MainId_CS
{
	MainId_CS_Register													= 0x0001,						//注册
	MainId_CS_GameList													= 0x0002,						//游戏列表
	MainId_CS_GameLoginMessage											= 0x0003,						//游戏-登录 服务器消息
	MainId_CS_GameCenterMessage											= 0x0004,						//游戏-中心 服务器消息
	MainId_CS_SMSLoginMessage											= 0x0005,						//短信-登录 服务器消息
};

enum SubId_CS_Register
{
	SubId_CS_Register_Req_Register										= 0x0001,						//注册请求

	SubId_CS_Register_Rep_RegisterSuccess								= 0x1001,						//注册成功
	SubId_CS_Register_Rep_RegisterFailure								= 0x1002,						//注册失败
};


enum ServerKind
{
	SK_None,
	SK_LoginServer,
	SK_GameServer,
	SK_SMSServer,
	SK_DBServer,
	SK_Max
};


typedef struct SubCSRegisterBase
{
	byte								cbServerKind;													//注册类型
	ushort								usGameKind;														//游戏类型
	uint								uServerId;														//服务器Id
	wchar								sServerName[NameLen];											//服务器名字
}*PSubCSRegisterBase;

typedef struct SubCSRegisterReq_RegisterLogin : public SubCSRegisterBase
{

}*PSubCSRegisterReq_RegisterLogin;

typedef struct SubCSRegisterReq_RegisterGame : public SubCSRegisterBase
{
	//游戏通过域名方式返回网关地址
	ushort								usListenPort;													//监听端口
	uint								uOnlineCount;													//在线玩家
	uint								uOnlineLimit;													//最大在线数量限制
}*PSubCSRegisterReq_RegisterGame;

typedef struct SubCSRegisterReq_RegisterSMS : public SubCSRegisterBase
{

}*PSubCSRegisterReq_RegisterSMS;

typedef struct SubCSRegisterReq_RegisterDB : public SubCSRegisterBase
{

}*PSubCSRegisterReq_RegisterDB;

typedef struct SubCSRegisterRep_RegisterSuccess
{

}*PSubCSRegisterRep_RegisterSuccess;

typedef struct SubCSRegisterRep_RegisterFailure
{
	wchar								sErrMsg[ErrMsgLen];
}*PSubCSRegisterRep_RegisterFailure;



enum SubId_CS_GameList
{
	SubId_CS_GameList_Notice_GameInfo									= 0x0001				//列表信息
};

typedef struct SubCSGameList_Notice_GameInfo
{
	byte							cbType;

	ushort							usKindId;
	uint							uServerId;

	ushort							usListenPort;

	uint							uOnlineCount;
	uint							uOnlineLimit;

	wchar							sName[NameLen];
}*PSubCSGameList_Notice_GameInfo;


enum SubId_CS_GameLoginMessage
{
	
};

typedef struct SubCSGameLoginMessageBase
{
	ushort							usKindId;
	uint							uServerId;
}*PSubCSGameLoginMessageBase;




enum SubId_CS_GameCenterMessage
{
	SubId_CS_GameCenterMessage_G2C_GameServerInfo						= 0x0001,						//游戏服务器信息
};


typedef struct SubCSGameCenterMessageG2C_GameServerInfo
{
	uint							uOnlineCount;
	uint							uOnlineLimit;
}*PSubCSGameCenterMessageG2C_GameServerInfo;




enum SubId_CS_SMSLoginMessage
{
	SubId_CS_SMSLoginMessage_L2S_PhoneCode								= 0x0001,						//手机验证码 登录到短信


	SubId_CS_SMSLoginMessage_S2L_PhoneCode								= 0x0001,						//手机验证码 短信到登录
};


typedef struct SubCSSMSLoginMessageL2S_PhoneCode
{
	uint								uServerId;
	wchar								sPhoneNum[PhoneNumLen];
	uint								uIPAddress;
}*PSubCSSMSLoginMessageL2S_PhoneCode;


typedef struct SubCSSMSLoginMessageS2L_PhoneCode
{
#define SMSError_MachineIdTooMany		1
#define SMSError_IPTooMany				2
#define SMSError_PhoneTooMany			3
#define SMSError_SystemError			4

	uint								uServerId;
	wchar								sPhoneNum[PhoneNumLen];
	uint								uCode;
	byte								cbSuccess;
	byte								cbErrorCode;
}*PSubCSSMSLoginMessageS2L_PhoneCode;





















#pragma pack()

#endif