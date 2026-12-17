/*****************************************************************
* File Name		: BasesTimer.h
* Description	: Timer.
* Author		: 
* Date			: 2015-9-4 16:32:01
*****************************************************************/



#ifndef BasesTimer_H_2015_9_4_16_32_01
#define BasesTimer_H_2015_9_4_16_32_01

#pragma once


enum TriggerType
{
	TT_Milliseconds,											// 按毫秒触发
	TT_Seconds,													// 按秒触发
	TT_Minutes,													// 按分钟触发
	TT_Hours,													// 按小时触发
	TT_Days,													// 按天触发
	TT_Weekends													// 按周触发
};

#define TimerPassByMilliseconds			0x0001
#define TimerPassBySeconds				0x0002
#define TimerPassByMinutes				0x0004
#define TimerPassByHours				0x0008
#define TimerPassByDays					0x0010
#define TimerPassByWeekends				0x0020
#define TimerPassByMonth				0x0040
#define TimerPassByYear					0x0080

enum TimerAdjustType
{
	TAT_None,													// 不做任何时间修正，每次的时间经过都需要触发
	TAT_TriggerValue,											// 按触发时间调整
	TAT_CurrentTime												// 按当前时间调整
};

#define TimerIdMax						0xffffffff				// timer id max.

#define FourHundredYearsDay				146097LL				// 400年总共天数

#define FourHundredYears				400						// 400年
#define MonthMax						12						// 12个月/年
#define DayMax							31						// 月最大天数


typedef struct tagTimerInfo
{
	uint								uTimerId;				// 定时器Id

	TriggerType							eTriggerType;			// 定时器触发类型
	uint64								u64TriggerValue;		// 定时器触发值

	uint64								u64TriggerTimes;		// 定时器触发次数

	uint64								u64TriggerTime;			// 定时器触发时间
	TimerAdjustType						eTimerAdjustType;		// 定时器修正类型

	ListHead							lhTimerInfo;			// 定时器链表指针

	void Reset() {
		this->eTriggerType = TT_Seconds;
		this->u64TriggerValue = 0;
		this->u64TriggerTimes = 0;
		this->u64TriggerTime = 0;
		this->eTimerAdjustType = TAT_None;
		this->uTimerId = TimerIdMax;

		InitListHead(&this->lhTimerInfo);
	}
}TimerInfo, *PTimerInfo;

typedef struct tagTimeInfo
{
	ushort								usYear;					//Year
	byte								btMonth;				//Month
	byte								btDay;					//Day
	byte								btWeek;					//Week
	byte								btHour;					//Hour
	byte								btMinute;				//Minute
	byte								btSecond;				//Second
	ushort								usMillisecond;			//Millisecond
}TimeInfo, *PTimeInfo;


class Timer : public Module
{
public:
	Timer();
	~Timer();

	//静态接口
public:
	//获取定时器实例
	static Timer * GetInstance();

	//获取当前时间
	static void GetTimeCurrent(uint64 &u64Milliseconds);

	//获取当前时间
	static void GetTimeCurrent(TimeInfo &tm);

	//打开/关闭Timer接口
public:
	//设置Timer
	bool SetTimer(uint uTimerId, TriggerType eTriggerType, uint64 u64TriggerValue, uint64 u64TriggerTimes, uint64 u64TriggerTime = 0, TimerAdjustType eTimerAdjustType = TAT_None);

	//关闭Timer
	bool KillTimer(uint uTimerId);

	//关闭所有Timer
	void KillAllTimer();

	//基础模块接口
private:
	//+模块主动调用接口
	bool OnStart();
	bool OnStop();
	//-模块主动调用接口


	//私有接口
private:
	//获取定时器
	PTimerInfo FindTimerInfo(uint uTimerId);
	//设置当前时间
	void SetCurrentTime(bool bCurrentTime = true, TimeInfo * tm = NULL);

	//转换TimeInfo为毫秒
	uint64 ConvertDateToMilliseconds(TimeInfo * tm);
	//转换毫秒为TimeInfo
	void ConvertMillisecondsToDate(uint64 u64Milliseconds, TimeInfo &tm);

	void CurrentTimeCheck(ushort &usPassByTimeType, uint64 &u64TickCurrent);

	/*
	 * timer main thread.
	 */
	void TimerThread();

public:
	Locker						m_locker;									// locker.

	std::thread *				m_pTimerThread;								// 定时器线程

	ListHead					m_lhTimerInfo;								// 定时器链表

	TimeInfo					m_TimeInfo;									// 保存当前时间

	uint						m_uYearMonthDay[FourHundredYearsDay];
	uint						m_uYearMonthDays[FourHundredYears][MonthMax][DayMax];
	byte						m_btYearZeroWeek;

	uint64						m_u64MillisecondsStart;						// 时间校准值

	uint64						m_u64Milliseconds;							// 从0000年到当前 总共的毫秒
	uint64						m_u64Seconds;								// 从0000年到当前 总共的秒
	uint64						m_u64Minutes;								// 从0000年到当前 总共的分
	uint64						m_u64Hours;									// 从0000年到当前 总共的小时
	uint64						m_u64Days;									// 从0000年到当前 总共的天
	uint64						m_u64Weeks;									// 从0000年到当前 总共的周
};






#endif