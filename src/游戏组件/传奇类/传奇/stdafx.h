/*****************************************************************
* File Name		: stdafx.h
* Description	: 
* Author		: 
* Date			: 2023-04-27 21:07:14
*****************************************************************/
#ifndef stdafx_H_2023_04_27_21_07_14
#define stdafx_H_2023_04_27_21_07_14



#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN		// 从 Windows 头中排除极少使用的资料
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


#include <string>
#include <functional>
#include <mutex>
#include <locale>

#define Platform_Windows

#include "../../../全局定义/Defines.h"
#include "../../../全局定义/Types.h"
#include "../../../全局定义/Random.h"
#include "../../../全局定义/MemoryPool.h"

#include "../../../全局定义/Locker.h"
#include "../../../全局定义/ListHead.h"
#include "../../../全局定义/HashTable.h"

#include "../../../全局定义/FileSystem.h"
#include "../../../全局定义/NString.h"

#include "../../../全局定义/Events.h"

#include "../../../全局定义/Module.h"
#include "../../../全局定义/Thread.h"

#include "../../../全局定义/Apis.h"


#include "../../../全局定义/GameInterfaces.h"


#include "GameDefines.h"
#include "GameCMDDefines.h"
#include "GameStructDefines.h"
#include "GameCMD.h"

#include "功能模块/AllIncludes.h"

#include "GamePlayer.h"
#include "GameLogic.h"

#include "TableFrameSink.h"

#include "ModuleInterface.h"
#include "TemploryBuffer.h"

#include "tinyxml2.h"
using namespace tinyxml2;
#include "XMLHelper.h"


#endif
