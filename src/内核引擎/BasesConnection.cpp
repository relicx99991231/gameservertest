#include "BasesIncludes.h"



NetConnection::NetConnection()
{

}

NetConnection::~NetConnection()
{
	this->CloseSocket();
}

void NetConnection::Initlialize(ushort usListenerId, uint uConnectId)
{
	this->m_socket = INVALID_SOCKET;

	this->m_IOParameterSend.Initialize(this);
	this->m_IOParameterRecv.Initialize(this);

	this->m_cs = ConnectionS_Disconnected;

	this->m_uRemoteAddress			= INADDR_ANY;					// 远程地址
	this->m_usRemotePort			= 0;							// 远程端口

	this->m_eShutdownReason			= SR_NormalClose;				// 断开原因
	this->m_uReasonCode				= 0;							// 错误码
	this->m_u64Timeout				= 0;							// 超时时间(长时间无数据传输或者断开操作超时)
	this->m_u64SendHeartBeatTimeout = 0;

	ZeroMemory(this->m_uBatchId, sizeof(this->m_uBatchId));
	this->m_uConnectId				= uConnectId;					// 连接Id
	this->m_usRoundId				= 0;
	this->MakeRoundId();
	this->m_usListenerId			= usListenerId;

	this->m_u64Ping					= 0;

	this->SetRandCode(0);

	this->SetHasPostBind(false);

	this->m_u64ConnectedTick		= 0;							// 连接时间

	this->m_usRecvCacheDataCount	= 0;							// 接收缓存数据大小
	ZeroMemory(this->m_cbTemploryRecvCache, sizeof(this->m_cbTemploryRecvCache));

	InitListHead(&this->m_lhSendCache);

	InitListHead(&this->m_ListHead);								// 链表

	this->m_SRInfo.Clear();
}

bool NetConnection::CreateSocket()
{
	if (this->m_socket != INVALID_SOCKET)
	{
		return true;
	}

	this->m_socket = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);

	if (this->m_socket == INVALID_SOCKET)
	{
		ErrorLog(L"创建Socket错误, 错误码:%d", WSAGetLastError());
		return false;
	}

	return true;
}

void NetConnection::CloseSocket()
{
	if (this->m_socket != INVALID_SOCKET)
	{
		this->ShutdownSendRecv(SD_BOTH);

		if (closesocket(this->m_socket) == SOCKET_ERROR)
		{
			int err = WSAGetLastError();
			ErrorLog(L"关闭Socket错误, 错误码:%d", err);
		}

		this->m_socket = INVALID_SOCKET;
	}
}

void NetConnection::ShutdownSendRecv(int nShut)
{
	this->m_locker.Lock();

	if (nShut == SD_RECEIVE)
	{
		if (this->m_IOParameterRecv.IsTransShuted() == false)
		{
			shutdown(m_socket, SD_RECEIVE);

			this->m_IOParameterRecv.SetTransShuted(true);
		}
	}
	else if (nShut == SD_SEND)
	{
		if (this->m_IOParameterSend.IsTransShuted() == false)
		{
			shutdown(m_socket, SD_SEND);

			this->m_IOParameterSend.SetTransShuted(true);
		}
	}
	else
	{
		bool bSendShuted = this->m_IOParameterSend.IsTransShuted();
		bool bRecvShuted = this->m_IOParameterRecv.IsTransShuted();

		if (bSendShuted == false && bRecvShuted == false)
		{
			shutdown(m_socket, SD_BOTH);

			this->m_IOParameterSend.SetTransShuted(true);
			this->m_IOParameterRecv.SetTransShuted(true);
		}
		else if (bSendShuted == false)
		{
			shutdown(m_socket, SD_SEND);

			this->m_IOParameterSend.SetTransShuted(true);
		}
		else if (bRecvShuted == false)
		{
			shutdown(m_socket, SD_RECEIVE);

			this->m_IOParameterRecv.SetTransShuted(true);
		}
	}

	this->m_locker.UnLock();
}

void NetConnection::ClearSendCache()
{
	while (this->m_lhSendCache.Next != &this->m_lhSendCache)
	{
		PListHead plhTemp = this->m_lhSendCache.Next;

		ListDel(plhTemp);

		PDeleteArray(plhTemp);
	}
}

