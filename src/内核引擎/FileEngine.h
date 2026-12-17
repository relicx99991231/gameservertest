/*****************************************************************
* File Name		: FileEngine.h
* Description	: 
* Author		: 
* Date			: 2021-09-09 00:00:00
*****************************************************************/
#ifndef FileEngine_H_2021_09_09_00_00_00
#define FileEngine_H_2021_09_09_00_00_00





class FileEngine : public IFileEngine
{
public:
	FileEngine();

	~FileEngine();

	virtual bool Start();

	virtual void Stop();

	virtual void BindRequestEventHandler(IEvent* pIEvent)
	{
		MessageQueueManager::GetInstance()->BindEventHandler(QET_FileRequest, pIEvent);

	}

	virtual void BindResponseEventHandler(IEvent* pIEvent)
	{
		MessageQueueManager::GetInstance()->BindEventHandler(QET_FileResponse, pIEvent);
	}

public:
	virtual bool SendFileRequest(uint uId, pvoid pvData, uint uDataSize, bool bOrdered = true);

	virtual bool SendFileResponse(uint uId, pvoid pvData, uint uDataSize, bool bOrdered = true);
};



#endif
