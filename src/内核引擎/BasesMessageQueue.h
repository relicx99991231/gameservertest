/*****************************************************************
* File Name		: BasesMessageQueue.h
* Description	: 消息队列.
* Author		: 
* Date			: 2016-06-17 18:56:22
*****************************************************************/



#ifndef BasesMessageQueue_H_2016_06_17_18_56_22
#define BasesMessageQueue_H_2016_06_17_18_56_22

#pragma once

enum QueueEventType
{
	/*
	 * Socket 连接成功/断开连接/消息处理.
	 */
	QET_NetworkBind,											//Socket连接成功
	QET_NetworkShut,											//Socket断开连接
	QET_NetworkRead,											//Socket接收
	QET_SocketLink,												//Socket连接成功
	QET_SocketShut,												//Socket断开连接
	QET_SocketRead,												//Socket接收

	/*
	 * 定时器消息.
	 */
	QET_Timer,													//定时器

	/*
	 * 数据库请求/回复消息.
	 */
	QET_DBRequest,												//数据库请求
	QET_DBResponse,												//数据库回复

	/*
	 * 文件请求/回复消息
	 */
	QET_FileRequest,											//文件请求
	QET_FileResponse,											//文件回复

	/*
	 * 命令消息.
	 */
	QET_Command,												//自定义命令
	QET_Max
};

/*
 * 消息队列基础定义
 */
typedef struct tagQueueEventBase
{
	ListHead				lhEvent;							//队列
	QueueEventType			eventType;							//事件类型
	uint64					u64TickBegin;						//事件开始时间
}QueueEventBase, *PQueueEventBase;

/*
 * 消息队列网络连接
 */
typedef struct tagQueueEventNetworkBind : public QueueEventBase
{
	uint					uSocketId;							//网络ID
	uint					uDestAddr;							//目标地址
	ushort					usDestPort;							//目标端口
}QueueEventNetworkBind, *PQueueEventNetworkBind;

/*
 * 消息队列网络断开
 */
typedef struct tagQueueEventNetworkShut : public QueueEventBase
{
	uint					uSocketId;							//网络ID
	uint					uReason;							//原因
	uint					uErrCode;							//错误码
	bool					bHasBind;							//是否链接
}QueueEventNetworkShut, *PQueueEventNetworkShut;

/*
 * 消息队列网络消息
 */
typedef struct tagQueueEventNetworkRead : public QueueEventBase
{
	uint					uSocketId;							//网络ID
	ushort					usMainId;							//消息主Id
	ushort					usSubId;							//消息子Id
	uint					uSendIndex;							//发送索引
	uint					uRecvIndex;							//接收索引
	ushort					usDataSize;							//消息大小
}QueueEventNetworkRead, *PQueueEventNetworkRead;

/*
 * 消息队列定时器事件
 */
typedef struct tagQueueEventTimer : public QueueEventBase
{
	uint					uId;								//定时器Id
	ushort					usDataSize;							//消息大小
}QueueEventTimer, *PQueueEventTimer;

/*
 * 消息队列数据库请求
 */
typedef struct tagQueueEventDBRequest : public QueueEventBase
{
	uint					uId;								//数据库请求Id
	ushort					usDataSize;							//消息Id
}QueueEventDBRequest, *PQueueEventDBRequest;

/*
 * 消息队列数据库回复
 */
typedef struct tagQueueEventDBResponse : public QueueEventBase
{
	uint					uId;								//数据库回复Id
	ushort					usDataSize;							//回复数据长度
}QueueEventDBResponse, *PQueueEventDBResponse;

/*
 * 消息队列文件请求
 */
typedef struct tagQueueEventFileRequest : public QueueEventBase
{
	uint					uId;
	uint					uDataSize;
}QueueEventFileRequest, *PQueueEventFileRequest;

/*
 * 消息队列文件回复
 */
