#include "stdafx.h"

#pragma warning(disable: 4996)

extern "C" _declspec(dllexport) bool AddDomainRecord(char* sDomainName, char* sRR, char* sType, char* sValue, WORD wTTL, char* sLine, char* sAccessKeyId, char* sAccessSecret, char* sOut)
{
	const char* sAction = "AddDomainRecord";

	const char* sFormat = "JSON";
	const char* sVersion = "2015-01-09";
	const char* sSignatureMethod = "HMAC-SHA1";
	const char* sSignatureVersion = "1.0";

	std::string sTimestamp = GetTime();
	std::string sNonce = GetNonce();


	char sEncodeData[2048] = { 0 };

	sprintf_s(sEncodeData,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&Line=%s"
		"&RR=%s"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&TTL=%d"
		"&Timestamp=%s"
		"&Type=%s"
		"&Value=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sLine,
		sRR,
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		wTTL,
		sTimestamp.c_str(),
		sType,
		sValue,
		sVersion);


	std::string sStringToSign = "GET&%2F&" + UrlEncode(sEncodeData);
	std::string sEncodeSecret = sAccessSecret;
	sEncodeSecret += '&';

	std::string sSignature = GetSignature(sStringToSign, sEncodeSecret);

	char sRequest[1024];

	sprintf_s(sRequest,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&Line=%s"
		"&RR=%s"
		"&Signature=%s"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&Timestamp=%s"
		"&Type=%s"
		"&TTL=%d"
		"&Value=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sLine,
		sRR,
		sSignature.c_str(),
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		sTimestamp.c_str(),
		sType,
		wTTL,
		sValue,
		sVersion);

	std::string sURL = "http://alidns.aliyuncs.com/?";
	sURL += sRequest;

	byte pRetBuffer[HttpResultBufferSize] = { 0 };

	DWORD dwRetBufferLen = HttpResultBufferSize;

	char sErr[8192] = { 0 };

	bool bRet = ConnectHttpServer(sURL.c_str(), CHttpConnection::HTTP_VERB_GET, NULL, (void*)NULL, (DWORD)0, pRetBuffer, dwRetBufferLen);

	if (bRet == false)
	{
		return false;
	}

	CopyMemory(sErr, pRetBuffer, dwRetBufferLen);

	if (bRet == false)
	{
		free(pRetBuffer);
		DebugLog("Request:%s, Error:%s", sAction, sErr);
	}
	else
	{
#define TempStringLen			8192
		char resultVersion[TempStringLen];
		memset(resultVersion, 0, TempStringLen);
		strncpy_s(resultVersion, (char*)pRetBuffer, dwRetBufferLen);

		free(pRetBuffer);
	}

	return bRet;
}

//¸üÐÂÓòÃû //return {"name": "controlserver", "value": "127.0.0.1", "recordid": "11111111"}
extern "C" _declspec(dllexport) bool UpdateDomainRecord(char* sDomainName, char* sRecordId, char* sRR, char* sType, char* sValue, WORD wTTL, char* sLine, char* sAccessKeyId, char* sAccessSecret, char* sOut)
{
	const char* sAction = "UpdateDomainRecord";

	const char* sFormat = "JSON";
	const char* sVersion = "2015-01-09";
	const char* sSignatureMethod = "HMAC-SHA1";
	const char* sSignatureVersion = "1.0";

	std::string sTimestamp = GetTime();
	std::string sNonce = GetNonce();


	char sEncodeData[2048] = { 0 };

	sprintf_s(sEncodeData,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&Line=%s"
		"&RR=%s"
		"&RecordId=%s"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&TTL=%d"
		"&Timestamp=%s"
		"&Type=%s"
		"&Value=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sLine,
		sRR,
		sRecordId,
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		wTTL,
		sTimestamp.c_str(),
		sType,
		sValue,
		sVersion);


	std::string sStringToSign = "GET&%2F&" + UrlEncode(sEncodeData);
	std::string sEncodeSecret = sAccessSecret;
	sEncodeSecret += '&';

	std::string sSignature = GetSignature(sStringToSign, sEncodeSecret);

	char sRequest[1024];

	sprintf_s(sRequest,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&Line=%s"
		"&RR=%s"
		"&RecordId=%s"
		"&Signature=%s"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&Timestamp=%s"
		"&Type=%s"
		"&TTL=%d"
		"&Value=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sLine,
		sRR,
		sRecordId,
		sSignature.c_str(),
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		sTimestamp.c_str(),
		sType,
		wTTL,
		sValue,
		sVersion);

	std::string sURL = "http://alidns.aliyuncs.com/?";
	sURL += sRequest;

	byte pRetBuffer[HttpResultBufferSize] = { 0 };

	DWORD dwRetBufferLen = HttpResultBufferSize;

	char sErr[8192] = { 0 };

	bool bRet = ConnectHttpServer(sURL.c_str(), CHttpConnection::HTTP_VERB_GET, NULL, (void*)NULL, (DWORD)0, pRetBuffer, dwRetBufferLen);

	if (bRet == false && pRetBuffer == NULL)
	{
		return false;
	}

	CopyMemory(sErr, pRetBuffer, dwRetBufferLen);

	if (bRet == false)
	{
		free(pRetBuffer);
		DebugLog("Request:%s, Error:%s", sAction, sErr);
	}
	else
	{
#define TempStringLen			8192
		char resultVersion[TempStringLen];
		memset(resultVersion, 0, TempStringLen);
		strncpy_s(resultVersion, (char*)pRetBuffer, dwRetBufferLen);

		free(pRetBuffer);

		std::string jResult = UTF8ToGBK(resultVersion);

		Json::JReader jReader;

		std::tstring sJErr;

		Json::JDocument* pDoc = jReader.Parse((ptchar)jResult.c_str(), (uint)jResult.length(), true, sJErr);

		if (pDoc == NULL)
		{
			DebugLog("Request:%s, Result:%s, Err:%s", sRequest, jResult.c_str(), sJErr.c_str());
			return false;
		}

		Json::JValue jValue = pDoc->GetRoot();

		try
		{
			std::string sNewRecordId = jValue[TEXT("RecordId")].ToString();

			std::string sResult = "{";

			sResult += "\"name\": \"";
			sResult += sDomainName;
			sResult += "\"";
			sResult += ", \"value\": \"";
			sResult += sValue;
			sResult += "\"";
			sResult += ", \"recordid\": \"";
			sResult += sNewRecordId;
			sResult += "\"";

			sResult += "}";

			strncpy(sOut, sResult.c_str(), sResult.length());
		}
		catch (...)
		{
			DebugLog("Request:%s, Result:%s RecordId not found", sRequest, jResult.c_str());
			return false;
		}
	}

	return bRet;
}

