#include "BasesIncludes.h"



#define DefinitionModuleInterface(i, e)			\
static e * g_p##i = NULL; \
\
KERNELDLL i * Create##e() \
{ \
	if(g_p##i == NULL) \
	{ \
		g_p##i = GNew e(); \
		if (g_p##i == NULL) \
		{ \
			ErrorLog(L"创建模块["#e"]失败，内存分配异常。"); \
		} \
	} \
\
	return g_p##i; \
}

DefinitionModuleInterface(INetworkEngine, NetworkEngine)
DefinitionModuleInterface(ITimerEngine, TimerEngine)
DefinitionModuleInterface(IDBEngine, DBEngine)
DefinitionModuleInterface(IFileEngine, FileEngine)
DefinitionModuleInterface(ICommandEngine, CommandEngine)
DefinitionModuleInterface(ILoggerEngine, LoggerEngine)
DefinitionModuleInterface(IConfigureEngine, ConfigureEngine)
DefinitionModuleInterface(IDllLoaderEngine, DllLoaderEngine)


EngineManager* g_pEngineManager = NULL;


bool Initialize()
{
	if (g_pEngineManager == NULL)
	{
		g_pEngineManager = GNew EngineManager();

		if (g_pEngineManager == NULL)
		{
			ErrorLog(TEXT("初始化失败，内存分配失败!"));
			return false;
		}
	}

	if (g_pEngineManager->StartCore() == false)
	{
		return false;
	}

	return true;
}

bool Start(PGlobalMQConfigure pMQConfig)
{
	if (g_pEngineManager->Start(pMQConfig) == false)
	{
		g_pEngineManager->Stop();
		SafeDelete(g_pEngineManager);
		return false;
	}

	return true;
}

void Stop()
{
	if(g_pEngineManager) g_pEngineManager->Stop();
}

void UnInitialize()
{
	if (g_pEngineManager)
	{
		g_pEngineManager->StopCore();
		SafeDelete(g_pEngineManager);
	}
}

EngineManager::EngineManager()
{
	this->m_bCoreStarted = false;
	this->m_bStarted = false;
}

EngineManager::~EngineManager()
{
	
}

bool EngineManager::MessageQueueInitialize(PGlobalMQConfigure pMQConfig)
{
	ModuleEngineStart(MessageQueueManager, L"消息队列模块", false);

	if (pMessageQueueManager->RegisterContext(pMQConfig) == false)
	{
		SafeDeleteModule(pMessageQueueManager);
		return false;
	}

	return true;
}

void EngineManager::MessageQueueUnInitalize()
{
	MessageQueueManager* pMessageQueueManager = MessageQueueManager::GetInstance();
	if (pMessageQueueManager) pMessageQueueManager->UnRegisterContext();

	SafeDeleteModule(pMessageQueueManager);
}

bool EngineManager::Start(PGlobalMQConfigure pMQConfig)
{
	bool bRet = true;

	bRet = MessageQueueInitialize(pMQConfig);


#define EngineCheckStart(eng)		if(bRet && eng != NULL) { bRet = eng->Start(); }

	EngineCheckStart(g_pITimerEngine);
	EngineCheckStart(g_pICommandEngine);
	EngineCheckStart(g_pINetworkEngine);
	EngineCheckStart(g_pIDBEngine);
	EngineCheckStart(g_pIFileEngine);

	if (bRet) this->m_bStarted = true;

	if (bRet == false) this->Stop();

	return bRet;
}

void EngineManager::Stop()
{
#define EngineCheckStop(eng)		if (eng != NULL){ eng->Stop(); }

#define EngineCheckDelete(eng)		if (eng != NULL){ SafeDelete(eng); }
	
	//MessageQueueManager * pMQ = MessageQueueManager::GetInstance();

	//if (pMQ) pMQ->StopDispatching();

	EngineCheckStop(g_pITimerEngine);
	EngineCheckStop(g_pICommandEngine);
	EngineCheckStop(g_pINetworkEngine);
	EngineCheckStop(g_pIDBEngine);
	EngineCheckStop(g_pIFileEngine);

	MessageQueueUnInitalize();

	EngineCheckDelete(g_pITimerEngine);
	EngineCheckDelete(g_pICommandEngine);
	EngineCheckDelete(g_pINetworkEngine);
	EngineCheckDelete(g_pIDBEngine);
	EngineCheckDelete(g_pIFileEngine);
}

bool EngineManager::StartCore()
{
	if (this->m_bCoreStarted) return true;

	InitMiniDump();

	bool bRet = true;

	MemoryPoolInit([](const tchar * sLog) {
		ErrorLog(sLog);
	});

	EngineCheckStart(g_pILoggerEngine);
	EngineCheckStart(g_pIConfigureEngine);
	EngineCheckStart(g_pIDllLoaderEngine);

	if(bRet) this->m_bCoreStarted = true;

	if (bRet == false) this->StopCore();

	return bRet;
}

void EngineManager::StopCore()
{
	this->Stop();

	EngineCheckStop(g_pILoggerEngine);
	EngineCheckStop(g_pIConfigureEngine);
	EngineCheckStop(g_pIDllLoaderEngine);

	EngineCheckDelete(g_pILoggerEngine);
	EngineCheckDelete(g_pIConfigureEngine);
	EngineCheckDelete(g_pIDllLoaderEngine);

	MemoryPoolUnInit();

	this->m_bCoreStarted = false;
}