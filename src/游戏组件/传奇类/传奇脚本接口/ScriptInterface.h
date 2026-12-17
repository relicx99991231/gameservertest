/*****************************************************************
* File Name		: ScriptInterface.h
* Description	: 
* Author		: 
* Date			: 2023-06-30 06:38:54
*****************************************************************/
#ifndef ScriptInterface_H_2023_06_30_06_38_54
#define ScriptInterface_H_2023_06_30_06_38_54


class IUnit
{
public:
	virtual uint ScriptGetUnitId() = 0;
	virtual uint ScriptGetUnitKind() = 0;
	virtual pwchar ScriptGetUnitName() = 0;

	virtual uint64 ScriptGetUnitLevel() = 0;
	virtual uint64 ScriptGetUnitExp() = 0;

	virtual void ScriptChangeLevel(int64 n64Level, byte cbSet) = 0;
	virtual void ScriptChangeExp(int64 n64Exp, byte cbSet) = 0;

	virtual void 
};

class IScriptInterface
{
public:
	virtual void MoveTo(IUnit* pUnit, uint uMapId, byte cbRep) = 0;

};




#endif
