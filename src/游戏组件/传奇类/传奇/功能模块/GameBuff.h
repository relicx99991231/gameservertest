/*****************************************************************
* File Name		: GameBuff.h
* Description	: 
* Author		: 
* Date			: 2022-04-17 10:48:29
*****************************************************************/
#ifndef GameBuff_H_2022_04_17_10_48_29
#define GameBuff_H_2022_04_17_10_48_29



enum BuffTypes
{
	BuffType_None,

	BuffType_DecHP,										//扣血				Value1为扣血值
	BuffType_DecHPPer,									//百分比扣血		Value1为百分比
	BuffType_DecHPPerMax,								//百分比扣血 最大值	Value1为百分比

	BuffType_AddHP,										//加血				Value1为回血值
	BuffType_AddHPPer,									//百分比加血		Value1为百分比
	BuffType_AddHPPerMax,								//百分比加血 最大值	Value1为百分比

	BuffType_Stone,										//石化效果
	BuffType_Froze,										//冰冻效果
	BuffType_MagicShield,								//魔法盾效果		Value1为护盾等级


	BuffType_AddAffix,									//词缀加成			Value1为词缀Id Value2为词缀值
	BuffType_DecAffix,									//词缀减少			Value1为词缀Id Value2为词缀值
};



/*
 * 游戏动作列表
 *		移动：步进
 *		移动：立即
 *
 *		
 *
 *
 *
 *
 *
 *
 * 游戏对象
 *		技能列表
 *			主动技能
 *			被动技能
 * 
 * 站立：被动技能（当无其他动作时触发）
 * 移动：主动技能
 * 攻击：主动技能
 * 
 * 
 * 
 *		效果列表
 *			
 * 
 * 
 * 技能系统
 *		技能逻辑列表
 *			单位播放动作
 *			单位位置变更
 * 
 * 
 * 
 * 
 * 
 * 
 */










#define UnitBuffSize				30


typedef struct GameBuffLogicItem
{
	uint							uId;				//BuffId 同Id效果直接覆盖

	uint							uBuffType;			//类型

	uint64							u64NextTriggerTick;	//下一次触发时间
	uint64							u64TriggerInterval;	//触发周期 0为一直触发
	uint64							u64TriggerTimes;	//触发次数 
	uint64							u64Duration;		//持续时间
	uint64							u64Value1;			//值
	uint64							u64Value2;			//值

	uint							uUnitKind;			//释放单位类型
	uint							uUnitId;			//释放单位Id
}*PGameBuffLogicItem;


#define BuffStepSizeMax				5
#define BuffLogicSizeMax			5

typedef struct GameBuffConfig
{
	uint							uId;				//BuffId 同Id效果直接覆盖

	GameBuffLogicItem				buffSteps[BuffStepSizeMax][BuffLogicSizeMax];
}*PGameBuffConfig;


typedef struct GameBuffItem
{

}*PGameBuffItem;




typedef struct GameEffect
{

}*PGameEffect;



#endif
