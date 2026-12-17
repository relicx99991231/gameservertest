/*****************************************************************
* File Name		: GamePlayer.h
* Description	: 
* Author		: 
* Date			: 2023-04-28 16:06:43
*****************************************************************/
#ifndef GamePlayer_H_2023_04_28_16_06_43
#define GamePlayer_H_2023_04_28_16_06_43




typedef struct RoleGameDatas
{
	RoleGameData			datas[GameRoleCountMax];
}*PRoleGameDatas;


class GamePlayer
{
private:
	IGameUserItem *			m_pIUserItem;								//玩家信息
	
	byte					m_cbGaming;									//是否正在游戏
	byte					m_cbChoosedRoleIndex;						//选择的角色索引

	RoleGameDatas			m_RoleGameDatas;							//游戏数据

public:
	GamePlayer();

	~GamePlayer();

	void Initialize(IGameUserItem* pIUserItem);

	void Reset()
	{
	}

	void Clear()
	{
		this->m_pIUserItem = NULL;
	}

	IGameUserItem* GetUserItem() { return this->m_pIUserItem; }

	bool IsOnline() { return (this->m_pIUserItem->IsOnline()); }

	bool HasPlayer() { return (this->m_pIUserItem != NULL); }

	bool CanLeave() { return (this->m_cbGaming == 0); }

	PRoleGameDatas GetRoleGameDatas() { return &this->m_RoleGameDatas; }

	bool CanCreateRole()
	{
		for (uint i = 0; i < GameRoleCountMax; i++)
		{
			if (this->m_RoleGameDatas.datas[i].id.uId == 0) return true;
		}

		return false;
	}

	bool IsGaming()
	{
		if (this->m_cbGaming != 0) return true;

		return false;
	}

	byte GetChoosedRoleIndex()
	{
		return this->m_cbChoosedRoleIndex;
	}
};


#endif
