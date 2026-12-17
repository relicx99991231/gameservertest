/*****************************************************************
* File Name		: GameStructDefines.h
* Description	: 
* Author		: 
* Date			: 2023-05-09 11:00:22
*****************************************************************/
#ifndef GameStructDefines_H_2023_05_09_11_00_22
#define GameStructDefines_H_2023_05_09_11_00_22


//////////////////////////////////////////////////////////////////////////
//基础结构

typedef struct GameVec2
{
	int											x;
	int											y;
}*PGameVec2;

typedef struct GameVec3
{
	int											x;
	int											y;
	int											z;
}*PGameVec3;

typedef struct GameVec4
{
	int											x;
	int											y;
	int											z;
	int											w;
}*PGameVec4;





//物品数据
typedef struct GoodsItemInfo
{
	uint									uDBId;												//物品数据库ID
	wchar									sName[GoodsNameLen];								//物品名（创建物品时赋予）

	uint64									u64Level;											//物品等级

	uint									uQuality;											//物品品质
	uint									uQualityAffixRatio;									//品质词缀倍率

	uint64									u64Count;											//数量

	uint64									u64CreateTime;										//掉落时间
	wchar									sCreateName[GameUnitNameLen];						//创建名
	uint									uCreateMap;											//创建地图

	ushort									usAffixTypes[GoodsAffixMax];						//词缀类型
	int64									n64AffixValues[GoodsAffixMax];						//词缀值

	void ToNet(uint uPos, PGoodsItemInfoNet pNetGoods)
	{
		pNetGoods->uPos = uPos;

		pNetGoods->uDBId = uDBId;

		CopyMemory(pNetGoods->sName, sName, sizeof(wchar) * GoodsNameLen);

		pNetGoods->u64Level = u64Level;
		pNetGoods->uQuality = uQuality;

		pNetGoods->u64Count = u64Count;

		pNetGoods->u64CreateTime = u64CreateTime;
		CopyMemory(pNetGoods->sCreateName, sCreateName, sizeof(wchar) * GameUnitNameLen);
		pNetGoods->uCreateMap = uCreateMap;

		CopyMemory(pNetGoods->usAffixTypes, usAffixTypes, sizeof(pNetGoods->usAffixTypes));
		CopyMemory(pNetGoods->n64AffixValues, n64AffixValues, sizeof(pNetGoods->n64AffixValues));
	}
}*PGoodsItemInfo;

//掉落物品信息
typedef struct GoodsItem
{
	ListHead								list;

	uint64									u64DropTick;
	uint64									uUniqueId;

	GoodsItemInfo							info;
}*PGoodsItem;




//////////////////////////////////////////////////////////////////////////
//单位数据

//单位Id数据
typedef struct UnitId
{
	uint									uId;									//单位Id
	uint									uKind;									//单位类型

	void ToNet(PUnitIdNet p)
	{
		p->uId = uId;
		p->uKind = uKind;
	}
}*PUnitId;

//单位基础数据
typedef struct UnitBaseInfo
{
	uint									uModelId;								//模型Id

	byte									cbSex;									//性别

	wchar									sName[GameUnitNameLen];					//名字

	void ToNet(PUnitBaseInfoNet p)
	{
		p->uModelId = uModelId;
		p->cbSex = cbSex;
		wcsncpy_s(p->sName, sName, GameUnitNameLen);
	}
}*PUnitBaseInfo;

//单位地图数据
typedef struct UnitSceneInfo
{
	class GameScene *						pScene;
}*PUnitSceneInfo;

typedef struct UnitMapInfo
{
	uint									uHomeSceneId;
	uint									uSceneId;
	uint64									u64RepId;

	void ToNet(PUnitMapInfoNet p)
	{
		p->uSceneId = uSceneId;
		p->u64RepId = u64RepId;
	}
}*PUnitMapInfo;

//单位地图数据
typedef struct UnitPosInfo
{
	uint									uDir;									//方向
	GameVec2								vecPos;									//坐标

	void ToNet(PUnitPosInfoNet p)
	{
		p->uDir = uDir;
		p->vecPos.x = vecPos.x;
		p->vecPos.y = vecPos.y;
	}
}*PUnitPosInfo;

//单位等级数据
typedef struct UnitLevelInfo
{
	uint64									u64Level;								//等级
	uint64									u64Exps;								//经验
	uint64									u64ExpMax;								//最大经验（升级用）

	uint									uLevelAffixId;							//等级词缀表

	void ToNet(PUnitLevelInfoNet p)
	{
		p->u64Level = u64Level;
		p->u64Exps = u64Exps;
		p->u64ExpMax = u64ExpMax;
	}
}*PUnitLevelInfo;

