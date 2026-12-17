/*****************************************************************
* File Name		: DBServer.h
* Description	: 
* Author		: 
* Date			: 2022-03-12 22:01:03
*****************************************************************/
#ifndef DBServer_H_2022_03_12_22_01_03
#define DBServer_H_2022_03_12_22_01_03









class DBServer : public ServerBase
{
public:
	DBServer();

	~DBServer();

	virtual bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
};




#endif