bool NetConnection::SetConnectionStatus(ConnectionStatus cs, bool bSupportFailure /*= false*/)
{
	ushort usConnectionStatus = (ushort)this->m_cs;

	usConnectionStatus = (usConnectionStatus >> 8) & 0xFF;

	if ((usConnectionStatus & (ushort)cs) == 0 && bSupportFailure == false)
	{
		ErrorLog(L"连接状态改变异常(%u-%u).", this->m_cs, cs);
		return false;
	}

	this->m_cs = cs;

	return true;
}

bool NetConnection::ConnectEx(wchar * sAddress, ushort usRemotePort)
{
	this->m_locker.Lock();

	pvoid lpSendBuffer = NULL;
	uint uBufferLen = 0;
	uint uBytesSend = 0;

	NetWorker * pNetWorker = NetWorker::GetInstance();

	if (this->GetConnectionStatus() != ConnectionS_Disconnected)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 连接状态异常:%u.", sAddress, usRemotePort, this->GetConnectionStatus());
		this->m_locker.UnLock();
		return false;
	}

	sockaddr_in inAddr;
	ZeroMemory(&inAddr, sizeof(inAddr));
	inAddr.sin_family = AF_INET;

	if (InetPton(AF_INET, sAddress, &inAddr.sin_addr) != TRUE)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 非法地址", sAddress, usRemotePort);
		this->m_locker.UnLock();
		return false;
	}

	if (inAddr.sin_addr.S_un.S_addr == 0)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 非法地址", sAddress, usRemotePort);
		this->m_locker.UnLock();
		return false;
	}

	if (this->CreateSocket() == false)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, Socket创建失败. 错误码:%u", sAddress, usRemotePort, GetLastError());
		goto _fail_exit;
	}

	inAddr.sin_port = htons(usRemotePort);

	sockaddr_in local_addr;
	ZeroMemory(&local_addr, sizeof(local_addr));
	local_addr.sin_family = AF_INET;
	if (bind(this->m_socket, (struct sockaddr *)&local_addr, sizeof(local_addr)) == INVALID_SOCKET)
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, Socket绑定失败, 错误码:%u", sAddress, usRemotePort, GetLastError());
		goto _fail_exit;
	}

	if (!CreateIoCompletionPort((HANDLE)this->m_socket, pNetWorker->GetCompletionPort(), NULL, 0))
	{
		ErrorLog(L"连接远程服务器(%s:%d)失败, 完成端口创建失败, 错误码:%u", sAddress, usRemotePort, GetLastError());
		goto _fail_exit;
	}

	this->m_IOParameterSend.SetTransType(TT_Connect);
	this->m_IOParameterSend.SetTransSize(TransCacheLen);
	
	if (!pNetWorker->m_pfnConnectEx(this->m_socket, (struct sockaddr *)&inAddr, sizeof(inAddr), lpSendBuffer, uBufferLen, (LPDWORD)&uBytesSend, this->m_IOParameterSend.GetOverlapped()))
	{
		int err = WSAGetLastError();
		if (err != ERROR_IO_PENDING)
		{
			ErrorLog(L"连接远程服务器(%s:%d)失败, 错误码:%d.", sAddress, usRemotePort, err);
			goto _fail_exit;
		}
	}

	this->m_uRemoteAddress = inAddr.sin_addr.s_addr;
	this->m_usRemotePort = usRemotePort;

	this->SetConnectionStatus(ConnectionS_Connecting);

	this->m_locker.UnLock();
	return true;

_fail_exit:
	this->CloseSocket();
	this->m_locker.UnLock();
	return false;
}

bool NetConnection::AcceptEx()
{
	this->m_locker.Lock();

	NetWorker * pNetWorker = NetWorker::GetInstance();

	UseListenerId(this->GetSocketId());

	SOCKET sListener = pNetWorker->GetListenerSocket(ListenerId);

	if (this->GetConnectionStatus() != ConnectionS_Disconnected)
	{
		ErrorLog(L"投递连接失败, 连接状态异常:%u.", this->GetConnectionStatus());
		goto _fail_exit;
	}

	if (this->CreateSocket() == false)
	{
		ErrorLog(L"投递连接失败, Socket创建失败.");
		goto _fail_exit;
	}

	DWORD dwLocalAddrLen, dwRemoteAddrLen, dwByteReceived;

	dwLocalAddrLen = dwRemoteAddrLen = sizeof(struct sockaddr_in) + 16;
	dwByteReceived = 0;

	this->m_IOParameterSend.SetTransType(TT_Accept);
	this->m_IOParameterSend.SetTransSize(TransCacheLen);

	if (!pNetWorker->m_pfnAcceptEx(sListener, this->m_socket, this->m_IOParameterSend.GetTransBuffer(), 0, dwLocalAddrLen, dwRemoteAddrLen, &dwByteReceived, this->m_IOParameterSend.GetOverlapped()))
	{
		int err = WSAGetLastError();
		if (err != ERROR_IO_PENDING)
		{
			ErrorLog(L"投递连接失败, 错误码:%d", err);
			goto _fail_exit;
		}
	}

	this->SetConnectionStatus(ConnectionS_Connecting);

	this->m_locker.UnLock();

	return true;

_fail_exit:
	this->CloseSocket();
	this->m_locker.UnLock();

	return false;
}

