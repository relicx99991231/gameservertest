#include "BasesIncludes.h"

static uint guMonthDays[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

Timer *				g_pTimer = NULL;


Timer::Timer()
{
	uint uAllDays = 0;

	for (int i = 0; i < FourHundredYears; i++)
	{
		bool bLeapYear = ((i & 3) == 0) && (((i % 100) != 0) || ((i % 400) == 0));

		for (int j = 0; j < MonthMax; j++)
		{
			for (uint k = 0; k < DayMax; k++)
			{
				if ((bLeapYear && j == 1 && (k >= (guMonthDays[j] + 1))) ||
					(bLeapYear && j != 1 && (k >= guMonthDays[j])) ||
					(!bLeapYear && (k >= guMonthDays[j])))
				{
					this->m_uYearMonthDays[i][j][k] = 0;
					continue;
				}

				this->m_uYearMonthDay[uAllDays] = (i << 16 & 0xFFFF0000) | ((j + 1) << 8 & 0x0000FF00) | ((k + 1) & 0x000000FF);
				this->m_uYearMonthDays[i][j][k] = uAllDays++;
			}
		}
	}
	
	this->m_btYearZeroWeek = 5;

	this->SetCurrentTime();
}

Timer::~Timer()
{
	
}

Timer * Timer::GetInstance()
{
	return g_pTimer;
}

inline uint64 Timer::ConvertDateToMilliseconds(TimeInfo * tm)
{
	ushort us4Years = tm->usYear / FourHundredYears;
	ushort usYearIn4 = tm->usYear % FourHundredYears;

	uint64 u64Days = FourHundredYearsDay * (uint64)us4Years + (uint64)this->m_uYearMonthDays[usYearIn4][tm->btMonth - 1][tm->btDay - 1];

	uint64 u64Milliseconds = u64Days * 86400000 + (uint64)tm->btHour * 3600000 + (uint64)tm->btMinute * 60000 + (uint64)tm->btSecond * 1000 + (uint64)tm->usMillisecond;

	return u64Milliseconds;
}

inline void Timer::ConvertMillisecondsToDate(uint64 u64Milliseconds, TimeInfo &tm)
{
	tm.usMillisecond = u64Milliseconds % 1000;
	tm.btSecond = (u64Milliseconds / 1000) % 60;
	tm.btMinute = (u64Milliseconds / 60000) % 60;
	tm.btHour = (u64Milliseconds / 3600000) % 24;

	uint64 u64AllDays = u64Milliseconds / 86400000;

	tm.btWeek = (u64AllDays % 7 + this->m_btYearZeroWeek) % 7;

	uint64 uDaysInFourHundredYears = u64AllDays % FourHundredYearsDay;
	uint64 uFourHundredYears = u64AllDays / FourHundredYearsDay;

	tm.usYear = (ushort)(uFourHundredYears * FourHundredYears + (this->m_uYearMonthDay[uDaysInFourHundredYears] >> 16 & 0xFFFF));
	tm.btMonth = (this->m_uYearMonthDay[uDaysInFourHundredYears] >> 8 & 0x00FF);
	tm.btDay = (this->m_uYearMonthDay[uDaysInFourHundredYears] & 0x00FF);
}

bool Timer::OnStart()
{
	this->m_locker.Lock();

	InitListHead(&this->m_lhTimerInfo);
	
	this->m_pTimerThread = GNew std::thread(&Timer::TimerThread, this);
	
	if (this->m_pTimerThread == NULL)
	{
		this->m_locker.UnLock();
		ErrorLog(0, L"定时器线程[0]创建失败, size(%d).", INT(sizeof(std::thread)));
		return false;
	}

	g_pTimer = this;

	this->m_locker.UnLock();

	return true;
}

bool Timer::OnStop()
{
	g_pTimer = NULL;

	this->m_locker.Lock();

	while (this->m_lhTimerInfo.Next != &this->m_lhTimerInfo)
	{
		ListHead* plhTimer = this->m_lhTimerInfo.Next;
		ListDel(plhTimer);

		PTimerInfo pTimerInfo = ListEntry(plhTimer, TimerInfo, lhTimerInfo);
		SafeDelete(pTimerInfo);
	}
	
	this->m_locker.UnLock();

	this->m_pTimerThread->join();
	SafeDelete(this->m_pTimerThread);

	return true;
}

PTimerInfo Timer::FindTimerInfo(uint uTimerId)
{
	ListHead * plhTimerInfo = this->m_lhTimerInfo.Next;

	while (plhTimerInfo != &this->m_lhTimerInfo)
	{
		PTimerInfo pTimerInfo = ListEntry(plhTimerInfo, TimerInfo, lhTimerInfo);

		if (pTimerInfo->uTimerId == uTimerId) return pTimerInfo;

		plhTimerInfo = plhTimerInfo->Next;
	}
	
	return NULL;
}

void Timer::SetCurrentTime(bool bCurrentTime /*= true*/, TimeInfo * tm /*= NULL*/)
{
	TimeInfo tmSet;

	if (bCurrentTime || tm == NULL)
	{
		SYSTEMTIME st;

		GetLocalTime(&st);

		tmSet.usYear = st.wYear;
		tmSet.btMonth = (byte)st.wMonth;
		tmSet.btDay = (byte)st.wDay;
		tmSet.btHour = (byte)st.wHour;
		tmSet.btMinute = (byte)st.wMinute;
		tmSet.btSecond = (byte)st.wSecond;
		tmSet.usMillisecond = 0;//st.wMilliseconds;
	}
	else if (tm)
	{
		tmSet = *tm;
		tmSet.usMillisecond = 0;
	}
	else
	{
		ZeroMemory(&tmSet, sizeof(tmSet));
	}

	uint64 u64TickCount = GetTickCount64R();

	uint64 u64Milliseconds = ConvertDateToMilliseconds(&tmSet);

	this->m_locker.Lock();

	this->m_u64MillisecondsStart = u64Milliseconds - u64TickCount;
	this->m_TimeInfo = tmSet;
	this->m_u64Milliseconds = u64Milliseconds;

	this->m_locker.UnLock();
}

void Timer::GetTimeCurrent(TimeInfo &tm)
{
	Timer * pTimer = Timer::GetInstance();

	if (pTimer == NULL)
	{
		SYSTEMTIME st;

		GetLocalTime(&st);

		tm.usYear = st.wYear;
		tm.btMonth = (byte)st.wMonth;
		tm.btDay = (byte)st.wDay;
		tm.btHour = (byte)st.wHour;
		tm.btMinute = (byte)st.wMinute;
		tm.btSecond = (byte)st.wSecond;
		tm.usMillisecond = 0;//st.wMilliseconds;
	}
	else
	{
		uint64 u64TickCurrent = GetTickCount64R();

		uint64 u64MillisecondsCur = pTimer->m_u64MillisecondsStart + u64TickCurrent;

		pTimer->ConvertMillisecondsToDate(u64MillisecondsCur, tm);
	}
}

void Timer::GetTimeCurrent(uint64 &u64Milliseconds)
{
	Timer * pTimer = Timer::GetInstance();

	if (pTimer == NULL)
	{
		SYSTEMTIME st;
		TimeInfo tm;

		GetLocalTime(&st);

		tm.usYear = st.wYear;
		tm.btMonth = (byte)st.wMonth;
		tm.btDay = (byte)st.wDay;
		tm.btHour = (byte)st.wHour;
		tm.btMinute = (byte)st.wMinute;
		tm.btSecond = (byte)st.wSecond;
		tm.usMillisecond = 0;//st.wMilliseconds;

		u64Milliseconds = pTimer->ConvertDateToMilliseconds(&tm);
	}
	else
	{
		uint64 u64TickCurrent = GetTickCount64R();

		u64Milliseconds = pTimer->m_u64MillisecondsStart + u64TickCurrent;
	}
}

bool Timer::SetTimer(uint uTimerId, TriggerType eTriggerType, uint64 u64TriggerValue, uint64 u64TriggerTimes, uint64 u64TriggerTime /*= 0*/, TimerAdjustType eTimerAdjustType /*= TAT_None*/)
{
	if (u64TriggerValue == 0)
	{
		ErrorLog(L"Timer(%d)设置失败，无效的参数.", uTimerId);
		return false;
	}

	this->m_locker.Lock();

	PTimerInfo pTimerSearch = this->FindTimerInfo(uTimerId);

	if (pTimerSearch != NULL)
	{
		this->m_locker.UnLock();
		ErrorLog(L"Timer(%d)设置失败，已经存在相同ID的定时器", uTimerId);
		return false;
	}

	PTimerInfo pTimerInfo = GNew TimerInfo;

	if (pTimerInfo == NULL)
	{
		this->m_locker.UnLock();
		ErrorLog(L"Timer(%d)设置失败，Timer信息分配失败.", uTimerId);
		return false;
	}

	pTimerInfo->uTimerId = uTimerId;

	pTimerInfo->eTriggerType = eTriggerType;

	switch (eTriggerType)
	{
	case TT_Milliseconds:
		pTimerInfo->u64TriggerValue = u64TriggerValue;
		break;
	case TT_Seconds:
		pTimerInfo->u64TriggerValue = u64TriggerValue * 1000;
		break;
	case TT_Minutes:
		pTimerInfo->u64TriggerValue = u64TriggerValue * 60 * 1000;
		break;
	case TT_Hours:
		pTimerInfo->u64TriggerValue = u64TriggerValue * 60 * 60 * 1000;
		break;
	case TT_Days:
		pTimerInfo->u64TriggerValue = u64TriggerValue * 24 * 60 * 60 * 1000;
		break;
	case TT_Weekends:
		pTimerInfo->u64TriggerValue = u64TriggerValue * 7 * 24 * 60 * 60 * 1000;
		break;
	}

	pTimerInfo->u64TriggerTimes = u64TriggerTimes == 0 ? ((uint64)-1) : u64TriggerTimes;

	pTimerInfo->u64TriggerTime = u64TriggerTime;

	pTimerInfo->eTimerAdjustType = eTimerAdjustType;
	
	ListAddTail(&pTimerInfo->lhTimerInfo, &this->m_lhTimerInfo);

	this->m_locker.UnLock();

	return true;
}

bool Timer::KillTimer(uint uTimerId)
{
	this->m_locker.Lock();

	PTimerInfo pTimerInfo = this->FindTimerInfo(uTimerId);

	if (pTimerInfo == NULL)
	{
		this->m_locker.UnLock();
		ErrorLog(L"Timer(%d)关闭异常，未找到指定定时器.", uTimerId);
		return false;
	}
	
	ListDel(&pTimerInfo->lhTimerInfo);

	this->m_locker.UnLock();

	SafeDelete(pTimerInfo);

	return true;
}

void Timer::KillAllTimer()
{
	this->m_locker.Lock();

	ListHead * plhTimerInfo = this->m_lhTimerInfo.Next;

	while (plhTimerInfo != &this->m_lhTimerInfo)
	{
		PTimerInfo pTimerInfo = ListEntry(plhTimerInfo, TimerInfo, lhTimerInfo);

		plhTimerInfo = plhTimerInfo->Next;

		ListDel(&pTimerInfo->lhTimerInfo);

		SafeDelete(pTimerInfo);
	}

	this->m_locker.UnLock();
}

inline void Timer::CurrentTimeCheck(ushort &usPassByTimeType, uint64 &u64TickCurrent)
{
	u64TickCurrent = GetTickCount64R();

	uint64 u64MillisecondsCur = this->m_u64MillisecondsStart + u64TickCurrent;

	usPassByTimeType = 0;

	if (u64MillisecondsCur != this->m_u64Milliseconds)
	{
		this->m_u64Milliseconds = u64MillisecondsCur;
		this->m_TimeInfo.usMillisecond = this->m_u64Milliseconds % 1000;
		usPassByTimeType |= TimerPassByMilliseconds;

		uint64 u64SecondsCur = this->m_u64Milliseconds / 1000;

		if (u64SecondsCur != this->m_u64Seconds)
		{
			this->m_u64Seconds = u64SecondsCur;
			this->m_TimeInfo.btSecond = this->m_u64Seconds % 60;
			usPassByTimeType |= TimerPassBySeconds;

			uint64 u64MinutesCur = this->m_u64Seconds / 60;

			if (u64MinutesCur != this->m_u64Minutes)
			{
				this->m_u64Minutes = u64MinutesCur;
				this->m_TimeInfo.btMinute = this->m_u64Minutes % 60;
				usPassByTimeType |= TimerPassByMinutes;

				uint64 u64HoursCur = this->m_u64Minutes / 60;

				if (u64HoursCur != this->m_u64Hours)
				{
					this->m_u64Hours = u64HoursCur;
					this->m_TimeInfo.btHour = this->m_u64Hours % 24;
					usPassByTimeType |= TimerPassByHours;

					uint64 u64DaysCur = this->m_u64Hours / 24;

					if (u64DaysCur != this->m_u64Days)
					{
						this->m_u64Days = u64DaysCur;

						uint64 uDaysInFourHundredYears = this->m_u64Days % FourHundredYearsDay;
						uint64 uFourHundredYears = this->m_u64Days / FourHundredYearsDay;

						byte btDayCur = (this->m_uYearMonthDay[uDaysInFourHundredYears] & 0x00FF);
						ushort usYearCur = (ushort)(uFourHundredYears * FourHundredYears + (this->m_uYearMonthDay[uDaysInFourHundredYears] >> 16 & 0xFFFF));
						byte btMonthCur = (this->m_uYearMonthDay[uDaysInFourHundredYears] >> 8 & 0x00FF);

						this->m_TimeInfo.btWeek = (this->m_u64Days % 7 + this->m_btYearZeroWeek) % 7;
						usPassByTimeType |= TimerPassByDays;

						uint64 u64WeeksCur = (this->m_u64Days + this->m_btYearZeroWeek) / 7;

						if (u64WeeksCur != this->m_u64Weeks)
						{
							this->m_u64Weeks = u64WeeksCur;
							usPassByTimeType |= TimerPassByWeekends;
						}

						if (usYearCur != this->m_TimeInfo.usYear)
						{
							this->m_TimeInfo.usYear = usYearCur;
							this->m_TimeInfo.btMonth = btMonthCur;
							usPassByTimeType |= (TimerPassByYear | TimerPassByMonth);
						}
						else
						{
							if (btMonthCur != this->m_TimeInfo.btMonth)
							{
								this->m_TimeInfo.btMonth = btMonthCur;
								usPassByTimeType |= TimerPassByMonth;
							}
						}
					}
				}
			}
		}
	}
}

void Timer::TimerThread()
{
	ThreadMemoryPoolInit();

	uint64							u64Milliseconds;
	uint64							u64Seconds;
	uint64							u64Minutes;
	uint64							u64Hours;
	uint64							u64Days;
	uint64							u64Weeks;

	uint64							u64TickCurrent = GetTickCount64R();

	u64Milliseconds					= this->m_u64MillisecondsStart + u64TickCurrent;
	u64Seconds						= u64Milliseconds / 1000;
	u64Minutes						= u64Seconds / 60;
	u64Hours						= u64Minutes / 60;
	u64Days							= u64Hours / 24;
	u64Weeks						= (u64Days + this->m_btYearZeroWeek) / 7;

	this->ConvertMillisecondsToDate(u64Milliseconds, this->m_TimeInfo);

	this->m_u64Milliseconds = u64Milliseconds;
	this->m_u64Seconds = u64Seconds;
	this->m_u64Minutes = u64Minutes;
	this->m_u64Hours = u64Hours;
	this->m_u64Days = u64Days;
	this->m_u64Weeks = u64Weeks;

	ModuleThreadBegin();
	this->m_locker.Lock();
	uint64 u64MinTriggerTime = 0;

	ushort usPassByTimeType = 0;

	this->CurrentTimeCheck(usPassByTimeType, u64TickCurrent);

	bool bHasTimer = false;

	ListHead* plhTimerInfo = this->m_lhTimerInfo.Next;

	while (plhTimerInfo != &this->m_lhTimerInfo)
	{
		bHasTimer = true;

		PTimerInfo pTimerInfo = ListEntry(plhTimerInfo, TimerInfo, lhTimerInfo);
		plhTimerInfo = plhTimerInfo->Next;

		bool bTimerEvent = false;

		if (pTimerInfo->u64TriggerTime == 0)
		{
			pTimerInfo->u64TriggerTime = this->m_u64Milliseconds + pTimerInfo->u64TriggerValue;
		}
		else
		{
			if (pTimerInfo->eTimerAdjustType == TAT_None)
			{
				if (this->m_u64Milliseconds >= pTimerInfo->u64TriggerTime)
				{
					pTimerInfo->u64TriggerTime += pTimerInfo->u64TriggerValue;
					bTimerEvent = true;
				}
			}
			else if (pTimerInfo->eTimerAdjustType == TAT_TriggerValue)
			{
				if (this->m_u64Milliseconds >= pTimerInfo->u64TriggerTime)
				{
					uint64 u64TimeDistance = this->m_u64Milliseconds - pTimerInfo->u64TriggerTime;
					pTimerInfo->u64TriggerTime += pTimerInfo->u64TriggerValue * ((u64TimeDistance / pTimerInfo->u64TriggerValue) + 1);
					bTimerEvent = true;
				}
				else
				{
					uint64 u64TimeDistance = pTimerInfo->u64TriggerTime - this->m_u64Milliseconds;

					if (u64TimeDistance >= pTimerInfo->u64TriggerValue)
					{
						pTimerInfo->u64TriggerTime -= pTimerInfo->u64TriggerValue * ((u64TimeDistance - 1) / pTimerInfo->u64TriggerValue);
						bTimerEvent = true;
					}
				}
			}
			else
			{
				if (this->m_u64Milliseconds >= pTimerInfo->u64TriggerTime)
				{
					pTimerInfo->u64TriggerTime = this->m_u64Milliseconds + pTimerInfo->u64TriggerValue;
					bTimerEvent = true;
				}
			}
		}

		if (u64MinTriggerTime == 0 || u64MinTriggerTime > pTimerInfo->u64TriggerTime)
		{
			u64MinTriggerTime = pTimerInfo->u64TriggerTime;
		}

		if (bTimerEvent && GlobalTimerHackCheck() == false)
		{
			PQueueEventTimer pTimerEvent = PNew QueueEventTimer();

			if (pTimerEvent != NULL)
			{
				pTimerEvent->eventType = QET_Timer;
				InitListHead(&pTimerEvent->lhEvent);
				pTimerEvent->u64TickBegin = GetTickCount64R();
				pTimerEvent->uId = pTimerInfo->uTimerId;
				pTimerEvent->usDataSize = 0;

				MessageQueueManager::GetInstance()->PushQueueEvent(pTimerEvent, true);
			}

			pTimerInfo->u64TriggerTimes--;

			if (pTimerInfo->u64TriggerTimes == 0)
			{
				//删除该定时器
				KillTimer(pTimerInfo->uTimerId);
			}
		}
	}

	this->m_locker.UnLock();

	if (bHasTimer)
	{
		uint64 u64TickNow = GetTickCount64R();

		uint64 u64MillisecondsNow = this->m_u64MillisecondsStart + u64TickNow;

		if (u64MinTriggerTime > u64MillisecondsNow)
		{
			uint64 u64Dis = u64MinTriggerTime - u64MillisecondsNow;

			if (u64Dis >= 1000)
			{
				Waiting(999);
			}
			else if (u64Dis < 15)
			{
				Waiting(u64Dis);
			}
			else
			{
				Waiting(u64Dis);
			}
		}
	}
	else
	{
		Waiting(200);
	}
	
	
	ModuleThreadEnd();

	ThreadMemoryPoolUnInit();
}

