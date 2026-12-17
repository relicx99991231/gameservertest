#include "stdafx.h"


ServerBase::ServerBase()
{
	this->m_pBindParameter = NULL;
	this->m_cbServerKind = SK_None;
	this->m_usGameKind = 0;
	this->m_uServerId = 0;
	ZeroMemory(this->m_sServerName, sizeof(this->m_sServerName));
	wcsncpy_s(this->m_sServerKindName, TEXT("未知服务器"), NameLen);

	this->SetConnectionStatus(CS_Invalid);
}

ServerBase::~ServerBase()
{

}

void ServerBase::OnLink(PBindParameter pBindParameter)
{
	this->m_pBindParameter = pBindParameter;

	this->SetConnectionStatus(CS_Online);

	pBindParameter->OnLoginSuccess(this);

	InfoLog(TEXT("[%s-[%s]-[%d:%d]] 连接成功"), this->m_sServerKindName, this->m_sServerName, this->m_usGameKind, this->m_uServerId);
}

void ServerBase::OnShut()
{
	InfoLog(TEXT("[%s-[%s]-[%d:%d]] 断开连接"), this->m_sServerKindName, this->m_sServerName, this->m_usGameKind, this->m_uServerId);

	this->m_pBindParameter = NULL;

	this->SetConnectionStatus(CS_Offline);

	this->m_usGameKind = 0;
	this->m_uServerId = 0;
	ZeroMemory(this->m_sServerName, sizeof(this->m_sServerName));
}

void ServerBase::OnRegister(PSubCSRegisterBase pRegister, PBindParameter pBindParameter)
{
	this->m_usGameKind = pRegister->usGameKind;
	this->m_uServerId = pRegister->uServerId;

	wcsncpy_s(this->m_sServerName, pRegister->sServerName, NameLen);

	this->OnLink(pBindParameter);

	this->SendMessage(MainId_CS_Register, SubId_CS_Register_Rep_RegisterSuccess, NULL, 0);
}

bool ServerBase::SendMessage(ushort usMainId, ushort usSubId, pvoid pvData/* = NULL*/, ushort usDataSize/* = 0*/)
{
	if (this->IsOnline())
	{
		return PFrameService->SendMessage(this->m_pBindParameter->uSocketId, usMainId, usSubId, pvData, usDataSize);
	}

	return false;
}
