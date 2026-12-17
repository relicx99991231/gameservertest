/*****************************************************************
* File Name		: CenterServer.h
* Description	: 
* Author		: 
* Date			: 2021-09-03 14:44:11
*****************************************************************/
#ifndef CenterServer_H_2021_09_03_14_44_11
#define CenterServer_H_2021_09_03_14_44_11



class CenterServer
{
public:
	CenterServer();
	~CenterServer();

	inline void SetConnectionStatus(ConnectionStatus cs) { this->m_cs = cs; }

	inline bool IsOnline() { return (this->m_cs == CS_Online); }

	void OnLink(PBindParameter pBindParameter);

	virtual void OnShut();

	virtual void OnRegisterSuccess(PBindParameter pBindParameter);

	virtual bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	virtual bool SendMessage(ushort usMainId, ushort usSubId, pvoid pvData = NULL, ushort usDataSize = 0);

	bool OnCenterGameList(ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnCenterGameLoginMessage(ushort usSubId, pvoid pvData, ushort usDataSize);
	bool OnCenterSMSLoginMessage(ushort usSubId, pvoid pvData, ushort usDataSize);

protected:
	ConnectionStatus				m_cs;
	PBindParameter					m_pBindParameter;
};






#endif
