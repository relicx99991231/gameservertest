/*****************************************************************
* File Name		: MD5.h
* Description	: MD5.
* Author		: 
* Date			: 2015-6-9 16:53:08
*****************************************************************/

#ifndef MD5_H_2015_6_9_16_53_08
#define MD5_H_2015_6_9_16_53_08





namespace MD5
{
#define MD5BlockSize			64
#define MD5HashLen				16
#define MD5SLen					33
#define MD5MultiPartCount		5
#define MD5MultiPartSLen		((MD5SLen - 1) * MD5MultiPartCount + 1)


	/* Constants for MD5Transform routine. */
#define S11						7
#define S12						12
#define S13						17
#define S14						22
#define S21						5
#define S22						9
#define S23						14
#define S24						20
#define S31						4
#define S32						11
#define S33						16
#define S34						23
#define S41						6
#define S42						10
#define S43						15
#define S44						21


/* F, G, H and I are basic MD5 functions. */
#define MD5F(x, y, z)			(((x) & (y)) | ((~x) & (z)))
#define MD5G(x, y, z)			(((x) & (z)) | ((y) & (~z)))
#define MD5H(x, y, z)			((x) ^ (y) ^ (z))
#define MD5I(x, y, z)			((y) ^ ((x) | (~z)))

/* ROTATE_LEFT rotates x left n bits. */
#define MD5ROTATE_LEFT(x, n)	(((x) << (n)) | ((x) >> (32-(n))))

/* FF, GG, HH, and II transformations for rounds 1, 2, 3, and 4.
Rotation is separate from addition to prevent recomputation. */
#define MD5FF(a, b, c, d, x, s, ac) { \
	(a) += MD5F((b), (c), (d)) + (x)+(uint)(ac); \
	(a) = MD5ROTATE_LEFT((a), (s)); \
	(a) += (b); \
}
#define MD5GG(a, b, c, d, x, s, ac) { \
	(a) += MD5G((b), (c), (d)) + (x)+(uint)(ac); \
	(a) = MD5ROTATE_LEFT((a), (s)); \
	(a) += (b); \
}
#define MD5HH(a, b, c, d, x, s, ac) { \
	(a) += MD5H((b), (c), (d)) + (x)+(uint)(ac); \
	(a) = MD5ROTATE_LEFT((a), (s)); \
	(a) += (b); \
}
#define MD5II(a, b, c, d, x, s, ac) { \
	(a) += MD5I((b), (c), (d)) + (x)+(uint)(ac); \
	(a) = MD5ROTATE_LEFT((a), (s)); \
	(a) += (b); \
}





	typedef struct Context
	{
		uint64						u64BitSize;
		uint64						u64LeftSize;
		byte						cbBuffer[MD5BlockSize];
		uint						uHashs[MD5HashLen / 4];
		byte						cbHash[MD5HashLen];
		nchar						sHash[MD5SLen];
		char						sHashA[MD5SLen];
		nchar						sHashLower[MD5SLen];
		char						sHashLowerA[MD5SLen];

		nchar						sMultiPartHash[MD5MultiPartSLen];
		char						sMultiPartHashA[MD5MultiPartSLen];
	}*PContext;

	inline void Reset(PContext pContext)
	{
		pContext->u64BitSize = 0;
		pContext->u64LeftSize = 0;

		ZeroMemory(pContext->cbBuffer, MD5BlockSize);
		
		pContext->uHashs[0] = 0x67452301;
		pContext->uHashs[1] = 0xefcdab89;
		pContext->uHashs[2] = 0x98badcfe;
		pContext->uHashs[3] = 0x10325476;

		ZeroMemory(pContext->cbHash, sizeof(pContext->cbHash));
		ZeroMemory(pContext->sHash, sizeof(pContext->sHash));
		ZeroMemory(pContext->sHashA, sizeof(pContext->sHashA));
		ZeroMemory(pContext->sHashLower, sizeof(pContext->sHashLower));
		ZeroMemory(pContext->sHashLowerA, sizeof(pContext->sHashLowerA));
	}

	inline void Encode(const puint pIn, pbyte cbBuffer, uint uLen)
	{
		for (uint i = 0, j = 0; j < uLen; i++, j += 4)
		{
			cbBuffer[j] = (byte)(pIn[i] & 0xff);
			cbBuffer[j + 1] = (byte)((pIn[i] >> 8) & 0xff);
			cbBuffer[j + 2] = (byte)((pIn[i] >> 16) & 0xff);
			cbBuffer[j + 3] = (byte)((pIn[i] >> 24) & 0xff);
		}
	}

	inline void Decode(const pbyte cbBuffer, puint pOut, uint uLen)
	{
		for (uint i = 0, j = 0; j < uLen; i++, j += 4)
		{
			pOut[i] = ((uint)cbBuffer[j]) |
				(((uint)cbBuffer[j + 1]) << 8) |
				(((uint)cbBuffer[j + 2]) << 16) |
				(((uint)cbBuffer[j + 3]) << 24);
		}
	}

	inline void Transform(uint uHashs[MD5HashLen / 4], byte cbBlocks[MD5BlockSize])
	{
		uint a = uHashs[0], b = uHashs[1], c = uHashs[2], d = uHashs[3], x[MD5HashLen];

		Decode(cbBlocks, x, MD5BlockSize);

		/* Round 1 */
		MD5FF(a, b, c, d, x[0], S11, 0xd76aa478); /* 1 */
		MD5FF(d, a, b, c, x[1], S12, 0xe8c7b756); /* 2 */
		MD5FF(c, d, a, b, x[2], S13, 0x242070db); /* 3 */
		MD5FF(b, c, d, a, x[3], S14, 0xc1bdceee); /* 4 */
		MD5FF(a, b, c, d, x[4], S11, 0xf57c0faf); /* 5 */
		MD5FF(d, a, b, c, x[5], S12, 0x4787c62a); /* 6 */
		MD5FF(c, d, a, b, x[6], S13, 0xa8304613); /* 7 */
		MD5FF(b, c, d, a, x[7], S14, 0xfd469501); /* 8 */
		MD5FF(a, b, c, d, x[8], S11, 0x698098d8); /* 9 */
		MD5FF(d, a, b, c, x[9], S12, 0x8b44f7af); /* 10 */
		MD5FF(c, d, a, b, x[10], S13, 0xffff5bb1); /* 11 */
		MD5FF(b, c, d, a, x[11], S14, 0x895cd7be); /* 12 */
		MD5FF(a, b, c, d, x[12], S11, 0x6b901122); /* 13 */
		MD5FF(d, a, b, c, x[13], S12, 0xfd987193); /* 14 */
		MD5FF(c, d, a, b, x[14], S13, 0xa679438e); /* 15 */
		MD5FF(b, c, d, a, x[15], S14, 0x49b40821); /* 16 */

		/* Round 2 */
		MD5GG(a, b, c, d, x[1], S21, 0xf61e2562); /* 17 */
		MD5GG(d, a, b, c, x[6], S22, 0xc040b340); /* 18 */
		MD5GG(c, d, a, b, x[11], S23, 0x265e5a51); /* 19 */
		MD5GG(b, c, d, a, x[0], S24, 0xe9b6c7aa); /* 20 */
		MD5GG(a, b, c, d, x[5], S21, 0xd62f105d); /* 21 */
		MD5GG(d, a, b, c, x[10], S22, 0x2441453); /* 22 */
		MD5GG(c, d, a, b, x[15], S23, 0xd8a1e681); /* 23 */
		MD5GG(b, c, d, a, x[4], S24, 0xe7d3fbc8); /* 24 */
		MD5GG(a, b, c, d, x[9], S21, 0x21e1cde6); /* 25 */
		MD5GG(d, a, b, c, x[14], S22, 0xc33707d6); /* 26 */
		MD5GG(c, d, a, b, x[3], S23, 0xf4d50d87); /* 27 */
		MD5GG(b, c, d, a, x[8], S24, 0x455a14ed); /* 28 */
		MD5GG(a, b, c, d, x[13], S21, 0xa9e3e905); /* 29 */
		MD5GG(d, a, b, c, x[2], S22, 0xfcefa3f8); /* 30 */
		MD5GG(c, d, a, b, x[7], S23, 0x676f02d9); /* 31 */
		MD5GG(b, c, d, a, x[12], S24, 0x8d2a4c8a); /* 32 */


		/* Round 3 */
		MD5HH(a, b, c, d, x[5], S31, 0xfffa3942); /* 33 */
		MD5HH(d, a, b, c, x[8], S32, 0x8771f681); /* 34 */
		MD5HH(c, d, a, b, x[11], S33, 0x6d9d6122); /* 35 */
		MD5HH(b, c, d, a, x[14], S34, 0xfde5380c); /* 36 */
		MD5HH(a, b, c, d, x[1], S31, 0xa4beea44); /* 37 */
		MD5HH(d, a, b, c, x[4], S32, 0x4bdecfa9); /* 38 */
		MD5HH(c, d, a, b, x[7], S33, 0xf6bb4b60); /* 39 */
		MD5HH(b, c, d, a, x[10], S34, 0xbebfbc70); /* 40 */
		MD5HH(a, b, c, d, x[13], S31, 0x289b7ec6); /* 41 */
		MD5HH(d, a, b, c, x[0], S32, 0xeaa127fa); /* 42 */
		MD5HH(c, d, a, b, x[3], S33, 0xd4ef3085); /* 43 */
		MD5HH(b, c, d, a, x[6], S34, 0x4881d05); /* 44 */
		MD5HH(a, b, c, d, x[9], S31, 0xd9d4d039); /* 45 */
		MD5HH(d, a, b, c, x[12], S32, 0xe6db99e5); /* 46 */
		MD5HH(c, d, a, b, x[15], S33, 0x1fa27cf8); /* 47 */
		MD5HH(b, c, d, a, x[2], S34, 0xc4ac5665); /* 48 */

		/* Round 4 */
		MD5II(a, b, c, d, x[0], S41, 0xf4292244); /* 49 */
		MD5II(d, a, b, c, x[7], S42, 0x432aff97); /* 50 */
		MD5II(c, d, a, b, x[14], S43, 0xab9423a7); /* 51 */
		MD5II(b, c, d, a, x[5], S44, 0xfc93a039); /* 52 */
		MD5II(a, b, c, d, x[12], S41, 0x655b59c3); /* 53 */
		MD5II(d, a, b, c, x[3], S42, 0x8f0ccc92); /* 54 */
		MD5II(c, d, a, b, x[10], S43, 0xffeff47d); /* 55 */
		MD5II(b, c, d, a, x[1], S44, 0x85845dd1); /* 56 */
		MD5II(a, b, c, d, x[8], S41, 0x6fa87e4f); /* 57 */
		MD5II(d, a, b, c, x[15], S42, 0xfe2ce6e0); /* 58 */
		MD5II(c, d, a, b, x[6], S43, 0xa3014314); /* 59 */
		MD5II(b, c, d, a, x[13], S44, 0x4e0811a1); /* 60 */
		MD5II(a, b, c, d, x[4], S41, 0xf7537e82); /* 61 */
		MD5II(d, a, b, c, x[11], S42, 0xbd3af235); /* 62 */
		MD5II(c, d, a, b, x[2], S43, 0x2ad7d2bb); /* 63 */
		MD5II(b, c, d, a, x[9], S44, 0xeb86d391); /* 64 */

		uHashs[0] += a;
		uHashs[1] += b;
		uHashs[2] += c;
		uHashs[3] += d;
	}

	inline void Update(PContext pContext, pbyte cbBuffer, uint64 u64Size)
	{
		pContext->u64BitSize += (u64Size << 3);

		byte cbBlock[MD5BlockSize] = { 0 };

		uint64 u64Offset = 0;

		if (pContext->u64LeftSize > 0)
		{
			uint64 u64Copy = MD5BlockSize - pContext->u64LeftSize;

			if (u64Size < u64Copy)
			{
				u64Copy = u64Size;
			}

			u64Size -= u64Copy;
			CopyMemory(&pContext->cbBuffer[pContext->u64LeftSize], &cbBuffer[u64Offset], u64Copy);
			pContext->u64LeftSize += u64Copy;
			u64Offset += u64Copy;
		}

		if (pContext->u64LeftSize >= MD5BlockSize)
		{
			Transform(pContext->uHashs, pContext->cbBuffer);
			pContext->u64LeftSize = 0;
		}
		
		uint64 u64Left = u64Size % MD5BlockSize;
		uint64 u64Times = u64Size / MD5BlockSize;

		for (uint64 i = 0; i < u64Times; i++)
		{
			Transform(pContext->uHashs, &cbBuffer[u64Offset]);

			u64Offset += MD5BlockSize;
		}

		if (u64Left > 0)
		{
			CopyMemory(&pContext->cbBuffer[0], &cbBuffer[u64Offset], u64Left);
			pContext->u64LeftSize += u64Left;
		}
	}

	inline void MakeHex(PContext pContext, uint uStep = 0)
	{
#define HexCharCodeCount 16

		const wchar HexTable[HexCharCodeCount] = {
			L'0', L'1', L'2', L'3',
			L'4', L'5', L'6', L'7',
			L'8', L'9', L'A', L'B',
			L'C', L'D', L'E', L'F'
		};

		const char HexTableA[HexCharCodeCount] = {
			'0', '1', '2', '3',
			'4', '5', '6', '7',
			'8', '9', 'A', 'B',
			'C', 'D', 'E', 'F'
		};

		const wchar HexTableLower[HexCharCodeCount] = {
			L'0', L'1', L'2', L'3',
			L'4', L'5', L'6', L'7',
			L'8', L'9', L'a', L'b',
			L'c', L'd', L'e', L'f'
		};

		const char HexTableLowerA[HexCharCodeCount] = {
			'0', '1', '2', '3',
			'4', '5', '6', '7',
			'8', '9', 'a', 'b',
			'c', 'd', 'e', 'f'
		};

		for (uint i = 0; i < MD5HashLen; i++)
		{
			uint uHash = pContext->cbHash[i];
			int a = uHash / HexCharCodeCount;
			int b = uHash % HexCharCodeCount;

			pContext->sHash[i * 2] = (nchar)(HexTable[a]);
			pContext->sHash[i * 2 + 1] = (nchar)(HexTable[b]);

			pContext->sHashA[i * 2] = (char)(HexTableA[a]);
			pContext->sHashA[i * 2 + 1] = (char)(HexTableA[b]);

			pContext->sHashLower[i * 2] = (nchar)(HexTableLower[a]);
			pContext->sHashLower[i * 2 + 1] = (nchar)(HexTableLower[b]);

			pContext->sHashLowerA[i * 2] = (char)(HexTableLowerA[a]);
			pContext->sHashLowerA[i * 2 + 1] = (char)(HexTableLowerA[b]);

			if (uStep > 0 && uStep <= MD5MultiPartCount)
			{
				uint uIndex = (uStep - 1) * (MD5SLen - 1) + i * 2;

				pContext->sMultiPartHash[uIndex] = (nchar)(HexTable[a]);
				pContext->sMultiPartHash[uIndex + 1] = (nchar)(HexTable[b]);

				pContext->sMultiPartHashA[uIndex] = (char)(HexTableA[a]);
				pContext->sMultiPartHashA[uIndex + 1] = (char)(HexTableA[b]);
			}
		}

		pContext->sHash[MD5SLen - 1] = 0;
		pContext->sHashA[MD5SLen - 1] = 0;

		pContext->sHashLower[MD5SLen - 1] = 0;
		pContext->sHashLowerA[MD5SLen - 1] = 0;

		if (uStep > 0 && uStep <= MD5MultiPartCount)
		{
			pContext->sMultiPartHash[MD5MultiPartSLen - 1] = 0;
			pContext->sMultiPartHashA[MD5MultiPartSLen - 1] = 0;
		}
	}

	inline void Final(PContext pContext, uint uStep = 0)
	{
		byte cbBlock[MD5BlockSize] = { 0 };
		byte cbBits[8] = { 0 };

		Encode((const puint)&pContext->u64BitSize, cbBits, 8);

		if (pContext->u64LeftSize > 0)
		{
			CopyMemory(cbBlock, pContext->cbBuffer, pContext->u64LeftSize);
		}

		cbBlock[pContext->u64LeftSize] = 0x80;

		if (pContext->u64LeftSize >= 56)
		{
			Transform(pContext->uHashs, cbBlock);
			ZeroMemory(cbBlock, MD5BlockSize);
		}

		CopyMemory(&cbBlock[56], cbBits, 8);
		Transform(pContext->uHashs, cbBlock);

		Encode(pContext->uHashs, pContext->cbHash, MD5HashLen);

		MakeHex(pContext, uStep);
	}

