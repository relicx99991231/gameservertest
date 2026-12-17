#include "BasesIncludes.h"


TimerEngine::TimerEngine()
{

}

TimerEngine::~TimerEngine()
{

}

bool TimerEngine::Start()
{
	ModuleEngineStart(Timer, L"¶¨Ê±Æ÷Ä£¿é", false);

	return true;
}

void TimerEngine::Stop()
{
	Timer * pTimer = Timer::GetInstance();
	if(pTimer) pTimer->KillAllTimer();

	SafeDeleteModule(pTimer);
}

void TimerEngine::BindEventHandler(IEvent* pIEvent)
{
	MessageQueueManager* pMQ = MessageQueueManager::GetInstance();

	if (pMQ) pMQ->BindEventHandler(QET_Timer, pIEvent);
}

bool TimerEngine::SetTimer(uint uId, uint64 u64TimeMilliseconds, uint64 u64Times)
{
	Timer* pTimer = Timer::GetInstance();

	if (pTimer == NULL) return true;

	return pTimer->SetTimer(uId, TriggerType::TT_Milliseconds, u64TimeMilliseconds, u64Times);
}

bool TimerEngine::KillTimer(uint uId)
{
	Timer* pTimer = Timer::GetInstance();

	if (pTimer == NULL) return true;

	return pTimer->KillTimer(uId);
}