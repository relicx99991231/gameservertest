/*****************************************************************
* File Name		: ConfigureEngine.h
* Description	: 
* Author		: 
* Date			: 2020-05-25 10:09:38
*****************************************************************/
#ifndef ConfigureEngine_H_2020_05_25_10_09_38
#define ConfigureEngine_H_2020_05_25_10_09_38



class ConfigureEngine : public IConfigureEngine
{
public:
	virtual bool Start() { return true; }

	virtual void Stop() { }

public:
	virtual void SafeClearConfigure();
	virtual int64 GetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Default, pwchar sFileName, uint uEncryptKey);
	virtual bool SetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Value, pwchar sFileName, uint uEncryptKey);
	virtual bool GetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sReturnedString, uint uSize, pwchar sDefault, pwchar sFileName, uint uEncryptKey);
	virtual bool SetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sString, pwchar sFileName, uint uEncryptKey);
	virtual bool GetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructOut, uint uStructSize, pbyte pbDefault, pwchar sFileName, uint uEncryptKey);
	virtual bool SetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructIn, uint uStructSize, pwchar sFileName, uint uEncryptKey);
};


#endif
