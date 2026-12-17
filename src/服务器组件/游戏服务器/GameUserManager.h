/*****************************************************************
* File Name		: GameUserManager.h
* Description	: 
* Author		: 
* Date			: 2023-04-07 04:09:28
*****************************************************************/
#ifndef GameUserManager_H_2023_04_07_04_09_28
#define GameUserManager_H_2023_04_07_04_09_28





typedef std::map<uint, GameUser*>		UserIdMap;
typedef std::list<GameUser*>			UserList;


class GameUserManager
{
private:
	UserIdMap							m_mapUserId;
	UserList							m_listUsers;


public:
	GameUserManager();
	~GameUserManager();

	static GameUserManager* GetInstance();

	GameUser* Allocate()
	{
		GameUser* pGameUser = NULL;

		auto iter = this->m_listUsers.begin();

		if (iter != this->m_listUsers.end())
		{
			pGameUser = *iter;
			this->m_listUsers.pop_front();
		}

		if (pGameUser == NULL)
		{
			pGameUser = GNew GameUser();
		}

		return pGameUser;
	}

	void Release(GameUser* pGameUser)
	{
		pGameUser->Reset();
		this->m_listUsers.push_back(pGameUser);
	}

	GameUser* FindUser(uint uUserId);

	void InsertUser(uint uUserId, GameUser* pGameUser)
	{
		GameUser* pGameUserTemp = this->FindUser(uUserId);

		if (pGameUserTemp != NULL)
		{
			
			return;
		}

		this->m_mapUserId[uUserId] = pGameUser;
	}

	void RemoveUser(uint uUserId)
	{
		this->m_mapUserId.erase(uUserId);
	}

	uint GetUsersCount()
	{
		return (uint)this->m_mapUserId.size();
	}

	void CheckOnlineUsers();
};


#endif
