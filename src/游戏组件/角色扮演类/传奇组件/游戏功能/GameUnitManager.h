/*****************************************************************
* File Name		: GameUnitManager.h
* Description	: 
* Author		: 
* Date			: 2021-09-15 20:17:15
*****************************************************************/
#ifndef GameUnitManager_H_2021_09_15_20_17_15
#define GameUnitManager_H_2021_09_15_20_17_15


typedef HashTable<uint, GameUnit*>		GameUnitMap;

#define GameNPCCountMax						(0x10000)
#define GameMonsterCountMax					(0x80000)


class GameUnitManager
{
private:
	Locker								m_lockerRole;
	Locker								m_lockerMonster;
	Locker								m_lockerNPC;
	Locker								m_lockerIdleMonsters;

	UnitEventContextInfo				m_ctxInfo;

	GameUnitMap							m_mapRoles;
	GameNPC *							m_pNPCs[GameNPCCountMax];
	GameMonster *						m_pMonster[GameMonsterCountMax];

	ListHead							m_lhIdleMonsters;

	Thread *							m_pThread;

public:
	GameUnitManager();
	~GameUnitManager();


public:
	static GameUnitManager* GetInstance();

	bool Initialize();

	bool AddUnit(uint uId, uint uKindId, GameUnit* pUnit);

	GameUnit* FindUnit(int uId, uint uKind);
	GameRole* FindRoleInstance(int uId, bool bCreate = false);

	void PrepareRoleData(GameRole* pRole);

	void OnRoleDataLoadSuccess(uint uRoleId, byte cbNewRole, byte * cbRoleData);
	void OnRoleDataLoadFailure(uint uRoleId);

	void OnRoleDataSaveSuccess(uint uRoleId);
	void OnRoleDataSaveFailure(uint uRoleId);



private:
	void RoleTickEventThread();
};



#endif
