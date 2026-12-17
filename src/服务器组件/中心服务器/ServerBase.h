/*****************************************************************
* File Name		: ServerBase.h
* Description	: 
* Author		: 
* Date			: 2021-08-22 09:29:12
*****************************************************************/
#ifndef ServerBase_H_2021_08_22_09_29_12
#define ServerBase_H_2021_08_22_09_29_12









class ServerBase
{
public:
	ServerBase();
	~ServerBase();

	inline void SetConnectionStatus(ConnectionStatus cs) { this->m_cs = cs; }

	inline bool IsOnline() { return (this->m_cs == CS_Online); }

	inline byte GetServerKind() { return this->m_cbServerKind; }

	void OnLink(PBindParameter pBindParameter);

	virtual void OnShut();

	virtual void OnRegister(PSubCSRegisterBase pRegister, PBindParameter pBindParameter);

	virtual bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize) = 0;

	virtual bool SendMessage(ushort usMainId, ushort usSubId, pvoid pvData = NULL, ushort usDataSize = 0);

	virtual bool IsSameKind(ushort usKindId) { return false; }

protected:
	ConnectionStatus				m_cs;
	PBindParameter					m_pBindParameter;
	byte							m_cbServerKind;
	ushort							m_usGameKind;
	uint							m_uServerId;
	wchar							m_sServerName[NameLen];
	wchar							m_sServerKindName[NameLen];
};










#endif
