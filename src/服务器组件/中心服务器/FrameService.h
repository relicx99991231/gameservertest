/*****************************************************************
* File Name		: FrameService.h
* Description	:
* Author		:
* Date			: 2018-12-20 20:28:07
*****************************************************************/




#ifndef FrameService_H_2018_12_20_20_28_07
#define FrameService_H_2018_12_20_20_28_07







class ServerBase;
class LoginServer;
class GameServer;
class SMSServer;



typedef std::map<uint, ServerBase*>			ServerMap;


class FrameService : public INetworkEvent, public ITimerEvent, public IDBRequestEvent, public IDBResponseEvent, public ICommandEvent
{
	/* 连接绑定信息 */
public:
	BindParameter							m_BindParameters[ListenerMax_Center][ConnectionMax_Center];
	GameAllConfig							m_GameAllConfig;
	GameRuntimeConfig						m_GameRuntimeConfig;
	/* 内核接口 */
public:
	bool									m_bStarted;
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
private:
	ServerMap								m_mapLoginServers;
	ServerMap								m_mapGameServers;
	SMSServer *								m_pSMSServer;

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


	/*功能接口*/
public:
	bool SendMessage(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnNetworkRegister(ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter);

	void BroadcastGameServers(uint uServerId);
	bool BroadcastGameServerMessage(ushort usServerKind, uint uServerId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
	bool BroadcastLoginServerMessage(uint uServerId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
	bool BroadcastSMSServerMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	SMSServer* GetSMSServer() { return this->m_pSMSServer; }
};












#endif