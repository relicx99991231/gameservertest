#include "stdafx.h"



SMSServer::SMSServer()
{
	this->m_cbServerKind = SK_SMSServer;

	wcsncpy_s(this->m_sServerKindName, TEXT("¶ÌÐÅ·þÎñÆ÷"), NameLen);
}

SMSServer::~SMSServer()
{

}

bool SMSServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = true;

	switch (usMainId)
	{
	case MainId_CS_SMSLoginMessage:
		{
			switch (usSubId)
			{
			case SubId_CS_SMSLoginMessage_S2L_PhoneCode:
				{
					PSubCSSMSLoginMessageS2L_PhoneCode pPhoneCode = (PSubCSSMSLoginMessageS2L_PhoneCode)pvData;
;
					uint uServerId = pPhoneCode->uServerId;

					PFrameService->BroadcastLoginServerMessage(uServerId, usMainId, usSubId, pvData, usDataSize);
				}
				break;
			default:
				throw Error_UnHandle;
			}
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}