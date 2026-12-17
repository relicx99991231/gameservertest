#include "BasesIncludes.h"


NetWorker * g_pNetWorker = NULL;

NetListener::NetListener()
{
	ZeroMemory(&this->m_ListenerInfo, sizeof(this->m_ListenerInfo));

	this->m_sListenSocket = INVALID_SOCKET;

	this->m_pThread = NULL;

	InitListHead(&this->m_lhConnections);

	InitListHead(&this->m_ListHead);

	this->m_usListenerId = 0;
	ZeroMemory(this->m_pConnections, sizeof(this->m_pConnections));

	InitListHead(&this->m_lhIdleBatchIter);
	for (uint i = 0; i < BatchIdMax; i++)
	{
		InitListHead(&this->m_lhBatchInfos[i]);
	}

	InitListHead(&this->m_lhSendCache);
}

NetListener::~NetListener()
{
	if (this->m_sListenSocket != INVALID_SOCKET)
	{
		closesocket(this->m_sListenSocket);
		this->m_sListenSocket = INVALID_SOCKET;
	}
}

void NetListener::Initialize(ushort usListenerId, ushort usPort, ProtocolType eProtocolType, int nBackLog /*= BackLogDefault*/, ushort usListenNumMax /*= NetConnectionMax*/)
{
	this->m_ListenerInfo.usListenPort = usPort;

	this->m_ListenerInfo.nBackLog = nBackLog;

	this->m_ListenerInfo.usListenNumMax = __min(usListenNumMax, NetConnectionMax);

	this->m_ListenerInfo.eProtocolType = eProtocolType;

	this->m_usListenerId = usListenerId;
}

bool NetListener::OnStart()
{
	NetWorker * pNetWorker = NetWorker::GetInstance();

	if (pNetWorker == NULL)
	{
		ErrorLog(L"创建监听模块异常，网络工作模块未找到.");
		return false;
	}

	SOCKET sListener = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);

	if (sListener == INVALID_SOCKET)
	{
		ErrorLog(L"创建监听模块异常，创建监听Socket错误：%ld", WSAGetLastError());
		return false;
	}

	if (!CreateIoCompletionPort((HANDLE)sListener, pNetWorker->GetCompletionPort(), NULL, 0))
	{
		ErrorLog(L"创建监听模块异常，创建完成端口失败：%lu", GetLastError());
		closesocket(sListener);
		return false;
	}

	sockaddr_in sockAddrIn;
	sockAddrIn.sin_family = AF_INET;
	sockAddrIn.sin_addr.s_addr = INADDR_ANY;
	sockAddrIn.sin_port = htons(this->m_ListenerInfo.usListenPort);

	if (bind(sListener,
		(SOCKADDR*)&sockAddrIn,
		sizeof(sockAddrIn)) == SOCKET_ERROR)
	{
		ErrorLog(L"创建监听模块异常，绑定Socket失败，端口：(%d) 错误码：%u", this->m_ListenerInfo.usListenPort, WSAGetLastError());
		closesocket(sListener);
		return false;
	}

	if (listen(sListener, this->m_ListenerInfo.nBackLog) == SOCKET_ERROR)
	{
		ErrorLog(L"创建监听模块异常，监听Socket失败，端口：(%d) 错误码：%u", this->m_ListenerInfo.usListenPort, WSAGetLastError());
		closesocket(sListener);
		return false;
	}

	InitListHead(&this->m_lhConnections);

	this->m_ListenerInfo.usListenNumCur = 0;

	this->m_pThread = GNew std::thread(&NetListener::Thread, this);

	if (this->m_pThread == NULL)
	{
		ErrorLog(L"创建监听模块异常，监听Socket失败，端口：(%d)，线程创建失败.", this->m_ListenerInfo.usListenPort);
		closesocket(sListener);
		return false;
	}

	this->m_pSendDataThread = GNew std::thread(&NetListener::ThreadSendData, this);

	if (this->m_pSendDataThread == NULL)
	{
		ErrorLog(L"创建监听模块异常，监听Socket失败，端口：(%d)，消息线程创建失败.", this->m_ListenerInfo.usListenPort);
		closesocket(sListener);
		return false;
	}

	this->m_sListenSocket = sListener;

	this->m_ListenerInfo.connInfo.u64LastCollectTick = GetTickCount64R() - 1000;

	return true;
}

bool NetListener::OnStop()
{
	if (this->m_pThread != NULL)
	{
		this->m_pThread->join();
		SafeDelete(this->m_pThread);
	}
	
	if (this->m_pSendDataThread != NULL)
	{
		this->m_pSendDataThread->join();
		SafeDelete(this->m_pSendDataThread);
	}

	if (this->m_sListenSocket != INVALID_SOCKET)
	{
		closesocket(this->m_sListenSocket);
		this->m_sListenSocket = INVALID_SOCKET;
	}

	return true;
}

void NetListener::Thread()
{
	ThreadMemoryPoolInit();
	ModuleThreadBegin();

	uint64 u64TickBegin = GetTickCount64R();

	this->StatusCheck();

	this->CheckAcceptCount();

	uint64 u64TickEnd = GetTickCount64R();
	uint64 u64Dis = u64TickEnd - u64TickBegin;

	if (u64Dis >= 950) continue;

	Waiting(1000 - u64Dis);
	ModuleThreadEnd();

	while (this->StatusCheck() == false)
	{
		Waiting(1000);
	}

	this->CheckBatch();

	ThreadMemoryPoolUnInit();
}

void NetListener::PushSendData(PSendDataInfo pSendData)
{
	this->m_cv.Lock();
	ListAddListTail(&pSendData->list, &this->m_lhSendCache);
	this->m_cv.UnLock();

	this->m_cv.WakeAllUp();
}

PBatchIter NetListener::AllocBatchIter()
{
	PListHead plhTemp = this->m_lhIdleBatchIter.Next;

	while (plhTemp != &this->m_lhIdleBatchIter)
	{
		PBatchIter pIter = ListEntry(plhTemp, BatchIter, list);

		ListDel(plhTemp);

		return pIter;
	}

	return GNew BatchIter();
}

void NetListener::ReleaseBatchIter(PBatchIter pIter)
{
	pIter->pConn = NULL;
	ListAddTail(&pIter->list, &this->m_lhIdleBatchIter);
}

void NetListener::EnableBatch(NetConnection* pConn, PListHead pBatchIterList, uint uBatchId, byte cbEnable)
{
	PListHead plhTemp = pBatchIterList->Next;

	PBatchIter pFound = NULL;

	while (plhTemp != pBatchIterList)
	{
		PBatchIter pIter = ListEntry(plhTemp, BatchIter, list);

		if (pIter->pConn == pConn)
		{
			pFound = pIter;
			break;
		}

		plhTemp = plhTemp->Next;
	}

	if (cbEnable == 0)
	{
		//remove
		pConn->SetBatchEnable(uBatchId, cbEnable);

		if (pFound != NULL)
		{
			ListDel(&pFound->list);
			this->ReleaseBatchIter(pFound);
		}
		else
		{
			ErrorLog(TEXT("删除批次失败，未在列表找到对应信息，Id: %d"), uBatchId);
		}
	}
	else
	{
		//insert
		pConn->SetBatchEnable(uBatchId, cbEnable);

		if (pFound != NULL)
		{
			ErrorLog(TEXT("添加批次失败，批次信息已经在列表内，Id: %d"), uBatchId);
		}
		else
		{
			PBatchIter pIter = this->AllocBatchIter();

			pIter->pConn = pConn;

			ListAddTail(&pIter->list, pBatchIterList);
		}
	}
}

void NetListener::ClearBatch(NetConnection* pConn)
{
	for (uint i = 0; i < ConnBatchIdCount; i++)
	{
		uint uBatchId = pConn->m_uBatchId[i];

		if (uBatchId == 0) continue;

		PListHead pBatchIterList = &this->m_lhBatchInfos[uBatchId - 1];

		PListHead plhTemp = pBatchIterList->Next;

		PBatchIter pFound = NULL;

		bool bFound = false;

		while (plhTemp != pBatchIterList)
		{
			PBatchIter pIter = ListEntry(plhTemp, BatchIter, list);

			if (pIter->pConn == pConn)
			{
				ListDel(&pIter->list);
				this->ReleaseBatchIter(pIter);
				bFound = true;
				break;
			}

			plhTemp = plhTemp->Next;
		}

		if (bFound == false)
		{
			ErrorLog(TEXT("清空批次失败，批次信息未找到，Id: %d"), uBatchId);
		}

		pConn->m_uBatchId[i] = 0;
	}
}

