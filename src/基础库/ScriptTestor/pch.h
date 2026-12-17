/*****************************************************************
* File Name		: pch.h
* Description	: 
* Author		: 
* Date			: 2021-08-05 15:29:02
*****************************************************************/
#ifndef pch_H_2021_08_05_15_29_02
#define pch_H_2021_08_05_15_29_02






#include <string>
#include <xstring>
#include <list>
#include <map>
#include <unordered_map>
#include <locale>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <thread>
#include <vector>
#include <chrono>
#include <fstream>
#include <iostream>

#include <stdarg.h>
#include <stdio.h>
#include <assert.h>

#define Platform_Windows


#if defined(Platform_Windows)
#include <direct.h>
#include <sys/stat.h>

#include <SDKDDKVer.h>

#include <afx.h>

#include <WinSock2.h>
#include <mswsock.h>
#include <ws2tcpip.h>
#include <io.h>



#define WIN32_LEAN_AND_MEAN
#include <windows.h>



#include <fcntl.h>
#else
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#endif


#include <atlstr.h>
#include <shellapi.h>

#ifdef _DEBUG
#define SCRIPTENGINE_LIBPATH		"../../开发库/ScriptEngineD.lib"
#else
#define SCRIPTENGINE_LIBPATH		"../../开发库/ScriptEngine.lib"
#endif


#pragma comment (lib, SCRIPTENGINE_LIBPATH)

#define Platform_Windows

#include "../../全局定义/Defines.h"
#include "../../全局定义/NString.h"
#include "../../全局定义/MD5.h"
#include "../../全局定义/FileSystem.h"


#include "../../全局定义/Apis.h"
#include "../../全局定义/ListHead.h"
#include "../../全局定义/HashTable.h"
#include "../../全局定义/Encrypt.h"

#include "../脚本引擎/include/ScriptEngine.h"

#endif
