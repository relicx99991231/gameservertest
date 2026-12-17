/*****************************************************************
* File Name		: GameRules_DropTable.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 15:27:22
*****************************************************************/
#ifndef GameRules_DropTable_H_2022_04_29_15_27_22
#define GameRules_DropTable_H_2022_04_29_15_27_22



#define DropItemGoodsCountMax				(100)
#define DropNameLen							NameLen
#define DropChildTableCountMax				(32)
#define DropTableSize						(1024)
#define LevelIncSize						(10)


typedef struct DropItem
{
	byte					cbValid;

	byte					cbOnlyThisDropRate;							//只使用当前概率
	uint					uRate;										//掉落概率

	uint					uCountMin;									//掉落数量最小值 仅对物品属性为可叠加有效
	uint					uCountMax;									//掉落数量最大值

	uint					uTimes;										//计算次数 超过1次则再次根据爆率计算一次掉落

	uint					uGdsListWeight[DropItemGoodsCountMax];		//掉落物品列表权重
	uint					uGdsList[DropItemGoodsCountMax];			//掉落物品列表 只取其1
	uint64					u64GdsCount[DropItemGoodsCountMax];			//掉落物品数量 可堆叠物品数量才有效
}*PDropItem;


typedef struct DropTable
{
	uint					uId;										//爆率Id

	wchar					sName[DropNameLen];							//爆率名

	byte					cbUseQuality;								//使用当前品质
	uint					uQualityWeight[QualityType_Max];			//品质权重

	uint					uCount;										//物品数量
	PDropItem				pItems;										//爆率物品表

	uint					uSubTableId[DropChildTableCountMax];		//子爆率表列表(子爆率表不会再触发下一级爆率)
}*PDropTable;




bool LoadDropTable(GameGlobalData* pGlobalData);
void UnLoadDropTable(GameGlobalData* pGlobalData);



#endif
