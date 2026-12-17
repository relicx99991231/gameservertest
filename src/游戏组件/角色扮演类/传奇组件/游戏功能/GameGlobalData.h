/*****************************************************************
* File Name		: GameGlobalData.h
* Description	: 
* Author		: 
* Date			: 2021-10-30 22:32:59
*****************************************************************/
#ifndef GameGlobalData_H_2021_10_30_22_32_59
#define GameGlobalData_H_2021_10_30_22_32_59


class GameGlobalData;

#include "GameRules_Affixs.h"
#include "GameRules_Goods.h"
#include "GameRules_Scene.h"
#include "GameRules_LevelTable.h"
#include "GameRules_EquipTable.h"
#include "GameRules_DropTable.h"
#include "GameRules_Monster.h"
#include "GameRules_RoleGen.h"
#include "GameRules_NPC.h"
#include "GameRules_GlobalConstants.h"










/*

UIConfig
<UIConfigs>
    
</UIConfig>








GameAffixConfig
<Root>
	<GoodsGlobalAffix>
		<Item kind="1" name="武器" affixs="5|6|13|15|17|18|25|27|28|100|101|102|103|104|105|106|107|108|109|110|111|112|" />
		<Item kind="2" name="衣服" affixs="" />
		<Item kind="3" name="头盔" affixs="" />
		<Item kind="4" name="项链" affixs="" />
		<Item kind="5" name="手镯" affixs="" />
		<Item kind="6" name="戒指" affixs="" />
		<Item kind="81" name="矿石" affixs="" />
		<Item kind="82" name="药材" affixs="" />
	</GoodsGlobalAffix>
	<AffixList>
		<Item type="1" name="生命值" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="2" name="生命值%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="3" name="魔法值" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="4" name="魔法值%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="5" name="物理攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="6" name="物理攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="7" name="魔法攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="8" name="魔法攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="9" name="物理防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="10" name="物理防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="11" name="魔法防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="12" name="魔法防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="13" name="暴击概率(物)" singlemin="0" singlemax="1000" totalmax="100" overflowconvert0="100" overflowconvert1="0" />
		<Item type="14" name="暴击概率(魔)" singlemin="0" singlemax="1000" totalmax="100" overflowconvert0="100" overflowconvert1="0" />
		<Item type="15" name="命中值" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="16" name="闪避值" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="17" name="物理防御穿透" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="18" name="物理防御穿透%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="19" name="魔法防御穿透" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="20" name="魔法防御穿透%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="21" name="物理伤害吸收" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="22" name="物理伤害吸收%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="23" name="魔法伤害吸收" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="24" name="魔法伤害吸收%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="25" name="物理吸血" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="26" name="魔法吸血" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="27" name="真实伤害" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="28" name="真实伤害%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="50" name="金系攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="51" name="金系攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="52" name="金系防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="53" name="金系防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="54" name="木系攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="55" name="木系攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="56" name="木系防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="57" name="木系防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="58" name="水系攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="59" name="水系攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="60" name="水系防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="61" name="水系防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="62" name="火系攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="63" name="火系攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="64" name="火系防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="65" name="火系防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="66" name="土系攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="67" name="土系攻击%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="68" name="土系防御" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="69" name="土系防御%" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="100" name="虚弱概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="101" name="中毒概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="102" name="多次伤害" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="103" name="急速攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="104" name="麻痹概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="105" name="防麻概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="106" name="无敌概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="107" name="重生概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="108" name="爆率概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="109" name="鞭尸概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="110" name="秒杀概率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="111" name="生命回复" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="112" name="护盾倍率" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
		<Item type="113" name="散射攻击" singlemin="0" singlemax="1000" totalmax="0" overflowconvert0="100" overflowconvert1="0" />
	</AffixList>
</Root>


<Root>
	<EquipConfig id="" name="" size="">
		<Item pos="0" name="武器" kinds="1" />
		<Item pos="1" name="衣服" kinds="2" />
		<Item pos="2" name="头盔" kinds="3" />
		<Item pos="3" name="项链" kinds="4" />
		<Item pos="4" name="手镯（左）" kinds="5" />
		<Item pos="5" name="手镯（右）" kinds="5" />
		<Item pos="6" name="戒指（左）" kinds="6" />
		<Item pos="7" name="戒指（右）" kinds="6" />
	</EquipConfig>
</Root>

<LevelConfig id="1">
	<Item lv="1" exp="100" rate="100" ratemax="100" lvfailedexpratio="80" goods="1" goodsratio="10" />
</LevelConfig>

<UnitConfig>
	<RoleConfig>
		<Unit id="1" defname="" deflooks="" affixs="" />

	<MonsterConfig>
	<NPCConfig>


GameUnitConfig
<Root>
	<Unit looksman="" lookswoman="" levelaffixid="" equipid="" bagitemcount="" skillitemcount="" scanrange="" />
</Root>



GoodsDB
<Root>
	<Items useminmax="0">
		<Item id="1" kind="2" name="" looks="" icon="" desc="" cmd="" variableid="" countmax="" />
	<Items>
</Root>

UnitDB
<Root>
	<Item id="1" kind="1" name="" looks="" desc="" defaultaffix="1|10000|2|100000" />
</Root>


UnitLevelConfig
<Root>
	<Item level="1" affixs="" />
</Root>








/*

GlobalVariables.xml
<Root>
	<User>
		<Var name="修为等级" vartype="number" varindex="1" min="1" max="1000" />
	</User>
	<Global>
	</Global>
</Root>

GlobalConfigSearchTable.xml
<Root>
	<Config kind="1" name="修真等级">
		<Item index="1" desc="炼气•初期" icon="xxx_01" />
		<Item index="2" desc="炼气•中期" icon="xxx_02" />
		<Item index="3" desc="炼气•后期" icon="xxx_03" />
		<Item index="4" desc="炼气•巅峰" icon="xxx_04" />
	</Config>
</Root>


GlobalAffixsConfig.xml
<Root>
	<Affix kind="1" maxcount="100">
		<Item index="1" affixs="1|100|2|100|" />
		<Item index="2" affixs="1|200|2|200|" />
		<Item index="3" affixs="1|300|2|300|" />
		<Item index="4" affixs="1|400|2|400|" />
	</Affix>
	<Affix kind="2" maxcount="100">
		<Item index="1" affixs="1|100|2|100|" />
		<Item index="2" affixs="1|200|2|200|" />
		<Item index="3" affixs="1|300|2|300|" />
		<Item index="4" affixs="1|400|2|400|" />
	</Affix>
</Root>

GameGlobalData.GetAffix(kind, index)
{
	return PUnitExtendAffixItem;
}


 */








