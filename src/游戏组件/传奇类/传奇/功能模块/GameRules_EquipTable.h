/*****************************************************************
* File Name		: GameRules_EquipTable.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 10:05:32
*****************************************************************/
#ifndef GameRules_EquipTable_H_2022_04_29_10_05_32
#define GameRules_EquipTable_H_2022_04_29_10_05_32


#define EquipItemSupportKindsSize				(16)


//装备栏配置
typedef struct EquipItemConfig
{
	uint					uPos;										//装备格子索引
	wchar					sName[GoodsNameLen];						//格子名

	uint					uSupportCount;								//数量
	uint					uSupportKinds[EquipItemSupportKindsSize];	//支持的物品类型
}*PEquipItemConfig;



bool LoadEquipItemConfig(GameGlobalData* pGlobalData);
void UnLoadEquipItemConfig(GameGlobalData* pGlobalData);



#endif
