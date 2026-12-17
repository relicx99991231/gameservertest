/*****************************************************************
* File Name		: CommandEngine.h
* Description	: 
* Author		: 
* Date			: 2020-05-25 09:55:32
*****************************************************************/
#ifndef CommandEngine_H_2020_05_25_09_55_32
#define CommandEngine_H_2020_05_25_09_55_32



class CommandEngine : public ICommandEngine
{
public:
	CommandEngine();
	~CommandEngine();

public:
	virtual bool Start();

	virtual void Stop();

	virtual void BindEventHandler(IEvent* pIEvent);
public:
	virtual bool SendCommand(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered = true);
};


#endif
