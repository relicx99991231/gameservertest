/*****************************************************************
* File Name		: GameStructs.h
* Description	: 
* Author		: 
* Date			: 2023-05-04 06:43:30
*****************************************************************/
#ifndef GameStructs_H_2023_05_04_06_43_30
#define GameStructs_H_2023_05_04_06_43_30


typedef struct ModuleRule
{
	uint									uDataVersion;
	uint									uDataSize;
	uint									uStoreKeepSize;
}*PModuleRule;

typedef struct ServerRule
{
	ushort							usKindId;									//游戏类型
	uint							uServerId;									//服务器Id

	ushort							usTableCount;								//桌子数量
	ushort							usTableUserCount;							//桌子玩家数量

	wchar							sModuleName[NameLen];						//模块名字
	wchar							sKindName[NameLen];							//游戏类型名

	byte							cbNoticeUsers;								//是否广播其他玩家

	SCORE							lCellScore;
}*PServerRule;



typedef struct UserInfo
{
	uint								uUserId;								//玩家Id
	uint								uPlatformId;							//平台Id

	wchar								sMachineId[MachineIdLen];				//机器码

	wchar								sNickName[NickNameLen];					//玩家昵称
	uint								uFaceId;								//头像

	byte								cbRobot;								//是否机器人

	int64								lGameScore;								//游戏金币
	int64								lGameDiamond;							//游戏钻石
}*PUserInfo;

enum DataSaveStatus
{
	DSS_None,
	DSS_Saving,
	DSS_SaveFailure,
	DSS_SaveSuccess
};

typedef struct GameInfo
{
	ushort								usTableId;								//桌子Id
	ushort								usChairId;								//椅子Id

	byte								cbGameData[GameDataSizeMax];			//游戏数据
	uint								uGameDataSize;							//数据大小

	byte								cbNeedSave;								//是否需要保存
	DataSaveStatus						eGameDataSaveStatus;					//数据保存状态
	uint64								u64GameDataSaveTick;					//数据缓存时间

	UserStatus							eUserStatus;							//玩家状态
}*PGameInfo;




#endif
