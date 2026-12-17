/*****************************************************************
* File Name		: Module.h
* Description	: 
* Author		: 
* Date			: 2021-04-02 10:47:31
*****************************************************************/
#ifndef Module_H_2021_04_02_10_47_31
#define Module_H_2021_04_02_10_47_31



enum ModuleStatus
{
	MS_Stopped,
	MS_Starting,
	MS_Started,
	MS_Stoping
};



#define ModuleNameLen							(32)									//模块名长度


#define ModuleThreadBegin()						while (true) \
												{ \
													if(this->m_eModuleStatus != MS_Started) \
													{ \
														if (this->m_eModuleStatus == MS_Starting) \
														{ /*正在启动中，等待启动完成再运行*/\
															Waiting(1); \
															continue; \
														} \
														\
														if (this->m_eModuleStatus == MS_Stoping || this->m_eModuleStatus == MS_Stopped) \
														{ /*已经结束*/\
															break; \
														} \
													}


#define ModuleThreadBeginC(cond)				while (true) \
												{ \
													if(this->m_eModuleStatus != MS_Started) \
													{ \
														if (this->m_eModuleStatus == MS_Starting) \
														{ /*正在启动中，等待启动完成再运行*/\
															Waiting(1); \
															continue; \
														} \
														\
														if (this->m_eModuleStatus == MS_Stoping || this->m_eModuleStatus == MS_Stopped) \
														{ /*已经结束*/\
															if((cond)) break; \
														} \
													}
													


#define ModuleThreadEnd()						}



#define SafeDeleteModule(x)						{if((x) != NULL) x->Stop(); SafeDelete(x);}


class Module
{
public:
	Module()
	{
		this->m_eModuleStatus = MS_Stopped;
	}

	~Module()
	{
		ASSERT(this->m_eModuleStatus == MS_Stopped);
	}

	//模块启动回调, 所有初始化以及启动的代码都放在这里，
	//如果成功，需要返回true
	//如果失败则返回false，实现者自行维护分配的内存以及创建的线程
	virtual bool OnStart() = 0;

	//模块停止回调，所有模块停止的代码都放在这里，
	//如果成功则返回true.
	//如果失败则返回false. 如果失败，那么整个模块将处于无效状态，此时需要重新启动应用程序.
	virtual bool OnStop() = 0;

public:
	//模块启动
	bool Start()
	{
		if (this->m_eModuleStatus == MS_Started)
		{
			return true;
		}

		if (this->m_eModuleStatus != MS_Stopped)
		{
			return false;
		}

		this->m_eModuleStatus = MS_Starting;

		if (this->OnStart() == false)
		{
			this->m_eModuleStatus = MS_Stopped;

			return false;
		}

		this->m_eModuleStatus = MS_Started;

		return true;
	}
	//模块停止
	bool Stop()
	{
		if (this->m_eModuleStatus == MS_Stopped) return true;

		this->m_eModuleStatus = MS_Stoping;

		if (this->OnStop() == false)
		{
			return false;
		}

		this->m_eModuleStatus = MS_Stopped;

		return true;
	}

	void TryStop()
	{
		if (this->m_eModuleStatus != MS_Stopped)
		{
			this->m_eModuleStatus = MS_Stoping;
		}
	}

	bool TryRealStop()
	{
		if (this->m_eModuleStatus == MS_Stopped) return true;

		if (this->m_eModuleStatus == MS_Stoping)
		{
			if (this->OnStop() == false)
			{
				return false;
			}

			this->m_eModuleStatus = MS_Stopped;
		}

		return true;
	}

public:
	ModuleStatus								m_eModuleStatus;						// 模块状态
};





#endif