void NetListener::CheckBatch()
{
	for (uint i = 1; i <= BatchIdMax; i++)
	{
		PListHead pBatchIterList = &this->m_lhBatchInfos[i - 1];

		PListHead plhTemp = pBatchIterList->Next;

		if (this->m_lhBatchInfos[i - 1].Next != &this->m_lhBatchInfos[i - 1])
		{
			ErrorLog(TEXT("批次校验失败，批次尚未清空，Id: %d"), i);
		}
	}
}

void NetListener::SetBatchEnable(ushort usRoundId, ushort usConnId, uint uBatchId, byte cbEnable)
{
	this->m_locker.Lock();

	if(usConnId < NetConnectionMax)
	{
		NetConnection* pConn = this->m_pConnections[usConnId];

		if (pConn != NULL)
		{
			uint uSocketId = pConn->GetSocketId();

			UseRoundIdEx(uSocketId);

			ConnectionStatus cs = pConn->GetConnectionStatus();

			if (cs != ConnectionS_Connected)
			{
				this->m_locker.UnLock();
				return;
			}

			if (usRoundId != RoundIdEx)
			{
				this->m_locker.UnLock();
				return;
			}

			if (uBatchId > 0 && uBatchId <= BatchIdMax)
			{
				PListHead plhIter = &this->m_lhBatchInfos[uBatchId - 1];

				this->EnableBatch(pConn, plhIter, uBatchId, cbEnable);
			}
		}
	}

	this->m_locker.UnLock();

	return;
}

void NetListener::ThreadSendData()
{
	ThreadMemoryPoolInit();
	ModuleThreadBegin();

	ListHead* pSendCacheList = NULL;

	this->m_cv.Lock();

	while (true)
	{
		if (this->m_eModuleStatus == MS_Stoping || this->m_eModuleStatus == MS_Stopped) break;

		pSendCacheList = ListRemoveAll(&this->m_lhSendCache);

		if (pSendCacheList != NULL) break;

		if (this->m_cv.Wait(1000000) != ConditionVariable::WS_Notify)
		{
			continue;
		}
	}

	this->m_cv.UnLock();

	while (pSendCacheList)
	{
		ListHead* plhData = pSendCacheList;
		pSendCacheList = pSendCacheList->Next;

		if (plhData == pSendCacheList)
		{
			pSendCacheList = NULL;
		}
		else
		{
			ListDel(plhData);
		}

		PSendDataInfo pSendData = ListEntry(plhData, SendDataInfo, list);
		bool bResult = false;
		bool bException = false;

		if (this->m_eModuleStatus == MS_Stoping || this->m_eModuleStatus == MS_Stopped)
		{
			SafePDelete(pSendData);
			continue;
		}

		UseRoundId(pSendData->uSocketId);
		UseConnectionId(pSendData->uSocketId);

		this->SendData(RoundId, ConnectionId, pSendData->usMainId, pSendData->usSubId, pSendData->cbData, pSendData->usDataSize, pSendData->uBatchId, -1, -1);

		SafePDelete(pSendData);
	}

	ModuleThreadEnd();
	ThreadMemoryPoolUnInit();
}

bool NetListener::StatusCheck()
{
	//遍历所有连接，处理连接
	//统计连接信息

	this->m_locker.Lock();

	uint64 u64TickCurrent = GetTickCount64R();

	ListHead * plhConnection = this->m_lhConnections.Next;

	uint uConnectingNum = 0;
	uint uConnectedNum = 0;
	uint uDisconnectingNum = 0;

	uint64 u64SendCacheLeftTotal = 0;
	uint64 u64SendPacketsLeftTotal = 0;
	uint64 u64SendBytesTotal = 0;
	uint64 u64RecvBytesTotal = 0;
	uint64 u64SendPacketsTotal = 0;
	uint64 u64RecvPacketsTotal = 0;

	ConnectionSRInfo sr;

	while (plhConnection != &this->m_lhConnections)
	{
		NetConnection * pConnection = ListEntry(plhConnection, NetConnection, m_ListHead);

		plhConnection = plhConnection->Next;

		ConnectionStatus cs = pConnection->GetConnectionStatus();

		switch (cs)
		{
		case ConnectionS_Disconnected:
			{
				this->ClearBatch(pConnection);

				pConnection->OnShut();

				//释放或者加入监听队列
				if (this->m_eModuleStatus == MS_Stoping)
				{
					UseListenerId(pConnection->GetSocketId());

					//释放连接
					this->m_pConnections[ListenerId] = NULL;
					ListDel(&pConnection->m_ListHead);
					SafeDelete(pConnection);
				}
				else
				{
					if (pConnection->AcceptEx())
					{
						uConnectingNum++;
					}
				}
			}
			break;
		case ConnectionS_Connecting:
			{
				uConnectingNum++;

				if (this->m_eModuleStatus == MS_Stoping)
				{
					pConnection->DisconnectEx(SR_NormalClose, 0);
				}
			}
			break;
		case ConnectionS_Connected:
			{
				uConnectedNum++;

				if (this->m_eModuleStatus == MS_Stoping)
				{
					pConnection->DisconnectEx(SR_NormalClose, 0);
				}
				else
				{
					//判断是否需要断开连接
					uint64 u64TimeCheck = pConnection->m_u64Timeout;

					if (u64TimeCheck <= u64TickCurrent)
					{
						//超时.
						pConnection->DisconnectEx(SR_NormalClose, 0);

						NormalLog(LogType_HeartBeat, L"连接心跳超时，断开连接");
					}
				}
			}
			break;
		case ConnectionS_Disconnecting:
			{
				uDisconnectingNum++;
				//处理断开
				pConnection->CheckClosed();
			}
			break;
		}

		if (pConnection)
		{
			pConnection->GetConnectionCollectData(&sr);

			u64SendCacheLeftTotal += sr.u64SendCacheLeft;
			u64SendPacketsLeftTotal += sr.u64SendPacketsLeft;
			u64SendBytesTotal += sr.u64SendBytes;
			u64RecvBytesTotal += sr.u64RecvBytes;
			u64SendPacketsTotal += sr.u64SendPackets;
			u64RecvPacketsTotal += sr.u64RecvPackets;
		}
	}

	PConnectionInfo pConnInfo = &this->m_ListenerInfo.connInfo;

	uint64 u64TickDis = u64TickCurrent - pConnInfo->u64LastCollectTick;

	if (u64TickDis < 1000) u64TickDis = 1000;

	pConnInfo->uCountConnecting = uConnectingNum;
	pConnInfo->uCountConnected = uConnectedNum;
	pConnInfo->uCountDisconnecting = uDisconnectingNum;

	pConnInfo->u64SendCacheLeftTotal = u64SendCacheLeftTotal;
	pConnInfo->u64SendPacketsLeftTotal = u64SendPacketsLeftTotal;
	pConnInfo->u64SendBytesTotal += u64SendBytesTotal;
	pConnInfo->u64RecvBytesTotal += u64RecvBytesTotal;
	pConnInfo->u64SendPacketsTotal += u64SendPacketsTotal;
	pConnInfo->u64RecvPacketsTotal += u64RecvPacketsTotal;

	pConnInfo->u64SendBytesSpeed = u64SendBytesTotal * 1000 / u64TickDis;
	pConnInfo->u64RecvBytesSpeed = u64RecvBytesTotal * 1000 / u64TickDis;
	pConnInfo->u64SendPacketsSpeed = u64SendPacketsTotal * 1000 / u64TickDis;
	pConnInfo->u64RecvPacketsSpeed = u64RecvPacketsTotal * 1000 / u64TickDis;

	pConnInfo->u64LastCollectTick = u64TickCurrent;

	bool bResult = this->m_lhConnections.Next == &this->m_lhConnections;

	this->m_locker.UnLock();

	return bResult;
}

