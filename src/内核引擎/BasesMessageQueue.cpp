#include "BasesIncludes.h"


MessageQueueManager * g_pMessageQueueManager = NULL;


MessageQueueManager::MessageQueueManager()
{
	this->m_pContextInfo = NULL;
	ZeroMemory(this->m_pEventInfo, sizeof(this->m_pEventInfo));
}

MessageQueueManager::~MessageQueueManager()
{

}

MessageQueueManager * MessageQueueManager::GetInstance()
{
	return g_pMessageQueueManager;
}

bool MessageQueueManager::RegisterContext(PGlobalMQConfigure pConfig)
{
	if (this->m_pContextInfo != NULL)
	{
		ErrorLog(L"异常：消息队列处理模块注册失败！已经注册。");
		return false;
	}

	if (pConfig->usUnOrderedThreadCount >= ContextThreadMax || pConfig->usDBUnOrderedThreadCount >= ContextThreadMax || pConfig->usFileUnOrderedThreadCount >= ContextThreadMax)
	{
		ErrorLog(L"异常：消息队列注册失败！处理线程数量(%d-%d-%d)不正确。", pConfig->usUnOrderedThreadCount, pConfig->usDBUnOrderedThreadCount, pConfig->usFileUnOrderedThreadCount);
		return false;
	}

	if (pConfig->bOrderedThread == false && pConfig->usUnOrderedThreadCount == 0)
	{
		ErrorLog(L"异常：消息队列注册失败！没有处理线程。");
		return false;
	}

	PQueueEventContextInfo pContextInfo = GNew QueueEventContextInfo();

	if (pContextInfo == NULL)
	{
		ErrorLog(L"异常：消息队列注册失败！内存分配失败。");
		return false;
	}

	pContextInfo->bOrderedThread = pConfig->bOrderedThread;
	pContextInfo->uUnOrderedThreadCount = pConfig->usUnOrderedThreadCount;
	pContextInfo->bDBOrderedThread = pConfig->bDBOrderedThread;
	pContextInfo->uDBUnOrderedThreadCount = pConfig->usDBUnOrderedThreadCount;
	pContextInfo->bFileOrderedThread = pConfig->bFileOrderedThread;
	pContextInfo->uFileUnOrderedThreadCount = pConfig->usFileUnOrderedThreadCount;
	pContextInfo->ms = MS_Starting;

	for (int i = 0; i < QT_Max; i++)
	{
		InitListHead(&pContextInfo->lhEvents[i]);
		InitListHead(&pContextInfo->lhDBEvents[i]);
		InitListHead(&pContextInfo->lhFileEvents[i]);
	}

	ZeroMemory(pContextInfo->pContextThread, sizeof(pContextInfo->pContextThread));
	ZeroMemory(pContextInfo->pDBContextThread, sizeof(pContextInfo->pDBContextThread));
	ZeroMemory(pContextInfo->pFileContextThread, sizeof(pContextInfo->pFileContextThread));

	ZeroMemory(pContextInfo->qs, sizeof(pContextInfo->qs));
	ZeroMemory(pContextInfo->qsdb, sizeof(pContextInfo->qsdb));
	ZeroMemory(pContextInfo->qsfile, sizeof(pContextInfo->qsfile));

	this->m_pContextInfo = pContextInfo;

	for (int i = 0; i < QT_Max; i++)
	{
		for (int j = 0; j < QET_Max; j++)
		{
			if (j == QET_DBRequest)
			{
				this->m_pEventInfo[j].pcv[i] = &this->m_pContextInfo->cvDBEvents[i];
				this->m_pEventInfo[j].plh[i] = &this->m_pContextInfo->lhDBEvents[i];
			}
			else if (j == QET_FileRequest)
			{
				this->m_pEventInfo[j].pcv[i] = &this->m_pContextInfo->cvFileEvents[i];
				this->m_pEventInfo[j].plh[i] = &this->m_pContextInfo->lhFileEvents[i];
			}
			else
			{
				this->m_pEventInfo[j].pcv[i] = &this->m_pContextInfo->cvEvents[i];
				this->m_pEventInfo[j].plh[i] = &this->m_pContextInfo->lhEvents[i];
			}
		}
	}

	if (pContextInfo->bOrderedThread)
	{
		pContextInfo->pContextThread[0] = GNew std::thread(&MessageQueueManager::MessageQueueDealer, this, true, false, false, 0);

		if (pContextInfo->pContextThread[0] == NULL)
		{
			ErrorLog(L"异常：消息队列线程(%lu)创建失败.", 0);
			goto _fail_exit;
		}
	}

	if (pContextInfo->bDBOrderedThread)
	{
		pContextInfo->pDBContextThread[0] = GNew std::thread(&MessageQueueManager::MessageQueueDealer, this, true, true, false, 0);

		if (pContextInfo->pDBContextThread[0] == NULL)
		{
			ErrorLog(L"异常：数据库消息队列线程(%lu)创建失败.", 0);
			goto _fail_exit;
		}
	}

	if (pContextInfo->bFileOrderedThread)
	{
		pContextInfo->pFileContextThread[0] = GNew std::thread(&MessageQueueManager::MessageQueueDealer, this, true, false, true, 0);

		if (pContextInfo->pFileContextThread[0] == NULL)
		{
			ErrorLog(L"异常：文件消息队列线程(%lu)创建失败.", 0);
			goto _fail_exit;
		}
	}

	if (pContextInfo->uUnOrderedThreadCount > 0)
	{
		for (uint uThreadId = 1; uThreadId <= pContextInfo->uUnOrderedThreadCount; uThreadId++)
		{
			pContextInfo->pContextThread[uThreadId] = GNew std::thread(&MessageQueueManager::MessageQueueDealer, this, false, false, false, uThreadId);

			if (pContextInfo->pContextThread[uThreadId] == NULL)
			{
				ErrorLog(L"异常：消息队列线程(%lu)创建失败.", uThreadId);
				goto _fail_exit;
			}
		}
	}

	if (pContextInfo->uDBUnOrderedThreadCount > 0)
	{
		for (uint uThreadId = 1; uThreadId <= pContextInfo->uDBUnOrderedThreadCount; uThreadId++)
		{
			pContextInfo->pDBContextThread[uThreadId] = GNew std::thread(&MessageQueueManager::MessageQueueDealer, this, false, true, false, uThreadId);

			if (pContextInfo->pDBContextThread[uThreadId] == NULL)
			{
				ErrorLog(L"异常：数据库消息队列线程(%lu)创建失败.", uThreadId);
				goto _fail_exit;
			}
		}
	}

	if (pContextInfo->uFileUnOrderedThreadCount > 0)
	{
		for (uint uThreadId = 1; uThreadId <= pContextInfo->uFileUnOrderedThreadCount; uThreadId++)
		{
			pContextInfo->pFileContextThread[uThreadId] = GNew std::thread(&MessageQueueManager::MessageQueueDealer, this, false, false, true, uThreadId);

			if (pContextInfo->pFileContextThread[uThreadId] == NULL)
			{
				ErrorLog(L"异常：文件消息队列线程(%lu)创建失败.", uThreadId);
				goto _fail_exit;
			}
		}
	}

	pContextInfo->ms = MS_Started;

	return true;

_fail_exit:
	this->UnRegisterContext();

	return false;

	
}

