// pch.h: 这是预编译标头文件。
// 下方列出的文件仅编译一次，提高了将来生成的生成性能。
// 这还将影响 IntelliSense 性能，包括代码完成和许多代码浏览功能。
// 但是，如果此处列出的文件中的任何一个在生成之间有更新，它们全部都将被重新编译。
// 请勿在此处添加要频繁更新的文件，这将使得性能优势无效。

#ifndef PCH_H
#define PCH_H

#define WIN32_LEAN_AND_MEAN             // 从 Windows 头文件中排除极少使用的内容

#include <tchar.h>
#include <memory.h>
#include <string>
#include <map>
#include <list>
#include <functional>

#define Platform_Windows

#include "../../全局定义/Defines.h"
#include "../../全局定义/ListHead.h"
#include "../../全局定义/MD5.h"
#include "../../全局定义/HashTable.h"
#include "../../全局定义/SHA1.h"
#include "../../全局定义/MemoryPool.h"

#include "include/Defines.h"
#include "include/TemploryBuffer.h"
#include "include/Exception.h"
#include "include/SyntaxDefines.h"
#include "include/Lexer.h"
#include "include/SyntaxTree.h"
#include "include/Parser.h"

#include "include/ScriptEngine.h"

#endif //PCH_H
