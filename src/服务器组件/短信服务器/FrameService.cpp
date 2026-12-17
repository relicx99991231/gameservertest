#include "stdafx.h"




INetworkEngine *		FrameService::s_pINetworkEngine			= NULL;
ITimerEngine *			FrameService::s_pITimerEngine			= NULL;
IDBEngine*				FrameService::s_pIDBEngine				= NULL;
IFileEngine*			FrameService::s_pIFileEngine			= NULL;
ICommandEngine*			FrameService::s_pICommandEngine			= NULL;
ILoggerEngine*			FrameService::s_pILoggerEngine			= NULL;
IConfigureEngine*		FrameService::s_pIConfigureEngine		= NULL;
IDllLoaderEngine*		FrameService::s_pIDllLoaderEngine		= NULL;

ConnectionInfo			FrameService::s_ConnectionInfo			= { 0 };

FrameService *			g_pFrameService							= NULL;

extern CRichEditCtrl*	g_pRichEditCtrl;
extern CServerFrameDlg*	g_pServerFrameDlg;


DefineInterface(bool, Start, (PGlobalMQConfigure pMQConfig));
DefineInterface(INetworkEngine*, CreateNetworkEngine, (void));
DefineInterface(ITimerEngine*, CreateTimerEngine, (void));
DefineInterface(IDBEngine*, CreateDBEngine, (void));
DefineInterface(IFileEngine*, CreateFileEngine, (void));
DefineInterface(ICommandEngine*, CreateCommandEngine, (void));
DefineInterface(ILoggerEngine*, CreateLoggerEngine, (void));
DefineInterface(IConfigureEngine*, CreateConfigureEngine, (void));
DefineInterface(IDllLoaderEngine*, CreateDllLoaderEngine, (void));
DefineInterface(void, Stop, (void));
DefineInterface(bool, Initialize, (void));
DefineInterface(void, UnInitialize, (void));

DefineLibInterface(bool, Start, (PGlobalMQConfigure pMQConfig));
DefineLibInterface(INetworkEngine*, CreateNetworkEngine, (void));
DefineLibInterface(ITimerEngine*, CreateTimerEngine, (void));
DefineLibInterface(IDBEngine*, CreateDBEngine, (void));
DefineLibInterface(IFileEngine*, CreateFileEngine, (void));
DefineLibInterface(ICommandEngine*, CreateCommandEngine, (void));
DefineLibInterface(ILoggerEngine*, CreateLoggerEngine, (void));
DefineLibInterface(IConfigureEngine*, CreateConfigureEngine, (void));
DefineLibInterface(IDllLoaderEngine*, CreateDllLoaderEngine, (void));
DefineLibInterface(void, Stop, (void));
DefineLibInterface(bool, Initialize, (void));
DefineLibInterface(void, UnInitialize, (void));


DeclareLibInterface(Start, g_pfnKernelStart);
DeclareLibInterface(Stop, g_pfnKernelStop);
DeclareLibInterface(Initialize, g_pfnKernelInitialize);
DeclareLibInterface(UnInitialize, g_pfnKernelUnInitialize);
DeclareLibInterface(CreateNetworkEngine, g_pfnKernelCreateNetworkEngine);
DeclareLibInterface(CreateTimerEngine, g_pfnKernelCreateTimerEngine);
DeclareLibInterface(CreateDBEngine, g_pfnKernelCreateDBEngine);
DeclareLibInterface(CreateFileEngine, g_pfnKernelCreateFileEngine);
DeclareLibInterface(CreateCommandEngine, g_pfnKernelCreateCommandEngine);
DeclareLibInterface(CreateLoggerEngine, g_pfnKernelCreateLoggerEngine);
DeclareLibInterface(CreateConfigureEngine, g_pfnKernelCreateConfigureEngine);
DeclareLibInterface(CreateDllLoaderEngine, g_pfnKernelCreateDllLoaderEngine);

RANDDECLARE();