bool MessageQueueManager::UnRegisterContext()
{
	PQueueEventContextInfo pContext = this->m_pContextInfo;

	if (pContext == NULL) return true;

	pContext->ms = MS_Stoping;

	pContext->cvEvents[QT_Ordered].WakeAllUp();
	pContext->cvEvents[QT_UnOrdered].WakeAllUp();

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pContextThread[uThreadId] == NULL) continue;

		pContext->pContextThread[uThreadId]->join();

		SafeDelete(pContext->pContextThread[uThreadId]);
	}

	pContext->cvDBEvents[QT_Ordered].WakeAllUp();
	pContext->cvDBEvents[QT_UnOrdered].WakeAllUp();

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pDBContextThread[uThreadId] == NULL) continue;

		pContext->pDBContextThread[uThreadId]->join();

		SafeDelete(pContext->pDBContextThread[uThreadId]);
	}

	pContext->cvFileEvents[QT_Ordered].WakeAllUp();
	pContext->cvFileEvents[QT_UnOrdered].WakeAllUp();

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pFileContextThread[uThreadId] == NULL) continue;

		pContext->pFileContextThread[uThreadId]->join();

		SafeDelete(pContext->pFileContextThread[uThreadId]);
	}

	this->ReleaseEvents(pContext, QT_Ordered);
	this->ReleaseEvents(pContext, QT_UnOrdered);

	pContext->ms = MS_Stopped;

	SafeDelete(this->m_pContextInfo);

	return true;
}