void NetListener::CheckAcceptCount()
{
	if (this->m_eModuleStatus != MS_Started) return;

	if (this->m_ListenerInfo.usListenNumCur < this->m_ListenerInfo.usListenNumMax)
	{
		uint uMaxIncrease = min((this->m_ListenerInfo.usListenNumMax - this->m_ListenerInfo.usListenNumCur), ListenNumIncrease);

		//计算当前空闲数量
		//如果空闲数量超过ListenNumIncrease / 5，那么不考虑增加
		if (this->m_ListenerInfo.connInfo.uCountConnecting < (ListenNumIncrease / 5))
		{
			for (uint i = 0; i < uMaxIncrease; i++)
			{
				NetConnection * pConnection = GNew NetConnection();

				if (pConnection == NULL)
				{
					ErrorLog(L"监听模块异常，连接对象创建失败，内存不足或者操作系统错误");
					break;
				}

				pConnection->Initlialize(this->m_usListenerId, this->m_ListenerInfo.usListenNumCur);
				this->m_pConnections[this->m_ListenerInfo.usListenNumCur] = pConnection;

				ListAddTail(&pConnection->m_ListHead, &this->m_lhConnections);
				this->m_ListenerInfo.usListenNumCur++;
			}
		}
	}
}

bool NetListener::Disconnect(ushort usRoundId, ushort usConnId, bool bWithoutNotice)
{
	this->m_locker.Lock();

	if (usConnId >= NetConnectionMax)
	{
		this->m_locker.UnLock();
		Warn3Log(L"警告：主动断开连接时，连接Id[%d]非法", usConnId);
		return false;
	}

	if (this->m_pConnections[usConnId] != NULL)
	{
		uint uSocketId = this->m_pConnections[usConnId]->GetSocketId();

		UseRoundIdEx(uSocketId);

		ConnectionStatus cs = this->m_pConnections[usConnId]->GetConnectionStatus();

		if (cs != ConnectionS_Connecting && cs != ConnectionS_Connected)
		{
			this->m_locker.UnLock();
			Warn3Log(L"警告：主动断开连接时，连接已经断开");
			return true;
		}

		if (usRoundId != RoundIdEx)
		{
			this->m_locker.UnLock();
			Warn3Log(L"警告：主动断开连接时RoundId[%d-%d]不一致", RoundId, RoundIdEx);
			return true;
		}

		if (bWithoutNotice)
		{
			this->m_pConnections[usConnId]->SetHasPostBind(false);
		}
		
		this->m_pConnections[usConnId]->DisconnectEx(SR_NormalClose, WSAECONNABORTED);
	}

	this->m_locker.UnLock();

	return true;
}

bool NetListener::SendData(ushort usRoundId, ushort usConnId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId, uint uSendIndex, uint uRecvIndex)
{
	this->m_locker.Lock();

	if (uBatchId != 0)
	{
		if (uBatchId > BatchIdMax)
		{
			//发送给所有连接
			ushort usMax = this->m_ListenerInfo.usListenNumCur;

			for (ushort i = 0; i < usMax; i++)
			{
				NetConnection* pConnection = this->m_pConnections[i];

				if (pConnection == NULL) continue;

				ConnectionStatus cs = pConnection->GetConnectionStatus();

				if (cs != ConnectionS_Connected) continue;

				uint uSocketId = pConnection->GetSocketId();

				UseConnectionIdEx(uSocketId);

				if (pConnection->SendData(usMainId, usSubId, pvData, usDataSize, uSendIndex, uRecvIndex) == false)
				{
					continue;
				}
			}
		}
		else
		{
			PListHead plhTemp = this->m_lhBatchInfos[uBatchId - 1].Next;

			while (plhTemp != &this->m_lhBatchInfos[uBatchId - 1])
			{
				PBatchIter pIter = ListEntry(plhTemp, BatchIter, list);

				ConnectionStatus cs = pIter->pConn->GetConnectionStatus();

				plhTemp = plhTemp->Next;

				if (cs != ConnectionS_Connected) continue;

				uint uSocketId = pIter->pConn->GetSocketId();

				UseConnectionIdEx(uSocketId);

				pIter->pConn->SendData(usMainId, usSubId, pvData, usDataSize, uSendIndex, uRecvIndex);
			}
		}
	}
	else
	{
		//单独发送

		if (this->m_pConnections[usConnId] != NULL)
		{
			uint uSocketId = this->m_pConnections[usConnId]->GetSocketId();

			UseRoundIdEx(uSocketId);

			ConnectionStatus cs = this->m_pConnections[usConnId]->GetConnectionStatus();

			if (cs != ConnectionS_Connected)
			{
				//BasesExceptionLog(L"警告：发送消息异常，连接已经断开");
				this->m_locker.UnLock();
				return false;
			}

			if (usRoundId != RoundIdEx)
			{
				this->m_locker.UnLock();
				Warn3Log(L"警告：发送消息时SessionId[%d-%d]不一致", RoundId, RoundIdEx);
				return true;
			}

			if (this->m_pConnections[usConnId]->SendData(usMainId, usSubId, pvData, usDataSize, uSendIndex, uRecvIndex) == false)
			{
				this->m_locker.UnLock();
				return false;
			}
		}
	}

	this->m_locker.UnLock();

	return true;
}

int NetListener::GetRandCode(ushort usRoundId, ushort usConnId)
{
	this->m_locker.Lock();

	int nRandCode = 0;

	if (usConnId >= NetConnectionMax)
	{
		Warn3Log(L"警告：获取RandCode异常，连接Id[%d]非法", usConnId);
		return false;
	}

	if (this->m_pConnections[usConnId] != NULL)
	{
		uint uSocketId = this->m_pConnections[usConnId]->GetSocketId();

		UseRoundIdEx(uSocketId);

		if (usRoundId != RoundIdEx)
		{
			this->m_locker.UnLock();
			Warn3Log(L"警告：获取RandCode异常，RoundId[%d-%d]不一致", RoundId, RoundIdEx);
			return true;
		}

		nRandCode = this->m_pConnections[usConnId]->GetRandCode();
	}

	this->m_locker.UnLock();

	return nRandCode;
}



NetWorker::NetWorker()
{
	this->m_pWorkerThreads = NULL;
	this->m_uWorkerThreadNum = 0;

	this->m_hIOCompletionPort = NULL;

	this->m_pfnAcceptEx = NULL;
	this->m_pfnConnectEx = NULL;
	this->m_pfnDisconnectEx = NULL;
	this->m_pfnGetAcceptExSockaddrs = NULL;

	this->m_pStatusThread = NULL;
	this->m_pIPListThread = NULL;

	ZeroMemory(&this->m_ConnectionInfo, sizeof(this->m_ConnectionInfo));
	ZeroMemory(this->m_pNetConnections, sizeof(this->m_pNetConnections));

	InitListHead(&this->m_lhConnectionsIdle);
	InitListHead(&this->m_lhConnectionsUsed);

	InitListHead(&this->m_lhListeners);
	ZeroMemory(this->m_pListeners, sizeof(this->m_pListeners));

	ZeroMemory(&this->m_NetSafeConfigure, sizeof(this->m_NetSafeConfigure));
}

NetWorker::~NetWorker()
{
	WSACleanup();
}

NetWorker * NetWorker::GetInstance()
{
	return g_pNetWorker;
}

