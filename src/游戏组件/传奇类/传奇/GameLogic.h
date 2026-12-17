/*****************************************************************
* File Name		: GameLogic.h
* Description	: 
* Author		: 
* Date			: 2023-04-28 01:33:23
*****************************************************************/
#ifndef GameLogic_H_2023_04_28_01_33_23
#define GameLogic_H_2023_04_28_01_33_23



class GameLogic
{
	//配置变量
public:
	ITableFrame *						m_pITableFrame;								//场景接口

	//游戏数据
private:


	//游戏状态变量
private:
	GameStatus							m_eGameStatus;								//游戏状态
	uint64								m_u64TickCount;								//超时时间

	//玩家数据
private:
	GamePlayer							m_GamePlayers[GamePlayerMax];				//玩家数据

public:
	GameLogic();

	~GameLogic();

	//初始化接口
public:
	//初始化
	void Initialize(ITableFrame* pITableFrame);

	//事件接口
public:
	//事件接口
public:
	//重置
	void Reset();

	//清理
	void Clear();

	SCORE GetCellScore() { return this->m_pITableFrame->GetCellScore(); }


	//+游戏消息事件
	bool OnGameMessage(ushort usMsgId, pvoid pvData, ushort usDataSize, IGameUserItem* pIUserItem);
	//-游戏消息事件

	//玩家事件
public:
	//玩家进入
	bool OnUserEnter(IGameUserItem* pIUserItem, ushort usChairId)
	{
		if (usChairId >= GamePlayerMax) return false;

		if (this->m_GamePlayers[usChairId].HasPlayer())
		{
			
			return false;
		}

		this->m_GamePlayers[usChairId].Clear();
		this->m_GamePlayers[usChairId].Initialize(pIUserItem);

		return true;
	}

	//玩家离开
	bool OnUserLeave(IGameUserItem* pIUserItem)
	{
		ushort usChairId = pIUserItem->GetChairId();

		if (this->m_GamePlayers[usChairId].CanLeave() == false) return false;

		this->m_GamePlayers[usChairId].Clear();

		return true;
	}

	void OnUserOnline(IGameUserItem* pIUserItem)
	{
		//不处理上线请求
		//客户端请求角色信息，角色信息附带了当前游戏角色
		//然后客户端请求进入游戏，判断是否在游戏中，如果在游戏中则自动绑定对应角色
	}

	void OnUserOffline(IGameUserItem* pIUserItem)
	{
		//玩家掉线，等待30秒，如果30秒还未上线，那么则将单位移出场景，并且保存玩家数据。
	}

	//定时器事件
	bool OnGameTimer(uint uTimerId);

	//游戏命令
	bool OnGameCommand(uint uCommandId, pvoid pData, ushort usDataSize);

	//场景请求
	void OnGameScene(IGameUserItem * pIUserItem);

	//功能接口
public:
	void SendConnNotice(PConnInfo pConn, const wchar* sMsg, uint uFlag);

	//游戏消息
public:
	bool OnReqGameRoleInfo(IGameUserItem* pIUserItem);
	bool OnReqCreateGameRole(PCMDReqCreateGameRole pReq, IGameUserItem* pIUserItem);
	bool OnReqJoinGame(PCMDReqJoinGame pReq, IGameUserItem* pIUserItem);
	bool OnReqGameUnitMove(PCMDReqGameUnitMove pReq, IGameUserItem* pIUserItem);
	bool OnReqGameUnitAttack(PCMDReqGameUnitAttack pReq, IGameUserItem* pIUserItem);
};




#define PGameLogic						g_pGameLogic;
#define PTableFrame						g_pGameLogic->m_pITableFrame

extern GameLogic* g_pGameLogic;


#endif
