#include "stdafx.h"


void LSKernelConfig(PGlobalNetworkConfigure pConfig, bool bLoad)
{
	if (bLoad)
	{
		pConfig->usWorkerThreadCount = (ushort)GetConfigI(TEXT("Kernel"), TEXT("WorkerThreadCount"), 2);
		pConfig->uEncryptKey = (uint)GetConfigI(TEXT("Kernel"), TEXT("EncryptKey"), NetEncryptKeyDefault);
	}
	else
	{
		SetConfigI(TEXT("Kernel"), TEXT("WorkerThreadCount"), pConfig->usWorkerThreadCount);
		SetConfigI(TEXT("Kernel"), TEXT("EncryptKey"), pConfig->uEncryptKey);
	}
}


void LSMQConfig(PGlobalMQConfigure pConfig, bool bLoad)
{
	if (bLoad)
	{
		pConfig->bOrderedThread = (bool)GetConfigI(TEXT("MQ"), TEXT("Ordered"), 1);
		pConfig->bDBOrderedThread = (bool)GetConfigI(TEXT("MQ"), TEXT("DBOrdered"), 1);
		pConfig->bFileOrderedThread = (bool)GetConfigI(TEXT("MQ"), TEXT("FileOrdered"), 1);

		pConfig->usUnOrderedThreadCount = (ushort)GetConfigI(TEXT("MQ"), TEXT("UnOrdered"), 0);
		pConfig->usDBUnOrderedThreadCount = (ushort)GetConfigI(TEXT("MQ"), TEXT("DBUnOrdered"), 0);
		pConfig->usFileUnOrderedThreadCount = (ushort)GetConfigI(TEXT("MQ"), TEXT("FileUnOrdered"), 0);
	}
	else
	{
		SetConfigI(TEXT("MQ"), TEXT("Ordered"), pConfig->bOrderedThread ? 1 : 0);
		SetConfigI(TEXT("MQ"), TEXT("DBOrdered"), pConfig->bDBOrderedThread ? 1 : 0);
		SetConfigI(TEXT("MQ"), TEXT("FileOrdered"), pConfig->bFileOrderedThread ? 1 : 0);
		SetConfigI(TEXT("MQ"), TEXT("UnOrdered"), pConfig->usUnOrderedThreadCount);
		SetConfigI(TEXT("MQ"), TEXT("DBUnOrdered"), pConfig->usDBUnOrderedThreadCount);
		SetConfigI(TEXT("MQ"), TEXT("FileUnOrdered"), pConfig->usFileUnOrderedThreadCount);
	}
}

void LSNetSafeConfig(PNetSafeConfigure pConfig, bool bLoad)
{
	if (bLoad)
	{
		pConfig->cbOpenWhiteList = (byte)GetConfigI(TEXT("NetSafe"), TEXT("OpenWhiteList"), 0);
		pConfig->cbOpenBlackList = (byte)GetConfigI(TEXT("NetSafe"), TEXT("OpenBlackList"), 0);

		pConfig->u64ForbidConnectTime = (uint64)GetConfigI(TEXT("NetSafe"), TEXT("ForbidConnectTime"), 0);

		pConfig->u64SendCacheLimit = (uint64)GetConfigI(TEXT("NetSafe"), TEXT("SendCacheLimit"), 0);
		pConfig->cbSendExceptionRule = (byte)GetConfigI(TEXT("NetSafe"), TEXT("SendExceptionRule"), 0);

		pConfig->u64RecvPacketLimit = (uint64)GetConfigI(TEXT("NetSafe"), TEXT("RecvPacketLimit"), 0);
		pConfig->u64RecvPacketSizeLimit = (uint64)GetConfigI(TEXT("NetSafe"), TEXT("RecvPacketSizeLimit"), 0);
		pConfig->cbRecvExceptionRule = (byte)GetConfigI(TEXT("NetSafe"), TEXT("RecvExceptionRule"), 0);

		pConfig->u64IPConnectionLimit = (uint64)GetConfigI(TEXT("NetSafe"), TEXT("IPConnectionLimit"), 0);
	}
	else
	{
		SetConfigI(TEXT("NetSafe"), TEXT("OpenWhiteList"), pConfig->cbOpenWhiteList);
		SetConfigI(TEXT("NetSafe"), TEXT("OpenBlackList"), pConfig->cbOpenBlackList);

		SetConfigI(TEXT("NetSafe"), TEXT("ForbidConnectTime"), pConfig->u64ForbidConnectTime);

		SetConfigI(TEXT("NetSafe"), TEXT("SendCacheLimit"), pConfig->u64SendCacheLimit);
		SetConfigI(TEXT("NetSafe"), TEXT("SendExceptionRule"), pConfig->cbSendExceptionRule);

		SetConfigI(TEXT("NetSafe"), TEXT("RecvPacketLimit"), pConfig->u64RecvPacketLimit);
		SetConfigI(TEXT("NetSafe"), TEXT("RecvPacketSizeLimit"), pConfig->u64RecvPacketSizeLimit);
		SetConfigI(TEXT("NetSafe"), TEXT("RecvExceptionRule"), pConfig->cbRecvExceptionRule);

		SetConfigI(TEXT("NetSafe"), TEXT("IPConnectionLimit"), pConfig->u64IPConnectionLimit);
	}
}

