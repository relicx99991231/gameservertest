/*****************************************************************
* File Name		: ConditionVariable.h
* Description	: 
* Author		: 
* Date			: 2021-03-31 14:38:16
*****************************************************************/
#ifndef ConditionVariable_H_2021_03_31_14_38_16
#define ConditionVariable_H_2021_03_31_14_38_16




#define CV_TimeOutInfinite				0xFFFFFFFF


class ConditionVariable
{
public:
	ConditionVariable(){}
	~ConditionVariable(){}

	enum WaitStatus
	{
		WS_Notify,
		WS_Timeout,
		WS_Error
	};

	void Lock(){ this->m_lk.Lock(); }

	void UnLock(){ this->m_lk.UnLock(); }

	WaitStatus Wait(uint uTimeOut = CV_TimeOutInfinite)
	{
		if (uTimeOut == CV_TimeOutInfinite)
		{
			this->m_cv.wait(this->m_lk.GetInstance());
		}
		else
		{
			if (this->m_cv.wait_for(this->m_lk.GetInstance(), std::chrono::microseconds(uTimeOut)) == std::cv_status::timeout)
			{
				return WS_Timeout;
			}
		}

		return WS_Notify;
	}

	void WakeAllUp(){ this->m_cv.notify_all(); }

private:
	std::condition_variable_any			m_cv;
	Locker								m_lk;
};




#endif