bool NetWorker::Initialize(uint uWorkerThreadNum, uint uEncryptKey)
{
	if (uWorkerThreadNum <= 0)
	{
		ErrorLog(L"无效的参数. WorkerThreadNum(%lu)", uWorkerThreadNum);
		return false;
	}

	int iResult;
	WSADATA wsaData;

	iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

	if (iResult != NO_ERROR) {
		ErrorLog(L"WSAStartup Failed: %d\n", iResult);
		return false;
	}

	DWORD dwBytes = 0;

	SOCKET sTemp = ::WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);

	if (INVALID_SOCKET == sTemp)
	{
		ErrorLog(L"Error WSASocket: %ld", WSAGetLastError());
		return false;
	}

	GUID guidAcceptEx = WSAID_ACCEPTEX;

	if (SOCKET_ERROR == WSAIoctl(sTemp, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidAcceptEx, sizeof(guidAcceptEx), &this->m_pfnAcceptEx, sizeof(this->m_pfnAcceptEx), &dwBytes, NULL, NULL))
	{
		ErrorLog(L"Error WSAIoctl Failed: %ld", WSAGetLastError());
		closesocket(sTemp);
		return false;
	}

	GUID guidConnectEx = WSAID_CONNECTEX;

	if (SOCKET_ERROR == WSAIoctl(sTemp, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidConnectEx, sizeof(guidConnectEx), &this->m_pfnConnectEx, sizeof(this->m_pfnConnectEx), &dwBytes, NULL, NULL))
	{
		ErrorLog(L"Error WSAIoctl Failed: %ld", WSAGetLastError());
		closesocket(sTemp);
		return false;
	}

	GUID guidDisconnectEx = WSAID_DISCONNECTEX;

	if (SOCKET_ERROR == WSAIoctl(sTemp, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidDisconnectEx, sizeof(guidDisconnectEx), &this->m_pfnDisconnectEx, sizeof(this->m_pfnDisconnectEx), &dwBytes, NULL, NULL))
	{
		ErrorLog(L"Error WSAIoctl Failed: %ld", WSAGetLastError());
		closesocket(sTemp);
		return false;
	}

	GUID guidGetAcceptExSockaddrs = WSAID_GETACCEPTEXSOCKADDRS;

	if (SOCKET_ERROR == WSAIoctl(sTemp, SIO_GET_EXTENSION_FUNCTION_POINTER, &guidGetAcceptExSockaddrs, sizeof(guidGetAcceptExSockaddrs), &this->m_pfnGetAcceptExSockaddrs, sizeof(this->m_pfnGetAcceptExSockaddrs), &dwBytes, NULL, NULL))
	{
		ErrorLog(L"Error WSAIoctl Failed: %ld", WSAGetLastError());
		closesocket(sTemp);
		return false;
	}

	closesocket(sTemp);

	this->m_uWorkerThreadNum = uWorkerThreadNum;

	uint uHashShift = (uint)GetPrivateProfileInt(TEXT("HashConfig"), TEXT("HashShift"), 16, TEXT("./kernelconfig.ini"));

	if (uHashShift < 6 || uHashShift > 26)
	{
		uHashShift = 16;
		ErrorLog(L"哈希配置错误，使用默认值");
	}

	uint uHashSize = 0xffffffffU >> uHashShift;

	if (this->m_IPList.Initialize(uHashSize, uHashShift, 10) == false)
	{
		ErrorLog(L"IP索引表初始化失败");
		return false;
	}

	this->m_uEncryptKey = uEncryptKey;

	return true;
}

void NetWorker::UpdateNetSafeConfigure(PNetSafeConfigure pNetSafeConfigure)
{
#define UpdateItem(name)	if(this->m_NetSafeConfigure.##name != pNetSafeConfigure->##name) this->m_NetSafeConfigure.##name = pNetSafeConfigure->##name

	UpdateItem(cbOpenWhiteList);
	UpdateItem(cbOpenBlackList);

	UpdateItem(u64ForbidConnectTime);

	UpdateItem(u64SendCacheLimit);
	UpdateItem(cbSendExceptionRule);

	UpdateItem(u64RecvPacketLimit);
	UpdateItem(u64RecvPacketSizeLimit);
	UpdateItem(cbRecvExceptionRule);

	UpdateItem(u64IPConnectionLimit);
}

void NetWorker::QueryIPList(std::function<bool(uint, uint64, byte)> pfEveryIP)
{
	uint64 u64TickCount = GetTickCount64R();

	this->m_lockerIPList.Lock();
	
	for (auto iter = this->m_IPList.begin(); iter != this->m_IPList.end(); iter++)
	{
		uint64 u64Tick = 0;

		if (iter->second.u64BlackListTick > u64TickCount) u64Tick = iter->second.u64BlackListTick - u64TickCount;

		if (iter->second.cbInWhiteList == 0 && u64Tick < 5000) continue;

		if (pfEveryIP(iter->first, u64Tick, iter->second.cbInWhiteList) == false) break;
	}

	this->m_lockerIPList.UnLock();
}

void NetWorker::QueryListenerInfo(ushort usListenerId, PConnectionInfo pInfo)
{
	this->m_locker.Lock();

	NetListener* pListener = this->FindListenerWithIndex(usListenerId);

	if (pListener == NULL)
	{
		this->m_locker.UnLock();
		return;
	}
	
	pListener->QueryConnectionInfo(pInfo);

	this->m_locker.UnLock();
}

void NetWorker::UpdateBlackIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend /*= true*/)
{
	this->m_lockerIPList.Lock();

	IPInfo info;
	info.cbInWhiteList = 0;
	info.uConnectedCount = 0;
	info.u64BlackListTick = GetTickCount64R() + u64BlackTime;


	auto iter = this->m_IPList.find(uIPAddress);

	if (iter != this->m_IPList.end())
	{
		if (bAppend)
		{
			iter->second.u64BlackListTick = info.u64BlackListTick;
		}
		else
		{
			iter->second.u64BlackListTick = 0;
		}
	}
	else
	{
		this->m_IPList[uIPAddress] = info;
	}

	this->m_lockerIPList.UnLock();
}

void NetWorker::UpdateWhiteIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend /*= true*/)
{
	this->m_lockerIPList.Lock();

	IPInfo info;
	info.cbInWhiteList = bAppend ? 1 : 0;
	info.uConnectedCount = 0;
	info.u64BlackListTick = 0;

	auto iter = this->m_IPList.find(uIPAddress);

	if (iter != this->m_IPList.end())
	{
		iter->second.cbInWhiteList = info.cbInWhiteList;
	}
	else
	{
		this->m_IPList[uIPAddress] = info;
	}

	this->m_lockerIPList.UnLock();
}

void NetWorker::UpdateIPConnList(uint uIPAddress, bool bAppend)
{
	if (this->m_NetSafeConfigure.u64IPConnectionLimit == 0) return;

	this->m_lockerIPList.Lock();

	IPInfo info;
	info.cbInWhiteList = 0;
	info.uConnectedCount = 1;
	info.u64BlackListTick = 0;

	bool bHasError = false;

	auto iter = this->m_IPList.find(uIPAddress);

	if (iter != this->m_IPList.end())
	{
		if (bAppend)
		{
			iter->second.uConnectedCount++;
		}
		else
		{
			if (iter->second.uConnectedCount > 0)
			{
				iter->second.uConnectedCount--;
			}
			else
			{
				bHasError = true;
			}
		}
	}
	else
	{
		if (bAppend)
		{
			this->m_IPList[uIPAddress] = info;
		}
		else
		{
			bHasError = true;
		}
	}
	this->m_lockerIPList.UnLock();

	if (bHasError)
	{
		ErrorLog(TEXT("连接数量统计异常!"));
	}
}

void NetWorker::ClearBlackIPList()
{
	this->m_lockerIPList.Lock();

	for (auto iter = this->m_IPList.begin(); iter != this->m_IPList.end(); iter++)
	{
		iter->second.u64BlackListTick = 0;
	}

	this->m_lockerIPList.UnLock();
}

void NetWorker::ClearWhiteIPList()
{
	this->m_lockerIPList.Lock();

	for (auto iter = this->m_IPList.begin(); iter != this->m_IPList.end(); iter++)
	{
		iter->second.cbInWhiteList = 0;
	}

	this->m_lockerIPList.UnLock();
}

bool NetWorker::IsCanAcceptAddress(uint uAddress)
{
	if (this->m_NetSafeConfigure.cbOpenWhiteList || this->m_NetSafeConfigure.cbOpenBlackList || this->m_NetSafeConfigure.u64IPConnectionLimit != 0)
	{
		uint64 u64Tick = GetTickCount64R();

		this->m_lockerIPList.Lock();

		auto iter = this->m_IPList.find(uAddress);

		if (iter != this->m_IPList.end())
		{
			if (this->m_NetSafeConfigure.cbOpenBlackList)
			{
				if (iter->second.u64BlackListTick >= u64Tick)
				{
					this->m_lockerIPList.UnLock();
					return false;
				}
			}

			if (this->m_NetSafeConfigure.cbOpenWhiteList)
			{
				if (iter->second.cbInWhiteList == 0)
				{
					this->m_lockerIPList.UnLock();
					return false;
				}
			}

			if (this->m_NetSafeConfigure.u64IPConnectionLimit != 0)
			{
				if (iter->second.uConnectedCount >= this->m_NetSafeConfigure.u64IPConnectionLimit)
				{
					this->m_lockerIPList.UnLock();
					return false;
				}
			}
		}
		else
		{
			if (this->m_NetSafeConfigure.cbOpenWhiteList)
			{
				this->m_lockerIPList.UnLock();
				return false;
			}
		}

		this->m_lockerIPList.UnLock();
	}

	return true;
}

