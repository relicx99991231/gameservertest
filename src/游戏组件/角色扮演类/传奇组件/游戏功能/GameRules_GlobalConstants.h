/*****************************************************************
* File Name		: GameRules_GlobalConstants.h
* Description	: 
* Author		: 
* Date			: 2022-04-30 17:59:43
*****************************************************************/
#ifndef GameRules_GlobalConstants_H_2022_04_30_17_59_43
#define GameRules_GlobalConstants_H_2022_04_30_17_59_43

typedef struct ConstantMemory
{
	uint					uRoleCount;									//角色数量
}*PConstantMemory;

typedef struct ConstantScene
{
	uint					uSceneThreadNormalCount;					//场景线程数量
	uint					uSceneThreadGroupCount;						//场景线程数量

	uint					uNewRoleScene[10];							//新角色主场景（当新创建角色时，从列表内随机选择一个）
}*PConstantScene;

typedef struct ConstantAI
{
	uint					uHardToMoveTime;							//无法移动到目标时瞬移时间
}*PConstantAI;

/*
 * 角色如果死亡，判断是否拥有游戏时间，如果有，则等待复活，如果没有，则回到主城
 * 
 */
typedef struct ConstantFight
{
	uint					nAttackMinRange;							//攻击下限

	uint					uRoleAliveTime;								//角色复活时间
	uint					uClearDeathMonTime;							//清空死亡怪物时间
}*PConstantFight;

typedef struct ConstantUnit
{
	//以下用于客户端显示外观用
	uint					uWeaponGoodsPos;							//武器物品类型
	uint					uClothGoodsPos;								//衣服物品类型
	uint					uBagGoodsPos;								//背包物品类型


}*PConstantUnit;


typedef struct GlobalConstants
{
	ConstantMemory			memory;										//内存相关

	ConstantScene			scene;										//场景配置

	ConstantAI				ai;											//AI配置

	ConstantFight			fight;										//战斗相关

	ConstantUnit			unit;										//单位相关
}*PGlobalConstants;




bool LoadGlobalConstants(GameGlobalData* pGlobalData);
void UnLoadGlobalConstants(GameGlobalData* pGlobalData);


#endif
