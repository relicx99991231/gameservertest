/*****************************************************************
* File Name		: BasesKernelEngine.h
* Description	: 内核引擎
* Author		: 
* Date			: 2014-3-13 13:50:32
*****************************************************************/



#ifndef BasesKernelEngine_H_2014_3_13_13_50_32
#define BasesKernelEngine_H_2014_3_13_13_50_32


#define ModuleEngineStart(type, name, errret)			\
														type * p##type = type::GetInstance(); \
														if (p##type != NULL) \
														{ \
															ErrorLog(name##"创建失败，重复创建！"); \
														} \
														\
														p##type = GNew type(); \
														if (p##type == NULL) \
														{ \
															ErrorLog(name##"创建失败，内存不足！"); \
															return errret; \
														} \
														\
														if (p##type->Start() == false) \
														{ \
															SafeDeleteModule(p##type); \
															return errret; \
														}

#define ModuleEngineStop(type)							\
														type * p##type = type::GetInstance(); \
														if(p##type != NULL) SafeDeleteModule(p##type);





class EngineManager
{
private:
	bool							m_bCoreStarted;
	bool							m_bStarted;

public:
	EngineManager();
	~EngineManager();

private:
	bool MessageQueueInitialize(PGlobalMQConfigure pMQConfig);

	void MessageQueueUnInitalize();

public:
	bool Start(PGlobalMQConfigure pMQConfig);

	void Stop();

	bool StartCore();

	void StopCore();
};





#endif