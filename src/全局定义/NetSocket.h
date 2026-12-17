/*****************************************************************
* File Name		: NetSocket.h
* Description	: 
* Author		: 
* Date			: 2021-04-14 15:01:21
*****************************************************************/
#ifndef NetSocket_H_2021_04_14_15_01_21
#define NetSocket_H_2021_04_14_15_01_21




#pragma pack(push, 1)

typedef struct tagNetworkCommandInfo
{
	ushort							usPacketSize;					//发送尺寸
}NetworkCommandInfo, * PNetworkCommandInfo;

typedef struct tagNetworkCommandCMD
{
	ushort							usMainId;						//消息主Id
	ushort							usSubId;						//消息子Id
	uint							uSendIndex;						//发送索引
	uint							uRecvIndex;						//接收索引
}NetworkCommandCMD, * PNetworkCommandCMD;

typedef struct tagNetworkCommandHead
{
	NetworkCommandInfo				networkCommandInfo;
	NetworkCommandCMD				networkCommandCMD;
}NetworkCommandHead, * PNetworkCommandHead;




#define MainId_Kernel				0								//内核消息

#define SubId_Kernel_Heart			1								//心跳消息
#define SubId_Kernel_Shut			2								//关闭消息


//心跳消息
typedef struct tagNetworkKernelHeartBeat
{
	uint64							u64TickCount;					//时间戳
	int								nRandCode;						//随机码
}NetworkKernelHeartBeat, * PNetworkKernelHeartBeat;


#pragma pack(pop)


#endif
