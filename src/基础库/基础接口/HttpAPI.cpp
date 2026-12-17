#include "stdafx.h"

extern "C" _declspec(dllexport) bool HttpDownload(const char * sURL, std::list<std::string> * pHeaders, byte * pbResult, DWORD &uResultSize)
{
	return ConnectHttpServer(sURL, CHttpConnection::HTTP_VERB_POST, pHeaders, NULL, 0, pbResult, uResultSize);
}