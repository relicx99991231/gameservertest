/*****************************************************************
* File Name		: GameServer.h
* Description	: 
* Author		: 
* Date			: 2021-08-23 10:24:40
*****************************************************************/
#ifndef GameServer_H_2021_08_23_10_24_40
#define GameServer_H_2021_08_23_10_24_40






class GameServer : public ServerBase
{
private:
	ushort							m_usListenPort;

	uint							m_uOnlineCount;
	uint							m_uOnlineLimit;

public:
	GameServer();

	~GameServer();

	virtual void OnRegister(PSubCSRegisterBase pRegister, PBindParameter pBindParameter)
	{
		__super::OnRegister(pRegister, pBindParameter);

		PSubCSRegisterReq_RegisterGame pRegGame = (PSubCSRegisterReq_RegisterGame)pRegister;

		this->m_usListenPort = pRegGame->usListenPort;
		this->m_uOnlineCount = pRegGame->uOnlineCount;
		this->m_uOnlineLimit = pRegGame->uOnlineLimit;
	}

	bool IsSameKind(ushort usKindId)
	{
		if (this->m_usGameKind == usKindId) return true;

		return false;
	}

	void FillGameInfoMessage(PSubCSGameList_Notice_GameInfo pMsg);

	virtual bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	bool OnGameCenterMessage(ushort usSubId, pvoid pvData, ushort usDataSize);

};











#endif
