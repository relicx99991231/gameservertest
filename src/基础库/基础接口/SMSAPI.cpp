#include "stdafx.h"

#pragma warning(disable: 4996)

extern "C" _declspec(dllexport) int SendSMS(char* sRequest)
{
	std::string sTimestamp = GetTime();
	std::string sNonce = GetNonce();

	std::list<std::string> headers;

	headers.push_back("Accept: *,*/*");
	headers.push_back("Accept-Language: zh-cn");
	headers.push_back("Content-Type: application/x-www-form-urlencoded");
	headers.push_back("AppKey: 251dc780bae31bb70c76b5f0a719cb48");

	headers.push_back("CurTime: " + sTimestamp);
	headers.push_back("Nonce: " + sNonce);

	std::string sAppSecret = "9cd33f11857e";

	std::string sSha1String = sAppSecret + sNonce + sTimestamp;

	SHA1::Context ctx;

	SHA1::Reset(&ctx);
	SHA1::Update(&ctx, (pbyte)sSha1String.c_str(), sSha1String.length());
	SHA1::Final(&ctx);

	std::string sCheckSum = "CheckSum: ";
	sCheckSum = sCheckSum + ctx.sHashA;

	headers.push_back(sCheckSum);

	std::string sURL = "http://api01.monyun.cn:7901/sms/v2/std/single_send";

	byte pRetBuffer[HttpResultBufferSize] = { 0 };

	DWORD dwRetBufferLen = HttpResultBufferSize;

	char sErr[8192] = { 0 };

	bool bRet = ConnectHttpServer(sURL.c_str(), CHttpConnection::HTTP_VERB_POST, &headers, (void*)sRequest, (DWORD)strlen(sRequest), pRetBuffer, dwRetBufferLen);

	if (bRet == false && pRetBuffer == NULL)
	{
		return -1;
	}

	CopyMemory(sErr, pRetBuffer, dwRetBufferLen);

	if (bRet == false)
	{
		DebugLog("Request:%s, Error:%s", sRequest, sErr);

		return -1;
	}
	else
	{
#define TempStringLen			8192
		char resultVersion[TempStringLen];
		memset(resultVersion, 0, TempStringLen);
		strncpy_s(resultVersion, (char*)pRetBuffer, dwRetBufferLen);

		std::string jResult = UTF8ToGBK(resultVersion);

		Json::JReader jReader;

		std::tstring sJErr;

		Json::JDocument* pDoc = jReader.Parse((ptchar)jResult.c_str(), (uint)jResult.length(), true, sJErr);

		if (pDoc == NULL)
		{
			DebugLog("Request:%s, Result:%s, Err:%s", sRequest, jResult.c_str(), sJErr.c_str());
			return -1;
		}

		Json::JValue jValue = pDoc->GetRoot();

		int nResult = -1;

		try
		{
			nResult = (int)jValue[TEXT("result")].ToInt();
		}
		catch (...)
		{
			DebugLog("Request:%s, Result:%s result not found", sRequest, jResult.c_str());
		}

		return nResult;
	}
}