void LSBaseConfig(PGameBaseConfig pConfig, bool bLoad)
{
	if (bLoad)
	{
		pConfig->uLogLevel = (uint)GetConfigI(TEXT("Base"), TEXT("LogLevel"), LL_Max);

		for (uint i = 0; i < LogType_Max; i++)
		{
			if (g_pLogButtonInfo->cbLogUse[i] != 0)
			{
				wchar sTemp[32] = { 0 };
				swprintf_s(sTemp, TEXT("LogTypeOpen%d"), i);

				pConfig->cbLogOpened[i] = (uint)GetConfigI(TEXT("Base"), sTemp, 0);
			}
		}
	}
	else
	{
		SetConfigI(TEXT("Base"), TEXT("LogLevel"), pConfig->uLogLevel);

		for (uint i = 0; i < LogType_Max; i++)
		{
			if (g_pLogButtonInfo->cbLogUse[i] != 0)
			{
				wchar sTemp[32] = { 0 };
				swprintf_s(sTemp, TEXT("LogTypeOpen%d"), i);

				SetConfigI(TEXT("Base"), sTemp, pConfig->cbLogOpened[i]);
			}
		}
	}
}


void LSDBConfig(PGameDBConfig pDBConfig, PGlobalDBConfigure pConfig, uint uKey, bool bLoad)
{
	GameDBConfig dbConfig = { 0 };
	ConfigureEngine->GetConfigureStruct(TEXT("DBConfig"), TEXT("DB"), (pbyte)pDBConfig, sizeof(GameDBConfig), (pbyte)&dbConfig, TEXT("./Config.ini"), uKey);

	if (bLoad)
	{
		pConfig->bDBOrderedThread = (ushort)GetConfigI(TEXT("DBConfig"), TEXT("Order"), 1);
		pConfig->usDBUnOrderedThreadCount = (uint)GetConfigI(TEXT("Kernel"), TEXT("UnOrderedThreadCount"), 0);
	}
	else
	{
		SetConfigI(TEXT("DBConfig"), TEXT("Order"), pConfig->bDBOrderedThread);
		SetConfigI(TEXT("DBConfig"), TEXT("EncryptKey"), pConfig->usDBUnOrderedThreadCount);
	}
}

void LoadLoginConfig()
{
	wchar* sCmdLine = AfxGetApp()->m_lpCmdLine;

	size_t nCmdLen = wcslen(sCmdLine) + 1;

	wchar* sCmdLineBuffer = GNew wchar[nCmdLen];

#pragma warning(disable: 4996)
	wcsncpy(sCmdLineBuffer, sCmdLine, nCmdLen);
#pragma warning(default: 4996)

	NString::SplitString splitObject;
	splitObject.Load(sCmdLineBuffer, L'-');

	PFrameService->m_StartConfig.uServerId = (ushort)splitObject.GetNumber(0);

	splitObject.UnLoad();

	SafeDeleteArray(sCmdLineBuffer);

	if (IsValidServerId(PFrameService->m_StartConfig.uServerId) == false)
	{
		ExitProcess(0);
	}
}

