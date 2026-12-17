/*****************************************************************
* File Name		: SMSServer.h
* Description	: 
* Author		: 
* Date			: 2021-08-22 09:28:41
*****************************************************************/
#ifndef SMSServer_H_2021_08_22_09_28_41
#define SMSServer_H_2021_08_22_09_28_41









class SMSServer : public ServerBase
{
public:
	SMSServer();

	~SMSServer();

	virtual bool OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize);
};









#endif