bool NetWorker::CheckNetSafeConfigSend(uint64 u64SendCacheLeft, uint uIPAddress)
{
	if (this->m_NetSafeConfigure.u64SendCacheLimit > 0 && this->m_NetSafeConfigure.u64SendCacheLimit < u64SendCacheLeft)
	{
		switch (this->m_NetSafeConfigure.cbSendExceptionRule)
		{
		case NSR_Disconnect:
			break;
		case NSR_ForbidConnectTime:
			this->UpdateBlackIPList(uIPAddress, this->m_NetSafeConfigure.u64ForbidConnectTime);
			break;
		case NSR_ForbidConnectTimeless:
			this->UpdateBlackIPList(uIPAddress, 0xffffffff);
			break;
		}

		return false;
	}

	return true;
}

bool NetWorker::CheckNetSafeConfigRecv(uint64 u64RecvPacket, uint64 u64RecvDataSize, uint uIPAddress)
{
	bool bNotSafe = false;

	if (this->m_NetSafeConfigure.u64RecvPacketLimit > 0 && this->m_NetSafeConfigure.u64RecvPacketLimit < u64RecvPacket)
	{
		bNotSafe = true;
	}

	if (this->m_NetSafeConfigure.u64RecvPacketSizeLimit > 0 && this->m_NetSafeConfigure.u64RecvPacketSizeLimit < u64RecvDataSize)
	{
		bNotSafe = true;
	}

	if (bNotSafe)
	{
		switch (this->m_NetSafeConfigure.cbRecvExceptionRule)
		{
		case NSR_Disconnect:
			break;
		case NSR_ForbidConnectTime:
			this->UpdateBlackIPList(uIPAddress, this->m_NetSafeConfigure.u64ForbidConnectTime);
			break;
		case NSR_ForbidConnectTimeless:
			this->UpdateBlackIPList(uIPAddress, 0xffffffff);
			break;
		}

		return false;
	}



	return true;
}

bool NetWorker::OnStart()
{
	this->m_bWorkerNeedQuit = false;

	//创建工作线程
	this->m_hIOCompletionPort = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, this->m_uWorkerThreadNum);

	if (this->m_hIOCompletionPort == NULL)
	{
		ErrorLog(L"CreateIoCompletionPort Failed, Error:%u", GetLastError());
		goto _fail_exit;
	}

	this->m_pWorkerThreads = GNew std::thread *[this->m_uWorkerThreadNum];

	if (this->m_pWorkerThreads == NULL)
	{
		ErrorLog(L"Allocate memory failed, size:%d", INT(sizeof(std::thread **) * this->m_uWorkerThreadNum));
		goto _fail_exit;
	}

	ZeroMemory(this->m_pWorkerThreads, INT(sizeof(std::thread **) * this->m_uWorkerThreadNum));

	for (uint i = 0; i < this->m_uWorkerThreadNum; i++)
	{
		this->m_pWorkerThreads[i] = GNew std::thread(&NetWorker::WorkerThread, this);

		if (this->m_pWorkerThreads[i] == NULL)
		{
			ErrorLog(L"create WorkerThread failed.");
			goto _fail_exit;
		}
	}

	this->m_pStatusThread = GNew std::thread(&NetWorker::StatusThread, this);

	if (this->m_pStatusThread == NULL)
	{
		ErrorLog(L"create StatusThread failed.");
		goto _fail_exit;
	}

	this->m_pIPListThread = GNew std::thread(&NetWorker::IPListThread, this);

	if (this->m_pIPListThread == NULL)
	{
		ErrorLog(L"create IPListThread failed.");
		goto _fail_exit;
	}

	g_pNetWorker = this;

	return true;

_fail_exit:

	this->m_eModuleStatus = MS_Stopped;

	this->OnStop();

	return false;
}

bool NetWorker::OnStop()
{
	for (ushort usListenerId = 1; usListenerId < NetListenerMax; usListenerId++)
	{
		NetListener * pListener = this->m_pListeners[usListenerId];

		if (pListener == NULL) continue;

		ListDel(&pListener->m_ListHead);
		this->m_pListeners[usListenerId] = NULL;

		SafeDeleteModule(pListener);
	}

	if (this->m_pStatusThread)
	{
		this->m_pStatusThread->join();

		SafeDelete(this->m_pStatusThread);
	}

	if (this->m_pIPListThread)
	{
		this->m_pIPListThread->join();

		SafeDelete(this->m_pIPListThread);
	}

	this->m_bWorkerNeedQuit = true;

	DWORD dwNumberOfBytesTransferred = 0;

	PostQueuedCompletionStatus(this->m_hIOCompletionPort, dwNumberOfBytesTransferred, 0, 0);

	for (uint i = 0; i < this->m_uWorkerThreadNum; i++)
	{
		if (this->m_pWorkerThreads[i] == NULL) continue;

		this->m_pWorkerThreads[i]->join();

		SafeDelete(this->m_pWorkerThreads[i]);
	}

	SafeDeleteArray(this->m_pWorkerThreads);

	SafeCloseHandle(this->m_hIOCompletionPort);

	g_pNetWorker = NULL;

	return true;
}

bool NetWorker::StartListener(ushort usListenerId, ushort usPort, ProtocolType eProtocolType, int nBacklog /*= BackLogDefault*/, uint uListenLimit /*= NetConnectionMax*/)
{
	this->m_locker.Lock();

	NetListener * pListener = NULL;

	if (eProtocolType == PT_Unknown || nBacklog <= 0 || uListenLimit == 0 || usListenerId == 0 || usListenerId >= NetListenerMax)
	{
		ErrorLog(L"创建监听模块异常，参数错误.");
		goto _fail_exit;
	}

	if (this->FindListenerWithPort(usPort) != NULL)
	{
		ErrorLog(L"创建监听模块异常，已经存在相同的端口绑定");
		goto _fail_exit;
	}

	if (this->FindListenerWithIndex(usListenerId) != NULL)
	{
		ErrorLog(L"创建监听模块异常，已经存在相同的监听索引");
		goto _fail_exit;
	}

	pListener = GNew NetListener();

	if (pListener == NULL)
	{
		ErrorLog(L"创建监听模块异常，内存不足或者操作系统错误");
		goto _fail_exit;
	}

	pListener->Initialize(usListenerId, usPort, eProtocolType, nBacklog, uListenLimit);

	if (pListener->Start() == false)
	{
		goto _fail_exit;
	}

	ListAddTail(&pListener->m_ListHead, &this->m_lhListeners);
	this->m_pListeners[usListenerId] = pListener;

	this->m_locker.UnLock();

	return true;

_fail_exit:

	this->m_locker.UnLock();

	SafeDeleteModule(pListener);

	return false;
}

bool NetWorker::StopListener(ushort usListenerId)
{
	this->m_locker.Lock();

	NetListener * pListener = this->FindListenerWithIndex(usListenerId);

	if (pListener == NULL)
	{
		ErrorLog(L"关闭监听模块异常，未找到监听器");
		goto _fail_exit;
	}

	ListDel(&pListener->m_ListHead);
	this->m_pListeners[usListenerId] = NULL;

	SafeDeleteModule(pListener);

	this->m_locker.UnLock();

	return true;

_fail_exit:

	this->m_locker.UnLock();

	return false;
}

void NetWorker::StopAllListener()
{
	this->m_locker.Lock();

	for (ushort usId = 1; usId < NetListenerMax; usId++)
	{
		NetListener* pListener = this->m_pListeners[usId];

		if (pListener == NULL) continue;

		ListDel(&pListener->m_ListHead);

		SafeDeleteModule(this->m_pListeners[usId]);
	}

	this->m_locker.UnLock();
}

NetConnection * NetWorker::AllocateConnection()
{
	this->m_locker.Lock();

	NetConnection * pConnection = NULL;

	if (this->m_lhConnectionsIdle.Next == &this->m_lhConnectionsIdle)
	{
		pConnection = GNew NetConnection();

		if (pConnection == NULL)
		{
			this->m_locker.UnLock();
			return NULL;
		}
	}
	else
	{
		pConnection = ListEntry(this->m_lhConnectionsIdle.Next, NetConnection, m_ListHead);

		ListDel(this->m_lhConnectionsIdle.Next);
	}

	this->m_locker.UnLock();

	return pConnection;
}

void NetWorker::ReleaseConnection(NetConnection * pConnection)
{
	this->m_locker.Lock();

	ListAddTail(&pConnection->m_ListHead, &this->m_lhConnectionsIdle);

	this->m_locker.UnLock();
}

