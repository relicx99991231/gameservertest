/*****************************************************************
* File Name		: GameRules_LevelTable.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 10:07:07
*****************************************************************/
#ifndef GameRules_LevelTable_H_2022_04_29_10_07_07
#define GameRules_LevelTable_H_2022_04_29_10_07_07



#define LevelTableSize					(10)




typedef struct LevelExpSets
{
	uint					uLevel;										//当前等级
	uint64					u64LevelUpExps;								//升级经验（下一级）
	uint					uLevelUpRate;								//升级概率
	uint					uLevelUpRateMax;							//升级最大概率

	uint					uLevelUpFailedExpRatio;						//升级失败经验设置

	uint					uAddRateGoods;								//升级加概率物品
	uint					uAddRateGoodsRate;							//升级加概率物品增加概率
}*PLevelExpSets;

typedef struct LevelTable
{
	uint					uId;
	wchar					sName[NameLen];

	uint					uSize;
	PLevelExpSets			pItems;
}*PLevelTable;

bool LoadLevelTable(GameGlobalData* pGlobalData);
void UnLoadLevelTable(GameGlobalData* pGlobalData);




#endif
