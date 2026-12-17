/*****************************************************************
* File Name		: GameSceneEvents.h
* Description	: 
* Author		: 
* Date			: 2021-09-27 15:26:47
*****************************************************************/
#ifndef GameSceneEvents_H_2021_09_27_15_26_47
#define GameSceneEvents_H_2021_09_27_15_26_47

//////////////////////////////////////////////////////////////////////////
//Scene Main Thread Events.
// 
// 
// 
// 
// 








//////////////////////////////////////////////////////////////////////////
//Scene Events
enum SceneEventType
{
	Event_UnitEnter,																//单位进入
	Event_UnitLeave,																//单位离开
	Event_UnitOnline,																//单位上线
	Event_UnitOffline,																//单位离线
	Event_UnitMove,																	//单位移动
	Event_UnitSkill,																//单位技能
	Event_UnitCommand,																//单位命令
	Event_Max
};





typedef struct SceneEvent
{
	ListHead									lhEvent;							//队列
	SceneEventType								eType;
	bool										bNeedDelayDeal;						//延迟处理
	uint64										u64DelayDeal;						//延迟处理
	uint64										u64DelayDealTimes;					//延迟处理次数

	uint										uUnitId;
	uint										uUnitKind;
}*PSceneEvent;

typedef struct SceneEventUnitEnter : public SceneEvent
{
	GameVec3									vecEnterPos;
}*PSceneEventUnitEnter;

typedef struct SceneEventUnitLeave : public SceneEvent
{
	uint										uNewSceneId;
	uint64										u64NewSceneRepId;
	GameVec3									vecNewPos;
}*PSceneEventUnitLeave;

typedef struct SceneEventUnitOnline : public SceneEvent
{
	GameController								controller;
	byte										cbHasOnline;
}*PSceneEventUnitOnline;

typedef struct SceneEventUnitOffline : public SceneEvent
{
}*PSceneEventUnitOffline;

typedef struct SceneEventUnitMove : public SceneEvent
{
	Directions									eMoveDirection;
	MoveTypes									eMoveType;
}*PSceneEventUnitMove;

typedef struct SceneEventUnitSkill : public SceneEvent
{
	
}*PSceneEventUnitSkill;

typedef struct SceneEventUnitCommand : public SceneEvent
{
	wchar										sCommand[GameCommandLen];
	wchar										sArgs[GameCommandLen][GameCommandArgsCount];
}*PSceneEventUnitCommand;


#endif
