/*****************************************************************
* File Name		: EventModule.h
* Description	: 
* Author		: 
* Date			: 2022-06-01 10:08:19
*****************************************************************/
#ifndef EventModule_H_2022_06_01_10_08_19
#define EventModule_H_2022_06_01_10_08_19





enum EventModuleStatus
{
	EMS_Idle,
	EMS_Request,
	EMS_RequestFailure,
	EMS_RequestSuccess
};


typedef std::function<bool()>								PFNRequest;
typedef std::function<bool(ushort, ushort, pvoid, ushort)>	PFNOnEvent;

#define StatusTime_RequestTimeout							(10000L)

class EventModule
{
public:
	wchar													m_sName[NameLen];
	EventModuleStatus										m_eEMS;
	uint64													m_u64Tick;

	uint													m_uFailureTimes;

	bool													m_bNeedReRequest;
	uint													m_uReRequestTime;

	PFNRequest												m_pfnRequest;
	PFNOnEvent												m_pfnOnEvent;

public:
	EventModule()
	{
		ZeroMemory(this->m_sName, sizeof(this->m_sName));
		this->m_eEMS = EMS_Idle;
		this->m_u64Tick = 0;

		this->m_uFailureTimes = 0;

		this->m_bNeedReRequest = true;
		this->m_uReRequestTime = 0;

		this->m_pfnRequest = nullptr;
		this->m_pfnOnEvent = nullptr;
	}
	~EventModule()
	{

	}

	void Init(
		wchar * sName,
		PFNRequest pfnRequest,
		PFNOnEvent pfnOnEvent,
		bool bNeedReRequest = false,
		uint uReRequestTime = 0)
	{
		this->m_eEMS = EMS_Idle;
		this->m_u64Tick = 0;

		wcsncpy_s(this->m_sName, sName, NameLen);

		this->m_pfnRequest = pfnRequest;
		this->m_pfnOnEvent = pfnOnEvent;

		this->m_bNeedReRequest = bNeedReRequest;
		this->m_uReRequestTime = uReRequestTime;
	}

	void Reset()
	{
		this->m_eEMS = EMS_Idle;
		this->m_u64Tick = 0;

		if (this->m_uReRequestTime > 0)
		{
			this->m_bNeedReRequest = true;
		}
	}

	bool IsNeedReRequest() { return this->m_bNeedReRequest; }

	bool IsOk() { return this->m_eEMS == EMS_RequestSuccess; }

	void TimerPulse()
	{
		uint64 u64Tick = GetTickCount64R();

		switch (this->m_eEMS)
		{
		case EMS_Idle:
			{
				if (u64Tick >= this->m_u64Tick)
				{
					this->OnRequest();
				}
			}
			break;
		case EMS_Request:
			{
				if (this->m_u64Tick + StatusTime_RequestTimeout < u64Tick)
				{
					InfoLog(TEXT("%s 可能存在异常，已经超时."), this->m_sName);
				}
			}
			break;
		case EMS_RequestFailure:
			{
				if (this->IsNeedReRequest())
				{
					this->m_eEMS = EMS_Idle;
					this->m_u64Tick = GetTickCount64R() + this->m_uReRequestTime;

					this->m_uFailureTimes++;
				}
			}
			break;
		case EMS_RequestSuccess:
			{
				
			}
			break;
		}
	}

	bool OnEvent(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
	{
		if (this->m_pfnOnEvent == nullptr) return false;

		return this->m_pfnOnEvent(usMainId, usSubId, pvData, usDataSize);
	}

	void OnRequest()
	{
		if (this->m_pfnRequest() == false)
		{
			this->OnRequestFailure();
			return;
		}

		this->m_eEMS = EMS_Request;
		this->m_u64Tick = GetTickCount64R();
	}

	void OnRequestFailure()
	{
		this->m_eEMS = EMS_RequestFailure;
	}

	void OnRequestSuccess()
	{
		this->m_eEMS = EMS_RequestSuccess;
		this->m_uFailureTimes = 0;
	}
};


#endif