void NetConnection::DisconnectEx(ShutdownReason eShutdownReason, uint uReasonCode)
{
	this->m_locker.Lock();

	this->m_u64Timeout = GetTickCount64R() + DisconnectTimeout;

	ConnectionStatus cs = this->GetConnectionStatus();

	if (cs != ConnectionS_Disconnecting && cs != ConnectionS_Disconnected)
	{
		if (eShutdownReason != SR_NormalClose)
		{
			//清空发送缓存
			this->ClearSendCache();
		}
		else
		{
			if (cs == ConnectionS_Connected)
			{
				this->SendData(MainId_Kernel, SubId_Kernel_Shut, NULL, 0, -1, -1);
			}
		}

		this->m_eShutdownReason = eShutdownReason;
		this->m_uReasonCode = uReasonCode;

		this->SetConnectionStatus(ConnectionS_Disconnecting);
	}

	this->m_locker.UnLock();
}

void NetConnection::SetBatchEnable(uint uBatchId, byte cbEnable)
{
	this->m_locker.Lock();

	if (this->GetConnectionStatus() != ConnectionS_Connected)
	{
		this->m_locker.UnLock();
		ErrorLog(L"在连接断开时不应该设置批次: %d", uBatchId);
		return;
	}

	uint uIndex = ConnBatchIdCount;

	for (uint i = 0; i < ConnBatchIdCount; i++)
	{
		if (this->m_uBatchId[i] == 0)
		{
			if (uIndex >= ConnBatchIdCount) uIndex = i;

			continue;
		}

		if (this->m_uBatchId[i] == uBatchId)
		{
			if (cbEnable == 1)
			{
				this->m_locker.UnLock();
				ErrorLog(L"重复设置批次Id: %d", uBatchId);
			}
			else
			{
				this->m_uBatchId[i] = 0;
				this->m_locker.UnLock();
			}

			return;
		}
	}

	if (cbEnable == 0)
	{
		this->m_locker.UnLock();
		ErrorLog(L"删除批次失败，未找到对应Id: %d", uBatchId);
		return;
	}

	if (uIndex >= ConnBatchIdCount)
	{
		this->m_locker.UnLock();
		ErrorLog(L"连接设置了太多批次，无法再次设置Id: %d", uBatchId);
		return;
	}

	this->m_uBatchId[uIndex] = uBatchId;

	this->m_locker.UnLock();
}

void NetConnection::OnConnectEx()
{
	this->m_locker.Lock();

	int err = setsockopt(this->m_socket,
		SOL_SOCKET,
		SO_UPDATE_CONNECT_CONTEXT,
		NULL,
		0);

	if (err != NO_ERROR)
	{
		ErrorLog(L"连接异常,setsockopt(SO_UPDATE_CONNECT_CONTEXT)失败, 错误码: %ld\n", WSAGetLastError());
	}

	this->OnLink();

	this->m_locker.UnLock();
}

