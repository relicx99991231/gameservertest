/*****************************************************************
* File Name		: BasesIncludes.h
* Description	: Includes.
* Author		: 
* Date			: 2015-5-23 22:17:13
*****************************************************************/



#ifndef BasesIncludes_H_2015_5_23_22_17_13
#define BasesIncludes_H_2015_5_23_22_17_13

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 从 Windows 头中排除极少使用的资料
#endif

#include <SDKDDKVer.h>

// 关闭 MFC 对某些常见但经常可放心忽略的警告消息的隐藏
//#define _AFX_ALL_WARNINGS

#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // MFC 对 Windows 公共控件的支持
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>


#include <memory.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <errno.h>
#include <math.h>
#include <time.h>
#include <thread>
#include <mutex>
#include <functional>
#include <condition_variable>
#include <locale>
#include <string>
#include <vector>

#include <WinSock2.h>
#include <mswsock.h>
#include <ws2tcpip.h>
#include <io.h>

#include <map>

#include <DbgHelp.h>
#pragma comment(lib, "dbghelp.lib")

#import "c:\program files\common files\system\ado\msado15.dll" no_namespace rename("EOF","adoEOF")

#include "../全局定义/Precompile.h"

#include "../全局定义/Defines.h"

#include "../全局定义/Types.h"
#include "../全局定义/ListHead.h"
#include "../全局定义/Apis.h" 
#include "../全局定义/Locker.h"
#include "../全局定义/ConditionVariable.h"
#include "../全局定义/NString.h"
#include "../全局定义/Module.h"

#include "BasesLogger.h"

#include "../全局定义/MemoryPool.h"
#include "../全局定义/Thread.h"
#include "../全局定义/Encrypt.h"


#include "../全局定义/MD5.h"
#include "../全局定义/SHA1.h"
#include "../全局定义/FileSystem.h"
#include "../全局定义/PakFile.h"
#include "../全局定义/FDB.h"
#include "../全局定义/Json.h"
#include "../全局定义/HashTable.h"

#include "../全局定义/NetSocket.h"


#include "../全局定义/Events.h"


#include "BasesAntiCrack.h"
#include "BasesDataArray.h"
#include "BasesRandom.h"




#include "BasesConfigure.h"
#include "BasesDump.h"

#include "BasesMessageQueue.h"
#include "BasesMemoryDllLoader.h"
#include "BasesDllLoader.h"

#include "BasesTimer.h"
#include "BasesConnection.h"
#include "BasesNetWorker.h"
#include "BasesDatabase.h"
#include "BasesExportModules.h"
#include "BasesKernelEngine.h"



#endif