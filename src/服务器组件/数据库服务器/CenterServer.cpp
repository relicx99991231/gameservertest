#include "stdafx.h"



CenterServer::CenterServer()
{
	this->m_pBindParameter = NULL;
	this->SetConnectionStatus(CS_Invalid);
}

CenterServer::~CenterServer()
{

}

void CenterServer::OnLink(PBindParameter pBindParameter)
{
	this->m_pBindParameter = pBindParameter;

	this->SetConnectionStatus(CS_Online);

	pBindParameter->OnLoginSuccess(this);
}

void CenterServer::OnShut()
{
	this->m_pBindParameter = NULL;

	this->SetConnectionStatus(CS_Offline);
}

void CenterServer::OnRegisterSuccess(PBindParameter pBindParameter)
{
	this->OnLink(pBindParameter);
}

bool CenterServer::SendMessage(ushort usMainId, ushort usSubId, pvoid pvData/* = NULL*/, ushort usDataSize/* = 0*/)
{
	if (this->IsOnline())
	{
		return PFrameService->SendMessage(this->m_pBindParameter->uSocketId, usMainId, usSubId, pvData, usDataSize);
	}

	return false;
}

bool CenterServer::OnNetworkMessage(ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize)
{
	bool bSuccess = true;

	switch (usMainId)
	{
	case MainId_CS_SMSLoginMessage:
		{
			bSuccess = this->OnCenterSMSLoginMessage(usSubId, pvData, usDataSize);
		}
		break;
	default:
		{
			throw Error_UnHandle;
		}
	}

	return bSuccess;
}

bool CenterServer::OnCenterSMSLoginMessage(ushort usSubId, pvoid pvData, ushort usDataSize)
{
	switch (usSubId)
	{
	case SubId_CS_SMSLoginMessage_L2S_PhoneCode:
		{
			if (usDataSize != sizeof(SubCSSMSLoginMessageL2S_PhoneCode))
			{
				ErrorLog(TEXT("无效的验证码消息！！"));
				return true;
			}

			PSubCSSMSLoginMessageL2S_PhoneCode pReq = (PSubCSSMSLoginMessageL2S_PhoneCode)pvData;

			SubCSSMSLoginMessageS2L_PhoneCode Rep = { 0 };
			Rep.uServerId = pReq->uServerId;

			uint uCode = RandS() * RandS() % 900000 + 100000;

			#ifdef _DEBUG
			uCode = 111111;
			#endif

			TCHAR sContent[100] = { 0 };
			_stprintf_s(sContent, TEXT("您的验证码是%d，在2分钟内输入有效。如非本人操作请忽略此短信。"), uCode);

			TCHAR sSource[1024] = { 0 };
			_stprintf_s(sSource, TEXT("apikey=%s&mobile=%s&content=%s"), PFrameService->m_SMSConfig.sMonYunAPIKey, pReq->sPhoneNum, sContent);

			int nResult = PFrameService->m_pfSendSMS(CW2A(sSource));

			switch (nResult)
			{
			case 0:
				{
					InfoLog(TEXT("短信请求成功：[%s]-%d"), pReq->sPhoneNum, uCode);

					_tcsncpy_s(Rep.sPhoneNum, pReq->sPhoneNum, CountArray(Rep.sPhoneNum));
					Rep.uCode = uCode;
					Rep.cbSuccess = 1;

					this->SendMessage(MainId_CS_SMSLoginMessage, SubId_CS_SMSLoginMessage_S2L_PhoneCode, &Rep, sizeof(Rep));

					return true;
				}
				break;
			case -100003:	//用户欠费
				{
					ErrorLog(TEXT("短信请求失败：[%s]-%d 已经欠费"), pReq->sPhoneNum, uCode);
				}
				break;
			case -100001:	//鉴权不通过, 请检查账号, 密码, 时间戳, 固定串, 以及MD5算法是否按照文档要求进行设置
			case -100002:	//用户多次鉴权不通过, 请检查帐号, 密码, 时间戳, 固定串, 以及MD5算法是否按照文档要求进行设置
			case -100004:	//custid或者exdata字段填写不合法
			case -100011:	//短信内容超长
			case -100012:	//手机号码不合法
			case -100014:	//手机号码超过最大支持数量（1000）
			case -100029:	//端口绑定失败
			case -100056:	//用户账号登录的连接数超限
			case -100057:	//用户账号登录的IP错误
			case -100999:	//平台数据库内部错误
				{
					ErrorLog(TEXT("短信请求失败：[%s]-%d 错误码:%d"), pReq->sPhoneNum, uCode, nResult);
				}
				break;
			}

			
			_tcsncpy_s(Rep.sPhoneNum, pReq->sPhoneNum, CountArray(Rep.sPhoneNum));
			Rep.uCode = uCode;
			Rep.cbSuccess = 0;
			Rep.cbErrorCode = SMSError_SystemError;

			this->SendMessage(MainId_CS_SMSLoginMessage, SubId_CS_SMSLoginMessage_S2L_PhoneCode, &Rep, sizeof(Rep));

			return true;
		}
		break;
	default:
		break;
	}

	return true;
}