void NetConnection::OnAcceptEx()
{
	this->m_locker.Lock();

	DWORD dwLocalAddressLen, dwRemoteAddressLen;
	int iLocalAddressLen, iRemoteAddressLen;
	struct sockaddr_in *pLocalAddress, *pRemoteAddress;

	iLocalAddressLen = iRemoteAddressLen = sizeof(struct sockaddr_in);
	dwLocalAddressLen = dwRemoteAddressLen = sizeof(struct sockaddr_in) + 16;
	pLocalAddress = pRemoteAddress = NULL;

	NetWorker * pNetWorker = NetWorker::GetInstance();

	SOCKET sListener = pNetWorker->GetListenerSocket(this->m_usListenerId);

	int err = setsockopt(this->m_socket,
		SOL_SOCKET,
		SO_UPDATE_ACCEPT_CONTEXT,
		(char *)&sListener,
		sizeof(sListener));

	if (err != NO_ERROR)
	{
		ErrorLog(L"接受连接异常, setsockopt(SO_UPDATE_ACCEPT_CONTEXT) 失败, 错误码: %ld\n", WSAGetLastError());
	}


	pNetWorker->m_pfnGetAcceptExSockaddrs(this->m_IOParameterSend.GetTransBuffer(),
		0,
		dwLocalAddressLen, dwRemoteAddressLen,
		(struct sockaddr**)&pLocalAddress, &iLocalAddressLen,
		(struct sockaddr**)&pRemoteAddress, &iRemoteAddressLen);

	//判断是否在地址黑名单
	//判断是否在地址白名单

	if (pNetWorker->IsCanAcceptAddress(pRemoteAddress->sin_addr.s_addr) == false)
	{
		this->DisconnectEx(SR_ForbidConnect);
		this->m_locker.UnLock();
		return;
	}

	if (!CreateIoCompletionPort((HANDLE)this->m_socket, pNetWorker->GetCompletionPort(), NULL, 0))
	{
		DWORD dwLastError = GetLastError();
		ErrorLog(L"接受连接失败,创建完成端口异常, 错误码:%lu", dwLastError);

		this->DisconnectEx(SR_NetworkError, dwLastError);
		this->m_locker.UnLock();
		return;
	}

	this->m_uRemoteAddress = pRemoteAddress->sin_addr.s_addr;
	this->m_usRemotePort = pRemoteAddress->sin_port;

	pNetWorker->UpdateIPConnList(this->m_uRemoteAddress, true);

	this->OnLink();

	this->m_locker.UnLock();
}

void NetConnection::OnLink()
{
	this->m_eShutdownReason = SR_NormalClose;

	this->m_IOParameterSend.SetTransing(false);
	this->m_IOParameterRecv.SetTransing(false);
	
	this->m_IOParameterSend.SetTransShuted(false);
	this->m_IOParameterRecv.SetTransShuted(false);

	this->m_u64ConnectedTick = GetTickCount64R();

	this->m_u64Timeout = GetTickCount64R() + HeartBeatTimeout;

	ZeroMemory(this->m_uBatchId, sizeof(this->m_uBatchId));

	this->SetHasPostBind(false);

	this->SetRandCode(0);

	this->SetConnectionStatus(ConnectionS_Connected);

	//投递消息
	MessageQueueManager * pMessageQueueManager = MessageQueueManager::GetInstance();

	PQueueEventNetworkBind pNetworkBindEvent = PNew QueueEventNetworkBind;

	if (pNetworkBindEvent == NULL)
	{
		this->DisconnectEx(SR_OutOfMemory);
		ErrorLog(L"连接异常，消息内存分配失败.");
		return;
	}

	InitListHead(&pNetworkBindEvent->lhEvent);

	pNetworkBindEvent->u64TickBegin = GetTickCount64R();
	pNetworkBindEvent->uSocketId = this->GetSocketId();
	pNetworkBindEvent->uDestAddr = this->m_uRemoteAddress;
	pNetworkBindEvent->usDestPort = this->m_usRemotePort;

	if (this->m_usListenerId > 0)
	{
		pNetworkBindEvent->eventType = QET_NetworkBind;

		this->SetRandCode(RandS() % 200000000 + 1);
	}
	else
	{
		pNetworkBindEvent->eventType = QET_SocketLink;
	}

	pMessageQueueManager->PushQueueEvent(pNetworkBindEvent, true);

	this->SetHasPostBind(true);

	this->RecvMessage();
}

