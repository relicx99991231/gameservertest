/*****************************************************************
* File Name		: FrameTimerPacket.h
* Description	: 
* Author		:
* Date			: 2018-12-26 18:57:37
*****************************************************************/




#ifndef FrameTimerPacket_H_2018_12_26_18_57_37
#define FrameTimerPacket_H_2018_12_26_18_57_37


#define TimerId_UpdateKernelInfo							0x0001							//更新内核信息
#define TimerId_Initialize									0x0002							//初始化
#define TimerId_RobotLogic									0x0003							//机器人逻辑

#define TimerTime_UpdateKernelInfo							(1000)							//更新内核信息时间
#define TimerTime_Initialize								(1000)							//初始化时间
#define TimerTime_RobotLogic								(1000)							//机器人逻辑



#endif