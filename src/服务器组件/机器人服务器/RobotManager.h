/*****************************************************************
* File Name		: RobotManager.h
* Description	: 
* Author		: 
* Date			: 2022-05-25 23:56:50
*****************************************************************/
#ifndef RobotManager_H_2022_05_25_23_56_50
#define RobotManager_H_2022_05_25_23_56_50



typedef std::map<std::wstring, Robot*>			RobotMap;
typedef std::map<uint, Robot*>					RobotIdMap;

class RobotManager
{
private:
	RobotMap									m_mapRobots;
	RobotIdMap									m_mapIdRobots;

	uint										m_uRobotIndex;

public:
	RobotManager(); 
	~RobotManager();

	static RobotManager* GetInstance();

	static uint ConnIdToRobotId(uint uConnId)
	{
		uint uRet = uConnId / 2;

		if (uConnId % 2 != 0) uRet += 1;
		
		return uRet;
	}

	void OnLoadRobot(wchar* sAccount, wchar* sPassword);

	Robot* GetRobot(uint uRobotId);

	void OnRobotTimer()
	{
		for (auto iter = this->m_mapRobots.begin(); iter != this->m_mapRobots.end(); iter++)
		{
			iter->second->OnTimer();
		}
	}
};


#endif
