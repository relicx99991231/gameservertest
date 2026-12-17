#include "BasesIncludes.h"

void ConfigureEngine::SafeClearConfigure()
{
	return Configure::SafeClearConfigure();
}

int64 ConfigureEngine::GetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Default, pwchar sFileName, uint uEncryptKey)
{
	return Configure::GetConfigureInt(sAppName, sKeyName, n64Default, sFileName, uEncryptKey);
}

bool ConfigureEngine::SetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Value, pwchar sFileName, uint uEncryptKey)
{
	return Configure::SetConfigureInt(sAppName, sKeyName, n64Value, sFileName, uEncryptKey);
}

bool ConfigureEngine::GetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sReturnedString, uint uSize, pwchar sDefault, pwchar sFileName, uint uEncryptKey)
{
	return Configure::GetConfigureString(sAppName, sKeyName, sReturnedString, uSize, sDefault, sFileName, uEncryptKey);
}

bool ConfigureEngine::SetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sString, pwchar sFileName, uint uEncryptKey)
{
	return Configure::SetConfigureString(sAppName, sKeyName, sString, sFileName, uEncryptKey);
}

bool ConfigureEngine::GetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructOut, uint uStructSize, pbyte pbDefault, pwchar sFileName, uint uEncryptKey)
{
	return Configure::GetConfigureStruct(sAppName, sKeyName, pbStructOut, uStructSize, pbDefault, sFileName, uEncryptKey);
}

bool ConfigureEngine::SetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructIn, uint uStructSize, pwchar sFileName, uint uEncryptKey)
{
	return Configure::SetConfigureStruct(sAppName, sKeyName, pbStructIn, uStructSize, sFileName, uEncryptKey);
}
