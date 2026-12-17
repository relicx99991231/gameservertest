/*****************************************************************
* File Name		: GameInterfaces.h
* Description	: 
* Author		: 
* Date			: 2022-01-11 19:23:11
*****************************************************************/
#ifndef GameInterfaces_H_2022_01_11_19_23_11
#define GameInterfaces_H_2022_01_11_19_23_11


interface UnitScriptInterface
{
public:
	virtual void UpdateAttributeValue(int64 n64ValueNew, bool bSet) = 0;
	
};

interface GameRoleInterface
{
public:
	virtual void OnRoleOnline() = 0;
	virtual void OnRoleOffline() = 0;
};



void InitializeScript(
	GameSceneManagerInstance * pSceneManager
	GameUnitManagerInstance * pUnitManager
)
{

}



interface UnitScriptEvents
{
public:
	virtual void OnOnline(UnitScriptInterface *) = 0;
	virtual void OnOffline(UnitScriptInterface *) = 0;

	virtual void OnCommand(UnitScriptInterface *, ushort usMainId, ushort usSubId, pvoid pData, ushort usDataSize) = 0;
	virtual void OnTimer(UnitScriptInterface*, ushort usTimerId) = 0;

};







#endif
