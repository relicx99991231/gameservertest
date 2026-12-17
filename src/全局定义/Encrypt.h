/*****************************************************************
* File Name		: Encrypt.h
* Description	: 
* Author		: 
* Date			: 2021-04-15 20:57:14
*****************************************************************/
#ifndef Encrypt_H_2021_04_15_20_57_14
#define Encrypt_H_2021_04_15_20_57_14


#define EncryptModFlag				0x7fffffff

inline uint GetEncryptKey(uint uKey)
{
	uKey = (uKey * 214013U + 2531011U) & EncryptModFlag;

	return uKey;
}

inline uint SKeyToUKey(pnchar sKey, uint uKeyLen)
{
	uint uKey = 0;

	for (uint i = 0; i < uKeyLen; i++)
	{
		uKey = uKey + sKey[i];
		uKey = GetEncryptKey(uKey);
	}

	return uKey;
}

inline void EncryptBufferWithKey(pbyte cbBuffer, uint uSize, uint uKey)
{
	uint uEncryptKey = uKey + uSize;

	for (uint uIter = 0; uIter < uSize; uIter++)
	{
		uEncryptKey = GetEncryptKey(uEncryptKey);
		cbBuffer[uIter] += (byte)uEncryptKey;

	}
}

inline void DecryptBufferWithKey(pbyte cbBuffer, uint uSize, uint uKey)
{
	uint uEncryptKey = uKey + uSize;

	for (uint uIter = 0; uIter < uSize; uIter++)
	{
		uEncryptKey = GetEncryptKey(uEncryptKey);
		cbBuffer[uIter] -= (byte)uEncryptKey;
	}
}

inline void EncryptBufferWithSKey(pbyte cbBuffer, uint uSize, pnchar sKey, uint uKeyLen)
{
	if (uKeyLen == 0) return;

	uint uEncryptKey = GetEncryptKey(sKey[0]) + uSize;

	for (uint i = 0; i < uKeyLen; i++)
	{
		uEncryptKey += GetEncryptKey(sKey[i]);
		uEncryptKey += GetEncryptKey(sKey[GetEncryptKey(uEncryptKey) % uKeyLen]);

		uEncryptKey = GetEncryptKey(uEncryptKey);

		EncryptBufferWithKey(cbBuffer, uSize, uEncryptKey);
	}
}

inline void DecryptBufferWithSKey(pbyte cbBuffer, uint uSize, pnchar sKey, uint uKeyLen)
{
	if (uKeyLen == 0) return;

	uint uEncryptKey = GetEncryptKey(sKey[0]) + uSize;

	for (uint i = 0; i < uKeyLen; i++)
	{
		uEncryptKey += GetEncryptKey(sKey[i]);
		uEncryptKey += GetEncryptKey(sKey[GetEncryptKey(uEncryptKey) % uKeyLen]);

		uEncryptKey = GetEncryptKey(uEncryptKey);

		DecryptBufferWithKey(cbBuffer, uSize, uEncryptKey);
	}
}




#endif