bool MessageQueueManager::BindEventHandler(QueueEventType eType, IEvent * pIEvent)
{
	if (pIEvent == NULL)
	{
		ErrorLog(L"异常：绑定队列处理函数失败！处理接口为空。");
		return false;
	}

	if (this->m_pContextInfo == NULL)
	{
		ErrorLog(L"异常：绑定队列处理函数失败！消息处理模块未注册。");
		return false;
	}

	if (this->m_pEventInfo[eType].pIEvent != NULL)
	{
		ErrorLog(L"异常：绑定队列处理函数失败！消息处理函数(%d)已经注册。", eType);
		return false;
	}

	this->m_pEventInfo[eType].pIEvent = pIEvent;

	return true;
}

void MessageQueueManager::PushQueueEvent(PQueueEventBase pEvent, bool bOrdered)
{
	if (this->m_pContextInfo == NULL || this->m_pContextInfo->ms != MS_Started)
	{
		ErrorLog(L"投递消息异常，Context未启动或已经终止。");
		PDelete(pEvent);
		return;
	}

	PQueueEventInfo pEventInfo = &this->m_pEventInfo[pEvent->eventType];

	if (pEventInfo->pIEvent == NULL)
	{
		ErrorLog(L"投递消息异常，消息处理函数(%d)尚未绑定!", pEvent->eventType);
		PDelete(pEvent);
		return;
	}

	ConditionVariable* pcv = NULL;
	ListHead* plh = NULL;

	if (bOrdered)
	{
		pcv = pEventInfo->pcv[QT_Ordered];
		plh = pEventInfo->plh[QT_Ordered];
	}
	else
	{
		pcv = pEventInfo->pcv[QT_UnOrdered];
		plh = pEventInfo->plh[QT_UnOrdered];
	}

	pcv->Lock();
	ListAddListTail(&pEvent->lhEvent, plh);
	pcv->UnLock();

	pcv->WakeAllUp();
}

void MessageQueueManager::StopDispatching()
{
	PQueueEventContextInfo pContext = this->m_pContextInfo;

	if (pContext == NULL) return;

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pContextThread[uThreadId] == NULL) continue;

		pContext->qs[uThreadId] = QS_StoppingDispatch;
	}

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pDBContextThread[uThreadId] == NULL) continue;

		pContext->qsdb[uThreadId] = QS_StoppingDispatch;
	}

	pContext->cvEvents[QT_Ordered].WakeAllUp();
	pContext->cvEvents[QT_UnOrdered].WakeAllUp();

	pContext->cvDBEvents[QT_Ordered].WakeAllUp();
	pContext->cvDBEvents[QT_UnOrdered].WakeAllUp();

	pContext->cvFileEvents[QT_Ordered].WakeAllUp();
	pContext->cvFileEvents[QT_UnOrdered].WakeAllUp();

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pContextThread[uThreadId] == NULL) continue;

		while (pContext->qs[uThreadId] != QS_StoppedDispatch)
		{
			Waiting(100);
		}
	}

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pDBContextThread[uThreadId] == NULL) continue;

		while (pContext->qsdb[uThreadId] != QS_StoppedDispatch)
		{
			Waiting(100);
		}
	}

	for (uint uThreadId = 0; uThreadId < ContextThreadMax; uThreadId++)
	{
		if (pContext->pFileContextThread[uThreadId] == NULL) continue;

		while (pContext->qsfile[uThreadId] != QS_StoppedDispatch)
		{
			Waiting(100);
		}
	}

	return;
}

bool MessageQueueManager::OnStart()
{
	g_pMessageQueueManager = this;

	return true;
}

bool MessageQueueManager::OnStop()
{
	g_pMessageQueueManager = NULL;

	PQueueEventContextInfo pContext = this->m_pContextInfo;

	if (pContext == NULL) return true;

	this->UnRegisterContext();

	return true;
}

