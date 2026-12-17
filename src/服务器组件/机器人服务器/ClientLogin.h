/*****************************************************************
* File Name		: ClientLogin.h
* Description	:
* Author		: 
* Date			: 2022-05-24 16:52:40
*****************************************************************/
#ifndef ClientLogin_H_2022_05_24_16_52_40
#define ClientLogin_H_2022_05_24_16_52_40


typedef std::list<SubLSUserServiceGameServerInfo>	MapGameServer;


class ClientLogin
{
private:
	uint											m_uConnId;
	PBindParameter									m_pBindParameter;

public:
	wchar											m_sRemoteAddress[IPLen];
	ushort											m_usLoginGatePort;
	ushort											m_usGameGatePort;

	wchar											m_sMachineId[MachineIdLen];
	wchar											m_sAccount[AccountLen];
	wchar											m_sPassword[PasswordLen];

public:
	uint											m_uRoleId;
	MapGameServer									m_mapGameServers;
	SubLSUserServiceRep_GameKey						m_GameKey;

private:
	EventModule										m_connEventModule;
	EventModule										m_loginEventModule;
	EventModule										m_serverEventModule;
	EventModule										m_gamekeyEventModule;


public:
	ClientLogin();

	~ClientLogin();

	void Init(uint uConnId, wchar* sRemoteAddress, ushort usRemotePort, wchar* sAccounts, wchar* sPassword, wchar* sMachineId);

	void InitConnEvent();
	void InitLoginEvent();
	void InitServerListEvent();
	void InitGameKeyEvent();

	//连接事件
public:
	void OnConnect(PBindParameter pBindParameter);
	void OnDisconnect();

	//定时器
public:
	virtual void OnTimerTick();

	//登录消息
public:
	bool OnMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);

	bool OnLoginMessageLoginSuccess(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageLoginFailure(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageLoginOtherPlace(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageLogout(pvoid pvData, ushort usDataSize);

	bool OnUserServiceKindListSuccess(pvoid pvData, ushort usDataSize);
	bool OnUserServiceKindListFailure(pvoid pvData, ushort usDataSize);
	bool OnUserServiceGameServerListSuccess(pvoid pvData, ushort usDataSize);
	bool OnUserServiceGameServerListFailure(pvoid pvData, ushort usDataSize);
	bool OnUserServiceGameKeySuccess(pvoid pvData, ushort usDataSize);
	bool OnUserServiceGameKeyFailure(pvoid pvData, ushort usDataSize);


	//校验
public:
	bool IsGameServerExists();
	bool IsGameKeyValid();
	bool IsReadyToEnterGame();
	void InvalidateGameKey()
	{
		ZeroMemory(&this->m_GameKey, sizeof(this->m_GameKey));

		this->m_gamekeyEventModule.OnRequestFailure();
	}

public:
	bool SendData(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
	{
		if (this->m_pBindParameter == NULL) return false;

		return NetworkEngine->SendData(this->m_pBindParameter->uSocketId, usMainId, usSubId, pvData, usDataSize);
	}

	void Disconnect()
	{
		this->m_connEventModule.m_bNeedReRequest = false;
		this->m_loginEventModule.m_bNeedReRequest = false;

		if (this->m_pBindParameter != NULL)
		{
			NetworkEngine->Disconnect(this->m_pBindParameter->uSocketId);
		}
	}
};


#endif
