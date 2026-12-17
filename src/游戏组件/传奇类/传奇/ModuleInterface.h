/*****************************************************************
* File Name		: ModuleInterface.h
* Description	: 
* Author		: 
* Date			: 2023-04-27 21:20:05
*****************************************************************/
#ifndef ModuleInterface_H_2023_04_27_21_20_05
#define ModuleInterface_H_2023_04_27_21_20_05


#define LogBase(sFormat, level, type, color, ...)	{ \
														g_pILoggerEngine->WriteLog(level, type, color, NULL, 0, sFormat, ##__VA_ARGS__); \
													}


#define FatalLog(sFormat, ...)						LogBase(sFormat, LL_Fatal, LogType_None, LogColor_Fatal, ##__VA_ARGS__)
#define ErrorLog(sFormat, ...)						LogBase(sFormat, LL_Error, LogType_None, LogColor_Error, ##__VA_ARGS__)
#define InfoLog(sFormat, ...)						LogBase(sFormat, LL_Info, LogType_None, LogColor_Info, ##__VA_ARGS__)
#define NormalLog(type, sFormat, ...)				LogBase(sFormat, LL_Normal, type, LogColor_Info, ##__VA_ARGS__)
#define Warn1Log(sFormat, ...)						LogBase(sFormat, LL_Warn1, LogType_None, LogColor_Warn, ##__VA_ARGS__)
#define Warn2Log(sFormat, ...)						LogBase(sFormat, LL_Warn2, LogType_None, LogColor_Warn, ##__VA_ARGS__)
#define Warn3Log(sFormat, ...)						LogBase(sFormat, LL_Warn3, LogType_None, LogColor_Warn, ##__VA_ARGS__)
#define Debug1Log(sFormat, ...)						LogBase(sFormat, LL_Debug1, LogType_None, LogColor_Debug, ##__VA_ARGS__)
#define Debug2Log(sFormat, ...)						LogBase(sFormat, LL_Debug2, LogType_None, LogColor_Debug, ##__VA_ARGS__)
#define Debug3Log(sFormat, ...)						LogBase(sFormat, LL_Debug3, LogType_None, LogColor_Debug, ##__VA_ARGS__)
#define Debug4Log(sFormat, ...)						LogBase(sFormat, LL_Debug4, LogType_None, LogColor_Debug, ##__VA_ARGS__)



extern ILoggerEngine* g_pILoggerEngine;



class ModuleInterface : public IModuleInterface
{
public:
	virtual ITableFrameSink * CreateTableFrameSink()
	{
		TableFrameSink * pTableFrameSink = NULL;

		try {
			//建立对象
			pTableFrameSink = GNew TableFrameSink();

			if (pTableFrameSink == NULL)
			{
				throw TEXT("创建桌子对象失败");
			}

			return pTableFrameSink;
		}
		catch (wchar * s)
		{
			ErrorLog(TEXT("%s"), s);
		}
		catch (...)
		{

		}

		SafeDelete(pTableFrameSink);

		return pTableFrameSink;
	}

	virtual void ReleaseTableFrameSink(ITableFrameSink* pITableFrameSink)
	{
		SafeDelete(pITableFrameSink);
	}

	virtual bool LoadConfig(wchar* sKindName, ushort usKindId, uint uServerId)
	{
		return true;
	}
};


#endif
