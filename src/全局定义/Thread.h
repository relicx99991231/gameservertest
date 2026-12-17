/*****************************************************************
* File Name		: Thread.h
* Description	: 
* Author		: 
* Date			: 2021-04-01 10:36:32
*****************************************************************/
#ifndef Thread_H_2021_04_01_10_36_32
#define Thread_H_2021_04_01_10_36_32



class Thread : public Module
{
public:
	Thread(std::function<void()> pfFunc)
	{
		this->m_pThread = NULL;
		this->m_pfFunc = pfFunc;
	}

	~Thread()
	{
		this->m_pfFunc = NULL;
	}

	bool OnStart()
	{
		this->m_pThread = GNew std::thread(&Thread::SafeThread, this);

		if (this->m_pThread == NULL)
		{
			return false;
		}

		return true;
	}

	bool OnStop()
	{
		if (this->m_pThread)
		{
			this->m_pThread->join();
			SafeDelete(this->m_pThread);
		}

		return true;
	}

	void SafeThread()
	{
		ThreadMemoryPoolInit();

		ModuleThreadBegin();

		this->m_pfFunc();

		ModuleThreadEnd();

		ThreadMemoryPoolUnInit();
	}

private:
	std::thread *					m_pThread;
	std::function<void()>			m_pfFunc;
};





#endif