void FrameService::InitStartParameter()
{
	InitializeLogButton();
	RegisterLogButton(Log_UserRequestFalse, TEXT("Íæ¼ÒÇëÇóÊ§°Ü"));

	RegisterLogButton(Log_TableFrameError, TEXT("×À×Ó´íÎóÈÕÖ¾"));
	RegisterLogButton(Log_TableFrameWarning, TEXT("×À×Ó¾¯¸æÈÕÖ¾"));
	RegisterLogButton(Log_TableFrameDebug, TEXT("×À×Óµ÷ÊÔÈÕÖ¾"));

	RegisterLogButton(Log_Memory, TEXT("ÄÚ´æÈÕÖ¾"));

	//ÄÚºËÅäÖÃ
	LSKernelConfig(&this->m_GameAllConfig.kernelConfig, true);

	//ÄÚºËÅäÖÃ
	LSMQConfig(&this->m_GameAllConfig.mqConfig, true);

	//ÍøÂç°²È«ÅäÖÃ
	LSNetSafeConfig(&this->m_GameAllConfig.netSafeConfig, true);

	//»ù´¡ÅäÖÃ
	LSBaseConfig(&this->m_GameAllConfig.baseConfig, true);

	LSDBConfig(&this->m_GameAllConfig.dbConfig, &this->m_GameAllConfig.kdbConfig, this->m_GameAllConfig.kernelConfig.uEncryptKey, true);

	if (FileSystem::FileExists(TEXT("./Config.ini")) == false)
	{
		LSBaseConfig(&this->m_GameAllConfig.baseConfig, false);
	}

	LoadLoginConfig();
}

void FrameService::ReloadConfig()
{
	bool bStarted = PFrameService->IsStart();

	//ÄÚºËÅäÖÃ
	LSKernelConfig(&this->m_GameAllConfig.kernelConfig, true);

	//ÄÚºËÅäÖÃ
	LSMQConfig(&this->m_GameAllConfig.mqConfig, true);

	//ÍøÂç°²È«ÅäÖÃ
	LSNetSafeConfig(&this->m_GameAllConfig.netSafeConfig, true);

	//»ù´¡ÅäÖÃ
	LSBaseConfig(&this->m_GameAllConfig.baseConfig, true);

	LSDBConfig(&this->m_GameAllConfig.dbConfig, &this->m_GameAllConfig.kdbConfig, this->m_GameAllConfig.kernelConfig.uEncryptKey, true);

	if (bStarted)
	{
		NetworkEngine->UpdateNetSafeConfigure(&this->m_GameAllConfig.netSafeConfig);

		LoggerEngine->ChangeLogLevel(LL_Error, this->m_GameAllConfig.baseConfig.uLogLevel, this->m_GameAllConfig.baseConfig.cbLogOpened);
	}
}

void FrameService::FlushConfig()
{
	//ÄÚºËÅäÖÃ
	LSKernelConfig(&this->m_GameAllConfig.kernelConfig, false);

	//ÄÚºËÅäÖÃ
	LSMQConfig(&this->m_GameAllConfig.mqConfig, false);

	//ÍøÂç°²È«ÅäÖÃ
	LSNetSafeConfig(&this->m_GameAllConfig.netSafeConfig, false);

	//»ù´¡ÅäÖÃ
	LSBaseConfig(&this->m_GameAllConfig.baseConfig, false);

	bool bStarted = PFrameService->IsStart();

	if (bStarted)
	{
		NetworkEngine->UpdateNetSafeConfigure(&this->m_GameAllConfig.netSafeConfig);

		LoggerEngine->ChangeLogLevel(LL_Error, this->m_GameAllConfig.baseConfig.uLogLevel, this->m_GameAllConfig.baseConfig.cbLogOpened);
	}
}