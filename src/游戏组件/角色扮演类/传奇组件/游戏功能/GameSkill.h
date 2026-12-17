/*****************************************************************
* File Name		: GameSkill.h
* Description	: 
* Author		: 
* Date			: 2022-02-16 15:20:54
*****************************************************************/
#ifndef GameSkill_H_2022_02_16_15_20_54
#define GameSkill_H_2022_02_16_15_20_54

#if 0


typedef struct tagBuffItem
{
	uint									uId;
	ushort									usEffects[];
}BuffItem, * PBuffItem;


#define EffectParamsCount					5


typedef struct tagEffectItem
{
	uint									uId;
	ushort									usEffectType;
	int64									n64EffectArgs[EffectParamsCount];
}EffectItem, *PEffectItem;


enum SkillEffectStage
{
	EffectStage_Using,
};





typedef struct tagSkillLogicItem
{
	uint									uId;

	uint									uUIIcon;

	EffectItem								effCharging;

	EffectItem								eff

	uint									uSelfEffectId;



	int64									n64CostMP;
	uint									uChargingTime;
	
	ushort									usSelfEffects[];
	ushort									usTargetEffects[];
}GameSkillItem, *PGameSkillItem;


#endif


typedef struct SkillItemInfo
{
	uint									uSkillId;
	uint									uCD;
}*PSkillItemInfo;





#endif
