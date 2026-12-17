/*****************************************************************
* File Name		: GameCMDDefines.h
* Description	: 
* Author		: 
* Date			: 2023-05-05 08:44:03
*****************************************************************/
#ifndef GameCMDDefines_H_2023_05_05_08_44_03
#define GameCMDDefines_H_2023_05_05_08_44_03




#pragma pack(push, 1)

//基础定义
#define GameNameLen							(32)											   //
#define GameNoticeLen						(128)											   //


//通知消息标记
#define NoticeFlag_Normal					(0x0000)											//普通消息
#define NoticeFlag_System					(0x0001)											//系统消息
#define NoticeFlag_Quit						(0x0002)											//退出游戏

#define NoticeFlag_Alert					(0x0010)											//弹窗消息
#define NoticeFlag_Chat						(0x0020)											//聊天消息
#define NoticeFlag_Float					(0x0030)											//飘动消息

#define NoticeFlag_Roll						(0x0100)											//滚动消息







//////////////////////////////////////////////////////////////////////////
//物品相关
#define GoodsDBSize							(200000)
#define GoodsNameLen						GameNameLen
#define GoodsAffixMax						(40)												//附加词缀数量

#define GoodsKindMax						(512)

#define IsValidGoodsId(x)					(((x) > 0) && ((x) <= GoodsDBSize))					//物品ID是否有效
#define IsValidGoodsKind(x)					(((x) > 0) && ((x) <= GoodsKindMax))				//物品类型是否有效

#define GoodsPosEquipRangeMin				(0)
#define GoodsPosEquipRangeMax				(100)

#define GoodsPosBagRangeMin					(1000)
#define GoodsPosBagRangeMax					(2000)

#define GoodsPosStoreRangeMin				(100000)
#define GoodsPosStoreRangeMax				(101000)




//////////////////////////////////////////////////////////////////////////
//单位相关

#define GameUnitNameLen						GameNameLen											//单位名长度
#define GameMapNameLen						GameNameLen											//游戏地图名
#define GameRoleCountMax					(2)													//角色最大数量


#define UnitEquipSizeMax					(30)
#define UnitBagSizeMax						(200)
#define UnitStoreSizeMax					(400)
#define UnitSkillSizeMax					(20)

//////////////////////////////////////////////////////////////////////////

enum GoodsKind
{
	GoodsKind_WuQi,									//武器
	GoodsKind_YiFu,									//衣服
	GoodsKind_TouKui,								//头盔
	GoodsKind_XiangLian,							//项链
	GoodsKind_ShouZhuo,								//手镯
	GoodsKind_JieZhi,								//戒指

	GoodsKind_HuoBi = 100,							//货币
	GoodsKind_CaiLiao,								//材料
	GoodsKind_DaoJu,								//道具
	GoodsKind_Max
};

enum GoodsQuality
{
	GoodsQuality_LieZhi,							//劣质（灰色）（词缀条数0 ）（属性倍率50%）
	GoodsQuality_PuTong,							//普通（白色）（词缀条数0 ）（属性倍率100%）
	GoodsQuality_JingLiang,							//精良（绿色）（词缀条数3 ）（属性倍率150%）
	GoodsQuality_XiYou,								//稀有（蓝色）（词缀条数5 ）（属性倍率225%）
	GoodsQuality_ZhuoYue,							//卓越（紫色）（词缀条数8 ）（属性倍率337%）
	GoodsQuality_WanMei,							//完美（粉色）（词缀条数12）（属性倍率506%）
	GoodsQuality_ShiShi,							//史诗（橙色）（词缀条数17）（属性倍率760%）
	GoodsQuality_ChuanShuo,							//传说（红色）（词缀条数23）（属性倍率1140%）
	GoodsQuality_HongHuang,							//洪荒（铜色）（词缀条数30）（属性倍率1708%）
	GoodsQuality_HunDun,							//混沌（黑色）（词缀条数40）（属性倍率2562%）
	GoodsQuality_Max
};


enum UnitKind
{
	UnitKind_Monster						= 0x0001,
	UnitKind_NPC							= 0x0002,
	UnitKind_Role							= 0x0004,
	UnitKind_Slave							= 0x0008,

	UnitKind_TransDoor						= 0x0010,					//传送门
};

enum UnitActionState
{
	UnitActionState_Idle,							//空闲
	UnitActionState_Move,							//移动
	UnitActionState_Attack,							//攻击
	UnitActionState_Skill,							//使用技能
	UnitActionState_Dead,							//死亡动作
	UnitActionState_Revive,							//复活动作
	UnitActionState_BeAttack,						//被攻击
};




