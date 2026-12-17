
// stdafx.h : 标准系统包含文件的包含文件，
// 或是经常使用但不常更改的
// 特定于项目的包含文件

#pragma once



#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include <SDKDDKVer.h>

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 某些 CString 构造函数将是显式的

// 关闭 MFC 对某些常见但经常可放心忽略的警告消息的隐藏
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 核心组件和标准组件
#include <afxext.h>         // MFC 扩展


#include <afxdisp.h>        // MFC 自动化类



#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // MFC 对 Internet Explorer 4 公共控件的支持
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // MFC 对 Windows 公共控件的支持
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // 功能区和控件条的 MFC 支持







#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif

#include <ws2tcpip.h>

#include <map>
#include <thread>
#include <mutex>
#include <functional>
#include <condition_variable>
#include <list>
#include <string>
#include <locale>

using namespace std;

#ifdef _DEBUG
#define KERNELENGINE_LIBPATH		"../../开发库/KernelEngineD.lib"
#else
#define KERNELENGINE_LIBPATH		"../../开发库/KernelEngine.lib"
#endif


#pragma comment (lib, KERNELENGINE_LIBPATH)


#include "../../全局定义/Precompile.h"

#include "../../全局定义/Defines.h"
#include "../../全局定义/Apis.h"
#include "../../全局定义/ListHead.h"
#include "../../全局定义/Locker.h"
#include "../../全局定义/ConditionVariable.h"
#include "../../全局定义/HashTable.h"
#include "../../全局定义/NString.h"
#include "../../全局定义/FileSystem.h"
#include "../../全局定义/Encrypt.h"
#include "../../全局定义/SHA1.h"
#include "../../全局定义/FDB.h"
#include "../../全局定义/Module.h"
#include "../../全局定义/Random.h"

#include "../../全局定义/Types.h"
#include "../../全局定义/Events.h"
#include "../../全局定义/Structs.h"

#include "../公共代码/FrameCommonDefines.h"
#include "../公共代码/FrameCommonStructs.h"
#include "../公共代码/FrameCommonLogButtons.h"

#include "../消息定义/CMD_Defines.h"
#include "../消息定义/CMD_Center.h"
#include "../消息定义/CMD_Game.h"
#include "../消息定义/CMD_Gate.h"

#include "../../全局定义/GameInterfaces.h"

#include "Resource.h"

#include "afxdialogex.h"

#include "MenuManager.h"
#include "MenuCallbacks.h"
#include "InfoTabs.h"

#include "ServerFrameDlg.h"
#include "ServerFrame.h"

#include "BaseOptionDlg.h"
#include "SafeOptionDlg.h"

#include "GateServer.h"
#include "CenterServer.h"



#include "GameStructs.h"

#include "TemploryBuffer.h"
#include "FrameTimerPacket.h"
#include "FrameCommandPacket.h"

#include "FrameService.h"

#include "FrameDBPacket.h"
#include "FrameFilePacket.h"

#include "GameUser.h"
#include "GameUserManager.h"
#include "GameUserDB.h"

#include "TableFrame.h"
#include "TableFrameManager.h"




#include "../../全局定义/MemoryPool.h"
#include "../../全局定义/Thread.h"