bool NetWorker::Connect(wchar * sAddressT, ushort usPortT, uint uConnectionId)
{
	wchar* sAddress = sAddressT;
	ushort usPort = usPortT;

	this->m_locker.Lock();

	NetConnection * pConnection = NULL;

	if (uConnectionId >= NetClientMax || uConnectionId == 0)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 连接Id(%d)超出限制（%d).", sAddress, usPort, uConnectionId, NetClientMax);
		goto _fail_exit;
	}

	if (this->m_pNetConnections[uConnectionId] != NULL)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 已经存在相同的Id[%d]", sAddress, usPort, uConnectionId);
		goto _fail_exit;
	}

	pConnection = AllocateConnection();

	if (pConnection == NULL)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 申请连接失败.", sAddress, usPort);
		goto _fail_exit;
	}

	pConnection->Initlialize(0, uConnectionId);

	if (pConnection->ConnectEx(sAddress, usPort) == false)
	{
		goto _fail_exit;
	}

	ListAddTail(&pConnection->m_ListHead, &this->m_lhConnectionsUsed);
	this->m_pNetConnections[uConnectionId] = pConnection;

	this->m_locker.UnLock();

	return true;

_fail_exit:

	if (pConnection != NULL)
	{
		this->ReleaseConnection(pConnection);
	}

	this->m_locker.UnLock();

	return false;
}

