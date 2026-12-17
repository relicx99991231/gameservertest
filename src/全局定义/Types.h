#ifndef Types_H
#define Types_H





#define LogColor_Fatal					(0x000000FF)			//红色
#define LogColor_Error					(0x00B5EBFF)			//红色
#define LogColor_Warn					(0x00B5EBFF)			//红色
#define LogColor_Info					(0x0000FF00)			//绿色
#define LogColor_Normal					(0x00B5EBFF)			//灰色
#define LogColor_Debug					(0x00FFFFFF)			//白色




/*
 * listenerid&0xff<<24 | roundid&0xff<<16 | socketid &0xffff
 */


#define ListenerId						usListenerId
#define RoundId							usRoundId
#define ConnectionId					usConnectionId

#define ListenerIdEx					usListenerIdEx
#define RoundIdEx						usRoundIdEx
#define ConnectionIdEx					usConnectionIdEx

#define UseListenerId(socketid)			ushort usListenerId = (((socketid) >> 24) & 0xFF)
#define UseRoundId(socketid)			ushort usRoundId = (((socketid) >> 16) & 0xFF)
#define UseConnectionId(socketid)		ushort usConnectionId = ((socketid) & 0xFFFF)

#define UseListenerIdEx(socketid)		ushort usListenerIdEx = (((socketid) >> 24) & 0xFF)
#define UseRoundIdEx(socketid)			ushort usRoundIdEx = (((socketid) >> 16) & 0xFF)
#define UseConnectionIdEx(socketid)		ushort usConnectionIdEx = ((socketid) & 0xFFFF)

#define BatchIdMax						(1000000)
#define BatchIdAll						(0xFFFFFFFF)

#define MakeSocketId(listenerid, roundid, connectionid) ((((uint)(listenerid)&0xFF) << 24) | (((uint)(roundid)&0xFF) << 16) | ((uint)(connectionid)&0xFFFF))
#define MakeBatchSocketId(listenerid)	(((uint)(listenerid)&0xFF) << 24)


enum LogLevel
{
	LL_Fatal 							= 0,						//致命错误（程序无法继续运行）
	LL_Error							= 0,						//状态错误（程序可继续运行，但很有可能会出问题）
	LL_Info								= 0,						//一般信息（程序运行中的一般信息，显示当前状态）
	LL_Normal							= 0,						//普通日志（用于存在开关的日志）
	LL_Warn1							= 3,						//警告错误（用于程序存在错误，但不影响正常运行，比如数据库异常，逻辑校验失败）
	LL_Warn2							= 4,						//警告错误（用于性能警告）
	LL_Warn3							= 5,						//警告错误（非法的数据或者请求，攻击信息，网络异常）
	LL_Debug1							= 6,						//调试信息（频繁输出的信息，用于调试，频繁度不高，比如网络心跳异常，登录，退出等）
	LL_Debug2							= 7,						//调试信息（频繁输出的信息，用于调试，频繁度普通，比如功能逻辑）
	LL_Debug3							= 8,						//调试信息（频繁输出的信息，用于调试，频繁度很高，比如网络连接/断开）
	LL_Debug4							= 9,						//调试信息（频繁输出的信息，用于调试，频繁度稍高，比如网络消息接收/发送）
	LL_Max								= 10
};



//网络配置
typedef struct tagGlobalNetworkConfigure
{
	ushort					usWorkerThreadCount;					//工作线程数量
	uint					uEncryptKey;							//加密密钥
}GlobalNetworkConfigure, *PGlobalNetworkConfigure;


//数据库配置
typedef struct tagGlobalDBConfigure
{
	bool					bDBOrderedThread;
	ushort					usDBUnOrderedThreadCount;
}GlobalDBConfigure, *PGlobalDBConfigure;

//消息队列配置
typedef struct tagGlobalMQConfigure
{
	bool					bOrderedThread;
	ushort					usUnOrderedThreadCount;

	bool					bDBOrderedThread;
	ushort					usDBUnOrderedThreadCount;

	bool					bFileOrderedThread;
	ushort					usFileUnOrderedThreadCount;
}GlobalMQConfigure, *PGlobalMQConfigure;


//网络安全配置

enum NetSafeRule
{
	NSR_Disconnect,																						//断开连接
	NSR_ForbidConnectTime,																				//加入动态列表
	NSR_ForbidConnectTimeless																			//加入永久列表
};

typedef struct tagNetSafeConfigure
{
	byte										cbOpenWhiteList;										//是否开启白名单
	byte										cbOpenBlackList;										//是否开启黑名单

	uint64										u64ForbidConnectTime;									//动态黑名单时长

	uint64										u64SendCacheLimit;										//发包缓存限制(限制缓存 防止攻击)
	byte										cbSendExceptionRule;									//发包溢出决策

	uint64										u64RecvPacketLimit;										//每秒收包限制(0不限制)
	uint64										u64RecvPacketSizeLimit;									//收包大小限制(限制大小 防止攻击)
	byte										cbRecvExceptionRule;									//收包溢出决策

	uint64										u64IPConnectionLimit;									//单IP连接数量限制
}NetSafeConfigure, * PNetSafeConfigure;





typedef struct tagMemoryPoolInfo
{
	uint64										u64TotalCacheSize, TotalCacheCount;
	uint64										u64IdleCacheCount, u64IdleCacheSize;
	uint64										u64UsedCacheCount, u64UsedCacheSize;
}MemoryPoolInfo, *PMemoryPoolInfo;

typedef struct tagConnectionInfo
{
	uint										uCountConnecting;										// 连接中/侦听中数量
	uint										uCountConnected;										// 已经连接数量
	uint										uCountDisconnecting;									// 正在断开数量
	uint64										u64LastCollectTick;										// 上次统计时间戳
	uint64										u64SendCacheLeftTotal;									// 剩余发送缓存
	uint64										u64SendPacketsLeftTotal;								// 剩余发送缓存包
	uint64										u64SendBytesTotal, u64RecvBytesTotal;					// 总收发流量
	uint64										u64SendPacketsTotal, u64RecvPacketsTotal;				// 总收发数据包
	uint64										u64SendBytesSpeed, u64RecvBytesSpeed;					// 收发流量速度
	uint64										u64SendPacketsSpeed, u64RecvPacketsSpeed;				// 收发数据包速度
}ConnectionInfo, * PConnectionInfo;







#endif