void NetConnection::OnShut()
{
	this->m_locker.Lock();

	if (this->m_usListenerId > 0)
	{
		NetWorker* pNetWorker = NetWorker::GetInstance();

		pNetWorker->UpdateIPConnList(this->m_uRemoteAddress, false);
	}

	this->m_SRInfo.Clear();

	if (this->m_bHasPostBind == false && this->m_usListenerId > 0)
	{
		this->MakeRoundId();

		this->m_locker.UnLock();
		return;
	}

	//投递消息
	MessageQueueManager * pMessageQueueManager = MessageQueueManager::GetInstance();

	PQueueEventNetworkShut pNetworkShutEvent = PNew QueueEventNetworkShut();

	if (pNetworkShutEvent == NULL)
	{
		this->m_locker.UnLock();
		ErrorLog(L"连接断开异常，消息内存分配失败.");
		return;
	}

	InitListHead(&pNetworkShutEvent->lhEvent);

	pNetworkShutEvent->u64TickBegin = GetTickCount64R();
	pNetworkShutEvent->uSocketId = this->GetSocketId();
	pNetworkShutEvent->uReason = this->m_eShutdownReason;
	pNetworkShutEvent->uErrCode = this->m_uReasonCode;

	if (this->m_usListenerId > 0)
	{
		pNetworkShutEvent->eventType = QET_NetworkShut;
	}
	else
	{
		pNetworkShutEvent->eventType = QET_SocketShut;
	}

	pNetworkShutEvent->bHasBind = this->m_bHasPostBind;
	pMessageQueueManager->PushQueueEvent(pNetworkShutEvent, true);

	this->SetHasPostBind(false);
	this->SetRandCode(0);

	this->MakeRoundId();

	this->m_locker.UnLock();
}

void NetConnection::OnRead()
{
	this->m_locker.Lock();

	ushort usDataCount = this->m_usRecvCacheDataCount;
	ushort usIndex = 0;

	NetWorker* pNetworker = NetWorker::GetInstance();
	uint uEncKey = pNetworker->GetEncKey();

	uint64 u64RecvPackets = 0;
	uint64 u64RecvPacketSize = 0;

	uint64 u64MaxPacketSize = 0;

	uint64 u64RecvPacketsTotal = 0;
	uint64 u64RecvPacketSizeTotal = 0;
	

	PQueueEventNetworkRead pNetworkReadHead = NULL;

	while (usDataCount >= sizeof(NetworkCommandHead))
	{
		PNetworkCommandHead pHead = (PNetworkCommandHead)&this->m_cbTemploryRecvCache[usIndex];

		ushort usPacketSize = pHead->networkCommandInfo.usPacketSize;

		if (usPacketSize > TransCacheLen)
		{
			ErrorLog(L"数据包长度太长:%d", usPacketSize);
			goto _fail_exit;
		}

		if (usPacketSize < sizeof(NetworkCommandHead))
		{
			ErrorLog(L"数据包长度太短:%d", usPacketSize);
			goto _fail_exit;
		}

		if (usDataCount < usPacketSize) break;

		ushort usDataSize = usPacketSize - sizeof(NetworkCommandHead);

		usIndex += sizeof(NetworkCommandHead);

		pbyte pbPacketData = &this->m_cbTemploryRecvCache[usIndex];

		usDataCount -= usPacketSize;
		usIndex += usDataSize;

		u64RecvPackets += 1;
		u64RecvPacketSize += usPacketSize;

		if (u64MaxPacketSize < usPacketSize)
		{
			u64MaxPacketSize = usPacketSize;
		}

		if (pHead->networkCommandCMD.usMainId == MainId_Kernel)
		{
			switch (pHead->networkCommandCMD.usSubId)
			{
			case SubId_Kernel_Heart:
				{
					NetworkKernelHeartBeat hb = *(PNetworkKernelHeartBeat)pbPacketData;

					DecryptBufferWithKey((pbyte)&hb, usDataSize, uEncKey);

					if (this->m_usListenerId > 0)
					{
						//回复
						hb.nRandCode = this->m_nRandCode;
						this->SendData(MainId_Kernel, SubId_Kernel_Heart, &hb, sizeof(hb), -1, -1);
					}
					else
					{
						uint64 u64TickCurrent = GetTickCount64R();

						if (u64TickCurrent <= hb.u64TickCount)
						{
							this->SetPing(0);
						}
						else
						{
							this->SetPing(u64TickCurrent - hb.u64TickCount);
						}

						this->SetRandCode(hb.nRandCode);
					}
				}
				break;
			case SubId_Kernel_Shut:
				{

				}
				break;
			default:
				{
					goto _fail_exit;
				}
				break;
			}
		}
		else
		{
			PQueueEventNetworkRead pNetworkRead = (PQueueEventNetworkRead)PNew byte[usDataSize + sizeof(QueueEventNetworkRead)];

			if (pNetworkRead == NULL)
			{
				ErrorLog(L"消息接收异常，消息内存分配失败.");
				break;
			}

			pNetworkRead->usMainId = pHead->networkCommandCMD.usMainId;
			pNetworkRead->usSubId = pHead->networkCommandCMD.usSubId;
			pNetworkRead->uSendIndex = pHead->networkCommandCMD.uSendIndex;
			pNetworkRead->uRecvIndex = pHead->networkCommandCMD.uRecvIndex;
			pNetworkRead->usDataSize = usDataSize;
			pNetworkRead->uSocketId = this->GetSocketId();

			InitListHead(&pNetworkRead->lhEvent);

			pNetworkRead->u64TickBegin = GetTickCount64R();

			if (this->m_usListenerId > 0)
			{
				pNetworkRead->eventType = QET_NetworkRead;
			}
			else
			{
				pNetworkRead->eventType = QET_SocketRead;
			}

			//提取数据
			if (usDataSize > 0)
			{
				CopyMemory(pNetworkRead + 1, pbPacketData, usDataSize);

				DecryptBufferWithKey((pbyte)(pNetworkRead + 1), usDataSize, uEncKey);
			}

			if (pNetworkReadHead == NULL)
			{
				pNetworkReadHead = pNetworkRead;
			}
			else
			{
				ListAddTail(&pNetworkRead->lhEvent, &pNetworkReadHead->lhEvent);
			}
		}
	}

	u64RecvPacketsTotal = u64RecvPackets + this->m_SRInfo.u64RecvPackets;
	u64RecvPacketSizeTotal = u64RecvPacketSize + this->m_SRInfo.u64RecvBytes;

	this->m_SRInfo.u64RecvPackets += u64RecvPackets;
	this->m_SRInfo.u64RecvBytes += u64RecvPacketSize;

	if (pNetworker->CheckNetSafeConfigRecv(u64RecvPacketsTotal, u64RecvPacketSizeTotal, this->m_uRemoteAddress) == false)
	{
		goto _fail_exit;
	}


	if (pNetworkReadHead != NULL)
	{
		MessageQueueManager * pMessageQueueManager = MessageQueueManager::GetInstance();
		pMessageQueueManager->PushQueueEvent(pNetworkReadHead, true);
	}

	if (usDataCount > 0)
	{
		CopyMemory(this->m_cbTemploryRecvCache, &this->m_cbTemploryRecvCache[usIndex], usDataCount);
	}

	this->m_usRecvCacheDataCount = usDataCount;

	this->m_locker.UnLock();
	return;
	
_fail_exit:
	if (pNetworkReadHead != NULL)
	{
		PListHead plhNext = pNetworkReadHead->lhEvent.Next;

		while (plhNext != &pNetworkReadHead->lhEvent)
		{
			PQueueEventNetworkRead pRead = ListEntry(plhNext, QueueEventNetworkRead, lhEvent);

			plhNext = plhNext->Next;

			ListDel(&pRead->lhEvent);

			PDeleteArray(pRead);
		}

		PDeleteArray(pNetworkReadHead);
	}

	this->DisconnectEx(SR_InvalidClient);

	this->m_locker.UnLock();
	return;
}