//return {[{"name": "controlserver", "value": "127.0.0.1", "recordid": "11111111"}]}
extern "C" _declspec(dllexport) bool QueryDomainRecord(char* sDomainName, char* sAccessKeyId, char* sAccessSecret, char* sOut)
{
	const char* sAction = "DescribeDomainRecords";

	const char* sFormat = "JSON";
	const char* sVersion = "2015-01-09";
	const char* sSignatureMethod = "HMAC-SHA1";
	const char* sSignatureVersion = "1.0";

	std::string sTimestamp = GetTime();
	std::string sNonce = GetNonce();


	char sEncodeData[2048] = { 0 };

	sprintf_s(sEncodeData,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&PageSize=500"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&Timestamp=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		sTimestamp.c_str(),
		sVersion);


	std::string sStringToSign = "GET&%2F&" + UrlEncode(sEncodeData);
	std::string sEncodeSecret = sAccessSecret;
	sEncodeSecret += '&';

	std::string sSignature = GetSignature(sStringToSign, sEncodeSecret);


	char sRequest[1024];

	sprintf_s(sRequest,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&PageSize=500"
		"&Signature=%s"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&Timestamp=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sSignature.c_str(),
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		sTimestamp.c_str(),
		sVersion);

	std::string sURL = "http://alidns.aliyuncs.com/?";
	sURL += sRequest;

	byte pRetBuffer[HttpResultBufferSize] = { 0 };

	DWORD dwRetBufferLen = HttpResultBufferSize;

	char sErr[8192] = { 0 };

	bool bRet = ConnectHttpServer(sURL.c_str(), CHttpConnection::HTTP_VERB_GET, NULL, (void*)NULL, (DWORD)0, pRetBuffer, dwRetBufferLen);

	if (bRet == false && pRetBuffer == NULL)
	{
		return false;
	}

	CopyMemory(sErr, pRetBuffer, dwRetBufferLen);

	if (bRet == false)
	{
		free(pRetBuffer);
		DebugLog("Request:%s, Error:%s", sAction, sErr);
	}
	else
	{
#define TempStringLen			8192
		char resultVersion[TempStringLen];
		memset(resultVersion, 0, TempStringLen);
		strncpy(resultVersion, (char*)pRetBuffer, dwRetBufferLen);

		free(pRetBuffer);

		std::string jResult = UTF8ToGBK(resultVersion);

		Json::JReader jReader;

		std::tstring sJErr;

		Json::JDocument* pDoc = jReader.Parse((ptchar)jResult.c_str(), (uint)jResult.length(), true, sJErr);

		if (pDoc == NULL)
		{
			DebugLog("Request:%s, Result:%s, Err:%s", sAction, jResult.c_str(), sJErr.c_str());
			return false;
		}

		Json::JValue jValue = pDoc->GetRoot();

		try
		{
			Json::JValue jRecords = jValue[TEXT("DomainRecords")][TEXT("Record")];

			if (jRecords.IsArray() == false)
			{
				DebugLog("Request:%s, Result:%s, Record NotArray:%s", sAction, jResult.c_str(), sErr);
				return false;
			}

			int size = jRecords.ArraySize();

			std::string sResult = "{\"records\":[";

			for (int i = 0; i < size; i++)
			{
				if (i == 0)
				{
					sResult += "{";
				}
				else
				{
					sResult += ", {";
				}


				sResult += "\"name\": \"" + jRecords[i]["RR"].ToString() + "\"";
				sResult += ", \"value\": \"" + jRecords[i]["Value"].ToString() + "\"";
				sResult += ", \"recordid\": \"" + jRecords[i]["RecordId"].ToString() + "\"";

				sResult += "}";
			}

			sResult += "]}";

			strncpy(sOut, sResult.c_str(), sResult.length());
		}
		catch (...)
		{
			DebugLog("Request:%s, Result:%s, DomainRecords Record not found", sAction, jResult.c_str());
			return false;
		}

		
	}

	return bRet;
}


