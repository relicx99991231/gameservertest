/*****************************************************************
* File Name		: GameUnitEvents.h
* Description	: 
* Author		: 
* Date			: 2022-11-03 17:06:13
*****************************************************************/
#ifndef GameUnitEvents_H_2022_11_03_17_06_13
#define GameUnitEvents_H_2022_11_03_17_06_13



enum UnitTickEventType
{
	Event_GameScene,
	Event_Online,
	Event_Offline
};


/*
 * 单位进入场景
 * 切换场景由主线程切换
 * 
 * 
 * 
 */


typedef struct UnitTickEvent
{
	ListHead									lhEvent;							//队列
	UnitTickEventType							eType;
	ushort										usDataSize;
	uint64										u64DealTick;						//处理时间

	uint										uUnitId;
	uint										uUnitKind;
}*PUnitTickEvent;

typedef struct UnitEventContextInfo
{
	Locker										locker;
	ListHead									list;
}*PUnitEventContextInfo;



#endif