bool NetConnection::CheckClosed()
{
	this->m_locker.Lock();

	uint64 u64TickTimeOut = GetTickCount64R();

	//判断接收是否关闭
	if (this->m_IOParameterRecv.IsTransShuted() == false)
	{
		//关闭接收
		this->ShutdownSendRecv(SD_RECEIVE);

		//清空接收缓冲区
		this->m_usRecvCacheDataCount = 0;
	}

	//将还未发送完成的数据发送完
	if (this->m_lhSendCache.Next != &this->m_lhSendCache)
	{
		//判断是否超时.
		if (this->m_u64Timeout > u64TickTimeOut)
		{
			//还未超时，等待发送.
			this->m_locker.UnLock();
			return false;
		}

		//已经超时，清空数据.重置超时时间
		this->ClearSendCache();
		this->m_u64Timeout = u64TickTimeOut + DisconnectTimeout;

		//关闭发送端
		this->ShutdownSendRecv(SD_SEND);
		this->m_locker.UnLock();
		return false;
	}

	//如果走到这里，证明可以关闭SOCKET，正常情况下所有未处理的IO操作都会失败。
	this->CloseSocket();

	//判断是否正在发送或者正在接收
	if (this->m_IOParameterSend.IsTransing() || this->m_IOParameterRecv.IsTransing())
	{
		//判断超时
		if (this->m_u64Timeout > u64TickTimeOut)
		{
			//还未超时，继续等待.
			this->m_locker.UnLock();
			return false;
		}

		pbyte pbAddr = (pbyte)&this->m_uRemoteAddress;

		ErrorLog(L"异常, SOCKET收发关闭超时. 远程地址(%d.%d.%d.%d:%d)", pbAddr[0], pbAddr[1], pbAddr[2], pbAddr[3], this->m_usRemotePort);

		this->m_IOParameterSend.SetTransing(false);
		this->m_IOParameterRecv.SetTransing(false);
	}

	this->SetConnectionStatus(ConnectionS_Disconnected);

	this->m_locker.UnLock();

	return true;
}

