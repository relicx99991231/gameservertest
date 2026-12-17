/*****************************************************************
* File Name		: Locker.h
* Description	: 
* Author		: 
* Date			: 2021-03-31 14:27:04
*****************************************************************/
#ifndef Locker_H_2021_03_31_14_27_04
#define Locker_H_2021_03_31_14_27_04





class Locker
{
public:
	Locker(){}
	~Locker(){}

	std::recursive_mutex& GetInstance(){ return this->m_cs; }

	bool TryLock()
	{
		if (this->m_cs.try_lock())
		{
			return true;
		}

		return false;
	}

	void Lock(){ this->m_cs.lock(); }

	void UnLock(){ this->m_cs.unlock(); }

private:
	std::recursive_mutex		m_cs;
};










#endif
