/*****************************************************************
* File Name		: FrameCommonDefines.h
* Description	: 
* Author		:
* Date			: 2018-12-20 20:28:07
*****************************************************************/




#ifndef FrameCommonDefines_H_2018_12_20_20_28_07
#define FrameCommonDefines_H_2018_12_20_20_28_07


#define LogBase(sFormat, level, type, color, ...)	{ \
														if(LoggerEngine == NULL) \
															FrameLoggerInterface(color, NULL, 0, sFormat, ##__VA_ARGS__); \
														else \
															LoggerEngine->WriteLog(level, type, color, NULL, 0, sFormat, ##__VA_ARGS__); \
													}


#define FatalLog(sFormat, ...)						LogBase(sFormat, LL_Fatal, LogType_None, LogColor_Fatal, ##__VA_ARGS__)
#define ErrorLog(sFormat, ...)						LogBase(sFormat, LL_Error, LogType_None, LogColor_Error, ##__VA_ARGS__)
#define InfoLog(sFormat, ...)						LogBase(sFormat, LL_Info, LogType_None, LogColor_Info, ##__VA_ARGS__)
#define NormalLog(type, sFormat, ...)				LogBase(sFormat, LL_Normal, type, LogColor_Info, ##__VA_ARGS__)
#define Warn1Log(sFormat, ...)						LogBase(sFormat, LL_Warn1, LogType_None, LogColor_Warn, ##__VA_ARGS__)
#define Warn2Log(sFormat, ...)						LogBase(sFormat, LL_Warn2, LogType_None, LogColor_Warn, ##__VA_ARGS__)
#define Warn3Log(sFormat, ...)						LogBase(sFormat, LL_Warn3, LogType_None, LogColor_Warn, ##__VA_ARGS__)
#define Debug1Log(sFormat, ...)						LogBase(sFormat, LL_Debug1, LogType_None, LogColor_Debug, ##__VA_ARGS__)
#define Debug2Log(sFormat, ...)						LogBase(sFormat, LL_Debug2, LogType_None, LogColor_Debug, ##__VA_ARGS__)
#define Debug3Log(sFormat, ...)						LogBase(sFormat, LL_Debug3, LogType_None, LogColor_Debug, ##__VA_ARGS__)
#define Debug4Log(sFormat, ...)						LogBase(sFormat, LL_Debug4, LogType_None, LogColor_Debug, ##__VA_ARGS__)



enum ServiceStatus
{
	SS_Starting,
	SS_Running,
	SS_Stoping,
	SS_Stopped,
	SS_Max
};


enum ConnectionStatus
{
	CS_Invalid,
	CS_Online,
	CS_Offline
};

typedef std::function<bool(ServiceStatus eStatus)>	PFNEnableCheck;
typedef std::function<void()>						PFNOnClick;


#define MainMenuCountMax							(10)
#define SubMenuCountMax								(20)
#define MenuBaseId									(5000)

#define DefaultPortCenter							(18000)
#define DefaultPortLogin							(17000)
#define DefaultPortGame								(30000)

#define DefaultListenIdCenter						(1)
#define DefaultListenIdLogin						(1)
#define DefaultListenIdGame							(1)
#define DefaultListenIdGate							(1)

#define DefaultConnectionIdCenter					(1)


#define ListenerMax_Center							(5)
#define ConnectionMax_Center						(1000)

#define ListenerMax_Login							(5)
#define ConnectionMax_Login							(500)

#define ListenerMax_Game							(5)
#define ConnectionMax_Game							(500)

#define ListenerMax_Gate							(100)
#define ConnectionMax_Gate							(20000)

#define BatchId_LoginGates							(1)
#define BatchId_GameGates							(1)




#define NetworkEngine								(FrameService::s_pINetworkEngine)
#define TimerEngine									(FrameService::s_pITimerEngine)
#define DBEngine									(FrameService::s_pIDBEngine)
#define FileEngine									(FrameService::s_pIFileEngine)
#define CommandEngine								(FrameService::s_pICommandEngine)
#define LoggerEngine								(FrameService::s_pILoggerEngine)
#define ConfigureEngine								(FrameService::s_pIConfigureEngine)
#define DllLoaderEngine								(FrameService::s_pIDllLoaderEngine)
#define FrameLoggerInterface						(FrameService::WriteLog)
#define FrameConnInfo								(FrameService::s_ConnectionInfo)
#define PFrameService								(FrameService::GetInstance())


#define IsValidServerId(x)							((x) > 0)
#define IsValidGameKind(x)							((x) > 0)
#define IsValidServerKind(x)						((x) > SK_None && (x) < SK_Max)

#define LoServerId(serverid)						((ushort)((serverid) & 0xffff))
#define HiServerId(serverid)						((ushort)(((serverid) >> 16) & 0xffff))


#define Error_UnRegistered							(1)
#define Error_UnHandle								(2)


#define DB_Success									(0)
#define DBErrMsgLen									(256)


#define GlobalEncryptKey							(0xF176A358)
#define EncryptKeyRandTimesMax						(20)
#define KeyOutOfDateTime							(3*24*3600*1000)

#define ConfigEncryptKey							(0)
#define NetEncryptKeyDefault						(0x8F934167U)

#define GetConfigI(key, app, def)					ConfigureEngine->GetConfigureInt(key, app, def, TEXT("./Config.ini"), ConfigEncryptKey)
#define GetConfigS(key, app, out, size, def)		ConfigureEngine->GetConfigureString(key, app, out, size, def, TEXT("./Config.ini"), ConfigEncryptKey)

#define SetConfigI(key, app, v)						ConfigureEngine->SetConfigureInt(key, app, v, TEXT("./Config.ini"), ConfigEncryptKey);
#define SetConfigS(key, app, v)						ConfigureEngine->SetConfigureString(key, app, v, TEXT("./Config.ini"), ConfigEncryptKey);



inline uint MakeGameKey(uint uUserId)
{
	uint uTimes = GetEncryptKey(uUserId) % EncryptKeyRandTimesMax + 1;

	uint uKey = GlobalEncryptKey;

	while (uTimes > 0) { uKey = GetEncryptKey(uKey + uUserId); uTimes--; }

	return uKey;
}

#endif