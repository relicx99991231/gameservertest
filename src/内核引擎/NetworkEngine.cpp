#include "BasesIncludes.h"



NetworkEngine::NetworkEngine()
{
	ZeroMemory(&this->m_NetworkConfig, sizeof(this->m_NetworkConfig));
}

NetworkEngine::~NetworkEngine()
{

}

bool NetworkEngine::Start()
{
	NetWorker * pNetWorker = NetWorker::GetInstance();
	if (pNetWorker != NULL)
	{
		ErrorLog(L"网络模块创建失败，重复创建！");
	}

	pNetWorker = GNew NetWorker();
	if (pNetWorker == NULL)
	{
		ErrorLog(L"网络模块创建失败，内存不足！");
		return false;
	}

	if (pNetWorker->Initialize(this->m_NetworkConfig.usWorkerThreadCount, this->m_NetworkConfig.uEncryptKey) == false)
	{
		SafeDeleteModule(pNetWorker);
		return false;
	}

	if (pNetWorker->Start() == false)
	{
		SafeDeleteModule(pNetWorker);
		return false;
	}

	return true;
}

void NetworkEngine::Stop()
{
	NetWorker* pNetWorker = NetWorker::GetInstance();
	if (pNetWorker) pNetWorker->StopAllListener();

	SafeDeleteModule(pNetWorker);
}

void NetworkEngine::BindEventHandler(IEvent* pIEvent)
{
	MessageQueueManager * pMQ = MessageQueueManager::GetInstance();

	if (pMQ == NULL) return;

	pMQ->BindEventHandler(QET_SocketLink, pIEvent);
	pMQ->BindEventHandler(QET_SocketShut, pIEvent);
	pMQ->BindEventHandler(QET_SocketRead, pIEvent);
	pMQ->BindEventHandler(QET_NetworkBind, pIEvent);
	pMQ->BindEventHandler(QET_NetworkShut, pIEvent);
	pMQ->BindEventHandler(QET_NetworkRead, pIEvent);
}

void NetworkEngine::SetInitParameters(PGlobalNetworkConfigure pNetworkConfigure)
{
	this->m_NetworkConfig = *pNetworkConfigure;
}

bool NetworkEngine::StartListener(ushort usIndex, ushort usPort, uint uLimit)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return true;

	return pNetworker->StartListener(usIndex, usPort, PT_SocketStream, BackLogDefault, uLimit);
}

bool NetworkEngine::StopListener(ushort usIndex)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return true;

	return pNetworker->StopListener(usIndex);
}

bool NetworkEngine::Connect(wchar* sAddress, ushort usPort, uint uConnId)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return true;

	return pNetworker->Connect(sAddress, usPort, uConnId);
}

bool NetworkEngine::Disconnect(uint uSocketId)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return true;

	return pNetworker->Disconnect(uSocketId, false);
}

void NetworkEngine::SetBatchEnable(uint uSocketId, uint uBatchId, byte cbEnabel)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return;

	pNetworker->SetBatchEnable(uSocketId, uBatchId, cbEnabel);
}

bool NetworkEngine::SendData(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId, uint uSendIndex, uint uRecvIndex)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return true;

	return pNetworker->SendData(uSocketId, usMainId, usSubId, pvData, usDataSize, uBatchId, uSendIndex, uRecvIndex);
}

uint64 NetworkEngine::GetPing(uint uSocketId)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return 0;

	return pNetworker->GetPing(uSocketId);
}

int NetworkEngine::GetRandCode(uint uSocketId)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return 0;

	return pNetworker->GetRandCode(uSocketId);
}

void NetworkEngine::UpdateNetSafeConfigure(PNetSafeConfigure pNetSafeConfigure)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return;

	return pNetworker->UpdateNetSafeConfigure(pNetSafeConfigure);
}

void NetworkEngine::UpdateBlackIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return;

	return pNetworker->UpdateBlackIPList(uIPAddress, u64BlackTime, bAppend);
}

void NetworkEngine::UpdateWhiteIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return;

	return pNetworker->UpdateWhiteIPList(uIPAddress, u64BlackTime, bAppend);
}

void NetworkEngine::QueryIPList(std::function<bool(uint, uint64, byte)> pfEveryIP)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return;

	return pNetworker->QueryIPList(pfEveryIP);
}

void NetworkEngine::QueryListenerInfo(ushort usListenerId, PConnectionInfo pInfo)
{
	NetWorker* pNetworker = NetWorker::GetInstance();

	if (pNetworker == NULL) return;

	return pNetworker->QueryListenerInfo(usListenerId, pInfo);
}
