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
#define TimerId_ConnectCenter								0x0003							//连接中心服务器
#define TimerId_LoadCommands								0x0004							//加载命令
#define TimerId_LoadGameKinds								0x0005							//加载游戏类型列表


#define TimerTime_UpdateKernelInfo							(1000)							//更新内核信息时间
#define TimerTime_Initialize								(1000)							//初始化时间
#define TimerTime_ConnectCenter								(1000)							//连接中心服务器
#define TimerTime_ReConnectCenter							(5000)							//连接中心服务器
#define TimerTime_LoadCommands								(5000)							//加载命令
#define TimerTime_LoadGameKinds								(10000)							//加载游戏类型列表



#endif