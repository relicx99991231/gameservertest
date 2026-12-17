/*****************************************************************
* File Name		: LoginServer.h
* Description	: 
* Author		: 
* Date			: 2021-08-22 09:36:47
*****************************************************************/
#ifndef LoginServer_H_2021_08_22_09_36_47
#define LoginServer_H_2021_08_22_09_36_47




class LoginServer : public ServerBase
{
public:
	LoginServer();

	~LoginServer();


	bool IsSameKind(ushort usKindId)
	{
		if (this->m_usGameKind == 0 || this->m_usGameKind == usKindId) return true;

		return false;
	}

	virtual bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
};






#endif