FrameService::FrameService()
{
	g_pFrameService = this;
	
	ZeroMemory(this->m_BindParameters, sizeof(this->m_BindParameters));

	ZeroMemory(&this->m_GameAllConfig, sizeof(this->m_GameAllConfig));
	ZeroMemory(&this->m_GameRuntimeConfig, sizeof(this->m_GameRuntimeConfig));
	
	this->m_bStarted = false;
	this->m_bService = false;

	this->m_hInstSMS = NULL;
	this->m_pfSendSMS = NULL;

	SRand();
}
	
FrameService::~FrameService()
{	
	g_pFrameService = NULL;
}
			
FrameService* FrameService::GetInstance()
{
	return g_pFrameService;
}
				
void FrameService::WriteLog(COLORREF clrLogColor, const wchar* sFile, int nLine, const wchar* sFormat, ...)
{
	const uint LogBufferSize = 0x200;
	wchar sLogBuffer[LogBufferSize];

	va_list vArgs;
	/*_crt_va_start(vArgs, sFormat);*/
	va_start(vArgs, sFormat);
	_vswprintf_c_l(sLogBuffer, LogBufferSize - 1, sFormat, NULL, vArgs);
	va_end(vArgs);
	/*_crt_va_end(vArgs);*/

	SYSTEMTIME st;

	GetLocalTime(&st);

	wchar sLogText[LogBufferSize];

	if (sFile == NULL)
	{
		swprintf_s(sLogText, L"[%04d/%02d/%02d %02d:%02d:%02d]: %sn",
			st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
			sLogBuffer);
	}
	else
	{
		swprintf_s(sLogText, L"[%04d/%02d/%02d %02d:%02d:%02d] %s(%d): %sn",
			st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
			sFile, nLine, sLogBuffer);
	}

	g_pServerFrameDlg->AddLogText(clrLogColor, sLogText);
}
	
void FrameService::UpdateWindowName()
{
	g_pServerFrameDlg->ChangeWindowName(this->m_GameRuntimeConfig.sName);
}

