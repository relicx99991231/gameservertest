/*****************************************************************
* File Name		: BasesConfigure.h
* Description	: Configure.
* Author		: 
* Date			: 2016-05-10 09:40:26
*****************************************************************/



#ifndef BasesConfigure_H_2016_05_10_09_40_26
#define BasesConfigure_H_2016_05_10_09_40_26




class Configure
{
private:
	/*
	 * uSize为返回数据占用空间最大大小
	 */
	static pbyte GetConfigure(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, uint& uSize, uint uEncryptKey);

	/*
	 * uSize为写入数据占用空间大小
	 */
	static bool SetConfigure(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, pbyte pbData, uint uSize, uint uEncryptKey);

	/*
	 * uSize为返回数据占用空间最大大小
	 */
	static pbyte GetConfigureS(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, uint& uSize);

	/*
	 * uSize为写入数据占用空间大小
	 */
	static bool SetConfigureS(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, pwchar sData);

	static bool AdjustThreadBuffer(uint uNeedSize);
public:
	static void SafeClearConfigure();
	static int64 GetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Default, pwchar sFileName, uint uEncryptKey);
	static bool SetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Value, pwchar sFileName, uint uEncryptKey);
	static bool GetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sReturnedString, uint uSize, pwchar sDefault, pwchar sFileName, uint uEncryptKey);
	static bool SetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sString, pwchar sFileName, uint uEncryptKey);
	static bool GetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructOut, uint uStructSize, pbyte pbDefault, pwchar sFileName, uint uEncryptKey);
	static bool SetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructIn, uint uStructSize, pwchar sFileName, uint uEncryptKey);
};




#endif