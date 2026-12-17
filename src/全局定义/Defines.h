/*****************************************************************
* File Name		: Defines.h
* Description	: 
* Author		: 
* Date			: 2021-08-04 20:53:50
*****************************************************************/
#ifndef Defines_H_2021_08_04_20_53_50
#define Defines_H_2021_08_04_20_53_50



// 1 byte
typedef unsigned char					uchar;
typedef uchar							byte;

// 2 bytes
typedef unsigned short					ushort;
typedef wchar_t							wchar;
typedef unsigned short					nchar;
#if defined(_UNICODE)
typedef wchar							tchar;
#else
typedef char							tchar;
#endif

// 4 bytes
typedef unsigned int					uint;
typedef unsigned int					ulong;

// 8 bytes
typedef __int64							int64;
typedef unsigned __int64				uint64;

typedef int64							SCORE;


// pointers
typedef char *							pchar;
typedef uchar *							puchar;
typedef byte *							pbyte;

typedef wchar *							pwchar;
typedef nchar *							pnchar;

typedef tchar *							ptchar;

typedef ushort *						pushort;

typedef int *							pint;
typedef uint *							puint;

typedef void *							pvoid;
typedef float *							pfloat;

typedef int64 *							pint64;
typedef uint64 *						puint64;

#define INT(x)							((int)(x))
#define UINT(x)							((uint)(x))
#define INT64(x)						((int64)(x))
#define UINT64(x)						((uint64)(x))


#define S_ISDIR(x)						(x & _S_IFDIR)
#define S_ISFILE(x)						(x & _S_IFMT)

#define GetLParamX(lp)					((int)(short)LOWORD(lp))
#define GetLParamY(lp)					((int)(short)HIWORD(lp))


#if defined(Platform_Windows)
#define ACCESS							_access
#define MKDIR							_mkdir
#define STAT							_stat
#define S_ISDIR(x)						(x & _S_IFDIR)
#define S_ISFILE(x)						(x & _S_IFMT)
#define RMDIR							_rmdir
#define RMFILE							remove
#define OPEN							_open
#define CLOSE							_close
#define CHDIR							_chdir
#define GETCWD							_getcwd
#else

#define ACCESS							access
#define MKDIR							mkdir
#define STAT							stat
#define RMDIR							rmdir
#define RMFILE							remove
#define S_ISFILE(x)						(x & _S_IFMT)
#define OPEN							open
#define CLOSE							close
#define CHDIR							chdir
#define GETCWD							getcwd
#endif

#if defined(_UNICODE)
#define tstrcpy							wcscpy_s
#define tstrncpy						wcsncpy
#define tstrlen							wcslen
#define tstrnlen						wcsnlen_s
#define tstrcmp							wcscmp
#define tstrncmp						wcsncmp
#define tstrchr							wcschr
#define tstrrchr						wcsrchr
#define taccess							_waccess
#define tmkdir							_wmkdir
#define tstat							_wstat
#define trmdir							_wrmdir
#define trmfile							_wremove
#define topen							_wopen
#define tclose							CLOSE
#define tchdir							_wchdir
#define tgetcwd							_wgetcwd
#define tfopen							_wfopen
#define T(quote)						L##quote
#define SFormatQuote					"%s"
namespace std
{
	typedef wstring						tstring;
	#define to_tstring					to_wstring
};
#else
#define tstrcpy							strcpy
#define tstrncpy						strncpy
#define tstrlen							strlen
#define tstrnlen						strnlen
#define tstrcmp							strcmp
#define tstrncmp						strncmp
#define tstrchr							strchr
#define tstrrchr						strrchr
#define taccess							ACCESS
#define tmkdir							MKDIR
#define tstat							STAT
#define trmdir							RMDIR
#define trmfile							remove
#define topen							OPEN
#define tclose							CLOSE
#define tchdir							CHDIR
#define tgetcwd							GETCWD
#define tfopen							fopen
#define T(quote)						quote
#define SFormatQuote					"%S"
namespace std
{
	typedef string						tstring;
	#define to_tstring					to_string
};
#endif



#define SafeDelete(x)					{if(x) { delete x; x = NULL; }}
#define SafeDeleteArray(x)				{if(x) { delete []x; x = NULL; }}
#define SafeCloseFile(x)				{if(x) { fclose(x); x = NULL; }}
#define SafeCloseHandle(x)				{if(x) { CloseHandle(x); x = NULL; }}

#define Waiting(x)						std::this_thread::sleep_for(std::chrono::milliseconds(x))

#define ConditionWaiting(cond, timeout)	{ \
											if(timeout == 0) \
											{ \
												while ((cond)) \
												{ \
													Waiting(1); \
												} \
											} \
											else \
											{ \
												uint64 u64TickBegin = Time::GetTickCurrent(); \
												while ((cond)) \
												{ \
													uint64 u64TickEnd = Time::GetTickCurrent(); \
													if (u64TickEnd + timeout >= u64TickBegin) \
													{ \
														break; \
													} \
													Waiting(1); \
												} \
											} \
										}




#if !defined(TEXT)
#define __TEXT(quote)					L##quote
#define TEXT(quote)						__TEXT(quote)
#endif

#if !defined(ASSERT)
#define ASSERT(x)						assert(x)
#endif

#if !defined(NULL)
#define NULL							0
#endif

#if !defined(ZeroMemory)
#define ZeroMemory(x, l)				memset(x, 0, l)
#endif

#if !defined(CopyMemory)
#define CopyMemory(d,s,l)				memcpy(d,s,l)
#endif

#if !defined(CountArray)
#define CountArray(x)					(sizeof(x)/sizeof(x[0]))
#endif





#define PathNameLen						(256)
#define	NameLen							(32)
#define Int64LenMax						(65)
#define IntLenMax						(33)
#define IPLen							(16)
#define AccountLenMin					(5)
#define AccountLen						(16)

#define PhoneNumLen						(12)
#define PasswordLen						(33)
#define MachineIdLen					(33)









//////////////////////////////////////////////////////////////////////////
//Log open

enum LogTypeOpenFlag
{
	LogType_None,
	LogType_NetLinkShut,
	LogType_NetRead,
	LogType_Timer,
	LogType_Database,
	LogType_File,
	LogType_Command,
	LogType_HeartBeat,
	LogType_MessageQueueFalse,
	LogType_MessageQueueDelay,
	LogType_KernelMax,

	LogType_UserCustom		= 100,
	LogType_Max				= 1024
};

const wchar g_sLogTypeName[LogType_KernelMax][32] = {
	L"",
	L"网络连接/断开",
	L"网络消息",
	L"定时器",
	L"数据库",
	L"文件",
	L"自定义命令",
	L"心跳",
	L"消息队列失败",
	L"消息队列延迟"
};



//////////////////////////////////////////////////////////////////////////
// MemoryPool


#define GNew									::new (std::nothrow)
#define DeleteArray								delete []

#define SafeDelete(x)							{if(x) { delete x; x = NULL; }}
#define SafeDeleteArray(x)						{if(x) { delete []x; x = NULL; }}


//////////////////////////////////////////////////////////////////////////









#endif