//return {[{"name": "controlserver", "value": "127.0.0.1", "recordid": "11111111"}]}
extern "C" _declspec(dllexport) bool SendSMSALI(char* sDomainName, char* sAccessKeyId, char* sAccessSecret, char* sOut)
{
	const char* sAction = "DescribeDomainRecords";

	const char* sFormat = "JSON";
	const char* sVersion = "2015-01-09";
	const char* sSignatureMethod = "HMAC-SHA1";
	const char* sSignatureVersion = "1.0";

	std::string sTimestamp = GetTime();
	std::string sNonce = GetNonce();


	char sEncodeData[2048] = { 0 };

	sprintf_s(sEncodeData,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&PageSize=500"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&Timestamp=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		sTimestamp.c_str(),
		sVersion);


	std::string sStringToSign = "GET&%2F&" + UrlEncode(sEncodeData);
	std::string sEncodeSecret = sAccessSecret;
	sEncodeSecret += '&';

	std::string sSignature = GetSignature(sStringToSign, sEncodeSecret);


	char sRequest[1024];

	sprintf_s(sRequest,
		"AccessKeyId=%s"
		"&Action=%s"
		"&DomainName=%s"
		"&Format=%s"
		"&PageSize=500"
		"&Signature=%s"
		"&SignatureMethod=%s"
		"&SignatureNonce=%s"
		"&SignatureVersion=%s"
		"&Timestamp=%s"
		"&Version=%s",
		sAccessKeyId,
		sAction,
		sDomainName,
		sFormat,
		sSignature.c_str(),
		sSignatureMethod,
		sNonce.c_str(),
		sSignatureVersion,
		sTimestamp.c_str(),
		sVersion);

	std::string sURL = "http://alidns.aliyuncs.com/?";
	sURL += sRequest;

	byte pRetBuffer[HttpResultBufferSize] = { 0 };

	DWORD dwRetBufferLen = HttpResultBufferSize;

	char sErr[8192] = { 0 };

	bool bRet = ConnectHttpServer(sURL.c_str(), CHttpConnection::HTTP_VERB_GET, NULL, (void*)NULL, (DWORD)0, pRetBuffer, dwRetBufferLen);

	if (bRet == false && pRetBuffer == NULL)
	{
		return false;
	}

	CopyMemory(sErr, pRetBuffer, dwRetBufferLen);

	if (bRet == false)
	{
		free(pRetBuffer);
		DebugLog("Request:%s, Error:%s", sAction, sErr);
	}
	else
	{
#define TempStringLen			8192
		char resultVersion[TempStringLen];
		memset(resultVersion, 0, TempStringLen);
		strncpy(resultVersion, (char*)pRetBuffer, dwRetBufferLen);

		free(pRetBuffer);

		std::string jResult = UTF8ToGBK(resultVersion);

		Json::JReader jReader;

		std::tstring sJErr;

		Json::JDocument* pDoc = jReader.Parse((ptchar)jResult.c_str(), (uint)jResult.length(), true, sJErr);

		if (pDoc == NULL)
		{
			DebugLog("Request:%s, Result:%s, Err:%s", sAction, jResult.c_str(), sJErr.c_str());
			return false;
		}

		Json::JValue jValue = pDoc->GetRoot();

		try
		{
			Json::JValue jRecords = jValue[TEXT("DomainRecords")][TEXT("Record")];

			if (jRecords.IsArray() == false)
			{
				DebugLog("Request:%s, Result:%s, Record NotArray:%s", sAction, jResult.c_str(), sErr);
				return false;
			}

			int size = jRecords.ArraySize();

			std::string sResult = "{\"records\":[";

			for (int i = 0; i < size; i++)
			{
				if (i == 0)
				{
					sResult += "{";
				}
				else
				{
					sResult += ", {";
				}


				sResult += "\"name\": \"" + jRecords[i]["RR"].ToString() + "\"";
				sResult += ", \"value\": \"" + jRecords[i]["Value"].ToString() + "\"";
				sResult += ", \"recordid\": \"" + jRecords[i]["RecordId"].ToString() + "\"";

				sResult += "}";
			}

			sResult += "]}";

			strncpy(sOut, sResult.c_str(), sResult.length());
		}
		catch (...)
		{
			DebugLog("Request:%s, Result:%s, DomainRecords Record not found", sAction, jResult.c_str());
			return false;
		}


	}

	return bRet;
}