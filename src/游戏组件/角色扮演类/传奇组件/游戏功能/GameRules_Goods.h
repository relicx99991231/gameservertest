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
	uint					uKind;										//物品类型
	wchar					sName[GoodsNameLen];						//物品类型名

	uint					uAffixCount;								//支持的词缀数量
	uint					uAffixList[GoodsSupportAffixSize];			//支持的词缀列表（创建物品时使用）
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

	uint									uCmdId;												//触发脚本Id（0为不触发）
	uint									uVariableId;										//变量索引

	uint									uBaseAffixId;										//基础词缀Id

	uint64									u64CountMax;										//叠加数量限制
}GoodsDBInfo, * PGoodsDBInfo;


typedef struct GoodsItemInfo
{
	ListHead								list;

	uint64									u64DropTick;										//掉落在地面上的时间戳（清理物品使用）

	uint									uId;												//物品数据库ID

	uint									uLevel;												//物品等级
	uint									uQuality;											//物品品质

	uint64									u64Count;											//数量

	uint64									u64CreateTime;										//掉落时间
	wchar									sCreateName[GameUnitNameLen];						//创建名
	uint									uCreateMap;											//创建地图

	ushort									usExAffixTypes[GoodsExAffixMax];					//词缀类型
	int64									n64ExAffixValues[GoodsExAffixMax];					//词缀值

	void ToNet(uint uPos, PGoodsItemInfoNet pNetGoods)
	{
		pNetGoods->uPos = uPos;

		pNetGoods->uId = uId;

		pNetGoods->uLevel = uLevel;
		pNetGoods->uQuality = uQuality;

		pNetGoods->u64Count = u64Count;

		pNetGoods->u64CreateTime = u64CreateTime;
		CopyMemory(pNetGoods->sCreateName, sCreateName, sizeof(wchar) * GameUnitNameLen);
		pNetGoods->uCreateMap = uCreateMap;

		CopyMemory(pNetGoods->usExAffixTypes, usExAffixTypes, sizeof(pNetGoods->usExAffixTypes));
		CopyMemory(pNetGoods->n64ExAffixValues, n64ExAffixValues, sizeof(pNetGoods->n64ExAffixValues));
	}
}*PGoodsItemInfo;










//极品配置
typedef struct GoodsJiPinConfig
{
	uint					uAffixRatioMin;								//极品词缀倍率
	uint					uAffixRatioMax;								//极品词缀倍率

	uint					uSupport;
	uint					uExAffixCount[QualityType_Max];				//物品品质对应词缀数量
}*PGoodsJiPinConfig;

typedef struct GoodsExAffixConfig
{
	uint					uExAffixCount[QualityType_Max];
};

typedef struct GoodsGenRule
{
	uint


	GoodsGenAffix			cfgAffixNormal[GoodsKindCountMax];			//普通地图
	GoodsGenAffix			cfgAffixEndlessTower[GoodsKindCountMax];	//无尽塔


}*PGoodsGenRule;















bool LoadGoodsConfigure(GameGlobalData* pGlobalData);
void UnLoadGoodsConfigure(GameGlobalData* pGlobalData);

bool LoadGoodsDB(GameGlobalData* pGlobalData);
void UnLoadGoodsDB(GameGlobalData* pGlobalData);


bool LoadGoodsGenRule(GameGlobalData* pGlobalData);
void UnLoadGoodsGenRule(GameGlobalData* pGlobalData);



#endif
