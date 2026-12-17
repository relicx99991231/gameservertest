/*****************************************************************
* File Name		: GameUnitManager.h
* Description	: 
* Author		: 
* Date			: 2021-09-15 20:17:15
*****************************************************************/
#ifndef GameUnitManager_H_2021_09_15_20_17_15
#define GameUnitManager_H_2021_09_15_20_17_15


typedef HashTable<uint64, GameUnit*>			GameUnitMap;
//typedef std::map<uint64, GameUnit*>			GameUnitMap;

//#define GameNPCCountMax						(0x10000)
//#define GameMonsterCountMax					(0x80000)


class GameUnitManager
{
private:
	Locker								m_locker;

	GameUnitMap							m_mapUnits;

public:
	GameUnitManager();
	~GameUnitManager();


public:
	static GameUnitManager* GetInstance();

	bool Initialize();

	void BindUnit(uint uId, uint uKindId, GameUnit* pUnit);
	void UnBindUnit(uint uId, uint uKindId);

	GameUnit* FindUnit(uint uId, uint uKind);
};



#endif
