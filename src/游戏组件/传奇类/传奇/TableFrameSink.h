/*****************************************************************
* File Name		: TableFrameSink.h
* Description	: 
* Author		: 
* Date			: 2023-04-27 21:18:40
*****************************************************************/
#ifndef TableFrameSink_H_2023_04_27_21_18_40
#define TableFrameSink_H_2023_04_27_21_18_40




class TableFrameSink : public ITableFrameSink
{
private:
	ITableFrame *								m_pITableFrame;
	GameLogic									m_GameLogic;


public:
	TableFrameSink()
	{
		this->m_pITableFrame = NULL;
	}
	~TableFrameSink()
	{

	}

	//桌子初始化接口
public:
	//初始化场景，第一次创建时调用
	virtual bool Initialize(ITableFrame* pITableFrame)
	{
		this->m_pITableFrame = pITableFrame;

		this->m_GameLogic.Initialize(this->m_pITableFrame);

		return true;
	}

	//重置场景
	virtual bool ResetTable(bool bClear)
	{
		if (bClear)
		{
			this->m_GameLogic.Clear();
		}
		else
		{
			this->m_GameLogic.Reset();
		}

		return true;
	}

	//场景事件
public:
	//游戏开始
	virtual bool OnGameStart()
	{
		return false;
	}

	//玩家请求场景
	virtual void OnGameScene(IGameUserItem* pIUserItem)
	{
		this->m_GameLogic.OnGameScene(pIUserItem);
	}

	//玩家进入/离开/准备
	virtual bool OnUserEnter(IGameUserItem* pIUserItem, ushort usChairId)
	{
		return this->m_GameLogic.OnUserEnter(pIUserItem, usChairId);
	}
	virtual bool OnUserLeave(IGameUserItem* pIUserItem)
	{
		return this->m_GameLogic.OnUserLeave(pIUserItem);
	}
	virtual bool OnUserReady(IGameUserItem* pIUserItem)
	{
		return true;
	}

	//玩家上线/离线
	virtual void OnUserOnline(IGameUserItem* pIUserItem)
	{
		return this->m_GameLogic.OnUserOnline(pIUserItem);
	}

	virtual void OnUserOffline(IGameUserItem* pIUserItem)
	{
		return this->m_GameLogic.OnUserOffline(pIUserItem);
	}

	//游戏定时器
	virtual bool OnGameTimer(uint uTimerId)
	{
		return this->m_GameLogic.OnGameTimer(uTimerId);
	}

	//游戏命令
	virtual bool OnGameCommand(uint uCommandId, pvoid pData, ushort usDataSize)
	{
		return this->m_GameLogic.OnGameCommand(uCommandId, pData, usDataSize);
	}

public:
	//游戏消息
	virtual bool OnGameMessage(ushort usMsgId, pvoid pvData, ushort usDataSize, IGameUserItem* pIUserItem)
	{
		return this->m_GameLogic.OnGameMessage(usMsgId, pvData, usDataSize, pIUserItem);
	}
};

#endif
