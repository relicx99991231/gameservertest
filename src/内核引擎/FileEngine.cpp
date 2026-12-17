#include "BasesIncludes.h"

FileEngine::FileEngine()
{
}

FileEngine::~FileEngine()
{

}

bool FileEngine::Start()
{
	return true;
}

void FileEngine::Stop()
{
}

bool FileEngine::SendFileRequest(uint uId, pvoid pvData, uint uDataSize, bool bOrdered /*= true*/)
{
	MessageQueueManager* pMessageQueue = MessageQueueManager::GetInstance();

	if (pMessageQueue == NULL) return true;

	PQueueEventFileRequest pReq = (PQueueEventFileRequest)PNew byte[uDataSize + sizeof(QueueEventFileRequest)];

	if (pReq == NULL)
	{
		ErrorLog(L"发送文件请求异常，消息内存分配失败.");
		return false;
	}

	InitListHead(&pReq->lhEvent);
	pReq->eventType = QET_FileRequest;
	pReq->u64TickBegin = GetTickCount64R();
	pReq->uId = uId;
	pReq->uDataSize = uDataSize;

	if (uDataSize > 0)
	{
		CopyMemory(pReq + 1, pvData, uDataSize);
	}

	pMessageQueue->PushQueueEvent(pReq, bOrdered);

	return true;
}

bool FileEngine::SendFileResponse(uint uId, pvoid pvData, uint uDataSize, bool bOrdered /*= true*/)
{
	MessageQueueManager* pMessageQueue = MessageQueueManager::GetInstance();

	if (pMessageQueue == NULL) return true;

	PQueueEventFileResponse pRep = (PQueueEventFileResponse)PNew byte[uDataSize + sizeof(QueueEventFileResponse)];

	if (pRep == NULL)
	{
		ErrorLog(L"发送文件回复异常，消息内存分配失败.");
		return false;
	}

	InitListHead(&pRep->lhEvent);
	pRep->eventType = QET_FileResponse;
	pRep->u64TickBegin = GetTickCount64R();
	pRep->uId = uId;
	pRep->uDataSize = uDataSize;

	if (uDataSize > 0)
	{
		CopyMemory(pRep + 1, pvData, uDataSize);
	}

	pMessageQueue->PushQueueEvent(pRep, bOrdered);

	return true;
}