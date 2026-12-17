/*****************************************************************
* File Name		: FrameCommonStructs.h
* Description	: 
* Author		:
* Date			: 2018-12-20 20:28:07
*****************************************************************/




#ifndef FrameCommonStructs_H_2018_12_20_20_28_07
#define FrameCommonStructs_H_2018_12_20_20_28_07



typedef struct BindParameter
{
	ushort							usListenerId;
	ushort							usConnId;
	uint							uSocketId;
	uint							uRemoteAddr;
	ushort							usRemotePort;

	uint64							u64LinkTick;
	uint64							u64LastRecvTick;
	uint							uSecRecvPacketCount;

	uint							uUserId;
	bool							bLogining;
	pvoid							pvBindData;

	void OnLink(uint uSocketIdTemp, ushort usListenerIdTemp, ushort usConnIdTemp, uint uRemoteAddrTemp, ushort usRemotePortTemp)
	{
		this->usListenerId = usListenerIdTemp;
		this->usConnId = usConnIdTemp;
		this->uSocketId = uSocketIdTemp;
		this->uRemoteAddr = uRemoteAddrTemp;
		this->usRemotePort = usRemotePortTemp;

		this->u64LinkTick = GetTickCount64R();
		this->u64LastRecvTick = GetTickCount64R();
		this->uSecRecvPacketCount = 0;

		this->uUserId = 0;
		this->bLogining = false;
		this->pvBindData = NULL;
	}

	void OnShut()
	{
		this->Reset();
	}

	bool IsSameLink(uint uSocketIdTemp) { return (uSocketIdTemp == this->uSocketId); }

	bool HasLogin() { return (this->pvBindData != NULL || this->uUserId != 0); }
	bool IsLogining() { return this->bLogining; }

	void OnLogining() { this->bLogining = true; }
	void OnLoginSuccess(pvoid pvBindDataTemp, uint uUserIdTemp = 0)
	{
		this->pvBindData = pvBindDataTemp;
		this->uUserId = uUserIdTemp;
	}
	void OnLoginFailure() { this->bLogining = false; }

	void OnLogout()
	{
		this->uUserId = 0;
		this->bLogining = false;
		this->pvBindData = NULL;

		this->u64LinkTick = GetTickCount64R();
	}

	void Reset()
	{
		this->usListenerId = 0;
		this->usConnId = 0;
		this->uSocketId = 0;
		this->uRemoteAddr = 0;
		this->usRemotePort = 0;

		this->u64LinkTick = 0;

		this->uUserId = 0;
		this->bLogining = false;
		this->pvBindData = NULL;
	}
}*PBindParameter;






typedef struct tagMenuInfo
{
	uint							uId;
	wchar							sName[NameLen];
	PFNEnableCheck					pfEnableCheck;
	PFNOnClick						pfOnClick;
}MenuInfo, * PMenuInfo;



typedef struct GameBaseConfig
{
	uint							uLogLevel;

	byte							cbLogOpened[LogType_Max];
}*PGameBaseConfig;

typedef struct GameDBConfig
{
	wchar							sDBAddr[IPLen];
	ushort							usDBPort;

	wchar							sDBUser[NameLen];
	wchar							sDBPass[NameLen];

	wchar							sDBName[NameLen];
}*PGameDBConfig;

typedef struct GameAllConfig
{
	//内核配置
	GlobalNetworkConfigure			kernelConfig;

	//消息队列配置
	GlobalMQConfigure				mqConfig;

	//安全配置
	NetSafeConfigure				netSafeConfig;

	//基础配置
	GameBaseConfig					baseConfig;

	//数据库配置
	GlobalDBConfigure				kdbConfig;
	GameDBConfig					dbConfig;
}*PGameAllConfig;

typedef struct GameRuntimeConfig
{
	wchar							sName[NameLen];

	ushort							usListenPort;
	ushort							usListenLimit;

	ushort							usGateListenPort;
	ushort							usGateListenLimit;

	wchar							sCenterIP[IPLen];
	ushort							usCenterPort;
}*PGameRuntimeConfig;

typedef struct StartConfig
{
	uint							uServerId;
}*PStartConfig;

typedef struct GameServerInfo
{
	byte							cbUpdating;					//是否正在更新

	ushort							usKindId;					//游戏类型
	uint							uServerId;					//服务器Id
	ushort							usPort;
	wchar							sName[NameLen];				//房间名字
}*PGameServerInfo;

typedef struct GameKindInfo
{
	byte							cbUpdating;

	ushort							usKindId;
	wchar							sName[NameLen];
}*PGameKindInfo;






#endif