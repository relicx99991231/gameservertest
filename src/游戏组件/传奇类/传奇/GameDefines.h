/*****************************************************************
* File Name		: GameDefines.h
* Description	: 
* Author		: 
* Date			: 2023-04-28 16:13:30
*****************************************************************/
#ifndef GameDefines_H_2023_04_28_16_13_30
#define GameDefines_H_2023_04_28_16_13_30




enum GameStatus
{
	GS_Waiting								= 0x01,									//等待开始
};






#define GamePlayerMax						(2000)									//游戏最大玩家数量





#define TimerId_LogicBase					1										//基础定时器








#define CommandId_RoleLeave					1										//角色离开命令（非主线程发送此请求）





#endif