void NetConnection::SendMessage()
{
	this->m_locker.Lock();

	if (this->m_IOParameterSend.IsTransing() || this->m_IOParameterSend.IsTransShuted())
	{
		this->m_locker.UnLock();
		return;
	}

	if (this->m_lhSendCache.Next == &this->m_lhSendCache)
	{
		this->m_locker.UnLock();
		return;
	}

	ConnectionStatus cs = this->GetConnectionStatus();

	if (cs != ConnectionS_Connected &&
		cs != ConnectionS_Disconnecting) // disconnecting need send left data.
	{
		this->m_locker.UnLock();
		return;
	}

	this->m_IOParameterSend.SetTransType(TT_Send);
	this->m_IOParameterSend.SetTransing(true);

	pbyte cbCache = (pbyte)this->m_IOParameterSend.GetTransBuffer();
	ushort usLen = 0;
	ushort usPackets = 0;

	PListHead plhNext = this->m_lhSendCache.Next;

	while (plhNext != &this->m_lhSendCache)
	{
		PNetworkCommandHead pHead = (PNetworkCommandHead)(plhNext + 1);

		if ((pHead->networkCommandInfo.usPacketSize + usLen) > TransCacheLen) break;
		
		CopyMemory(&cbCache[usLen], pHead, pHead->networkCommandInfo.usPacketSize);

		usLen += pHead->networkCommandInfo.usPacketSize;

		usPackets++;

		PListHead plhTemp = plhNext;
		plhNext = plhNext->Next;

		ListDel(plhTemp);

		PDeleteArray(plhTemp);
	}

	this->m_SRInfo.u64SendCacheLeft -= usLen;
	this->m_SRInfo.u64SendPacketsLeft -= usPackets;

	this->m_SRInfo.u64SendBytes += usLen;
	this->m_SRInfo.u64SendPackets += usPackets;

	this->m_IOParameterSend.SetTransSize(usLen);


	if (WSASend(this->m_socket, this->m_IOParameterSend.GetTransWSABUF(), 1, NULL, 0, this->m_IOParameterSend.GetOverlapped(), NULL) == SOCKET_ERROR)
	{
		int nErrCode = WSAGetLastError();

		if (nErrCode != ERROR_IO_PENDING)
		{
			if (nErrCode != WSAECONNABORTED && nErrCode != WSAECONNRESET)
			{
				ErrorLog(L"WSASend Failed, ErrorCode:%d", nErrCode);
			}
			
			this->m_IOParameterSend.SetTransing(false);

			this->DisconnectEx(SR_NetworkError, nErrCode);
			this->m_locker.UnLock();
			return;
		}
	}

	this->m_locker.UnLock();
}

void NetConnection::RecvMessage()
{
	this->m_locker.Lock();

	if (this->m_IOParameterRecv.IsTransing())
	{
		this->m_locker.UnLock();
		ErrorLog(L"RecvMessage error, conn is recving.");
		return;
	}

	if (this->m_IOParameterRecv.IsTransShuted())
	{
		this->m_locker.UnLock();
		return;
	}

	if (this->GetConnectionStatus() != ConnectionS_Connected)
	{
		this->m_locker.UnLock();
		return;
	}

	this->m_IOParameterRecv.SetTransing(true);
	this->m_IOParameterRecv.SetTransType(TT_Recv);
	this->m_IOParameterRecv.SetTransSize(TransCacheLen);

	DWORD dwFlag = 0;

	if (WSARecv(this->m_socket, this->m_IOParameterRecv.GetTransWSABUF(), 1, NULL, &dwFlag, this->m_IOParameterRecv.GetOverlapped(), NULL) == SOCKET_ERROR)
	{
		int nErrCode = WSAGetLastError();

		if (nErrCode != ERROR_IO_PENDING)
		{
			if (nErrCode != WSAECONNABORTED && nErrCode != WSAECONNRESET)
			{
				ErrorLog(L"WSARecv Failed, ErrorCode:%d", nErrCode);
			}

			this->m_IOParameterRecv.SetTransing(false);
			this->DisconnectEx(SR_NetworkError, nErrCode);
			this->m_locker.UnLock();
			return;
		}
	}

	this->m_locker.UnLock();
}

