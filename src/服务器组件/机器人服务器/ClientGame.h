/*****************************************************************
* File Name		: ClientGame.h
* Description	: 
* Author		: 
* Date			: 2022-05-24 16:54:52
*****************************************************************/
#ifndef ClientGame_H_2022_05_24_16_54_52
#define ClientGame_H_2022_05_24_16_54_52

enum ClientGameStatus
{
	CGS_None,
	CGS_Gaming,
	CGS_Quiting
};


class ClientGame
{
private:
	ClientGameStatus								m_cgs;
	uint											m_uConnId;
	PBindParameter									m_pBindParameter;

private:
	ClientLogin *									m_pClientLogin;

private:
	EventModule										m_connEventModule;
	EventModule										m_loginEventModule;
	EventModule										m_noticeEventModule;

public:
	ClientGame();

	~ClientGame();

	void Init(uint uConnId);

	void InitAllEventModule();

	void InitConnEvent();
	void InitLoginEvent();
	void InitNoticeEvent();
	void InitTakeGoodsEvent() {}
	void InitUseGoodsEvent() {}

public:
	void Update(ClientLogin * pClientLogin);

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

	bool OnLoginMessageRoleLoginSuccess(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageRoleLoginFailure(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageRoleLoginWaiting(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageRoleLoginOtherPlace(pvoid pvData, ushort usDataSize);
	bool OnLoginMessageRoleAuthInvalidate(pvoid pvData, ushort usDataSize);

	bool OnRoleMessageRoleBaseInfo(pvoid pvData, ushort usDataSize);
	bool OnRoleMessageRoleGoods(pvoid pvData, ushort usDataSize);
	bool OnRoleMessageRoleSkill(pvoid pvData, ushort usDataSize);


	bool OnUnitMessageNoticeMove(pvoid pvData, ushort usDataSize);
	bool OnUnitMessageNoticeAttack(pvoid pvData, ushort usDataSize);

	bool OnUnitMessageNoticeUnitEnter(pvoid pvData, ushort usDataSize);
	bool OnUnitMessageNoticeUnitLeave(pvoid pvData, ushort usDataSize);
	bool OnUnitMessageNoticeUnitAlive(pvoid pvData, ushort usDataSize);
	bool OnUnitMessageNoticeUnitDeath(pvoid pvData, ushort usDataSize);

	

	//校验
public:
	bool IsIdle() { return this->m_cgs == CGS_None; }
	bool IsQuiting() { return this->m_cgs == CGS_Quiting; }
	bool IsGaming() { return this->m_cgs == CGS_Gaming; }

public:
	bool SendData(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
	{
		if (this->m_pBindParameter == NULL) return false;

		return NetworkEngine->SendData(this->m_pBindParameter->uSocketId, usMainId, usSubId, pvData, usDataSize);
	}

	void Disconnect()
	{
		this->m_cgs = CGS_Quiting;

		if (this->m_pBindParameter != NULL)
		{
			NetworkEngine->Disconnect(this->m_pBindParameter->uSocketId);
		}
	}
};



#endif
