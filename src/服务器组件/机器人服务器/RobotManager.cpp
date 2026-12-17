#include "stdafx.h"

RobotManager* g_pRobotManager = NULL;

RobotManager::RobotManager()
{
	this->m_uRobotIndex = 1;

	g_pRobotManager = this;
}

RobotManager::~RobotManager()
{
	g_pRobotManager = NULL;
}

RobotManager* RobotManager::GetInstance()
{
	return g_pRobotManager;
}

void RobotManager::OnLoadRobot(wchar* sAccount, wchar* sPassword)
{
	auto iter = this->m_mapRobots.find(sAccount);

	if (iter != this->m_mapRobots.end())
	{
		ErrorLog(TEXT("加载机器人账号异常，重复账号信息[%s]"), sAccount);
		return;
	}

	uint uRobotId = this->m_uRobotIndex;

	Robot* pRobot = GNew Robot(uRobotId);

	pRobot->InitLogin(sAccount, sPassword);
	pRobot->InitGame();

	this->m_mapRobots[sAccount] = pRobot;
	this->m_mapIdRobots[uRobotId] = pRobot;

	this->m_uRobotIndex++;
}

Robot* RobotManager::GetRobot(uint uRobotId)
{
	auto iter = this->m_mapIdRobots.find(uRobotId);

	if (iter != this->m_mapIdRobots.end())
	{
		return iter->second;
	}

	ErrorLog(TEXT("查找机器人[%d]失败，未找到该机器人"));

	return NULL;
}
