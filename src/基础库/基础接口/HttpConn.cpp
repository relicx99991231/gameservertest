#include "stdafx.h"

#define TempStringLen			4096
#define FileBufferLen			8192

bool ConnectHttpServerEx(const TCHAR * sServer, int iPort, int iVerb, std::list<std::string> * pHeaders, TCHAR * sObject, void* pRequest, DWORD dwLength, byte * pResult, DWORD & dwResult)
{
	CInternetSession cInternetSession("BaseAPIAgent");
	CHttpConnection * pHttpConnection = NULL;
	CHttpFile * pHttpFile = NULL;

	cInternetSession.SetOption(INTERNET_OPTION_CONNECT_TIMEOUT, 5000); //联接超时设置
	cInternetSession.SetOption(INTERNET_OPTION_CONNECT_RETRIES, 1);  //重试1次

	TCHAR pszErrorMsg[TempStringLen];

	try
	{
		pHttpConnection = cInternetSession.GetHttpConnection(sServer, (INTERNET_PORT)iPort);
	}
	catch (CInternetException * e)
	{
		memset(pszErrorMsg, 0, sizeof(pszErrorMsg));
		e->GetErrorMessage(pszErrorMsg, TempStringLen - 1);
		e->Delete();
		DebugLog(TEXT("连接HTTP服务器失败 %s"), pszErrorMsg);
		cInternetSession.Close();
		return false;
	}

	pHttpFile = pHttpConnection->OpenRequest(iVerb, sObject);

	if (pHttpFile == NULL)
	{
		DebugLog(TEXT("打开HTTP请求失败 %d"), GetLastError());

		pHttpConnection->Close();
		cInternetSession.Close();
		delete pHttpConnection;
		return false;
	}
	try
	{
		if (pHeaders != NULL)
		{
			for (auto iter = pHeaders->begin(); iter != pHeaders->end(); iter++)
			{
				pHttpFile->AddRequestHeaders((*iter).c_str());
			}
		}

		if (!pHttpFile->SendRequest(NULL, 0, pRequest, dwLength))
		{
			DebugLog(TEXT("发送HTTP请求失败 %d"), GetLastError());

			pHttpFile->Close();
			pHttpConnection->Close();
			cInternetSession.Close();
			delete pHttpConnection;
			delete pHttpFile;
			return false;
		}
	}
	catch (CInternetException * e)
	{
		memset(pszErrorMsg, 0, sizeof(pszErrorMsg));
		e->GetErrorMessage(pszErrorMsg, TempStringLen - 1);
		e->Delete();
		DebugLog(TEXT("发送HTTP请求失败 %s"), pszErrorMsg);
		pHttpConnection->Close();
		cInternetSession.Close();
		pHttpFile->Close();
		delete pHttpConnection;
		delete pHttpFile;
		return false;
	}

	DWORD dwStatusCode = 0;

	if (!pHttpFile->QueryInfoStatusCode(dwStatusCode))
	{
		DebugLog(TEXT("查询HTTP结果失败 %d"), GetLastError());

		pHttpFile->Close();
		pHttpConnection->Close();
		cInternetSession.Close();
		delete pHttpConnection;
		delete pHttpFile;
		return false;
	}

	UINT uResultDataLenMax = dwResult;
	UINT uResultDataLen = 0;

	try
	{
		byte cbFileBuffer[FileBufferLen];
		UINT uLen = 0;
		UINT uReadLen = uResultDataLenMax >= FileBufferLen ? FileBufferLen : uResultDataLenMax;

		while (uReadLen > 0 && (uLen = pHttpFile->Read(cbFileBuffer, uReadLen)) > 0)
		{
			memcpy(&pResult[uResultDataLen], cbFileBuffer, uLen);

			uResultDataLen += uLen;

			UINT uLeftMax = uResultDataLenMax - uResultDataLen;

			uReadLen = uLeftMax >= FileBufferLen ? FileBufferLen : uLeftMax;
		}
	}
	catch (CInternetException * e)
	{
		memset(pszErrorMsg, 0, sizeof(pszErrorMsg));
		e->GetErrorMessage(pszErrorMsg, TempStringLen - 1);
		e->Delete();
		DebugLog(TEXT("读取数据失败 %s"), pszErrorMsg);

		pHttpFile->Close();
		pHttpConnection->Close();
		cInternetSession.Close();
		delete pHttpConnection;
		delete pHttpFile;
		return false;
	}

	pHttpFile->Close();
	delete pHttpConnection;
	delete pHttpFile;
	

	dwResult = uResultDataLen;

	if (dwStatusCode != HTTP_STATUS_OK)
	{
		return false;
	}

	return true;
}

bool ConnectHttpServer(const TCHAR * sUrl, int iVerb, std::list<std::string> * pHeaders, void * pRequest, DWORD dwLength, byte * pResult, DWORD & dwResult)
{
	CString strServer;
	CString strObject;
	INTERNET_PORT wPort = 0;
	DWORD dwType = 0;

	BOOL bResult = AfxParseURL(sUrl, dwType, strServer, strObject, wPort);

	if (!bResult)
	{
		return false;
	}

	bool bRet = ConnectHttpServerEx(strServer.GetBuffer(), wPort, iVerb, pHeaders, strObject.GetBuffer(), pRequest, dwLength, pResult, dwResult);

	strServer.ReleaseBuffer();
	strObject.ReleaseBuffer();

	return bRet;
}
