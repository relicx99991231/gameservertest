/*****************************************************************
* File Name		: GameRules_EquipTable.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 10:05:32
*****************************************************************/
#ifndef GameRules_EquipTable_H_2022_04_29_10_05_32
#define GameRules_EquipTable_H_2022_04_29_10_05_32


#define EquipTableSize					(10)





//装备栏配置
typedef struct EquipItemConfig
{
	uint					uPos;										//装备格子索引
	wchar					sName[GoodsNameLen];						//格子名

	uint					uSupportKind;								//支持的物品类型
}*PEquipItemConfig;

typedef struct EquipTable
{
	uint					uId;
	wchar					sName[NameLen];

	uint					uSize;										//大小
	PEquipItemConfig		pItems;										//装备栏列表
}*PEquipTable;



bool LoadEquipTable(GameGlobalData* pGlobalData);
void UnLoadEquipTable(GameGlobalData* pGlobalData);



#endif
