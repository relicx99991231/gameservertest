/*****************************************************************
* File Name		: GameRules_Goods.h
* Description	: 
* Author		: 
* Date			: 2022-04-29 10:00:49
*****************************************************************/
#ifndef GameRules_Goods_H_2022_04_29_10_00_49
#define GameRules_Goods_H_2022_04_29_10_00_49




#define GoodsSupportAffixSize				(128)


//物品配置
typedef struct GoodsConfigure
{
	uint									uKind;												//物品类型
	wchar									sName[GoodsNameLen];								//物品类型名

	uint									uAffixCount;										//支持的词缀数量
	uint									uAffixList[GoodsSupportAffixSize];					//支持的词缀列表（创建物品时使用）
}*PGoodsConfigure;





typedef struct tagGoodsDBInfo
{
	uint									uId;												//物品ID（数据库索引）

	wchar									sName[GoodsNameLen];								//物品名
	uint									uLooksId;											//物品外观
	uint									uIconId;											//物品图标
	uint									uDescId;											//物品描述

	uint									uKind;												//物品类型

	uint64									u64Exps;											//经验

	uint64									u64Level;											//物品等级

	uint									uCmdId;												//触发脚本Id（物品类型必须为道具，0为不触发）
		
	uint									uBaseAffixId;										//基础词缀Id

	uint64									u64CountMax;										//叠加数量限制
}GoodsDBInfo, * PGoodsDBInfo;








typedef struct GoodsGenQualityItem
{
	uint									uAffixRatioMin;								//词缀倍率(基础)
	uint									uAffixRatioMax;								//词缀倍率(基础)

	uint									uWeight;									//权重
	uint									uAffixCount;								//词缀数量
}*PGoodsGenQualityItem;

//物品品质配置
typedef struct GoodsGenEquipConfig
{
	GoodsGenQualityItem						items[GoodsQuality_Max];
}*PGoodsGenEquipConfig;


typedef struct GoodsGenRule
{
	GoodsGenEquipConfig						quality;									//品质配置						
}*PGoodsGenRule;















bool LoadGoodsConfigure(GameGlobalData* pGlobalData);
void UnLoadGoodsConfigure(GameGlobalData* pGlobalData);

bool LoadGoodsDB(GameGlobalData* pGlobalData);
void UnLoadGoodsDB(GameGlobalData* pGlobalData);


bool LoadGoodsGenRule(GameGlobalData* pGlobalData);
void UnLoadGoodsGenRule(GameGlobalData* pGlobalData);



#endif
