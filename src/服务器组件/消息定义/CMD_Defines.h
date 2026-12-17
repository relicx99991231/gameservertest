/*****************************************************************
* File Name		: CMD_Defines.h
* Description	: 
* Author		: 
* Date			: 2021-08-16 15:16:16
*****************************************************************/
#ifndef CMD_Defines_H_2021_08_16_15_16_16
#define CMD_Defines_H_2021_08_16_15_16_16


#pragma pack(push, 1)





//////////////////////////////////////////////////////////////////////////
//基础定义
#define MsgPacketSize						(7168)

#define GameKeyLength						(20)


#define ListInsertType_Begin				(1)													//第一条，清空数据
#define ListInsertType_Insert				(2)													//单独插入
#define ListInsertType_Remove				(4)													//单独删除该条
#define ListInsertType_End					(8)													//结束标记，针对Begin不清空的情况

#define GameKindListCountMax				(20)
#define GameServerListCountMax				(20)



//////////////////////////////////////////////////////////////////////////
//基础定义

#define ErrMsgLen							(32)												//错误信息
#define NickNameLen							(32)												//昵称长度



//游戏框架定义
#define ChairIdMax							(0xFFFF)
#define TableIdMax							(512)

#define InvalidChairId						(ChairIdMax)
#define InvalidTableId						(TableIdMax)

#define IsValidChairId(c, m)				((c) < (m))
#define IsValidTableId(x)					((x) < TableIdMax)


//其他
typedef struct GameKeyBase
{
	uint									uUserId;
	byte									cbForbidLogin;

	nchar									sMachineId[MachineIdLen];
	uint64									u64OutOfDate;
}*PGameKeyBase;

typedef struct GameAuthInfo
{
	GameKeyBase								base;

	byte									cbGameKey[GameKeyLength];
}*PGameAuthInfo;




enum ErrorCodes
{
	Error_Success							= 0,												//成功
	Error_ParamCheckFailure					= 1,												//参数校验失败
	Error_LoginOtherPlace					= 2,												//异地登录
};





#pragma pack()








#endif
