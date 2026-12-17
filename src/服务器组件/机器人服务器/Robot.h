/*****************************************************************
* File Name		: Robot.h
* Description	: 
* Author		: 
* Date			: 2022-05-24 16:05:56
*****************************************************************/
#ifndef Robot_H_2022_05_24_16_05_56
#define Robot_H_2022_05_24_16_05_56





class Robot
{
private:
	uint											m_uRobotId;

	ClientLogin										m_ClientLogin;
	ClientGame										m_ClientGame;

public:
	Robot(uint uRobotId)
	{
		this->m_uRobotId = uRobotId;
	}
	~Robot()
	{

	}

	void InitLogin(wchar * sAccount, wchar * sPassword)
	{
		PGameRuntimeConfig pRuntimeCfg = &PFrameService->m_GameRuntimeConfig;
		PRobotConfig pRobotCfg = &PFrameService->m_RobotConfig;

		wchar sMachineId[MachineIdLen] = { 0 };

		this->m_ClientLogin.Init(
			this->m_uRobotId * 2 -1,
			pRuntimeCfg->sCenterIP,
			pRuntimeCfg->usCenterPort,
			sAccount,
			sPassword,
			pRobotCfg->sMachineId);
	}

	void InitGame()
	{
		this->m_ClientGame.Init(this->m_uRobotId * 2);
	}

	void OnConnect(uint uConnId, PBindParameter pBindParameter)
	{
		uint uLoginConnId = this->m_uRobotId * 2 - 1;
		uint uGameConnId = this->m_uRobotId * 2;

		if (uConnId == uLoginConnId)
		{
			this->m_ClientLogin.OnConnect(pBindParameter);
		}
		else if (uConnId == uGameConnId)
		{
			this->m_ClientGame.OnConnect(pBindParameter);
		}
		else
		{
			ErrorLog(TEXT("机器人连接成功连接Id[%d]异常，不应该存在此逻辑"), uConnId);
		}
	}

	void OnDisconnect(uint uConnId)
	{
		uint uLoginConnId = this->m_uRobotId * 2 - 1;
		uint uGameConnId = this->m_uRobotId * 2;

		if (uConnId == uLoginConnId)
		{
			this->m_ClientLogin.OnDisconnect();
		}
		else if (uConnId == uGameConnId)
		{
			this->m_ClientGame.OnDisconnect();
		}
		else
		{
			ErrorLog(TEXT("机器人连接断开连接Id[%d]异常，不应该存在此逻辑"), uConnId);
		}
	}

	bool OnMessage(uint uConnId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
	{
		bool bRet = false;

		uint uLoginConnId = this->m_uRobotId * 2 - 1;
		uint uGameConnId = this->m_uRobotId * 2;

		if (uConnId == uLoginConnId)
		{
			bRet = this->m_ClientLogin.OnMessage(usMainId, usSubId, pvData, usDataSize);
		}
		else if (uConnId == uGameConnId)
		{
			bRet = this->m_ClientGame.OnMessage(usMainId, usSubId, pvData, usDataSize);
		}
		else
		{
			ErrorLog(TEXT("机器人消息连接Id[%d]异常，不应该存在此逻辑"), uConnId);
		}

		return bRet;
	}

	void OnTimer()
	{
		this->m_ClientLogin.OnTimerTick();

		this->m_ClientGame.OnTimerTick();

		if (this->m_ClientLogin.IsReadyToEnterGame())
		{
			this->m_ClientGame.Update(&this->m_ClientLogin);
		}
	}
};







#endif
