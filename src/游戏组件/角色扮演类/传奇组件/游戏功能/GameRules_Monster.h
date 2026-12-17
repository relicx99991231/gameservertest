/*****************************************************************
* File Name		: GameRules_Monster.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 09:59:12
*****************************************************************/
#ifndef GameRules_Monster_H_2022_04_29_09_59_12
#define GameRules_Monster_H_2022_04_29_09_59_12


#define MonDBSize						(10240)
#define MonEventTableSize				(1024)
#define NextMonsSize					10


typedef struct MonDBInfo
{
	uint					uId;						//Id

	uint					uModel;						//模型

	wchar					sName[GameUnitNameLen];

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




//地图刷怪配置
typedef struct SceneMonGenItem
{
	byte					cbValid;

	uint					uMonDBId;									//单位Id

	wchar					sName[GameUnitNameLen];						//单位名（不设置则使用默认怪物名）

	int						nPosX;										//坐标X
	int						nPosY;										//坐标Y
	int						nRange;										//范围  -1为全地图

	uint					uCount;										//数量

	byte					cbSupportCrazy;								//是否支持狂暴

	byte					cbRefreshOnGen;								//是否创建时立即刷新

	uint					uRefreshInterval;							//刷新间隔 0为死亡立即刷新
	uint					uRefreshTimes;								//刷新次数 0为无限制
}*PSceneMonGenItem;

typedef struct SceneMonGenRule
{
	uint					uSceneId;									//地图Id

	uint					uSize;
	PSceneMonGenItem		pItems;
}*PSceneMonGenRule;




bool LoadMonsterDB(GameGlobalData* pGlobalData);
void UnLoadMonsterDB(GameGlobalData* pGlobalData);

bool LoadMonEventTable(GameGlobalData* pGlobalData);
void UnLoadMonEventTable(GameGlobalData* pGlobalData);

bool LoadSceneMonGenRule(GameGlobalData* pGlobalData);
void UnLoadSceneMonGenRule(GameGlobalData* pGlobalData);




#endif
