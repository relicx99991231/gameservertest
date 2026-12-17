/*****************************************************************
* File Name		: GameInterfaces.h
* Description	: 
* Author		: 
* Date			: 2023-04-01 18:12:48
*****************************************************************/
#ifndef GameInterfaces_H_2023_04_01_18_12_48
#define GameInterfaces_H_2023_04_01_18_12_48

#define UserStatus_Idle						(0x00)
#define UserStatus_Sit						(0x01)
#define UserStatus_Ready					(0x02)
#define UserStatus_Gaming					(0x03)
#define UserStatus_Offline					(0x10)

enum UserStatus
{
	US_Idle						= UserStatus_Idle,
	US_Sit						= UserStatus_Sit,
	US_Ready					= UserStatus_Ready,
	US_Gaming					= UserStatus_Gaming,
};

typedef struct ConnInfo
{
	uint						uUserId;
	uint						uGateSocket;
	uint						uUserSocket;
	uint						uUserAddress;
}*PConnInfo;


typedef struct tagGameScoreInfo
{
	int64						lScoreChange;
	int64						lDiamondChange;
}GameScoreInfo, * PGameScoreInfo;

class IGameUserItem
{
	//玩家信息接口
public:
	virtual uint GetPlatformId() = NULL;
	virtual uint GetUserId() = 0;

	virtual uint GetFaceId() = NULL;
	virtual wchar* GetNickName() = NULL;
	virtual bool IsRobot() = 0;

	virtual bool IsOnline() = 0;
	virtual PConnInfo GetConnInfo() = 0;
	
	virtual int64 GetGameScore() = 0;
	virtual int64 GetGameDiamond() = 0;

	virtual ushort GetChairId() = 0;
	virtual ushort GetTableId() = 0;
	virtual UserStatus GetUserStatus() = 0;

	
	//自定义数据接口
public:
#define GameDataSizeMax			(1024*1024)
	/* 设置玩家自定义数据 */
	virtual void SetUserData(void* pData, uint uDataSize) = 0;
	virtual void GetUserData(void* pData, uint uDataSize) = 0;

	/* 写入玩家日志 */
	virtual void WriteUserLog(wchar* sFormat, ...) = 0;

	//玩家金币操作
public:
	virtual void ChangeGameScore(SCORE lScoreChange, SCORE lDiamondChange, bool bSet = false) = 0;
};




class ITableFrame
{
	//基础信息接口
public:
	/* 获取底分 */
	virtual int64 GetCellScore() = 0;
	virtual ushort GetServerId() = 0;
	virtual ushort GetTableId() = 0;
	virtual wchar* GetKindName() = 0;
	virtual wchar* GetRoomName() = 0;

	//桌子事件接口
public:
	/* 游戏结束回调事件 */
	virtual void OnGameEnd(GameScoreInfo ScoreInfo[], ushort usCount) = 0;

	//定时器接口
public:
	virtual bool SetGameTimer(uint uTimerId, uint uInterval, uint uRepeat) = 0;
	virtual bool KillGameTimer(uint uTimerId) = 0;

	//消息发送接口
public:
	virtual void SendGameMessage(PConnInfo pInfo, ushort usMsgId, pvoid pData, ushort usDataSize) = 0;
	virtual void SendFrameMessage(PConnInfo pInfo, ushort usMsgId, pvoid pData, ushort usDataSize) = 0;
	virtual void BroadcastGameMessage(ushort usMsgId, pvoid pData, ushort usDataSize, uint uBatchId) = 0;

	virtual void SendGameScene(PConnInfo pInfo, pvoid pData, ushort usDataSize) = 0;

	//批次设置
public:
	virtual void SetBatchEnable(PConnInfo pInfo, uint uBatchId, byte cbEnable) = 0;
};


class ITableFrameSink
{
	//桌子初始化接口
public:
	//初始化场景，第一次创建时调用
	virtual bool Initialize(ITableFrame* pITableFrame) = 0;

	//重置场景
	virtual bool ResetTable(bool bClear) = 0;

	//判断是否可以开始
public:
	virtual bool IsNeedStart() { return false; }
	virtual bool CanStartGame(ushort usReadyCount, bool bAllReady) { return false; }
	virtual bool IsAutoStartNextRound() { return false; }
	virtual uint64 GetNextRoundTime() { return 0; }
	virtual bool CanEnter() { return true; }

	//场景事件
public:
	//游戏开始
	virtual bool OnGameStart() = 0;

	//玩家请求场景
	virtual void OnGameScene(IGameUserItem* pIUserItem) = 0;

	//玩家进入/离开/准备
	virtual bool OnUserEnter(IGameUserItem* pIUserItem, ushort usChairId) = 0;
	virtual bool OnUserLeave(IGameUserItem* pIUserItem) = 0;
	virtual bool OnUserReady(IGameUserItem* pIUserItem) = 0;

	//玩家上线/离线
	virtual void OnUserOnline(IGameUserItem* pIUserItem) = 0;
	virtual void OnUserOffline(IGameUserItem* pIUserItem) = 0;

	//游戏定时器
	virtual bool OnGameTimer(uint uTimerId) = 0;

	//游戏命令
	virtual bool OnGameCommand(uint uCommandId, pvoid pData, ushort usDataSize) = 0;

public:
	//游戏消息
	virtual bool OnGameMessage(ushort usMsgId, pvoid pvData, ushort usDataSize, IGameUserItem* pIUserItem) = 0;
};


class IModuleInterface
{
public:
	virtual uint GetUserDataVersion() { return 0; }
	virtual uint GetUserDataSize() { return 0; }
	virtual uint GetUserDataStoreKeep() { return 0; }
	virtual ITableFrameSink * CreateTableFrameSink() = 0;
	virtual void ReleaseTableFrameSink(ITableFrameSink *) = 0;
	virtual bool LoadConfig(wchar * sKindName, ushort usKindId, uint uServerId) = 0;
};





#define CreateModuleInterfaceName				"CreateModuleInterface"

#define LogType_GameModule						(LogType_UserCustom+100)

typedef IModuleInterface* (*LPFN_CreateModuleInterface)(
	ILoggerEngine *
	);





#endif
