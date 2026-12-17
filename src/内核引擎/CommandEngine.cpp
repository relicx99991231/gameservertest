#include "BasesIncludes.h"

CommandEngine::CommandEngine()
{

}

CommandEngine::~CommandEngine()
{

}

bool CommandEngine::Start()
{
	return true;
}

void CommandEngine::Stop()
{

}

void CommandEngine::BindEventHandler(IEvent* pIEvent)
{
	MessageQueueManager * pMQ = MessageQueueManager::GetInstance();

	if (pMQ == NULL) return;

	pMQ->BindEventHandler(QET_Command, pIEvent);
}

bool CommandEngine::SendCommand(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered /*= true*/)
{
	MessageQueueManager* pMessageQueue = MessageQueueManager::GetInstance();

	if (pMessageQueue == NULL) return true;

	PQueueEventCommand pReq = (PQueueEventCommand)PNew byte[usDataSize + sizeof(QueueEventCommand)];

	if (pReq == NULL)
	{
		ErrorLog(L"发送自定义命令异常，消息内存分配失败.");
		return false;
	}

	InitListHead(&pReq->lhEvent);
	pReq->eventType = QET_Command;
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
