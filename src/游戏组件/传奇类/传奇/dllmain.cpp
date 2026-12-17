// dllmain.cpp : 定义 DLL 应用程序的入口点。
#include "stdafx.h"

static AFX_EXTENSION_MODULE GameModuleDLL = { NULL, NULL };

BOOL APIENTRY DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
    UNREFERENCED_PARAMETER(lpReserved);

    switch (dwReason)
    {
    case DLL_PROCESS_ATTACH:
        {
			if (!AfxInitExtensionModule(GameModuleDLL, hInstance)) return 0;

			new CDynLinkLibrary(GameModuleDLL);
        }
        break;
    case DLL_THREAD_ATTACH:
        break;
    case DLL_THREAD_DETACH:
        break;
    case DLL_PROCESS_DETACH:
        {
            AfxTermExtensionModule(GameModuleDLL);
        }
        break;
    }

    return TRUE;
}

ILoggerEngine* g_pILoggerEngine = NULL;

RANDDECLARE();

//建立对象函数
extern "C" __declspec(dllexport) IModuleInterface * CreateModuleInterface(ILoggerEngine * pILoggerEngine)
{
    g_pILoggerEngine = pILoggerEngine;

	ModuleInterface * pModuleInterface = NULL;

	try {
		//建立对象
        pModuleInterface = GNew ModuleInterface();

		if (pModuleInterface == NULL)
		{
			throw TEXT("创建游戏模块接口失败");
		}

		return pModuleInterface;
	}
	catch (TCHAR* s)
	{
        ErrorLog(TEXT("%s"), s);
	}
	catch (...)
    {

    }

	SafeDelete(pModuleInterface);

	return pModuleInterface;
}