#if defined(Platform_Windows)
	inline bool FileMultiPart(PContext pContext, const pwchar sFile)
	{
#pragma warning(disable: 4996)
		FILE* pFile = _wfopen(sFile, L"rb");
#pragma warning(default: 4996)

		if (pFile == NULL) return false;

		int nRet = _fseeki64(pFile, 0, SEEK_END);

		if (nRet != 0)
		{
			fclose(pFile);
			return false;
		}

		int64 n64FileSize = _ftelli64(pFile);

		if (n64FileSize <= 0)
		{
			fclose(pFile);
			return false;
		}

		nRet = _fseeki64(pFile, 0, SEEK_SET);

		if (nRet != 0)
		{
			fclose(pFile);
			return false;
		}

		byte cbBuffer[8192] = { 0 };

		int64 n64PartReads[MD5MultiPartCount] = { 0 };
		for (int i = 1; i <= MD5MultiPartCount; i++)
		{
			n64PartReads[i - 1] = n64FileSize / MD5MultiPartCount;

			if (i == MD5MultiPartCount) n64PartReads[i - 1] += n64FileSize % MD5MultiPartCount;
		}

		for (int i = 0; i < MD5MultiPartCount; i++)
		{
			Reset(pContext);

			int64 n64Read = 0;
			int64 n64NeedRead = 0;
			n64PartReads[i] = n64PartReads[i] - n64NeedRead;

			while (n64PartReads[i] > 0)
			{
				n64NeedRead = __min(n64PartReads[i], 8192);
				n64PartReads[i] -= n64NeedRead;

				n64Read = fread(cbBuffer, 1, n64NeedRead, pFile);

				if (n64Read != n64NeedRead)
				{
					fclose(pFile);
					return false;
				}

				Update(pContext, cbBuffer, n64Read);
			}

			Final(pContext, i + 1);
		}

		fclose(pFile);

		return true;
	}

	inline bool File(PContext pContext, const pwchar sFile)
	{
		Reset(pContext);

#pragma warning(disable: 4996)
		FILE* pFile = _wfopen(sFile, L"rb");
#pragma warning(default: 4996)

		if (pFile == NULL) return false;

		int nRet = _fseeki64(pFile, 0, SEEK_END);

		if (nRet != 0)
		{
			fclose(pFile);
			return false;
		}

		int64 n64FileSize = _ftelli64(pFile);

		if (n64FileSize <= 0)
		{
			fclose(pFile);
			return false;
		}

		nRet = _fseeki64(pFile, 0, SEEK_SET);

		if (nRet != 0)
		{
			fclose(pFile);
			return false;
		}

		byte cbBuffer[8192] = { 0 };

		int64 n64Read = 0;
		int64 n64NeedRead = 0;
		n64FileSize = n64FileSize - n64NeedRead;

		while (n64FileSize > 0)
		{
			n64NeedRead = __min(n64FileSize, 8192);
			n64FileSize -= n64NeedRead;

			n64Read = fread(cbBuffer, 1, n64NeedRead, pFile);

			if (n64Read != n64NeedRead)
			{
				fclose(pFile);
				return false;
			}

			Update(pContext, cbBuffer, n64Read);
		}

		Final(pContext);

		fclose(pFile);

		return true;
	}
#endif

	inline bool File(PContext pContext, const pchar sFile)
	{
		Reset(pContext);

#pragma warning(disable: 4996)
		FILE* pFile = fopen(sFile, "rb");
#pragma warning(default: 4996)

		if (pFile == NULL) return false;

		int nRet = _fseeki64(pFile, 0, SEEK_END);

		if (nRet != 0)
		{
			fclose(pFile);
			return false;
		}

		int64 n64FileSize = _ftelli64(pFile);

		if (n64FileSize <= 0)
		{
			fclose(pFile);
			return false;
		}

		byte cbBuffer[8192] = { 0 };

		int64 n64Read = 0;
		int64 n64NeedRead = 0;
		n64FileSize = n64FileSize - n64NeedRead;

		while (n64FileSize > 0)
		{
			n64NeedRead = __min(n64FileSize, 8192);
			n64FileSize -= n64NeedRead;

			n64Read = fread(cbBuffer, 1, n64NeedRead, pFile);

			if (n64Read != n64NeedRead)
			{
				fclose(pFile);
				return false;
			}

			Update(pContext, cbBuffer, n64Read);
		}

		Final(pContext);

		fclose(pFile);

		return true;
	}
}



#endif