/*****************************************************************
* File Name		: ScriptEngine.h
* Description	: 
* Author		: 
* Date			: 2021-09-09 11:58:18
*****************************************************************/
#ifndef ScriptEngine_H_2021_09_09_11_58_18
#define ScriptEngine_H_2021_09_09_11_58_18


typedef void (*LPFN_ScriptEvent)(
	pvoid pParam1,
	pvoid pParam2,
	pvoid pParam3,
	pvoid pParam4,
	pvoid pParam5,
	pvoid pParam6,
	pvoid pParam7,
	pvoid pParam8,
	pvoid pParam9,
	pvoid pParam10);

#define ScriptEventCountMax				(4096)


enum ScriptEventId
{
	ScriptEventId_Invalid				= 0,
	ScriptEventId_OnGameInit,												//游戏初始化
	ScriptEventId_OnGameStart,												//游戏开始

	ScriptEventId_OnRoleOnline,												//角色上线
	ScriptEventId_OnRoleOffline,											//角色下线

	ScriptEventId_OnRoleEnterMap,											//角色进入地图
	ScriptEventId_OnRoleLeaveMap,											//角色离开地图

	ScriptEventId_OnRoleUseGoods,											//角色使用物品
	ScriptEventId_OnRolePickGoods,											//角色拾取物品
	ScriptEventId_OnRoleDropGoods,											//角色丢弃物品

	ScriptEventId_Max
};



class ScriptEngine
{
private:
	LPFN_ScriptEvent							m_ScriptEvents[ScriptEventId_Max];

public:
	ScriptEngine();
	~ScriptEngine();

	bool Initialize();

	bool BindScriptEvent(uint uId, LPFN_ScriptEvent pfnEvent)
	{
		if (uId <= 0 || uId >= ScriptEventId_Max)
		{
			ErrorLog("绑定脚本事件失败，事件ID无效，事件ID：%d", uId);
			return false;
		}

		if (this->m_ScriptEvents[uId] != NULL)
		{
			ErrorLog("绑定脚本事件失败，事件ID重复，事件ID：%d", uId);
			return false;
		}

		this->m_ScriptEvents[uId] = pfnEvent;
	}

	bool CallEvent(uint uId)
	{

	}





	bool RegisterScriptFunction(wchar* sFuncName, LPFN_ScriptFunction pfnFunction)
	{
		auto iter = this->m_mapScriptFunction.find(sFuncName);

		if (iter != this->m_mapScriptFunction.end())
		{
			ErrorLog("注册脚本函数失败，函数名重复，函数名：%s", sFuncName);
			return false;
		}

		this->m_mapScriptFunction[sFuncName] = pfnFunction;
	}

	bool ExecuteScript(uint uId);
	bool ExecuteScript(wchar* sFun);
};







#endif
