/*****************************************************************
* File Name		: GameUser.h
* Description	:
* Author		: 
* Date			: 2023-04-06 06:45:30
*****************************************************************/
#ifndef GameUser_H_2023_04_06_06_45_30
#define GameUser_H_2023_04_06_06_45_30




class GameUser : public IGameUserItem
{
private:
	UserInfo							m_UserInfo;
	ConnInfo							m_ConnInfo;
	GameInfo							m_GameInfo;

	uint64								m_u64TickLogin;
	uint64								m_u64TickHeart;


public:
	GameUser();

	~GameUser();

	//基础接口
	void Reset();
	bool IsSameConn(PConnInfo pConnInfo);

	//更新基础数据
	void UpdateUserInfo(PUserInfo pUserInfo);
	void UpdateConnInfo(PConnInfo pConnInfo);
	void UpdateMachineId(wchar* sMachineId);
	void UpdateGameData(pvoid pData);

	//上线离线
	void OnOnline(ConnInfo* pConnInfo);
	void OnOffline(bool bClearGateInfo = true);

	//心跳相关
	bool CheckHeartBeat(uint64 u64TickCurrent);
	void ResetHeartBeatTime();

	//发送登录成功
	void SendUserLoginSuccess();

	//数据库写分成功
	void OnDBWriteGameScore(SCORE lGameScore, SCORE lGameDiamond);


	//玩家信息接口
public:
	virtual uint GetPlatformId() { return this->m_UserInfo.uPlatformId; }
	virtual uint GetUserId() { return this->m_UserInfo.uUserId; }

	virtual uint GetFaceId() { return this->m_UserInfo.uFaceId; }
	virtual wchar* GetNickName() { return this->m_UserInfo.sNickName; }
	virtual bool IsRobot() { return (this->m_UserInfo.cbRobot != 0); }

	virtual bool IsOnline() { return (this->m_ConnInfo.uUserId != 0); }
	virtual PConnInfo GetConnInfo() { return &this->m_ConnInfo; }

	virtual int64 GetGameScore() { return this->m_UserInfo.lGameScore; }
	virtual int64 GetGameDiamond() { return this->m_UserInfo.lGameDiamond; }

	virtual ushort GetChairId() { return this->m_GameInfo.usChairId; }
	virtual ushort GetTableId() { return this->m_GameInfo.usTableId; }
	virtual UserStatus GetUserStatus() { return this->m_GameInfo.eUserStatus; }


	//自定义数据接口
public:
#define GameDataSizeMax			(1024*1024)
	/* 设置玩家自定义数据 */
	virtual void SetUserData(void* pData, uint uDataSize);
	virtual void GetUserData(void* pData, uint uDataSize);

	/* 写入玩家日志 */
	virtual void WriteUserLog(wchar* sFormat, ...);

	//玩家金币操作
public:
	virtual void ChangeGameScore(SCORE lScoreChange, SCORE lDiamondChange, bool bSet = false);


	//游戏逻辑
public:
	//游戏状态改变
	void SetTableId(ushort usTableId) { this->m_GameInfo.usTableId = usTableId; }
	void SetChairId(ushort usChairId) { this->m_GameInfo.usChairId = usChairId; }
	void SetUserStatus(UserStatus eUserStatus, class TableFrame* pTableFrame);

	//填充消息
	void FillUserEnterMessage(PSubGSFrameRep_UserEnter pEnter);
	void FillUserLeaveMessage(PSubGSFrameRep_UserLeave pLeave);
	void FillUserStatusMessage(PSubGSFrameRep_UserStatus pStatus);
	void FillUserScoreMessage(PSubGSFrameRep_UserScore pScore);

	//发送消息
	void SendFrameMessage(ushort usSubId, pvoid pData, ushort usDataSize);
	void SendGameMessage(ushort usSubId, pvoid pData, ushort usDataSize);

	bool IsNeedSaveData();
	void CheckDataSaveStatus();
};






#endif