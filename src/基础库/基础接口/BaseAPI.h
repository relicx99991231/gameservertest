// ALIAPI.h: ALIAPI DLL 的主标头文件
//

#ifndef ALIAPI_HEAD_FILE
#define ALIAPI_HEAD_FILE


#define DebugLog(...)		do {\
	WriteLog(__FILE__,__LINE__,__VA_ARGS__);\
} while (0)

void WriteLog(const char *file, int line, const char *format, ...);

#define HttpResultBufferSize			8192

std::string UTF8ToGBK(std::string utf8);
std::string GetTime();
std::string GetNonce();
std::string GetSignature(std::string sStringToSign, std::string sSecret);



#endif