void MessageQueueManager::ReleaseEvents(PQueueEventContextInfo pContextInfo, QueueType eQueueType)
{
	ListHead * pQueueEventList = ListRemoveAll(&pContextInfo->lhEvents[eQueueType]);

	if (pQueueEventList != NULL)
	{
		while (pQueueEventList)
		{
			ListHead* pQueueEvent = pQueueEventList;
			pQueueEventList = pQueueEventList->Next;

			if (pQueueEvent == pQueueEventList)
			{
				pQueueEventList = NULL;
			}
			else
			{
				ListDel(pQueueEvent);
			}

			PQueueEventBase pEvent = ListEntry(pQueueEvent, QueueEventBase, lhEvent);

			SafePDelete(pEvent);
		}
	}

	pQueueEventList = ListRemoveAll(&pContextInfo->lhDBEvents[eQueueType]);

	if (pQueueEventList != NULL)
	{
		while (pQueueEventList)
		{
			ListHead* pQueueEvent = pQueueEventList;
			pQueueEventList = pQueueEventList->Next;

			if (pQueueEvent == pQueueEventList)
			{
				pQueueEventList = NULL;
			}
			else
			{
				ListDel(pQueueEvent);
			}

			PQueueEventBase pEvent = ListEntry(pQueueEvent, QueueEventBase, lhEvent);

			SafePDelete(pEvent);
		}
	}

	pQueueEventList = ListRemoveAll(&pContextInfo->lhFileEvents[eQueueType]);

	if (pQueueEventList != NULL)
	{
		while (pQueueEventList)
		{
			ListHead* pQueueEvent = pQueueEventList;
			pQueueEventList = pQueueEventList->Next;

			if (pQueueEvent == pQueueEventList)
			{
				pQueueEventList = NULL;
			}
			else
			{
				ListDel(pQueueEvent);
			}

			PQueueEventBase pEvent = ListEntry(pQueueEvent, QueueEventBase, lhEvent);

			SafePDelete(pEvent);
		}
	}
}

