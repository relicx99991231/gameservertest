#include "BasesIncludes.h"

#define NumLengthMax					20		//64位

typedef struct tagConfigBufferInfo
{
	uint				uLen;
	pbyte				pbBuffer;
	~tagConfigBufferInfo()
	{
		SafeDeleteArray(pbBuffer);
	}
}ConfigBufferInfo, *PConfigBufferInfo;

thread_local ConfigBufferInfo g_ConfigBufferInfo = { 0, NULL };

pbyte Configure::GetConfigure(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, uint& uSize, uint uEncryptKey)
{
	//首先获取HEX数据 空间最大大小为 (uSize*2[1字节对应2个HEX]+1[终止符])*sizeof(wchar)
	//然后将HEX转换为Bytes
	//然后将BytesDecode.

	if (uSize == 0)
	{
		return NULL;
	}

	uint uHexDataSize = uSize * 2 + 1;

	if (Configure::AdjustThreadBuffer(uHexDataSize * sizeof(wchar) + uSize) == false)
	{
		return NULL;
	}

	pbyte pbDecript = g_ConfigBufferInfo.pbBuffer;

	pwchar sHexData = (pwchar)(pbDecript + uSize);

	GetPrivateProfileString(sAppName, sKeyName, L"", sHexData, uHexDataSize, sConfigureFile);
	sHexData[uHexDataSize - 1] = 0;

	uint uResultLength = (uint)wcslen(sHexData);

	if (uResultLength == 0 || uResultLength % 2 != 0)
	{
		return NULL;
	}

	if (NString::HexToBytes(sHexData, uResultLength, pbDecript) == false)
	{
		return NULL;
	}

	uSize = uResultLength / 2;

	if(uEncryptKey != 0) DecryptBufferWithKey(pbDecript, uSize, uEncryptKey);

	return pbDecript;
}

bool Configure::SetConfigure(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, pbyte pbData, uint uSize, uint uEncryptKey)
{
	//首先将BytesEcode
	//然后将数据转换为HEX数据, 空间大小为 (uSize*2[1字节对应2个HEX]+1[终止符])*sizeof(wchar)

	if (uSize == 0 || pbData == NULL)
	{
		return false;
	}

	uint uHexDataSize = uSize * 2 + 1;

	if (Configure::AdjustThreadBuffer(uHexDataSize * sizeof(wchar) + uSize) == false)
	{
		return NULL;
	}

	pbyte pbEncript = g_ConfigBufferInfo.pbBuffer;

	memcpy(pbEncript, pbData, uSize);

	pwchar sHexData = (pwchar)(pbEncript + uSize);

	if (uEncryptKey != 0) EncryptBufferWithKey(pbEncript, uSize, uEncryptKey);

	NString::BytesToHex(pbEncript, uSize, sHexData);

	sHexData[uHexDataSize - 1] = 0;

	if (WritePrivateProfileString(sAppName, sKeyName, sHexData, sConfigureFile) == FALSE)
	{
		return false;
	}

	return true;
}



pbyte Configure::GetConfigureS(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, uint& uSize)
{
	//首先获取HEX数据 空间最大大小为 (uSize*2[1字节对应2个HEX]+1[终止符])*sizeof(wchar)
	//然后将HEX转换为Bytes
	//然后将BytesDecode.

	if (uSize == 0)
	{
		return NULL;
	}

	uint uStringSize = uSize + 1;

	if (Configure::AdjustThreadBuffer(uStringSize * sizeof(wchar)) == false)
	{
		return NULL;
	}

	pwchar sResult = (pwchar)(g_ConfigBufferInfo.pbBuffer);

	GetPrivateProfileString(sAppName, sKeyName, L"", sResult, uStringSize, sConfigureFile);
	sResult[uStringSize - 1] = 0;

	uint uResultLength = (uint)wcslen(sResult);

	if (uResultLength == 0)
	{
		return NULL;
	}

	uSize = uResultLength;

	return (pbyte)sResult;
}

bool Configure::SetConfigureS(pwchar sAppName, pwchar sKeyName, pwchar sConfigureFile, pwchar sData)
{
	//首先将BytesEcode
	//然后将数据转换为HEX数据, 空间大小为 (uSize*2[1字节对应2个HEX]+1[终止符])*sizeof(wchar)

	if (sData == NULL)
	{
		return false;
	}

	if (WritePrivateProfileString(sAppName, sKeyName, sData, sConfigureFile) == FALSE)
	{
		return false;
	}

	return true;
}


