/*****************************************************************
* File Name		: ScriptEngine.h
* Description	: 
* Author		: 
* Date			: 2021-09-09 11:58:18
*****************************************************************/
#ifndef ScriptEngine_H_2021_09_09_11_58_18
#define ScriptEngine_H_2021_09_09_11_58_18





class ScriptEngine
{
public:
	ScriptEngine();
	~ScriptEngine();

	bool Initialize();

	bool ExecuteScript(uint uId);
	bool ExecuteScript(wchar* sFun);
};







#endif
