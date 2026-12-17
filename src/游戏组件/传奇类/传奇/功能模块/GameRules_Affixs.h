/*****************************************************************
* File Name		: GameRules_Affixs.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 09:59:58
*****************************************************************/
#ifndef GameRules_Affixs_H_2022_04_29_09_59_58
#define GameRules_Affixs_H_2022_04_29_09_59_58




#define AffixNameLen						(8)
#define AffixShortNameLen					(8)
#define AffixExValuesMax					(10)

#define AffixItemCount						(16)
#define AffixTableNameLen					NameLen
#define AffixTableSize						(1024)




//词缀配置
typedef struct AffixRule
{
	uint					uType;										//词缀类型

	wchar					sName[AffixNameLen];						//词缀名
	wchar					sShortName[AffixShortNameLen];				//词缀简称 装备名显示用

	int64					n64SingleMin;								//单条最小值
	int64					n64SingleMax;								//单条最大值
	int64					n64TotalMax;								//总最大值 0为无限制

	int64					n64ExValues[AffixExValuesMax];				//扩展值
}*PAffixRule;


//词缀
typedef struct AffixItem
{
	uint					uTypes[AffixItemCount];						//类型列表
	int64					affixs[AffixItemCount];						//值
}*PAffixItem;

//词缀表
typedef struct AffixTable
{
	uint					uId;										//表Id
	wchar					sName[AffixTableNameLen];					//表名

	uint					uSize;										//数量
	PAffixItem				pItems;										//词缀索引数据
}*PAffixTable;





bool LoadAffixRule(GameGlobalData * pGlobalData);
void UnLoadAffixRule(GameGlobalData* pGlobalData);

bool LoadAffixTable(GameGlobalData* pGlobalData);
void UnLoadAffixTable(GameGlobalData* pGlobalData);


#endif
