#include "BasesIncludes.h"

DBEngine::DBEngine()
{
	ZeroMemory(&this->m_DBConfig, sizeof(this->m_DBConfig));
	ZeroMemory(this->m_pDBInterface, sizeof(this->m_pDBInterface));
}

DBEngine::~DBEngine()
{

}

bool DBEngine::Start()
{
	this->Init();

	return true;
}

void DBEngine::Stop()
{
	for (ushort i = 0; i < ContextThreadMax; i++)
	{
		SafeDelete(this->m_pDBInterface[i]);
	}
}

void DBEngine::Init()
{
	if (this->m_DBConfig.bDBOrderedThread)
	{
		this->m_pDBInterface[0] = GNew DBInterface();
	}

	for (ushort i = 1; i <= this->m_DBConfig.usDBUnOrderedThreadCount; i++)
	{
		this->m_pDBInterface[i] = GNew DBInterface();
	}
}

bool DBEngine::SendDBRequest(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered /*= true*/)
{
	MessageQueueManager* pMessageQueue = MessageQueueManager::GetInstance();

	if (pMessageQueue == NULL) return true;

	PQueueEventDBRequest pReq = (PQueueEventDBRequest)PNew byte[usDataSize + sizeof(QueueEventDBRequest)];

	if (pReq == NULL)
	{
		ErrorLog(L"发送数据库请求异常，消息内存分配失败.");
		return false;
	}

	InitListHead(&pReq->lhEvent);
	pReq->eventType = QET_DBRequest;
	pReq->u64TickBegin = GetTickCount64R();
	pReq->uId = uId;
	pReq->usDataSize = usDataSize;

	if (usDataSize > 0)
	{
		CopyMemory(pReq + 1, pvData, usDataSize);
	}

	pMessageQueue->PushQueueEvent(pReq, bOrdered);

	return true;
}

bool DBEngine::SendDBResponse(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered /*= true*/)
{
	MessageQueueManager* pMessageQueue = MessageQueueManager::GetInstance();

	if (pMessageQueue == NULL) return true;

	PQueueEventDBResponse pRep = (PQueueEventDBResponse)PNew byte[usDataSize + sizeof(QueueEventDBResponse)];

	if (pRep == NULL)
	{
		ErrorLog(L"发送数据库回复异常，消息内存分配失败.");
		return false;
	}

	InitListHead(&pRep->lhEvent);
	pRep->eventType = QET_DBResponse;
	pRep->u64TickBegin = GetTickCount64R();
	pRep->uId = uId;
	pRep->usDataSize = usDataSize;

	if (usDataSize > 0)
	{
		CopyMemory(pRep + 1, pvData, usDataSize);
	}

	pMessageQueue->PushQueueEvent(pRep, bOrdered);

	return true;
}

IDBInterface* DBEngine::GetDBInterface(uint uDBThreadIndex /*= 0*/)
{
	if (uDBThreadIndex >= ContextThreadMax)
	{
		ErrorLog(L"获取数据库接口异常，索引不正确.");
		return NULL;
	}

	return this->m_pDBInterface[uDBThreadIndex];
}