enum Directions
{
	Direction_T								= 0x00,								//top
	Direction_RT							= 0x01,								//righttop
	Direction_R								= 0x02,								//right
	Direction_RB							= 0x03,								//rightbottom
	Direction_B								= 0x04,								//bottom
	Direction_LB							= 0x05,								//leftbottom
	Direction_L								= 0x06,								//left
	Direction_LT							= 0x07,								//lefttop
	Direction_Max
};

enum MoveTypes
{
	MoveType_Walk							= 0x01,								//走动（半速）
	MoveType_Run							= 0x02,								//跑步（全速）
	MoveType_Fly							= 0x03,								//飞行（？？）
};

enum AffixType
{
	Affix_None								= 0,


	Affix_HP,																	//生命值
	Affix_MP,																	//魔法值
	Affix_DC,																	//物理攻击
	Affix_MC,																	//魔法攻击
	Affix_AC,																	//物理防御
	Affix_MAC,																	//魔法防御

	Affix_ScanRange,															//扫描范围
	Affix_AttackRange,															//攻击范围
	Affix_AttackSpeed,															//攻击速度
	Affix_SkillSpeed,															//技能速度
	Affix_MoveSpeed,															//移动速度

	Affix_HPRatio,																//生命值倍率
	Affix_MPRatio,																//魔法值倍率
	Affix_DCRatio,																//物理攻击倍率
	Affix_MCRatio,																//魔法攻击倍率
	Affix_ACRatio,																//物理防御倍率
	Affix_MACRatio,																//魔法防御倍率
	
	
	Affix_PhysicCritRate,														//物理暴击概率（超过部分转化为伤害倍率，默认100%）
	Affix_MagicCritRate,														//魔法暴击概率（超过部分转化为伤害倍率，默认100%）

	Affix_HitValue,																//命中值
	Affix_EvadeValue,															//闪避值 计算方式为 攻击者命中 - 目标玩家闪避，如果 > 0，那么直接命中，如果 < 0，那么躲避概率为 |差值|/1000

	Affix_PhysicPenetrateRatio,													//物理防御穿透% 最大值为XX% 超过部分，每增加10% 最大值增长1%
	Affix_MagicPenetrateRatio,													//魔法防御穿透% 最大值为XX% 超过部分，每增加10% 最大值增长1%

	Affix_PhysicDrainRatio,														//物理伤害吸收% 最大值为XX% 超过部分，每增加10% 最大值增长1%
	Affix_MagicDrainRatio,														//魔法伤害吸收% 最大值为XX% 超过部分，每增加10% 最大值增长1%

	Affix_PhysicVampireRatio,													//物理吸血% 最大值为XX% 超过部分，每增加10% 最大值增长1%
	Affix_MagicVampireRatio,													//魔法吸血% 最大值为XX% 超过部分，每增加10% 最大值增长1%

	//以上为基础数据

	//以下为特殊效果数据
	Affix_Sep								= 30,								//分割线---------------------------

	Affix_BaoLvValue,															//幸运 爆率数值 增加一定倍率的爆率 单条属性最高30% （总倍率无上限）
	Affix_BianShiValue,															//鞭尸 鞭尸数值 当怪物死亡时有概率触发鞭尸1次 单条属性最高10% （总概率最高100% ，超过部分转化为次数）
	Affix_MiaoShaValue,															//秒杀 秒杀数值 每次攻击怪物，有1%概率秒杀怪物(1 + 数值点/1000)%的生命值，最高80%，低于20%无法秒杀。
	Affix_HPHuiFuValue,															//治疗 回复数值 每隔60秒，回复(1 + 数值点/1000)%的生命值。
	Affix_JiPinValue,															//极品 极品数值 增加出现极品的概率
	Affix_MaBiValue,															//麻痹 麻痹数值 ex0 麻痹时间
	Affix_FangMaValue,															//防麻 防麻数值 计算方式为 攻击者麻痹 - 目标玩家防麻，如果 > 0，那么计算概率 数值/1000
	Affix_FuHuoValue,															//复活 复活数值 ex0
	Affix_FangFuHuoValue,														//防复 防复数值 计算方式为 攻击者防复-目标玩家复活，如果 < 0，则计算玩家复活概率，概率为|数值|/1000， 如果大于等于0则目标不能复活