bool Configure::AdjustThreadBuffer(uint uNeedSize)
{
	if (uNeedSize == 0)
	{
		if (g_ConfigBufferInfo.uLen > 0)
		{
			SafeDeleteArray(g_ConfigBufferInfo.pbBuffer);
		}

		return true;
	}

	uint uAdjustSize = uNeedSize / 8192;

	uAdjustSize = (uAdjustSize + 1) * 8192;

	if (g_ConfigBufferInfo.uLen < uAdjustSize)
	{
		pbyte pbBuffer = GNew byte[uAdjustSize];

		if (pbBuffer == NULL)
		{
			return false;
		}

		SafeDeleteArray(g_ConfigBufferInfo.pbBuffer);

		g_ConfigBufferInfo.pbBuffer = pbBuffer;
		g_ConfigBufferInfo.uLen = uAdjustSize;
	}

	return true;
}

void Configure::SafeClearConfigure()
{
	Configure::AdjustThreadBuffer(0);
}

int64 Configure::GetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Default, pwchar sFileName, uint uEncryptKey)
{
	uint uSize = (NumLengthMax + 1) * sizeof(wchar);

	pbyte pbData = NULL;

	if (uEncryptKey != 0)
	{
		pbData = Configure::GetConfigure(sAppName, sKeyName, sFileName, uSize, uEncryptKey);
	}
	else
	{
		pbData = Configure::GetConfigureS(sAppName, sKeyName, sFileName, uSize);
	}

	if (pbData == NULL)
	{
		return n64Default;
	}

	int64 n64Result = _wtoi64((pwchar)pbData);

	return n64Result;
}

bool Configure::SetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Value, pwchar sFileName, uint uEncryptKey)
{
	wchar sInteger[NumLengthMax + 1];
	_i64tow_s(n64Value, sInteger, NumLengthMax + 1, 10);

	sInteger[NumLengthMax] = 0;

	if (uEncryptKey != 0)
	{
		uint uLen = (uint)((wcslen(sInteger) + 1) * sizeof(wchar));

		if (Configure::SetConfigure(sAppName, sKeyName, sFileName, (pbyte)sInteger, uLen, uEncryptKey) == false)
		{
			return false;
		}
	}
	else
	{
		if (Configure::SetConfigureS(sAppName, sKeyName, sFileName, sInteger) == false)
		{
			return false;
		}
	}

	return true;
}

bool Configure::GetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sReturnedString, uint uSize, pwchar sDefault, pwchar sFileName, uint uEncryptKey)
{
	uint uMemSize = uSize * sizeof(wchar);

	pbyte pbData = NULL;

	if (uEncryptKey != 0)
	{
		pbData = Configure::GetConfigure(sAppName, sKeyName, sFileName, uMemSize, uEncryptKey);
	}
	else
	{
		pbData = Configure::GetConfigureS(sAppName, sKeyName, sFileName, uMemSize);
	}
	
	bool bResult = true;

#pragma warning(disable:4996)
	if (pbData == NULL)
	{
		wcsncpy(sReturnedString, sDefault, uSize - 1);
		bResult = false;
	}
	else
	{
		wcsncpy(sReturnedString, (pwchar)pbData, uSize - 1);
	}
#pragma warning(default:4996)

	sReturnedString[uSize - 1] = 0;

	return bResult;
}

bool Configure::SetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sString, pwchar sFileName, uint uEncryptKey)
{
	if (uEncryptKey != 0)
	{
		uint uLen = (uint)((wcslen(sString) + 1) * sizeof(wchar));

		if (Configure::SetConfigure(sAppName, sKeyName, sFileName, (pbyte)sString, uLen, uEncryptKey) == false)
		{
			return false;
		}
	}
	else
	{
		if (Configure::SetConfigureS(sAppName, sKeyName, sFileName, sString) == false)
		{
			return false;
		}
	}

	return true;
}

bool Configure::GetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructOut, uint uStructSize, pbyte pbDefault, pwchar sFileName, uint uEncryptKey)
{
	uint uSizeOut = uStructSize;

	pbyte pbData = Configure::GetConfigure(sAppName, sKeyName, sFileName, uSizeOut, uEncryptKey);

	if (pbData == NULL || uSizeOut != uStructSize)
	{
		memcpy(pbStructOut, pbDefault, uStructSize);
		return false;
	}

	memcpy(pbStructOut, pbData, uStructSize);

	return true;
}

bool Configure::SetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructIn, uint uStructSize, pwchar sFileName, uint uEncryptKey)
{
	if (Configure::SetConfigure(sAppName, sKeyName, sFileName, pbStructIn, uStructSize, uEncryptKey) == false)
	{
		return false;
	}

	return true;
}