//爆率列表
//<Item rate="50" goods="" count="" />
/*

1 UR
10 SSR
100 SR
1000 R
5000 N

1/50 无尽之刃
1/30 {
1 无尽之刃
}

<DropTable id="1" name="普通地图_装备_普通怪" quality="0|0|0|0|0|" itemscount="10" subtable="">
	<Item rate="50" times="" countmin="" countmax="" gds="100|1|150|2|" />
	<Item rate="5" times="" countmin="" countmax="" gds="100|1|150|2|" />
</DropTable>
<DropTable id="1" name="普通地图_材料_普通怪" quality="0|0|0|0|0|" childs="10">
	<Item rate="50" times="" countmin="" countmax="" gds="100|1|150|2|" />
	<Item rate="5" times="" countmin="" countmax="" gds="100|1|150|2|" />
</DropTable>

*/




class GameGlobalData
{
public:
	//词缀相关
	AffixRule								m_AffixRule[Affix_Max];						//词缀配置
	AffixTable								m_AffixTable[AffixTableSize];				//词缀表

	//物品相关
	GoodsConfigure							m_GoodsConfigure[GoodsKindMax];				//物品配置
	GoodsGenRule							m_GoodsGenRule;								//物品创建规则
	GoodsDBInfo								m_GoodsDB[GoodsDBSize];

	//地图相关
	SceneConfig								m_SceneConfig[GameSceneIdMax];
	SceneBlockInfo							m_SceneBlockInfo[GameSceneBlockSize];

	//装备栏表
	EquipTable								m_EquipTable[EquipTableSize];				//装备栏表

	//等级表
	LevelTable								m_LevelTable[LevelTableSize];				//等级表

	//爆率列表
	DropTable								m_DropTable[DropTableSize];

	//怪物相关
	MonsterDB								m_MonsterDB;								//怪物数据库
	MonEventTable							m_MonEventTable[MonEventTableSize];			//怪物游戏规则
	SceneMonGenRule							m_SceneMonGenRule[GameSceneIdMax];		//怪物创建规则

	//NPC相关
	SceneNPCGenRule							m_SceneNPCGenRule[GameSceneIdMax];

	//角色相关
	RoleGenRule								m_RoleGenRule;

	//全局常量配置
	GlobalConstants							m_GlobalConstants;

public:
	GameGlobalData();
	~GameGlobalData();

public:
	static GameGlobalData* GetInstance();

	bool Initialize();
	void UnInitialize();

	//词缀接口
	PAffixRule GetAffixRule(uint uId);
	PAffixTable GetAffixTable(uint uTableId);
	PAffixItem GetAffix(uint uTableId, uint uIndex);
	bool GetAffix(uint uTableId, uint uIndex, int64 n64Affixs[Affix_Max]);


	//物品接口
	PGoodsConfigure GetGoodsConfigure(uint uKind);
	PGoodsGenAffix GetGoodsGenAffixNormal(uint uKindId);
	PGoodsGenAffix GetGoodsGenAffixEndlessTower(uint uKindId);
	PGoodsDBInfo GetGoodsDBInfo(uint uId);

	void MakeGoods(PGoodsItemInfo pGdsInfo, uint uGoodsId, uint64 u64Count, uint uLevel, uint uQuality);
	void MakeGoodsBaseAffix(PGoodsItemInfo pGdsInfo, bool bReBuild);
	void MakeGoodsExAffix(PGoodsItemInfo pGdsInfo, byte* cbLocked);
	void MakeDropGoods(PGoodsItemInfo pGdsInfo, uint uGoodsId, uint64 u64Count, PDropTable pDropTableQuality, PDropTable pDropTableLevel, uint uLevelBase);


	//地图接口
	PSceneConfig GetSceneConfig(uint uSceneId);
	PSceneBlockInfo GetSceneBlockInfo(uint uResId);


	//装备栏表
	PEquipTable GetEquipTable(uint uTableId);


	//等级表
	PLevelTable GetLevelTable(uint uTableId);


	//爆率表
	PDropTable GetDropTable(uint uTableId);
	void GetDropGoodsId(PDropItem pDropItem, uint& uGdsId, uint64& u64GdsCount);
	

	//怪物相关
	PMonDBInfo GetMonsterDBInfo(uint uId);
	PMonEventTable GetMonEventTable(uint uId);
	PSceneMonGenRule GetSceneMonGenRule(uint uId);

	//NPC相关
	PSceneNPCGenRule GetSceneNPCGenRule(uint uId);

	//角色相关
	PRoleGenRule GetRoleGenRule() { return &this->m_RoleGenRule; }

	//全局常量
	PGlobalConstants GetGlobalConstants() { return &this->m_GlobalConstants; }
};

#endif
