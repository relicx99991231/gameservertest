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
	
}*PConstantMemory;

typedef struct ConstantScene
{
	uint					uSceneThreadNormalCount;					//场景线程数量
	uint					uSceneThreadGroupCount;						//场景线程数量

#define BaseSceneCount			(1024)

	uint					uBaseSceneSize;
	uint					uBaseScene[BaseSceneCount];					//基础场景

	byte					cbBaseSceneRep;								//基础场景是否为副本

	uint GetBaseScene()
	{
		return uBaseScene[RandS() % uBaseSceneSize];
	}
}*PConstantScene;

typedef struct ConstantAI
{
	
}*PConstantAI;

/*
 * 角色如果死亡，判断是否拥有游戏时间，如果有，则等待复活，如果没有，则回到主城
 * 
 */
typedef struct ConstantFight
{
	uint					nAttackMinRange;							//攻击下限

	uint					uClearDeathMonTime;							//清空死亡怪物时间
}*PConstantFight;

typedef struct ConstantUnit
{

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