	/*
	 * 属性计算：
	 *		系统常量：
	 *			无敌：
	 *				无敌概率最大 100%
	 *				无敌基础时间 1S
	 *				无敌最大时间 -1
	 *				超过部分转化时间率% 0% 100%
	 * 
	 *			多次攻击：
	 *				多次攻击概率最大 100%
	 *				多次攻击次数基础 1
	 *				多次攻击次数最大 -1
	 *				超过部分转化次数率% 0% 100%
	 *			
	 *			...以此类推
	 * 
	 * 
	 *     <!-- 中毒-防毒则为具体中毒值 ex0基础时间 ex1溢出转换时间率 ex2减治疗率 ex3每秒减血率 -->
			<Affix type="41" name="中毒数值" shortname="毒素" singlemin="1" singlemax="100" totalmax="1000" ex="1000|100|900|1|" />
			<Affix type="102" name="防毒数值" shortname="防毒" singlemin="1" singlemax="100" totalmax="1000" ex="" />
			<!-- 麻痹-防麻则为具体麻痹值 ex0基础时间 ex1溢出转换时间率 -->
			<Affix type="103" name="麻痹数值" shortname="麻痹" singlemin="1" singlemax="100" totalmax="500" ex="1000|100|" />
			<Affix type="104" name="防麻数值" shortname="防麻" singlemin="1" singlemax="100" totalmax="500" ex="" />
			<!-- 复活-防复则为具体复活值 ex0基础回复生命率 ex1溢出转换回复生命率 ex2冷却时间 -->
			<Affix type="105" name="复活数值" shortname="复活" singlemin="1" singlemax="100" totalmax="1000" ex="100|1|60000|" />
			<Affix type="106" name="防复数值" shortname="防复" singlemin="1" singlemax="100" totalmax="1000" ex="" />
	 */
	
	Affix_Max								= 40,								//暂时只支持这么多
};


enum EffectType
{
	Effect_IncDecHPImm,															//立即增加/减少血量
	Effect_IncDecMPImm,															//立即增加/减少魔法

	Effect_IncDecHPDuration,													//持续性增加/减少血量
	Effect_IncDecMPDuration,													//持续性增加/减少魔法
	
	Effect_PhysicDamage,
	Effect_MagicDamage,

	Effect_Shield,																//护盾（效果为显示一个护盾）
	
	Effect_God,
};













//////////////////////////////////////////////////////////////////////////
/// 基础结构
typedef struct GameVec2Net
{
	int										x;
	int										y;
}*PGameVec2Net;

typedef struct GameVec3Net
{
	int										x;
	int										y;
	int										z;
}*PGameVec3Net;

typedef struct GameVec4Net
{
	int										x;
	int										y;
	int										z;
	int										w;
}*PGameVec4Net;




typedef struct GoodsItemInfoNet
{
	uint									uPos;												//0-1000为装备位置 1000-10000为装备栏 10000-100000为仓库

	uint									uDBId;												//物品数据库ID
	wchar									sName[GoodsNameLen];								//物品名

	uint64									u64Level;											//物品等级
	uint									uQuality;											//物品品质
	uint									uQualityAffixRatio;									//品质词缀倍率

	uint64									u64Count;											//数量

	uint64									u64CreateTime;										//物品创建时间
	wchar									sCreateName[GameUnitNameLen];						//物品创建归属名
	uint									uCreateMap;											//物品创建地图

	ushort									usAffixTypes[GoodsAffixMax];						//词缀类型
	int64									n64AffixValues[GoodsAffixMax];						//词缀值
}*PGoodsItemInfoNet;


typedef struct UnitIdNet
{
	uint									uId;
	uint									uKind;
}*PUnitIdNet;

typedef struct UnitBaseInfoNet
{
	uint									uModelId;

	byte									cbSex;

	wchar									sName[GameUnitNameLen];
}*PUnitBaseInfoNet;

typedef struct UnitHPMPInfoNet
{
	int64									n64HP;
	int64									n64HPMax;

	int64									n64MP;
	int64									n64MPMax;
}*PUnitHPMPInfoNet;

typedef struct UnitLevelInfoNet
{
	uint64									u64Level;
	uint64									u64Exps;
	uint64									u64ExpMax;
}*PUnitLevelInfoNet;

typedef struct UnitMapInfoNet
{
	uint									uSceneId;
	uint64									u64RepId;
}*PUnitMapInfoNet;

typedef struct UnitPosInfoNet
{
	uint									uDir;
	GameVec2Net								vecPos; 
}*PUnitPosInfoNet;

typedef struct UnitAffixsNet
{
	int64									n64HP;
	int64									n64MP;

	int64									n64AffixInfo[Affix_Max];
}*PUnitAffixsNet;

typedef struct UnitSkillTargetInfoNet
{
	UnitIdNet								idTarget;

	int64									n64HPDamage;				//为负为加血？这一条是否需要？
	int64									n64HPCurrent;				//当前血量

	byte									cbMiss;
	byte									cbCrit;

	byte									cbDie;
}*PUnitSkillTargetInfoNet;



typedef struct GameCommandNet
{
#define GameCommandLen				(16)
#define GameCommandArgsCount		(5)
	wchar									sCmd[GameCommandLen];
}*PGameCommandNet;



#pragma pack()






#endif