bool FrameService::Initialize()
{
	if (FrameService::s_pILoggerEngine == NULL)
	{
		FrameService::s_pILoggerEngine = ExecInterface(g_pfnKernelCreateLoggerEngine, ());

		if (FrameService::s_pILoggerEngine == NULL)
		{
			ErrorLog(L"获取日志模块失败!");
			return false;
		}

		FrameService::s_pILoggerEngine->InitLogCtrl(g_pRichEditCtrl);
	}

	FrameService::s_pIConfigureEngine = ExecInterface(g_pfnKernelCreateConfigureEngine, ());
	FrameService::s_pIDllLoaderEngine = ExecInterface(g_pfnKernelCreateDllLoaderEngine, ());

	if (FrameService::s_pIConfigureEngine == NULL)
	{
		ErrorLog(L"内核模块初始化失败!");
		return false;
	}

	if (ExecInterface(g_pfnKernelInitialize, ()) == false)
	{
		ErrorLog(L"内核初始化失败!");
		return false;
	}

	DllLoaderEngine->Initialize();
		
	return true;
}


			
bool FrameService::Start()
{
	if (this->IsStart() == true)
	{
		ErrorLog(L"服务已经启动，请勿重复启动!");
		return true;
	}

	FrameService::s_pINetworkEngine = ExecInterface(g_pfnKernelCreateNetworkEngine, ());
	FrameService::s_pITimerEngine = ExecInterface(g_pfnKernelCreateTimerEngine, ());
	FrameService::s_pIDBEngine = ExecInterface(g_pfnKernelCreateDBEngine, ());
	FrameService::s_pIFileEngine = ExecInterface(g_pfnKernelCreateFileEngine, ());
	FrameService::s_pICommandEngine = ExecInterface(g_pfnKernelCreateCommandEngine, ());

	if (FrameService::s_pINetworkEngine == NULL ||
		FrameService::s_pITimerEngine == NULL ||
		FrameService::s_pIDBEngine == NULL ||
		FrameService::s_pIFileEngine == NULL ||
		FrameService::s_pICommandEngine == NULL)
	{
		ErrorLog(L"内核模块创建失败!");
		return false;
	}

	NetworkEngine->SetInitParameters(&this->m_GameAllConfig.kernelConfig);

	DBEngine->SetInitParameters(&this->m_GameAllConfig.kdbConfig);

	bool bRet = ExecInterface(g_pfnKernelStart, (&this->m_GameAllConfig.mqConfig));

	if (bRet == false)
	{
		ErrorLog(L"内核模块启动失败!");
		FrameService::s_pINetworkEngine = NULL;
		FrameService::s_pITimerEngine = NULL;
		FrameService::s_pIDBEngine = NULL;
		FrameService::s_pIFileEngine = NULL;
		FrameService::s_pICommandEngine = NULL;
		return false;
	}

	NetworkEngine->BindEventHandler((INetworkEvent*)this);
	TimerEngine->BindEventHandler((ITimerEvent*)this);
	CommandEngine->BindEventHandler((ICommandEvent*)this);
	DBEngine->BindRequestEventHandler((IDBRequestEvent*)this);
	DBEngine->BindResponseEventHandler((IDBResponseEvent*)this);
	FileEngine->BindRequestEventHandler((IFileRequestEvent*)this);
	FileEngine->BindResponseEventHandler((IFileResponseEvent*)this);
	
	bRet = this->InitDatabase() &&
		this->InitSMSAPI();
				
	if(bRet == false)
	{
		ExecInterface(g_pfnKernelStop, ());
		FrameService::s_pINetworkEngine = NULL;
		FrameService::s_pITimerEngine = NULL;
		FrameService::s_pIDBEngine = NULL;
		FrameService::s_pIFileEngine = NULL;
		FrameService::s_pICommandEngine = NULL;
		return false;
	}

	LoggerEngine->ChangeLogLevel(LL_Error, this->m_GameAllConfig.baseConfig.uLogLevel, this->m_GameAllConfig.baseConfig.cbLogOpened);
	NetworkEngine->UpdateNetSafeConfigure(&this->m_GameAllConfig.netSafeConfig);

	this->m_bStarted = true;

	InfoLog(L"内核服务启动成功...");
	this->OnStarted();

	return true;
}

bool FrameService::InitSMSAPI()
{
	this->m_hInstSMS = LoadLibF(TEXT("./BaseAPI.dll"));

	if (this->m_hInstSMS == NULL)
	{
		ErrorLog(TEXT("加载短信模块失败!"));
		return false;
	}

	LoadInterface(this->m_hInstSMS, SendSMS, this->m_pfSendSMS);

	if (this->m_pfSendSMS == NULL)
	{
		ErrorLog(TEXT("加载短信接口失败"));
		FreeLib(this->m_hInstSMS);
		return false;
	}

	return true;
}



			
void FrameService::Stop()
{
	this->m_bService = false;

	if (this->IsStart() == false) return;
			
	ExecInterface(g_pfnKernelStop, ());

	FrameService::s_pINetworkEngine = NULL;
	FrameService::s_pITimerEngine = NULL;
	FrameService::s_pIDBEngine = NULL;
	FrameService::s_pIFileEngine = NULL;
	FrameService::s_pICommandEngine = NULL;

	this->m_bStarted = false;

	InfoLog(L"服务停止成功...");
}
		
void FrameService::OnStarted()
{
	this->m_bService = true;

	TimerEngine->SetTimer(TimerId_Initialize, TimerTime_Initialize, 1);
}
	
void FrameService::UnInitialize()
{		
	if (g_pfnKernelUnInitialize)
	{
		ExecInterface(g_pfnKernelUnInitialize, ());

		FrameService::s_pIConfigureEngine = NULL;
		FrameService::s_pILoggerEngine = NULL;
		FrameService::s_pIDllLoaderEngine = NULL;
	}
}