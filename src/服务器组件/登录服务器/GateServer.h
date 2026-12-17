/*****************************************************************
* File Name		: GateServer.h
* Description	: 
* Author		: 
* Date			: 2021-08-25 19:36:26
*****************************************************************/
#ifndef GateServer_H_2021_08_25_19_36_26
#define GateServer_H_2021_08_25_19_36_26


typedef std::map<uint, GameUser*>				UserMap;



class GateServer
{
private:
	UserMap										m_mapUsers;

public:
	GateServer();
	~GateServer();

	inline void SetConnectionStatus(ConnectionStatus cs) { this->m_cs = cs; }

	inline bool IsOnline() { return (this->m_cs == CS_Online); }

	void OnLink(PBindParameter pBindParameter);

	void OnShut();

	void OnRegister(PSubGateRegisterReq_Register pRegister, PBindParameter pBindParameter);

	bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	bool SendMessage(ushort usMainId, ushort usSubId, pvoid pvData = NULL, ushort usDataSize = 0);

	bool OnGateNotice(ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnGateNetMessage(ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnGateNetUserMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);

	/*玩家列表*/
public:
	void InsertUser(GameUser* pUser);

	void RemoveUser(GameUser* pUser);


	/*玩家消息*/
public:
	bool OnGateNetUserLogin(ushort usSubId, pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);
	bool OnGateNetUserService(ushort usSubId, pvoid pvData, ushort usDataSize, GameUser* pUser);

	bool OnGateNetUserLoginReqPhoneCode(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);
	bool OnGateNetUserLoginReqRegister(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);
	bool OnGateNetUserLoginReqLogin(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);
	bool OnGateNetUserLoginReqLogout(pvoid pvData, ushort usDataSize, PConnInfo pConnInfo);

	bool OnGateNetUserServiceReqKindList(pvoid pvData, ushort usDataSize, GameUser* pUser);
	bool OnGateNetUserServiceReqServerList(pvoid pvData, ushort usDataSize, GameUser* pUser);


protected:
	ConnectionStatus				m_cs;
	PBindParameter					m_pBindParameter;
	ushort							m_usGateId;
	wchar							m_sAddress[IPLen];
};



#endif
