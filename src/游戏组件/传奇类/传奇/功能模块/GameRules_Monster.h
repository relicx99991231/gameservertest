/*****************************************************************
* File Name		: GameRules_Monster.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 09:59:12
*****************************************************************/
#ifndef GameRules_Monster_H_2022_04_29_09_59_12
#define GameRules_Monster_H_2022_04_29_09_59_12


#define MonDBSize						(100000)
#define MonEventTableSize				(100000)
#define NextMonsSize					10


typedef struct MonDBInfo
{
	uint					uId;						//Id

	UnitBaseInfo			base;						//基础信息

	uint					uEventId;					//怪物事件Id
	uint64					u64Level;					//怪物等级
	uint					uAffixId;					//词缀Id
}*PMonDBInfo;

typedef struct MonsterDB
{
	MonDBInfo				dbs[MonDBSize];
}*PMonsterDB;



//怪物创建
typedef struct MonRefreshEvent
{
}*PMonRefreshEvent;

//怪物被攻击
typedef struct MonAttackedEvent
{
	//被攻击
	uint					uDropTableHitRate;							//触发概率
	uint					uDropTableId;								//被攻击时触发爆率表
}*PMonAttackedEvent;

//怪物死亡
typedef struct MonDeathEvent
{
	uint					uDropTableId;								//爆率表Id
	
	uint					uNextMonId[NextMonsSize];					//死亡出现新怪物Id列表
	uint					uNextMonWeight[NextMonsSize];				//死亡出现新怪物权重
}*PMonDeathEvent;

//怪物配置
typedef struct MonEventTable
{
	uint					uId;

	MonRefreshEvent			refresh;
	MonAttackedEvent		attacked;
	MonDeathEvent			death;
}*PMonEventTable;








bool LoadMonsterDB(GameGlobalData* pGlobalData);
void UnLoadMonsterDB(GameGlobalData* pGlobalData);

bool LoadMonEventTable(GameGlobalData* pGlobalData);
void UnLoadMonEventTable(GameGlobalData* pGlobalData);






#endif
