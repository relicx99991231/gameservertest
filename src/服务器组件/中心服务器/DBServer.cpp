#include "stdafx.h"



DBServer::DBServer()
{
	this->m_cbServerKind = SK_DBServer;

	wcsncpy_s(this->m_sServerKindName, TEXT("数据库服务器"), NameLen);
}

DBServer::~DBServer()
{

}

bool DBServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = true;

	return bSuccess;
}