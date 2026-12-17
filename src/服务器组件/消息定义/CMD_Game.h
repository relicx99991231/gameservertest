/*****************************************************************
* File Name		: CMD_Game.h
* Description	: 
* Author		: 
* Date			: 2021-08-16 15:09:09
*****************************************************************/
#ifndef CMD_Game_H_2021_08_16_15_09_09
#define CMD_Game_H_2021_08_16_15_09_09



#pragma pack(push, 1)

enum MainId_GameServer
{
	MainId_GS_Login													= 0x1001,					//登录主消息

	MainId_GS_Frame													= 0x1002,					//游戏框架消息
	MainId_GS_Game													= 0x1003,					//游戏子游戏消息
};


//////////////////////////////////////////////////////////////////////////
//游戏登录
enum SubId_GS_Login
{
	SubId_GS_Login_Req_Login										= 0x0001,					//登录
	SubId_GS_Login_Req_Logout										= 0x0002,					//注销

	SubId_GS_Login_Rep_LoginSuccess									= 0x1011,					//登录成功
	SubId_GS_Login_Rep_LoginFailure									= 0x1012,					//登录失败
	SubId_GS_Login_Rep_LoginOtherPlace								= 0x1013,					//其他地方登录
	SubId_GS_Login_Rep_AuthInvalidate								= 0x1014,					//角色认证信息失效

	SubId_GS_Login_Rep_RoleLogout									= 0x1021,					//注销
};

//登录
typedef struct SubGSLoginReq_Login
{
	uint									uUserId;
	uint									uPlatformId;
	uint64									u64OutOfDate;
	nchar									sMachineId[MachineIdLen];
	byte									cbGameKey[PasswordLen];
	
	void Create()
	{
		sMachineId[MachineIdLen - 1] = 0;
		cbGameKey[PasswordLen - 1] = 0;
	}
}*PSubGSLoginReq_Login;

//注销账号
typedef struct SubGSLoginReq_Logout
{
	
}*PSubGSLoginReq_Logout;

//登录成功
typedef struct SubGSLoginRep_LoginSuccess
{

}*PSubGSLoginRep_LoginSuccess;







enum SubId_GS_Frame
{
	SubId_GS_Frame_Req_Sit											= 0x0001,					//请求坐下
	SubId_GS_Frame_Req_Ready										= 0x0002,					//准备
	SubId_GS_Frame_Req_Leave										= 0x0003,					//离开请求
	SubId_GS_Frame_Req_Scene										= 0x0004,					//请求场景

	SubId_GS_Frame_Req_HeartBeat									= 0xF000,					//心跳

	SubId_GS_Frame_Rep_UserEnter									= 0x0001,					//玩家进入
	SubId_GS_Frame_Rep_UserLeave									= 0x0002,					//玩家离开
	SubId_GS_Frame_Rep_UserStatus									= 0x0003,					//玩家状态
	SubId_GS_Frame_Rep_UserScore									= 0x0004,					//玩家分数

	SubId_GS_Frame_Rep_Scene										= 0x0010,					//场景信息

	SubId_GS_Frame_Rep_Error										= 0x1000,					//错误信息

	SubId_GS_Frame_Rep_HeartBeat									= 0xF000,					//心跳
};


typedef struct SubGSFrameReq_HeartBeat
{
	uint64					u64Tick;
}*PSubGSFrameReq_HeartBeat;

//玩家进入
typedef struct SubGSFrameRep_UserEnter
{
	uint					uUserId;
	ushort					usTableId;
	ushort					usChairId;
	nchar					sNickName[NickNameLen];
	uint					uFaceId;

	SCORE					lGameScore;
	SCORE					lGameDiamond;

	byte					cbStatus;
}*PSubGSFrameRep_UserEnter;

//玩家离开
typedef struct SubGSFrameRep_UserLeave
{
	uint					uUserId;
	ushort					usTableId;
	ushort					usChairId;
}*PSubGSFrameRep_UserLeave;

typedef struct SubGSFrameRep_UserStatus
{
	uint					uUserId;
	ushort					usTableId;
	ushort					usChairId;
	byte					cbStatus;
}*PSubGSFrameRep_UserStatus;

typedef struct SubGSFrameRep_UserScore
{
	uint					uUserId;
	ushort					usTableId;
	ushort					usChairId;

	SCORE					lGameScore;
	SCORE					lGameDiamond;
}*PSubGSFrameRep_UserScore;


typedef struct SubGSFrameRep_HeartBeat
{
	uint64					u64Tick;
}*PSubGSFrameRep_HeartBeat;

#pragma pack()

#endif