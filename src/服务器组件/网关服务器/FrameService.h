/*****************************************************************
* File Name		: FrameService.h
* Description	:
* Author		:
* Date			: 2018-12-20 20:28:07
*****************************************************************/




#ifndef FrameService_H_2018_12_20_20_28_07
#define FrameService_H_2018_12_20_20_28_07


typedef struct StartConfigGate : public StartConfig
{
	ushort							usKindId;
	uint							uServerId;
	ushort							usGateId;
	wchar							sAddress[IPLen];
}*PStartConfigGate;



class FrameService : public INetworkEvent, public ITimerEvent, public IDBRequestEvent, public IDBResponseEvent, public ICommandEvent
{
	/* 连接绑定信息 */
public:
	BindParameter							m_BindParameters[ListenerMax_Gate][ConnectionMax_Gate];
	GameAllConfig							m_GameAllConfig;
	GameRuntimeConfig						m_GameRuntimeConfig;
	StartConfigGate							m_StartConfig;

	/* 基础数据 */
public:
	bool									m_bStarted;
	bool									m_bService;

	bool									m_bRegister;
	byte									m_cbMasterType;
	std::map<ushort, uint>					m_mapWaitingAuth;					//等待登录的连接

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
	uint GetMasterSocketId();
		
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
	bool SendMasterMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, PBindParameter pBindParameter);
	void SendLoginFailure(uint uSocketId, byte cbMasterType, wchar* sMessage);

	void AddWaitAuthenSocket(uint uSocketId);
	void DelWaitAuthenSocket(uint uSocketId);
	void RefreshWaitAuthenSocket();

	/*主服务器消息*/
public:
	bool OnSocketRegisterMessage(PBindParameter pBindParameter, ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnSocketNoticeMessage(PBindParameter pBindParameter, ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnSocketNetMessage(PBindParameter pBindParameter, ushort usSubId, pvoid pvData, ushort usDataSize);



	/*登录服务器网络消息*/
public:
	bool OnLoginServerNetMessage(PBindParameter pBindParameter, PSubGateNetMessage_Message pMessage);
	bool OnUserNetworkMessageLogin(PBindParameter pBindParameter, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	/*游戏服务器网络消息*/
public:
	bool OnGameServerNetMessage(PBindParameter pBindParameter, PSubGateNetMessage_Message pMessage);
	bool OnUserNetworkMessageGame(PBindParameter pBindParameter, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
};












#endif