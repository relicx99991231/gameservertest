/*****************************************************************
* File Name		: Script.h
* Description	: 
* Author		: 
* Date			: 2023-04-20 04:25:04
*****************************************************************/
#ifndef Script_H_2023_04_20_04_25_04
#define Script_H_2023_04_20_04_25_04


//生成一个C语言解释器
void* CreateScriptEngine();

//销毁C语言解释器
void DestroyScriptEngine(void* pScriptEngine);

//初始化C语言解释器
void InitScriptEngine(void* pScriptEngine);

//执行脚本
void ExecuteScript(void* pScriptEngine, const char* szScript);

//执行脚本文件
void ExecuteScriptFile(void* pScriptEngine, const char* szScriptFile);

//注册脚本函数
void RegisterScriptFunc(void* pScriptEngine, const char* szFuncName, void* pFunc);





#endif