bool NetWorker::Disconnect(uint uSocketId, bool bWithoutNotice)
{
	this->m_locker.Lock();

	UseListenerId(uSocketId);
	UseRoundId(uSocketId);
	UseConnectionId(uSocketId);

	if (ListenerId >= NetListenerMax)
	{
		ErrorLog(L"断开连接(%d-%d)异常，非法索引.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	if (ListenerId == 0)
	{
		if (ConnectionId >= NetClientMax || ConnectionId == 0)
		{
			ErrorLog(L"断开连接(%d-%d)异常，无效索引.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		if (this->m_pNetConnections[ConnectionId] == NULL)
		{
			ErrorLog(L"断开连接(%d-%d)异常，连接未找到.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		ConnectionStatus cs = this->m_pNetConnections[ConnectionId]->GetConnectionStatus();

		if (cs != ConnectionS_Connecting && cs != ConnectionS_Connected)
		{
			Warn3Log(L"警告：主动断开连接(%d-%d)时，连接已经断开", ListenerId, ConnectionId);
			this->m_locker.UnLock();
			return true;
		}

		uint uSocketIdEx = this->m_pNetConnections[ConnectionId]->GetSocketId();

		UseRoundIdEx(uSocketIdEx);

		if (RoundId != RoundIdEx)
		{
			Warn3Log(L"警告：主动断开连接(%d-%d)时RoundId[%d-%d]不一致", ListenerId, ConnectionId, RoundId, RoundIdEx);
			goto _fail_exit;
		}

		//本地连接
		this->m_pNetConnections[ConnectionId]->DisconnectEx(SR_NormalClose);
	}
	else
	{
		//监听连接
		if (this->m_pListeners[ListenerId] == NULL)
		{
			ErrorLog(L"断开连接(%d-%d)异常，非法索引.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		if (this->m_pListeners[ListenerId]->Disconnect(RoundId, ConnectionId, bWithoutNotice) == false)
		{
			goto _fail_exit;
		}
	}

	this->m_locker.UnLock();
	return true;

_fail_exit:
	this->m_locker.UnLock();

	return false;
}

void NetWorker::SetBatchEnable(uint uSocketId, uint uBatchId, byte cbEnable)
{
	this->m_locker.Lock();

	UseRoundId(uSocketId);
	UseListenerId(uSocketId);
	UseConnectionId(uSocketId);

	if (ListenerId >= NetListenerMax || ListenerId == 0)
	{
		ErrorLog(L"设置连接批次异常，连接(%d-%d)，非法索引.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	//监听连接
	if (this->m_pListeners[ListenerId] == NULL)
	{
		ErrorLog(L"设置连接批次异常，连接(%d-%d)，非法索引.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	this->m_pListeners[ListenerId]->SetBatchEnable(RoundId, ConnectionId, uBatchId, cbEnable);

	this->m_locker.UnLock();

	return;

_fail_exit:
	this->m_locker.UnLock();

	return;
}

bool NetWorker::SendData(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId, uint uSendIndex, uint uRecvIndex)
{
	this->m_locker.Lock();

	UseRoundId(uSocketId);
	UseListenerId(uSocketId);
	UseConnectionId(uSocketId);

	if (ListenerId >= NetListenerMax)
	{
		ErrorLog(L"发送消息异常，连接(%d-%d)，非法索引.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	if (usDataSize >= TransCacheLen)
	{
		ErrorLog(L"发送消息异常，连接(%d-%d)，非法数据大小.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	if (ListenerId == 0)
	{
		if (ConnectionId >= NetClientMax || ConnectionId == 0)
		{
			ErrorLog(L"发送消息异常，连接(%d-%d)，无效索引.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		if (this->m_pNetConnections[ConnectionId] == NULL)
		{
			ErrorLog(L"发送消息异常，连接(%d-%d)，未找到.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		ConnectionStatus cs = this->m_pNetConnections[ConnectionId]->GetConnectionStatus();

		if (cs != ConnectionS_Connected)
		{
			//BasesExceptionLog(L"警告：发送消息异常，连接已经断开");
			goto _fail_exit;
		}

		uint uSocketIdEx = this->m_pNetConnections[ConnectionId]->GetSocketId();
		UseRoundIdEx(uSocketIdEx);

		if (RoundId != RoundIdEx)
		{
			Warn3Log(L"警告：发送消息时RoundId[%d-%d]不一致", RoundId, RoundIdEx);
			goto _fail_exit;
		}

		//本地连接
		if (this->m_pNetConnections[ConnectionId]->SendData(usMainId, usSubId, pvData, usDataSize, uSendIndex, uRecvIndex) == false)
		{
			goto _fail_exit;
		}
	}
	else
	{
		//监听连接
		if (this->m_pListeners[ListenerId] == NULL)
		{
			ErrorLog(L"发送消息异常，连接(%d-%d)，非法索引.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		PSendDataInfo pSendDataInfo = (PSendDataInfo)PNew byte[sizeof(SendDataInfo) - sizeof(SendDataInfo::cbData) + usDataSize];

		if (pSendDataInfo == NULL)
		{
			ErrorLog(L"发送数据异常，内存分配失败.");
			goto _fail_exit;
		}

		InitListHead(&pSendDataInfo->list);

		pSendDataInfo->uSocketId = uSocketId;
		pSendDataInfo->uBatchId = uBatchId;
		pSendDataInfo->usMainId = usMainId;
		pSendDataInfo->usSubId = usSubId;
		pSendDataInfo->uSendIndex = uSendIndex;
		pSendDataInfo->uRecvIndex = uRecvIndex;
		pSendDataInfo->usDataSize = usDataSize;

		if (uBatchId != 0)
		{
			pSendDataInfo->uSocketId = 0;
		}
		
		if (usDataSize > 0)
		{
			CopyMemory(pSendDataInfo->cbData, pvData, usDataSize);
		}

		this->m_pListeners[ListenerId]->PushSendData(pSendDataInfo);
	}

	this->m_locker.UnLock();

	return true;

_fail_exit:
	this->m_locker.UnLock();

	return false;
}

uint64 NetWorker::GetPing(uint uSocketId)
{
	this->m_locker.Lock();

	UseRoundId(uSocketId);
	UseListenerId(uSocketId);
	UseConnectionId(uSocketId);

	uint64 u64Ping = 0;

	if (ListenerId != 0)
	{
		ErrorLog(L"获取Ping异常，Server端暂未开放该接口.");
		goto _fail_exit;
	}

	if (ConnectionId >= NetClientMax || ConnectionId == 0)
	{
		ErrorLog(L"获取Ping异常，连接(%d-%d)，无效索引.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	if (this->m_pNetConnections[ConnectionId] == NULL)
	{
		ErrorLog(L"获取Ping异常，连接(%d-%d)，未找到.", ListenerId, ConnectionId);
		goto _fail_exit;
	}

	u64Ping = this->m_pNetConnections[ConnectionId]->GetPing();

	this->m_locker.UnLock();

	return u64Ping;

_fail_exit:
	this->m_locker.UnLock();

	return u64Ping;
}

int NetWorker::GetRandCode(uint uSocketId)
{
	this->m_locker.Lock();

	UseRoundId(uSocketId);
	UseListenerId(uSocketId);
	UseConnectionId(uSocketId);

	int nCode = 0;

	if (ListenerId == 0)
	{
		if (ConnectionId >= NetClientMax || ConnectionId == 0)
		{
			ErrorLog(L"获取RandCode异常，连接(%d-%d)，无效索引.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		if (this->m_pNetConnections[ConnectionId] == NULL)
		{
			ErrorLog(L"获取RandCode异常，连接(%d-%d)，未找到.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		uint uSocketIdEx = this->m_pNetConnections[ConnectionId]->GetSocketId();
		UseRoundIdEx(uSocketIdEx);

		if (RoundId != RoundIdEx)
		{
			Warn3Log(L"警告：发送消息时RoundId[%d-%d]不一致", RoundId, RoundIdEx);
			goto _fail_exit;
		}

		nCode = this->m_pNetConnections[ConnectionId]->GetRandCode();
	}
	else
	{
		//监听连接
		if (this->m_pListeners[ListenerId] == NULL)
		{
			ErrorLog(L"获取RandCode异常，连接(%d-%d)，非法索引.", ListenerId, ConnectionId);
			goto _fail_exit;
		}

		nCode = this->m_pListeners[ListenerId]->GetRandCode(RoundId, ConnectionId);
	}

	this->m_locker.UnLock();

	return nCode;

_fail_exit:
	this->m_locker.UnLock();

	return nCode;
}

void NetWorker::WorkerThread()
{
	ThreadMemoryPoolInit();
	ModuleThreadBeginC(this->m_bWorkerNeedQuit);

	uint uBytesTransferred = 0;
	pvoid lpCompletionKey = NULL;
	LPOVERLAPPED lpOverlapped = NULL;

	BOOL bSuccess = GetQueuedCompletionStatus(this->m_hIOCompletionPort, (LPDWORD)&uBytesTransferred, (PULONG_PTR)&lpCompletionKey, &lpOverlapped, 1000);

	//断开逻辑:
	//首先shutdown recv.
	//当发送缓冲没有数据的时候，然后shutdown send.
	//当send和recv状态都为false，此时才能closesocket.
	//如果超过指定时间recv或者send还未结束，此时强制closesocket，并且设置回收时间(Connection等待一段时间回收，避免出现异常)

	if (lpOverlapped == NULL)
	{
		continue;
	}

	if (bSuccess == FALSE)
	{
		uint uErrorCode = GetLastError();

		if (lpOverlapped == NULL)
		{
			Warn3Log(L"完成端口异常，错误码:%08X", uErrorCode);
			continue;
		}

		PIOParameter pIOParameter = (PIOParameter)CONTAINING_RECORD(lpOverlapped, IOParameter, m_ol);

		NetConnection * pConnection = (NetConnection *)pIOParameter->GetConnection();

		//连接断开不应该由这里主动发起，这里只能是发生异常而主动断开连接。

		pConnection->m_locker.Lock();

		if (pConnection->IsDisconnecting() == false &&
			(uErrorCode != ERROR_OPERATION_ABORTED &&
				uErrorCode != ERROR_NETNAME_DELETED &&
				uErrorCode != ERROR_CONNECTION_REFUSED))
		{
			//如果是正在断开状态，则过滤部分消息
			Warn3Log(L"完成端口错误:%08X 当前状态:%X", uErrorCode, pConnection->GetConnectionStatus());
		}

		switch (pIOParameter->GetTransType())
		{
		case TT_Accept:
		case TT_Connect:
		case TT_Send:
		case TT_Recv:
			{
				pConnection->DisconnectEx(SR_NetworkError, uErrorCode);
				pIOParameter->SetTransing(false);
			}
			break;
		default:
			ErrorLog(L"未知Trans类型");
			break;
		}

		pConnection->m_locker.UnLock();

		continue;
	}

	PIOParameter pIOParameter = (PIOParameter)CONTAINING_RECORD(lpOverlapped, IOParameter, m_ol);

	NetConnection * pConnection = (NetConnection *)pIOParameter->GetConnection();

	pConnection->m_locker.Lock();

	switch (pIOParameter->GetTransType())
	{
	case TT_Accept:
		{
			pConnection->OnAcceptEx();
		}
		break;
	case TT_Connect:
		{
			pConnection->OnConnectEx();
		}
		break;
	case TT_Send:
		{
			if (uBytesTransferred == 0)
			{
				pConnection->DisconnectEx(SR_RemoteClose);
				pIOParameter->SetTransing(false);
			}
			else
			{
				pConnection->OnSendCompleted(uBytesTransferred);
			}
		}
		break;
	case TT_Recv:
		{
			if (uBytesTransferred == 0)
			{
				pConnection->DisconnectEx(SR_RemoteClose);
				pIOParameter->SetTransing(false);
			}
			else
			{
				pConnection->OnRecvCompleted((pbyte)pIOParameter->GetTransBuffer(), uBytesTransferred);
			}
		}
		break;
	default:
		FatalLog(L"未知Trans类型");
		break;
	}

	pConnection->m_locker.UnLock();

	ModuleThreadEnd();

	ThreadMemoryPoolUnInit();
}

void NetWorker::StatusThread()
{
	ThreadMemoryPoolInit();
	ModuleThreadBegin();

	uint64 u64TickBegin = GetTickCount64R();

	this->StatusCheck();

	uint64 u64TickEnd = GetTickCount64R();
	uint64 u64Dis = u64TickEnd - u64TickBegin;

	if (u64Dis >= 800) continue;

	Waiting(1000 - u64Dis);
	ModuleThreadEnd();

	while (this->StatusCheck() == false)
	{
		Waiting(1000);
	}

	this->DeleteIdleConnections();

	ThreadMemoryPoolUnInit();
}

static pbyte g_cbBlackIPListTemporyBuffer = NULL;
static pbyte g_cbWhiteIPListTemporyBuffer = NULL;

#define IPListTemporyBufferSize					(1024*1024*10)

void NetWorker::IPListThread()
{
	ThreadMemoryPoolInit();

	FileSystem::File fIPList;
	NString::SplitString sp;

	bool bHasBlackList = false, bHasWhiteList = false;

	uint64 u64TickBegin = GetTickCount64R();

	ModuleThreadBegin();

	uint64 u64TickEnd = GetTickCount64R();

	if ((u64TickEnd - u64TickBegin) < 10000)
	{
		Waiting(1000);
		continue;
	}

	u64TickBegin = u64TickEnd;

	if (g_cbBlackIPListTemporyBuffer == NULL)
	{
		g_cbBlackIPListTemporyBuffer = GNew byte[IPListTemporyBufferSize];
	}

	if (g_cbWhiteIPListTemporyBuffer == NULL)
	{
		g_cbWhiteIPListTemporyBuffer = GNew byte[IPListTemporyBufferSize];
	}

	uint64 u64TickBegin = GetTickCount64R();

	std::function<void(FileSystem::File*, const pwchar, bool&, pbyte)> pfLoadIP = 
		[](FileSystem::File* pFile, const pwchar sFile, bool& bHasData, pbyte cbBuffer)
	{
		if (cbBuffer == NULL) return;

		if (pFile->OpenFile(sFile, T("rb")) == false) return;

		uint64 u64Size = 0;

		if (pFile->GetFileSize(u64Size) == false)
		{
			pFile->CloseFile();
			return;
		}

		if (u64Size <= 2 || u64Size >= (IPListTemporyBufferSize - 2))
		{
			pFile->CloseFile();
			return;
		}

		if (pFile->Read(cbBuffer, 0, u64Size, true) == false)
		{
			pFile->CloseFile();
			return;
		}

		pFile->CloseFile();

		if (cbBuffer[0] != 0xFF || cbBuffer[1] != 0xFE)
		{
			Warn3Log(L"IP地址文件(%s)格式错误，请使用Unicode保存文本！", sFile);
		}
		else
		{
			bHasData = true;
			cbBuffer[u64Size] = 0;
			cbBuffer[u64Size + 1] = 0;
		}
	};

	bHasBlackList = false;
	bHasWhiteList = false;

	pfLoadIP(&fIPList, (pwchar)TEXT("./BlackList.txt"), bHasBlackList, g_cbBlackIPListTemporyBuffer);
	pfLoadIP(&fIPList, (pwchar)TEXT("./WhiteList.txt"), bHasWhiteList, g_cbWhiteIPListTemporyBuffer);

	
	
	if (bHasBlackList)
	{
		sp.Load((ptchar)(g_cbBlackIPListTemporyBuffer + 2), T('|'));

		wchar sIPAddress[IPLen] = { 0 };

		while (sp.IsEmpty() == false)
		{
			sp.GetString(sIPAddress, IPLen, (const ptchar)T("0.0.0.0"));

			IN_ADDR inAddr;

			if (InetPton(AF_INET, sIPAddress, &inAddr) == TRUE && inAddr.S_un.S_addr != 0)
			{
				byte cbAdd = (byte)sp.GetNumber(0);

				uint64 u64BlackTime = 0xffffffff;

				if (cbAdd == 0)
				{
					//remove from black list.
					u64BlackTime = 0;
				}

				this->UpdateBlackIPList(inAddr.S_un.S_addr, u64BlackTime);
			}
			else
			{
				Warn3Log(L"无效黑名单地址：%s", sIPAddress);
			}

			if (sp.NextLine() == false) break;
		}

		sp.UnLoad();
	}

	if (bHasWhiteList)
	{
		sp.Load((ptchar)(g_cbWhiteIPListTemporyBuffer + 2), T('|'));

		wchar sIPAddress[IPLen] = { 0 };

		while (sp.IsEmpty() == false)
		{
			sp.GetString(sIPAddress, IPLen, (const ptchar)T("0.0.0.0"));

			IN_ADDR inAddr;

			if (InetPton(AF_INET, sIPAddress, &inAddr) == TRUE && inAddr.S_un.S_addr != 0)
			{
				byte cbAdd = (byte)sp.GetNumber(0);

				this->UpdateWhiteIPList(inAddr.S_un.S_addr, 0, cbAdd == 1 ? true : false);
			}
			else
			{
				Warn3Log(L"无效白名单地址：%s", sIPAddress);
			}

			if (sp.NextLine() == false) break;
		}

		sp.UnLoad();
	}

	//write list.

	if (g_cbBlackIPListTemporyBuffer != NULL && g_cbWhiteIPListTemporyBuffer != NULL)
	{
		uint uBlackListSize = 2;
		uint uWhiteListSize = 2;

		ZeroMemory(g_cbBlackIPListTemporyBuffer, IPListTemporyBufferSize);
		ZeroMemory(g_cbWhiteIPListTemporyBuffer, IPListTemporyBufferSize);

		g_cbBlackIPListTemporyBuffer[0] = 0xFF;
		g_cbBlackIPListTemporyBuffer[1] = 0xFE;

		g_cbWhiteIPListTemporyBuffer[0] = 0xFF;
		g_cbWhiteIPListTemporyBuffer[1] = 0xFE;

		this->QueryIPList([&uBlackListSize, &uWhiteListSize](uint uAddress, uint64 u64BlackTime, byte cbWhiteList) {

			if (u64BlackTime > 100000000)
			{
				//black list.
				if (uBlackListSize < (IPListTemporyBufferSize - 42))
				{
					uint uLen = ConvertIpAddress(uAddress, (ptchar)&g_cbBlackIPListTemporyBuffer[uBlackListSize]);
					uBlackListSize += uLen*2;

					pwchar sTemp = (pwchar)&g_cbBlackIPListTemporyBuffer[uBlackListSize];

					sTemp[0] = L'|';
					sTemp[1] = L'1';
					sTemp[2] = L'\r';
					sTemp[3] = L'\n';

					uBlackListSize += 8;
				}
			}
			
			if (cbWhiteList > 0)
			{
				//white list.
				if (uWhiteListSize < (IPListTemporyBufferSize - 42))
				{
					uint uLen = ConvertIpAddress(uAddress, (ptchar)&g_cbWhiteIPListTemporyBuffer[uWhiteListSize]);
					uWhiteListSize += uLen * 2;

					pwchar sTemp = (pwchar)&g_cbWhiteIPListTemporyBuffer[uWhiteListSize];

					sTemp[0] = L'|';
					sTemp[1] = L'1';
					sTemp[2] = L'\r';
					sTemp[3] = L'\n';

					uWhiteListSize += 8;
				}
			}

			return true;
		});

		if (fIPList.OpenFile(TEXT("./BlackList.txt"), TEXT("wb+")))
		{
			fIPList.Write(g_cbBlackIPListTemporyBuffer, uBlackListSize);

			fIPList.CloseFile();
		}

		if (fIPList.OpenFile(TEXT("./WhiteList.txt"), TEXT("wb+")))
		{
			fIPList.Write(g_cbWhiteIPListTemporyBuffer, uWhiteListSize);

			fIPList.CloseFile();
		}
	}

	ModuleThreadEnd();
	ThreadMemoryPoolUnInit();


}

bool NetWorker::StatusCheck()
{
	//遍历所有连接，处理连接
	//统计连接信息

	this->m_locker.Lock();

	uint64 u64TickCurrent = GetTickCount64R();

	ListHead * plhConnection = this->m_lhConnectionsUsed.Next;

	uint uConnectingNum = 0;
	uint uConnectedNum = 0;
	uint uDisconnectingNum = 0;

	while (plhConnection != &this->m_lhConnectionsUsed)
	{
		NetConnection * pConnection = ListEntry(plhConnection, NetConnection, m_ListHead);

		plhConnection = plhConnection->Next;

		ConnectionStatus cs = pConnection->GetConnectionStatus();

		switch (cs)
		{
		case ConnectionS_Disconnected:
			{
				pConnection->OnShut();

				ListDel(&pConnection->m_ListHead);

				//释放或者加入监听队列
				if (this->m_eModuleStatus == MS_Stoping)
				{
					//释放连接
					SafeDelete(pConnection);
				}
				else
				{
					ListAddTail(&pConnection->m_ListHead, &this->m_lhConnectionsIdle);

					uint uSocketId = pConnection->GetSocketId();

					UseConnectionId(uSocketId);

					//释放连接
					this->m_pNetConnections[ConnectionId] = NULL;
				}
			}
			break;
		case ConnectionS_Connecting:
			{
				uConnectingNum++;

				if (this->m_eModuleStatus == MS_Stoping)
				{
					pConnection->DisconnectEx(SR_NormalClose, 0);
				}
			}
			break;
		case ConnectionS_Connected:
			{
				uConnectedNum++;

				if (this->m_eModuleStatus == MS_Stoping)
				{
					pConnection->DisconnectEx(SR_NormalClose, 0);
				}
				else
				{
					//判断是否需要发送心跳消息
					uint64 u64TimeCheck = pConnection->m_u64Timeout;

					if (u64TimeCheck <= u64TickCurrent)
					{
						//超时.
						pConnection->DisconnectEx(SR_NormalClose, 0);

						uint uSocketId = pConnection->GetSocketId();

						UseConnectionId(uSocketId);

						NormalLog(LogType_HeartBeat, L"连接[%d]心跳超时，断开连接", ConnectionId);
					}
					else
					{
						uint64 u64SendHeartBeatTimeout = pConnection->m_u64SendHeartBeatTimeout;

						if (u64SendHeartBeatTimeout <= u64TickCurrent)
						{
							NetworkKernelHeartBeat hb;
							hb.u64TickCount = GetTickCount64R();

							pConnection->SendData(MainId_Kernel, SubId_Kernel_Heart, &hb, sizeof(hb), 0, 0);
						}
					}
				}
			}
			break;
		case ConnectionS_Disconnecting:
			{
				uDisconnectingNum++;
				//处理断开
				pConnection->CheckClosed();
			}
			break;
		}
	}

	this->m_ConnectionInfo.uCountConnecting = uConnectingNum;
	this->m_ConnectionInfo.uCountConnected = uConnectedNum;
	this->m_ConnectionInfo.uCountDisconnecting = uDisconnectingNum;

	bool bResult = this->m_lhConnectionsUsed.Next == &this->m_lhConnectionsUsed;

	this->m_locker.UnLock();

	return bResult;
}

void NetWorker::DeleteIdleConnections()
{
	this->m_locker.Lock();

	ListHead * plhConnection = this->m_lhConnectionsIdle.Next;

	while (plhConnection != &this->m_lhConnectionsIdle)
	{
		NetConnection * pConnection = ListEntry(plhConnection, NetConnection, m_ListHead);

		plhConnection = plhConnection->Next;

		ListDel(&pConnection->m_ListHead);

		SafeDelete(pConnection);
	}

	this->m_locker.UnLock();
}