void NetConnection::OnSendCompleted(uint uSendBytes)
{
	this->m_locker.Lock();

	this->m_IOParameterSend.SetTransing(false);

	this->SendMessage();

	this->m_locker.UnLock();
}

void NetConnection::OnRecvCompleted(pbyte pbRecvBytes, uint uRecvBytesLen)
{
	this->m_locker.Lock();

	this->m_IOParameterRecv.SetTransing(false);

	if (this->GetConnectionStatus() != ConnectionS_Connected)
	{
		this->m_locker.UnLock();
		return;
	}

	if ((this->m_usRecvCacheDataCount + uRecvBytesLen) > TemploryCacheLen)
	{
		this->DisconnectEx(SR_CacheFull);
		this->m_locker.UnLock();
		ErrorLog(L"接收缓冲区已满，断开连接！");
		return;
	}

	memcpy(&this->m_cbTemploryRecvCache[this->m_usRecvCacheDataCount], pbRecvBytes, uRecvBytesLen);
	this->m_usRecvCacheDataCount += uRecvBytesLen;

	this->m_u64Timeout = GetTickCount64R() + HeartBeatTimeout;

	this->RecvMessage();

	this->OnRead();

	this->m_locker.UnLock();
}

void NetConnection::GetConnectionCollectData(PConnectionSRInfo pSRInfo)
{
	*pSRInfo = this->m_SRInfo;

	this->m_SRInfo.Reset();
}

bool NetConnection::SendData(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex)
{
	ushort usHeadLen = sizeof(NetworkCommandHead) + sizeof(ListHead);

	if (usDataSize > (TransCacheLen - usHeadLen))
	{
		ErrorLog(L"消息[%d-%d]包太大，超过限制长度:%d", usMainId, usSubId, usDataSize + usHeadLen);
		return false;
	}

	ushort usSize = usHeadLen + usDataSize;

	PListHead pListHead = (PListHead)PNew byte[usSize];

	if (pListHead == NULL)
	{
		ErrorLog(L"发送消息异常，消息内存分配失败.");
		return false;
	}

	uint uEncKey = NetWorker::GetInstance()->GetEncKey();


	PNetworkCommandHead pMsgHead = (PNetworkCommandHead)(pListHead + 1);

	pMsgHead->networkCommandCMD.usMainId = usMainId;
	pMsgHead->networkCommandCMD.usSubId = usSubId;
	pMsgHead->networkCommandCMD.uSendIndex = uSendIndex;
	pMsgHead->networkCommandCMD.uRecvIndex = uRecvIndex;

	pMsgHead->networkCommandInfo.usPacketSize = usDataSize + sizeof(NetworkCommandHead);

	if (usDataSize > 0)
	{
		CopyMemory(pMsgHead + 1, pvData, usDataSize);

		EncryptBufferWithKey((pbyte)(pMsgHead + 1), usDataSize, uEncKey);
	}

	this->m_locker.Lock();

	if (this->GetConnectionStatus() != ConnectionS_Connected)
	{
		this->m_locker.UnLock();
		PDeleteArray(pListHead);
		ErrorLog(L"在连接断开时不应该发送消息: %d-%d:%d", usMainId, usSubId, usDataSize);
		return false;
	}

	this->m_SRInfo.u64SendPacketsLeft += 1;
	this->m_SRInfo.u64SendCacheLeft += pMsgHead->networkCommandInfo.usPacketSize;

	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker->CheckNetSafeConfigSend(this->m_SRInfo.u64SendCacheLeft, this->m_uRemoteAddress) == false)
	{
		this->DisconnectEx(SR_CacheFull);
		this->m_locker.UnLock();
		PDeleteArray(pListHead);
		return false;
	}

	if (usMainId == MainId_Kernel && usSubId == SubId_Kernel_Heart)
	{
		this->m_u64SendHeartBeatTimeout = GetTickCount64R() + HeartBeatCheckTimeout;
	}

	ListAddTail(pListHead, &this->m_lhSendCache);

	this->SendMessage();

	this->m_locker.UnLock();

	return true;
}
