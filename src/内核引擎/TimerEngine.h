/*****************************************************************
* File Name		: TimerEngine.h
* Description	: 
* Author		: 
* Date			: 2020-05-25 09:52:42
*****************************************************************/
#ifndef TimerEngine_H_2020_05_25_09_52_42
#define TimerEngine_H_2020_05_25_09_52_42




class TimerEngine : public ITimerEngine
{
public:
	TimerEngine();

	~TimerEngine();

public:
	virtual bool Start();

	virtual void Stop();

	virtual void BindEventHandler(IEvent* pIEvent);

public:
	virtual bool SetTimer(uint uId, uint64 u64TimeMilliseconds, uint64 u64Times);
	virtual bool KillTimer(uint uId);
};



#endif
