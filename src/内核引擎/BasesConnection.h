/*****************************************************************
* File Name		: BasesConnection.h
* Description	: Connection.
* Author		: 
* Date			: 2015-8-30 23:07:46
*****************************************************************/



#ifndef BasesConnection_H_2015_8_30_23_07_46
#define BasesConnection_H_2015_8_30_23_07_46

#pragma once


enum ConnectionStatus
{
	ConnectionS_Disconnected			= 0x0201,						//断开状态
	ConnectionS_Connecting				= 0x0C02,						//连接中
	ConnectionS_Connected				= 0x0804,						//已连接
	ConnectionS_Disconnecting			= 0x0108						//正在断开
};

#define InvalidConnectionId				(0)								//无效连接Id

#define DisconnectTimeout				(5000)							//断开超时
#define HeartBeatTimeout				(15000)							//心跳超时时间
#define HeartBeatCheckTimeout			(5000)							//心跳检查时间


class NetConnection;

enum TransType
{
	TT_Invalid,															// 无效操作
	TT_Accept,															// 接受操作
	TT_Connect,															// 连接操作
	TT_Send,															// 发送操作
	TT_Recv																// 接收操作
};

enum ShutdownReason
{
	SR_NormalClose,														// 正常关闭
	SR_OutOfMemory,														// 内存不足
	SR_NetworkError,													// 网络错误
	SR_RemoteClose,														// 远程断开
	SR_ForbidConnect,													// 禁止连接
	SR_CacheFull,														// 缓冲区满
	SR_InvalidClient,													// 非法客户端
};

enum ConnectionType
{
	CT_Invalid,
	CT_Server,
	CT_Client
};

typedef struct tagConnectionSRInfo
{
	uint64								u64SendCacheLeft;
	uint64								u64SendPacketsLeft;
	uint64								u64SendBytes;
	uint64								u64RecvBytes;
	uint64								u64SendPackets;
	uint64								u64RecvPackets;

	void Clear()
	{
		this->u64SendCacheLeft = 0;
		this->u64SendPacketsLeft = 0;

		this->Reset();
	}

	void Reset()
	{
		this->u64SendBytes = 0;
		this->u64RecvBytes = 0;
		this->u64SendPackets = 0;
		this->u64RecvPackets = 0;
	}
}ConnectionSRInfo, *PConnectionSRInfo;

typedef struct tagIOParameter
{
	/*
	 * 重叠IO相关
	 */
	inline void ResetOverlapped() { ZeroMemory(&this->m_ol, sizeof(this->m_ol)); }

	inline OVERLAPPED * GetOverlapped() { return &this->m_ol;}
	inline char * GetTransBuffer() { return this->m_wsaBuf.buf; }
	inline WSABUF * GetTransWSABUF() { return &this->m_wsaBuf; }
	inline TransType GetTransType() { return this->m_eTransType; }

	inline void SetTransSize(uint uLen) { this->m_wsaBuf.len = uLen; }
	inline void SetTransType(TransType eTransType) {
		this->ResetOverlapped();
		this->m_eTransType = eTransType;
	}

	/*
	 * 连接相关
	 */
	inline pvoid GetConnection() { return this->m_pConnection; }

	/*
	 * 状态接口
	 * IsTransing: 是否正在传输
	 * SetTransing: 设置传输状态
	 * IsTransShuted: 传输是否关闭
	 * SetTransShuted: 设置传输关闭状态
	 */
	inline bool IsTransing() { return this->m_bTransing; }
	inline void SetTransing(bool bTransing) { this->m_bTransing = bTransing; }
	inline bool IsTransShuted() { return this->m_bTransShuted; }
	inline void SetTransShuted(bool bShut) { this->m_bTransShuted = bShut; }
	

	/*
	 * 初始化接口
	 * Initialize: 初始化
	 * Reset: 重置
	 */
	inline void Initialize(pvoid pConnection)
	{
		this->m_wsaBuf.buf = (char *)this->m_cbTransCache;
		this->SetTransType(TT_Invalid);

		this->m_pConnection = pConnection;

		this->Reset();
	}
	inline void Reset()
	{
		this->ResetOverlapped();
		this->SetTransing(false);
		this->SetTransShuted(false);
	}



	/*
	 * 数据结构
	 */
	OVERLAPPED							m_ol;							// 重叠IO结构
	WSABUF								m_wsaBuf;						// 重叠操作BUFFER
	TransType							m_eTransType;					// 操作类型

#define TransCacheLen			8192
#define TemploryCacheLen		16384
	byte								m_cbTransCache[TransCacheLen];	// 传输缓存

	pvoid								m_pConnection;					// 连接句柄

	bool								m_bTransing;					// 数据是否正在传输
	bool								m_bTransShuted;					// 数据传输通道是否关闭
}IOParameter, *PIOParameter;

#define ConnBatchIdCount				(10)