typedef struct tagQueueEventFileResponse : public QueueEventBase
{
	uint					uId;
	uint					uDataSize;
}QueueEventFileResponse, * PQueueEventFileResponse;

/*
 * 消息队列命令消息
 */
typedef struct tagQueueEventCommand : public QueueEventBase
{
	uint					uId;								//命令Id
	ushort					usDataSize;							//消息长度
}QueueEventCommand, *PQueueEventCommand;


enum QueueType
{
	QT_Ordered,
	QT_UnOrdered,
	QT_Max
};

enum QueueStatus
{
	QS_Dispatching,
	QS_StoppingDispatch,
	QS_StoppedDispatch
};

/*
 * 消息队列线程队列信息
 */
#define ContextThreadMax			(32)						//消息队列处理线程最大数量
typedef struct tagQueueEventContextInfo
{
	ConditionVariable		cvEvents[QT_Max];					//条件变量
	ListHead				lhEvents[QT_Max];					//有序事件队列
	ConditionVariable		cvDBEvents[QT_Max];					//数据库条件变量
	ListHead				lhDBEvents[QT_Max];					//数据库有序事件队列
	ConditionVariable		cvFileEvents[QT_Max];				//文件条件变量
	ListHead				lhFileEvents[QT_Max];				//文件有序事件队列
	bool					bOrderedThread;						//是否开启有序队列
	bool					bDBOrderedThread;					//是否开启数据有序队列
	bool					bFileOrderedThread;					//是否开启文件有序队列
	uint					uUnOrderedThreadCount;				//无序队列数量
	uint					uDBUnOrderedThreadCount;			//数据库无序队列数量
	uint					uFileUnOrderedThreadCount;			//文件无序队列数量
	std::thread *			pContextThread[ContextThreadMax];	//处理线程 0:有序队列处理线程 1-N为无序队列处理线程
	std::thread *			pDBContextThread[ContextThreadMax];	//数据库处理线程 0:有序队列处理线程 1-N为无序队列处理线程
	std::thread *			pFileContextThread[ContextThreadMax];//文件处理线程 0:有序队列处理线程 1-N为无序队列处理线程
	QueueStatus				qs[ContextThreadMax];
	QueueStatus				qsdb[ContextThreadMax];
	QueueStatus				qsfile[ContextThreadMax];
	ModuleStatus			ms;
}QueueEventContextInfo, *PQueueEventContextInfo;

typedef struct tagQueueEventInfo
{
	ConditionVariable *		pcv[QT_Max];
	ListHead *				plh[QT_Max];
	IEvent *				pIEvent;							//事件处理
}QueueEventInfo, *PQueueEventInfo;

/*
 * 每个事件对应一个消息处理模块
 * 每个模块分为1个单线程处理队列 | N个无序队列 （ID为0，则为单线程队列 ID>0则为无序队列）
 * 单线程处理队列从队列获所有数据，然后依次执行。
 * 无序队列，每个线程从队列里面获取一个数据，处理，然后进行下次处理
 */

class MessageQueueManager : public Module
{
public:
	MessageQueueManager();

	~MessageQueueManager();

	static MessageQueueManager * GetInstance();

	//注册Context
	bool RegisterContext(PGlobalMQConfigure pConfig);

	bool UnRegisterContext();

	//绑定事件回调
	bool BindEventHandler(QueueEventType eType, IEvent * pIEvent);

	void PushQueueEvent(PQueueEventBase pEvent, bool bOrdered);

	void StopDispatching();

private:
	bool OnStart();

	bool OnStop();

private:
	void ReleaseEvents(PQueueEventContextInfo pContextInfo, QueueType eQueueType);

	void MessageQueueDealer(bool bOrdered, bool bDB, bool bFile, uint uThreadId);

private:
	PQueueEventContextInfo				m_pContextInfo;							//消息处理
	QueueEventInfo						m_pEventInfo[QET_Max];
};













#endif