//单位词缀数据
typedef struct UnitAffixs
{
	int64									n64HP;									//生命值
	int64									n64MP;									//魔法值

	int64									n64AffixInfo[Affix_Max];				//所有词缀

	void ToNet(PUnitAffixsNet p)
	{
		p->n64HP = n64HP;
		p->n64MP = n64MP;
		
		for (uint i = 0; i < Affix_Max; i++)
		{
			p->n64AffixInfo[i] = n64AffixInfo[i];
		}
	}
}*PUnitAffixs;


typedef struct UnitGoods
{
	uint									uUnlockBagSize;
	uint									uUnlockStoreSize;

	GoodsItemInfo							equip[UnitEquipSizeMax];
	GoodsItemInfo							bag[UnitBagSizeMax];
	GoodsItemInfo							store[UnitStoreSizeMax];
}*PUnitGoods;







typedef struct EnemyInfo
{
	class GameUnit *						pUnit;
	uint64									u64Damage;
	uint64									u64AttackTick;
}*PEnemyInfo;

typedef struct OwnerInfo
{
	class GameUnit *						pOwner;
	uint64									u64LastAttackTick;
}*POwnerInfo;

typedef struct RefreshInfo
{
	uint									uDBId;										//数据库Id 如果是怪物，则查询怪物数据 如果是NPC则查询NPC数据

	uint									uLeftRefreshTimes;							//剩余刷新次数
	uint									uRefreshInterval;							//刷新间隔
	uint64									u64NextRefreshTick;							//下次刷新时间
}*PRefreshInfo;

typedef struct UnitAILogic
{
	RefreshInfo								refresh;

	OwnerInfo								owner;
	EnemyInfo								enemy;

	UnitAILogic()
	{
		this->Reset();
	}

	void Reset()
	{
		ZeroMemory(&this->refresh, sizeof(this->refresh));

		ZeroMemory(&this->owner, sizeof(this->owner));
		ZeroMemory(&this->enemy, sizeof(this->enemy));
	}

	bool OnRefresh()
	{
		if (this->refresh.uLeftRefreshTimes <= 0) return false;

		if (this->refresh.u64NextRefreshTick > GetTickCount64R()) return false;

		this->refresh.uLeftRefreshTimes--;

		return true;
	}

	void OnDeath()
	{
		this->refresh.u64NextRefreshTick = GetTickCount64R() + this->refresh.uRefreshInterval;
	}
}*PUnitAILogic;




//单位变量
typedef struct UnitVariables
{
#define UnitNumberVariableCount				(100)
#define UnitStringVariableCount				(100)
	int64									n64Numbers[UnitNumberVariableCount];

	wchar									sString[UnitStringVariableCount];
}*PUnitVariables;





//单位生成信息
typedef struct UnitBuildInfo
{
	//基础信息
	UnitId									id;										//Id
	UnitBaseInfo							base;									//基础信息

	UnitMapInfo								map;									//地图信息
	UnitPosInfo								pos;									//坐标信息

	UnitLevelInfo							level;									//等级数据

	UnitGoods								goods;									//物品信息

	//UnitSkills							skills;									//技能信息

	UnitAILogic								ai;
}*PUnitBuildInfo;








typedef struct GameController
{
	UnitId									id;
	ushort									usChairId;
	ConnInfo								conn;

	bool IsOnline() { return id.uId != 0 ? true : false; }
	ushort GetChairId() { return usChairId; }
	PConnInfo GetConnInfo() { return &conn; }
}*PGameController;




//////////////////////////////////////////////////////////////////////////
//角色数据
typedef struct RoleGameData
{
	UnitId									id;
	UnitBaseInfo							base;
	UnitMapInfo								map;
	UnitPosInfo								pos;
	UnitLevelInfo							level;
	UnitGoods								goods;
	
	uint64									u64CreateDate;							//创建日期
	uint64									u64TotalOnlineTime;						//总在线时长
}*PRoleGameData;

















typedef struct SceneObjectList
{
	ListHead								listunits;
	ListHead								listgoods;
}*PSceneObjectList;

typedef HashTable<uint64, PListHead>		SceneObjectListMap;











//////////////////////////////////////////////////////////////////////////
//游戏命令

//单位离开
typedef struct GameCommandRoleLeave
{
	UnitId									id;										//单位Id
}*PGameCommandRoleLeave;





#endif
