#ifndef HTTPCONN_HEAD_FILE
#define HTTPCONN_HEAD_FILE







bool ConnectHttpServerEx(const TCHAR * sServer, int iPort, int iVerb, std::list<std::string> * pHeaders, TCHAR * sObject, void * pRequest, DWORD dwLength, byte * pResult, DWORD & dwResult);

bool ConnectHttpServer(const TCHAR * sUrl, int iVerb, std::list<std::string> * pHeaders, void * pRequest, DWORD dwLength, byte * pResult, DWORD & dwResult);
















#endif