void MessageQueueManager::MessageQueueDealer(bool bOrdered, bool bDB, bool bFile, uint uThreadId)
{
	ThreadMemoryPoolInit();

	PQueueEventContextInfo pContext = this->m_pContextInfo;
	ConditionVariable * pcv = NULL;
	ListHead * plh = NULL;
	QueueStatus* pqs = NULL;

	const wchar sQueueEventNames[QET_Max][NameLen] = {
		TEXT("NetworkBind"),
		TEXT("NetworkShut"),
		TEXT("NetworkRead"),
		TEXT("SocketLink"),
		TEXT("SocketShut"),
		TEXT("SocketRead"),
		TEXT("Timer"),
		TEXT("DBRequest"),
		TEXT("DBResponse"),
		TEXT("FileRequest"),
		TEXT("FileResponse"),
		TEXT("Command")
	};

	if (bOrdered)
	{
		if (bDB)
		{
			pcv = &pContext->cvDBEvents[QT_Ordered];
			plh = &pContext->lhDBEvents[QT_Ordered];
			pqs = &pContext->qsdb[0];
		}
		else if (bFile)
		{
			pcv = &pContext->cvFileEvents[QT_Ordered];
			plh = &pContext->lhFileEvents[QT_Ordered];
			pqs = &pContext->qsfile[0];
		}
		else
		{
			pcv = &pContext->cvEvents[QT_Ordered];
			plh = &pContext->lhEvents[QT_Ordered];
			pqs = &pContext->qs[0];
		}
	}
	else
	{
		if (bDB)
		{
			pcv = &pContext->cvDBEvents[QT_UnOrdered];
			plh = &pContext->lhDBEvents[QT_UnOrdered];

			pqs = &pContext->qsdb[uThreadId];
		}
		else if (bFile)
		{
			pcv = &pContext->cvFileEvents[QT_UnOrdered];
			plh = &pContext->lhFileEvents[QT_UnOrdered];

			pqs = &pContext->qsfile[uThreadId];
		}
		else
		{
			pcv = &pContext->cvEvents[QT_UnOrdered];
			plh = &pContext->lhEvents[QT_UnOrdered];

			pqs = &pContext->qs[uThreadId];
		}
	}

	ModuleThreadBegin();

	if (pContext->ms == MS_Stoping || pContext->ms == MS_Stopped) break;

	if (*pqs != QS_Dispatching)
	{
		if (*pqs = QS_StoppingDispatch) *pqs = QS_StoppedDispatch;

		continue;
	}

	ListHead * pQueueEventList = NULL;

	pcv->Lock();

	while (true)
	{
		if (pContext->ms == MS_Stoping || pContext->ms == MS_Stopped) break;

		if (*pqs != QS_Dispatching) break;

		if (bOrdered)
		{
			pQueueEventList = ListRemoveAll(plh);
		}
		else
		{
			pQueueEventList = ListRemoveHead(plh);
		}

		if (pQueueEventList != NULL) break;

		if (pcv->Wait(1000000) != ConditionVariable::WS_Notify)
		{
			continue;
		}
	}

	pcv->UnLock();

	while (pQueueEventList)
	{
		ListHead * plhQueueEvent = pQueueEventList;
		pQueueEventList = pQueueEventList->Next;

		if (plhQueueEvent == pQueueEventList)
		{
			pQueueEventList = NULL;
		}
		else
		{
			ListDel(plhQueueEvent);
		}

		PQueueEventBase pEvent = ListEntry(plhQueueEvent, QueueEventBase, lhEvent);
		bool bResult = false;
		bool bException = false;

		if (pContext->ms == MS_Stoping || pContext->ms == MS_Stopped || GlobalMQHackCheck())
		{
			SafePDelete(pEvent);
			continue;
		}

		uint64 u64TickBeginExec = GetTickCount64R();

		[&uThreadId, &bResult, &bException, &pEvent, this]()
		{
			ExceptionCatchBegin();
			//do something.
			switch (pEvent->eventType)
			{
			case QET_NetworkBind:
				{
					uint uSocketId = ((PQueueEventNetworkBind)pEvent)->uSocketId;
					uint uDestAddr = ((PQueueEventNetworkBind)pEvent)->uDestAddr;
					ushort usDestPort = ((PQueueEventNetworkBind)pEvent)->usDestPort;

					bResult = ((INetworkEvent *)this->m_pEventInfo[QET_NetworkBind].pIEvent)->OnNetworkBindEvent(uSocketId, uDestAddr, usDestPort);

					if (bResult == false)
					{
						NetWorker* pNetworker = NetWorker::GetInstance();

						pNetworker->Disconnect(((PQueueEventNetworkBind)pEvent)->uSocketId, true);

						bResult = true;
					}

					pbyte pIP = (pbyte)&uDestAddr;

					NormalLog(LogType_NetLinkShut, TEXT("网络连接Net 端口[%d] 地址[%d.%d.%d.%d : %d] 是否接受[%d]"), uSocketId, pIP[0], pIP[1], pIP[2], pIP[3], usDestPort, bResult ? 1 : 0);
				}
				break;
			case QET_NetworkShut:
				{
					uint uSocketId = ((PQueueEventNetworkShut)pEvent)->uSocketId;
					uint uReason = ((PQueueEventNetworkShut)pEvent)->uReason;
					uint uErrCode = ((PQueueEventNetworkShut)pEvent)->uErrCode;

					bResult = true;
					((INetworkEvent *)this->m_pEventInfo[QET_NetworkShut].pIEvent)->OnNetworkShutEvent(uSocketId, uReason, uErrCode);

					NormalLog(LogType_NetLinkShut, TEXT("网络断开Net 端口[%d] 原因[%d] 错误码[%d]"), uSocketId, uReason, uErrCode);
				}
				break;
			case QET_NetworkRead:
				{
					uint uSocketId = ((PQueueEventNetworkRead)pEvent)->uSocketId;
					ushort usMainId = ((PQueueEventNetworkRead)pEvent)->usMainId;
					ushort usSubId = ((PQueueEventNetworkRead)pEvent)->usSubId;
					ushort usDataSize = ((PQueueEventNetworkRead)pEvent)->usDataSize;
					
					NormalLog(LogType_NetRead, TEXT("网络消息Net 端口[%d] 消息:%d-%d-%d"), uSocketId, usMainId, usSubId, usDataSize);

					if (((PQueueEventNetworkRead)pEvent)->usDataSize > 0)
					{
						bResult = ((INetworkEvent *)this->m_pEventInfo[QET_NetworkRead].pIEvent)->OnNetworkReadEvent(uSocketId, usMainId, usSubId, ((PQueueEventNetworkRead)pEvent) + 1, usDataSize, ((PQueueEventNetworkRead)pEvent)->uSendIndex, ((PQueueEventNetworkRead)pEvent)->uRecvIndex);
					}
					else
					{
						bResult = ((INetworkEvent *)this->m_pEventInfo[QET_NetworkRead].pIEvent)->OnNetworkReadEvent(uSocketId, usMainId, usSubId, NULL, usDataSize, ((PQueueEventNetworkRead)pEvent)->uSendIndex, ((PQueueEventNetworkRead)pEvent)->uRecvIndex);
					}
				}
				break;
			case QET_SocketLink:
				{
					uint uSocketId = ((PQueueEventNetworkBind)pEvent)->uSocketId;
					uint uDestAddr = ((PQueueEventNetworkBind)pEvent)->uDestAddr;
					ushort usDestPort = ((PQueueEventNetworkBind)pEvent)->usDestPort;

					bResult = ((INetworkEvent *)this->m_pEventInfo[QET_SocketLink].pIEvent)->OnSocketBindEvent(uSocketId);

					pbyte pIP = (pbyte)&uDestAddr;

					NormalLog(LogType_NetLinkShut, TEXT("网络连接Loc 端口[%d] 地址[%d.%d.%d.%d : %d] 是否接受[%d]"), uSocketId, pIP[0], pIP[1], pIP[2], pIP[3], usDestPort, bResult ? 1 : 0);
				}
				break;
			case QET_SocketShut:
				{
					uint uSocketId = ((PQueueEventNetworkShut)pEvent)->uSocketId;
					uint uReason = ((PQueueEventNetworkShut)pEvent)->uReason;
					uint uErrCode = ((PQueueEventNetworkShut)pEvent)->uErrCode;

					bResult = true;
					((INetworkEvent *)this->m_pEventInfo[QET_SocketShut].pIEvent)->OnSocketShutEvent(uSocketId, uReason, uErrCode, ((PQueueEventNetworkShut)pEvent)->bHasBind);

					NormalLog(LogType_NetLinkShut, TEXT("网络连接Loc 端口[%d] 原因[%d] 错误码[%d]"), uSocketId, uReason, uErrCode);
				}
				break;
			case QET_SocketRead:
				{
					uint uSocketId = ((PQueueEventNetworkRead)pEvent)->uSocketId;
					ushort usMainId = ((PQueueEventNetworkRead)pEvent)->usMainId;
					ushort usSubId = ((PQueueEventNetworkRead)pEvent)->usSubId;
					ushort usDataSize = ((PQueueEventNetworkRead)pEvent)->usDataSize;

					NormalLog(LogType_NetRead, TEXT("网络消息Loc 端口[%d] 消息:%d-%d-%d"), uSocketId, usMainId, usSubId, usDataSize);

					if (((PQueueEventNetworkRead)pEvent)->usDataSize > 0)
					{
						bResult = ((INetworkEvent *)this->m_pEventInfo[QET_SocketRead].pIEvent)->OnSocketReadEvent(uSocketId, usMainId, usSubId, ((PQueueEventNetworkRead)pEvent) + 1, usDataSize, ((PQueueEventNetworkRead)pEvent)->uSendIndex, ((PQueueEventNetworkRead)pEvent)->uRecvIndex);
					}
					else
					{
						bResult = ((INetworkEvent *)this->m_pEventInfo[QET_SocketRead].pIEvent)->OnSocketReadEvent(uSocketId, usMainId, usSubId, NULL, usDataSize, ((PQueueEventNetworkRead)pEvent)->uSendIndex, ((PQueueEventNetworkRead)pEvent)->uRecvIndex);
					}
				}
				break;
			case QET_Timer:
				{
					uint uId = ((PQueueEventTimer)pEvent)->uId;
					ushort usDataSize = ((PQueueEventTimer)pEvent)->usDataSize;

					NormalLog(LogType_Timer, TEXT("定时器消息 消息:%d-%d"), uId, usDataSize);

					if (((PQueueEventTimer)pEvent)->usDataSize > 0)
					{
						bResult = ((ITimerEvent *)this->m_pEventInfo[QET_Timer].pIEvent)->OnTimerEvent(uId, ((PQueueEventTimer)pEvent) + 1, usDataSize);
					}
					else
					{
						bResult = ((ITimerEvent *)this->m_pEventInfo[QET_Timer].pIEvent)->OnTimerEvent(uId, NULL, usDataSize);
					}
				}
				break;
			case QET_DBRequest:
				{
					uint uId = ((PQueueEventDBRequest)pEvent)->uId;
					ushort usDataSize = ((PQueueEventDBRequest)pEvent)->usDataSize;

					NormalLog(LogType_Database, TEXT("数据库请求 消息:%d-%d"), uId, usDataSize);

					if (((PQueueEventDBRequest)pEvent)->usDataSize > 0)
					{
						bResult = ((IDBRequestEvent *)this->m_pEventInfo[QET_DBRequest].pIEvent)->OnDBRequestEvent(uThreadId, uId, ((PQueueEventDBRequest)pEvent) + 1, usDataSize);
					}
					else
					{
						bResult = ((IDBRequestEvent *)this->m_pEventInfo[QET_DBRequest].pIEvent)->OnDBRequestEvent(uThreadId, uId, NULL, usDataSize);
					}
				}
				break;
			case QET_DBResponse:
				{
					uint uId = ((PQueueEventDBResponse)pEvent)->uId;
					ushort usDataSize = ((PQueueEventDBResponse)pEvent)->usDataSize;

					NormalLog(LogType_Database, TEXT("数据库回复 消息:%d-%d"), uId, usDataSize);

					if (((PQueueEventDBResponse)pEvent)->usDataSize > 0)
					{
						bResult = ((IDBResponseEvent *)this->m_pEventInfo[QET_DBResponse].pIEvent)->OnDBResponseEvent(uId, ((PQueueEventDBResponse)pEvent) + 1, usDataSize);
					}
					else
					{
						bResult = ((IDBResponseEvent *)this->m_pEventInfo[QET_DBResponse].pIEvent)->OnDBResponseEvent(uId, NULL, usDataSize);
					}
				}
				break;
			case QET_FileRequest:
				{
					uint uId = ((PQueueEventFileRequest)pEvent)->uId;
					uint uDataSize = ((PQueueEventFileRequest)pEvent)->uDataSize;

					NormalLog(LogType_File, TEXT("文件请求 消息:%d-%d"), uId, uDataSize);

					if (((PQueueEventFileRequest)pEvent)->uDataSize > 0)
					{
						bResult = ((IFileRequestEvent*)this->m_pEventInfo[QET_FileRequest].pIEvent)->OnFileRequestEvent(uThreadId, uId, ((PQueueEventFileRequest)pEvent) + 1, uDataSize);
					}
					else
					{
						bResult = ((IFileRequestEvent*)this->m_pEventInfo[QET_FileRequest].pIEvent)->OnFileRequestEvent(uThreadId, uId, NULL, uDataSize);
					}
				}
				break;
			case QET_FileResponse:
				{
					uint uId = ((PQueueEventFileResponse)pEvent)->uId;
					uint uDataSize = ((PQueueEventFileResponse)pEvent)->uDataSize;

					NormalLog(LogType_File, TEXT("文件回复 消息:%d-%d"), uId, uDataSize);

					if (((PQueueEventFileResponse)pEvent)->uDataSize > 0)
					{
						bResult = ((IFileResponseEvent*)this->m_pEventInfo[QET_FileResponse].pIEvent)->OnFileResponseEvent(uId, ((PQueueEventFileResponse)pEvent) + 1, uDataSize);
					}
					else
					{
						bResult = ((IFileResponseEvent*)this->m_pEventInfo[QET_FileResponse].pIEvent)->OnFileResponseEvent(uId, NULL, uDataSize);
					}
				}
				break;
			case QET_Command:
				{
					uint uId = ((PQueueEventCommand)pEvent)->uId;
					ushort usDataSize = ((PQueueEventCommand)pEvent)->usDataSize;

					NormalLog(LogType_Command, TEXT("命令消息 消息:%d-%d"), uId, usDataSize);

					if (((PQueueEventCommand)pEvent)->usDataSize > 0)
					{
						bResult = ((ICommandEvent *)this->m_pEventInfo[QET_Command].pIEvent)->OnCommandEvent(uId, ((PQueueEventCommand)pEvent) + 1, usDataSize);
					}
					else
					{
						bResult = ((ICommandEvent *)this->m_pEventInfo[QET_Command].pIEvent)->OnCommandEvent(uId, NULL, usDataSize);
					}
				}
				break;
			}
			ExceptionCatching();
			bException = true;
			ExceptionCatchEnd();
		}();


		uint64 u64TickEndExec = GetTickCount64R();

		uint64 u64DisExec = u64TickEndExec - u64TickBeginExec;
		uint64 u64DisTotal = u64TickEndExec - pEvent->u64TickBegin;

		if (bResult == false || bException == true || u64DisTotal > 1)
		{
			uint uExceptionPara1 = 0;
			uint uExceptionPara2 = 0;
			uint uExceptionPara3 = 0;

			switch (pEvent->eventType)
			{
			case QET_NetworkBind:
			case QET_NetworkShut:
				break;
			case QET_NetworkRead:
				uExceptionPara1 = ((PQueueEventNetworkRead)pEvent)->usMainId;
				uExceptionPara2 = ((PQueueEventNetworkRead)pEvent)->usSubId;
				uExceptionPara3 = ((PQueueEventNetworkRead)pEvent)->usDataSize;
				break;
			case QET_SocketLink:
			case QET_SocketShut:
				break;
			case QET_SocketRead:
				uExceptionPara1 = ((PQueueEventNetworkRead)pEvent)->usMainId;
				uExceptionPara2 = ((PQueueEventNetworkRead)pEvent)->usSubId;
				uExceptionPara3 = ((PQueueEventNetworkRead)pEvent)->usDataSize;
				break;
			case QET_Timer:
				uExceptionPara1 = ((PQueueEventTimer)pEvent)->uId;
				uExceptionPara2 = ((PQueueEventTimer)pEvent)->usDataSize;
				break;
			case QET_DBRequest:
				uExceptionPara1 = ((PQueueEventDBRequest)pEvent)->uId;
				uExceptionPara2 = ((PQueueEventDBRequest)pEvent)->usDataSize;
				break;
			case QET_DBResponse:
				uExceptionPara1 = ((PQueueEventDBResponse)pEvent)->uId;
				uExceptionPara2 = ((PQueueEventDBResponse)pEvent)->usDataSize;
				break;
			case QET_FileRequest:
				uExceptionPara1 = ((PQueueEventFileRequest)pEvent)->uId;
				uExceptionPara2 = ((PQueueEventFileRequest)pEvent)->uDataSize;
				break;
			case QET_FileResponse:
				uExceptionPara1 = ((PQueueEventFileResponse)pEvent)->uId;
				uExceptionPara2 = ((PQueueEventFileResponse)pEvent)->uDataSize;
				break;
			case QET_Command:
				uExceptionPara1 = ((PQueueEventCommand)pEvent)->uId;
				uExceptionPara2 = ((PQueueEventCommand)pEvent)->usDataSize;
				break;
			}

			if (bException)
			{
				ErrorLog(L"消息队列处理异常: 事件类型:%s exception catch, %d-%d-%d", sQueueEventNames[pEvent->eventType], uExceptionPara1, uExceptionPara2, uExceptionPara3);
			}
			else if(bResult == false)
			{
				NormalLog(LogType_MessageQueueFalse, L"消息队列处理异常: 事件类型:%s return false, %d-%d-%d", sQueueEventNames[pEvent->eventType], uExceptionPara1, uExceptionPara2, uExceptionPara3);
			}
			else if(u64DisTotal > 16)
			{
				NormalLog(LogType_MessageQueueDelay, L"消息队列处理延迟: 执行时间[%llu] 总队列时间[%llu]: 事件类型:%s, %d-%d-%d", u64DisExec, u64DisTotal, sQueueEventNames[pEvent->eventType], uExceptionPara1, uExceptionPara2, uExceptionPara3);

				if (u64DisTotal > 1000)
				{
					NormalLog(LogType_MessageQueueDelay, L"延迟时间开始: [%llu]", pEvent->u64TickBegin);
					NormalLog(LogType_MessageQueueDelay, L"延迟时间处理: [%llu]", u64TickBeginExec);
					NormalLog(LogType_MessageQueueDelay, L"延迟时间结束: [%llu]", u64TickEndExec);
				}
			}
		}

		SafePDelete(pEvent);
	}

	ModuleThreadEnd();

	ThreadMemoryPoolUnInit();
}