class NetConnection
{
public:
	ListHead							m_ListHead;									// 链表

public:
	Locker								m_locker;									// 连接互斥锁
	SOCKET								m_socket;									// SOCKET句柄
	ConnectionStatus					m_cs;										// 连接状态

	IOParameter							m_IOParameterSend, m_IOParameterRecv;		// 收发IO信息

	ushort								m_usRecvCacheDataCount;						// 接收缓存大小
	byte								m_cbTemploryRecvCache[TemploryCacheLen];	// 临时接收缓存
	ListHead							m_lhSendCache;								// 发送缓存

	uint								m_uRemoteAddress;							// 远程地址
	ushort								m_usRemotePort;								// 远程端口

	ShutdownReason						m_eShutdownReason;							// 断开原因
	uint								m_uReasonCode;								// 错误码
	uint64								m_u64Timeout;								// 超时时间(长时间无数据传输或者断开操作超时)
	uint64								m_u64SendHeartBeatTimeout;					// 发送心跳超时

	uint								m_uBatchId[ConnBatchIdCount];				// 批次Id
	uint								m_uConnectId;								// 连接Id
	ushort								m_usRoundId;								// RoundId
	ushort								m_usListenerId;								// ListenerId
	uint64								m_u64Ping;									// Ping.
	bool								m_bHasPostBind;								// 是否发送link事件

	uint64								m_u64ConnectedTick;							// 连接时间

	int									m_nRandCode;								//随机码

	ConnectionSRInfo					m_SRInfo;

public:
	NetConnection();
	~NetConnection();

	/*
	 * 初始化接口
	 */
	virtual void Initlialize(ushort usListenerId, uint uConnectId);


	/*
	 * SOCKET操作接口
	 * CreateSocket: 创建SOCKET
	 * CloseSocket: 关闭SOCKET
	 * ShutdownSendRecv: 终止收发数据
	 * ClearSendCache: 清空发送缓存
	 */
	bool CreateSocket();
	void CloseSocket();
	void ShutdownSendRecv(int nShut);
	void ClearSendCache();

	/*
	 * 连接状态接口
	 * SetConnectionStatus: 设置连接状态
	 * GetConnectionStatus: 获取连接状态
	 * IsDisconnecting: 连接是否正在断开
	 * GetConnectionId: 获取连接Id
	 */
	bool SetConnectionStatus(ConnectionStatus cs, bool bSupportFailure = false);
	inline ConnectionStatus GetConnectionStatus() { return this->m_cs; }
	bool IsDisconnecting() {
		return (this->GetConnectionStatus() == ConnectionS_Disconnecting);
	}
	uint GetSocketId() { return MakeSocketId(this->m_usListenerId, this->m_usRoundId, this->m_uConnectId); }
	void MakeRoundId() { this->m_usRoundId++; if (this->m_usRoundId == 0) { this->m_usRoundId = 1; } }
	void SetHasPostBind(bool bHasPostBind) { this->m_bHasPostBind = bHasPostBind; }

	/*
	 * 功能接口
	 * ConnectEx: 投递连接服务器请求
	 * AcceptEx: 投递等待连接请求
	 * DisconnectEx: 投递断开连接请求
	 */
	bool ConnectEx(wchar * sAddress, ushort usRemotePort);
	bool AcceptEx();
	void DisconnectEx(ShutdownReason eShutdownReason, uint uReasonCode = 0);

	void SetBatchEnable(uint uBatchId, byte cbEnable);
	bool SendData(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex);

	/*
	 * 通知接口
	 * OnConnectEx: 连接成功通知
	 * OnAcceptEx: 接受连接通知
	 * OnLink: 连接绑定
	 * OnShut: 连接断开
	 * OnRead: 数据收到
	 */
	void OnConnectEx();
	void OnAcceptEx();
	void OnLink();
	void OnShut();
	void OnRead();

	/*
	 * 连接关闭检测
	 */
	bool CheckClosed();

	/*
	 * 网络消息处理接口
	 * SendMessage: 投递发送IO请求，将消息从消息队列投递到网络接口
	 * RecvMessage: 投递接收IO请求，通知IO设备读取网络消息
	 *
	 * OnSendCompleted: 消息发送完成通知
	 * OnRecvCompleted: 消息接收完成通知
	 */
	void SendMessage();
	void RecvMessage();

	void OnSendCompleted(uint uSendBytes);
	void OnRecvCompleted(pbyte pbRecvBytes, uint uRecvBytesLen);

	void SetPing(uint64 u64Ping) { this->m_u64Ping = u64Ping; }
	uint64 GetPing() { return this->m_u64Ping; }

	void SetRandCode(int nRand) { this->m_nRandCode = nRand; }
	int GetRandCode() { return this->m_nRandCode; }

	void GetConnectionCollectData(PConnectionSRInfo pSRInfo);
};




#endif