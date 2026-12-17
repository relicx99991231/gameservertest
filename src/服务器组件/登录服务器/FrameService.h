/*****************************************************************
* File Name		: FrameService.h
* Description	:
* Author		:
* Date			: 2018-12-20 20:28:07
*****************************************************************/




#ifndef FrameService_H_2018_12_20_20_28_07
#define FrameService_H_2018_12_20_20_28_07

#define Log_UserRequestFalse			LogType_UserCustom

#define DebugRequest(mainid, subid, err, conninfo)						{ NormalLog(Log_UserRequestFalse, TEXT("(%d)[%d-%d]: %s"), __LINE__, mainid, subid, err); PFrameService->SendUserMessage(mainid, subid, err, conninfo);}


typedef std::map<ushort, GateServer*>		GateMap;
typedef std::map<ushort, GameKindInfo>		GameKindMap;
typedef std::map<uint, GameServerInfo>		GameServerMap;

class FrameService : public INetworkEvent, public ITimerEvent, public IDBRequestEvent, public IDBResponseEvent, public ICommandEvent
{
	/* 连接绑定信息 */
public:
	BindParameter							m_BindParameters[ListenerMax_Login][ConnectionMax_Login];
	GameAllConfig							m_GameAllConfig;
	GameRuntimeConfig						m_GameRuntimeConfig;
	StartConfig								m_StartConfig;

	/* 基础数据 */
public:
	bool									m_bStarted;
	bool									m_bService;

	/* 内核接口 */
public:
	static INetworkEngine *					s_pINetworkEngine;
	static ITimerEngine *					s_pITimerEngine;
	static IDBEngine *						s_pIDBEngine;
	static ICommandEngine *					s_pICommandEngine;
	static ILoggerEngine *					s_pILoggerEngine;
	static IConfigureEngine *				s_pIConfigureEngine;
	static IDllLoaderEngine *				s_pIDllLoaderEngine;
		
	static ConnectionInfo					s_ConnectionInfo;

	/*功能数据*/
public:
	GateMap									m_mapGateServers;
	GameKindMap								m_mapGameKinds;
	GameServerMap							m_mapGameServers;
	CenterServer							m_CenterServer;

public:
	FrameService();
	~FrameService();
public:
	static FrameService* GetInstance();
	static void WriteLog(COLORREF clrLogColor, const wchar* sFile, int nLine, const wchar* sFormat, ...);
	/*控制接口*/
public:
	bool Initialize();
		
	bool Start();
	void Stop();
	void OnStarted();
		
	void UnInitialize();
		
	bool IsStart() { return this->m_bStarted; }
	/*窗口接口*/
public:
	void UpdateWindowName();
	/*网络事件*/
public:
	PBindParameter GetBindParameter(uint uSocketId, bool bIsBinded);
		
	virtual bool OnNetworkBindEvent(uint uSocketId, uint uRemoteAddr, ushort usRemotePort);
	virtual void OnNetworkShutEvent(uint uSocketId, uint nReason, uint uErrCode);
	virtual bool OnNetworkReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex);
	virtual bool OnSocketBindEvent(uint uSocketId);
	virtual void OnSocketShutEvent(uint uSocketId, uint nReason, uint uErrCode, bool bHasBind);
	virtual bool OnSocketReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex);
		
	/*定时器事件*/
public:
	virtual bool OnTimerEvent(uint uId, pvoid pvData, ushort usDataSize);
		
	/*数据库请求事件*/
public:
	bool InitDatabase();
		
	virtual bool OnDBRequestEvent(uint uThreadId, uint uId, pvoid pvData, ushort usDataSize);
		
	/*数据库回复事件*/
public:
	virtual bool OnDBResponseEvent(uint uId, pvoid pvData, ushort usDataSize);
		
	/*自定义命令事件*/
public:
	virtual bool OnCommandEvent(uint uId, pvoid pvData, ushort usDataSize);
		
	/*参数接口*/
public:
	void InitStartParameter();
	void ReloadConfig();
	void FlushConfig();


	/*中心服务器消息*/
public:
	bool OnSocketCenterRegister(ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter);

	/*网关消息*/
public:
	bool OnNetworkGateRegister(ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter);

	/*功能接口*/
public:
	//数据库请求
	bool SendConnDBRequest(uint uId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);

	//消息发送
	bool SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	//发送玩家消息
	bool SendUserMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo, uint uBatchId = 0);
	bool SendUserMessage(ushort usMainId, ushort usSubId, wchar* sMessage, PConnInfo pConnInfo);
	bool SendUserMessage(ushort usMainId, ushort usSubId, wchar * sMessage, GameUser * pUser);
	bool SendUserMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, GameUser* pUser);

	//发送中心服务器消息
	bool SendCenterMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	//网关玩家管理
	void InsertGateUser(uint uSocketId, GameUser* pUser);
	void RemoveGateUser(uint uSocketId, GameUser* pUser);

	//玩家功能
	void OnUserLoginOtherPlace(GameUser* pUser);

};












#endif