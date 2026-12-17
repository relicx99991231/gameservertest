/*****************************************************************
* File Name		: SHA1.h
* Description	: 
* Author		: 
* Date			: 2015-6-9 16:53:08
*****************************************************************/
#ifndef SHA1_H_2015_6_9_16_53_08
#define SHA1_H_2015_6_9_16_53_08





namespace SHA1
{
#define SHA1BlockSize				64
#define SHA1HashLen					20
#define SHA1SLen					41


#define SHA1F(x, y, z)				(((x)&(y))|((~(x))&(z)))
#define SHA1G(x, y, z)				((x) ^ (y) ^ (z))
#define SHA1H(x, y, z)				(((x) & (y)) | ((x) & (z)) | ((y) & (z)))
#define SHA1I(x, y, z)				((x) ^ (y) ^ (z))


/* ROTATE_LEFT rotates x left n bits. */
#define SHA1ROTATE_LEFT(x, n)		(((x) << (n)) | ((x) >> (32-(n))))

#define SHA1ROUND(h, i, j, k, l, m, block, v)		{ \
	(t) = SHA1ROTATE_LEFT(h, 5) + (m(i, j, k)) + (l) + (block) + (v);\
	(l) = (k); \
	(k) = (j); \
	(j) = SHA1ROTATE_LEFT(i, 30); \
	(i) = (h); \
	(h) = (t); \
}

	typedef struct Context
	{
		uint64						u64BitSize;
		uint64						u64LeftSize;
		byte						cbBuffer[SHA1BlockSize];
		uint						uHashs[SHA1HashLen / 4];
		byte						cbHash[SHA1HashLen];
		nchar						sHash[SHA1SLen];
		char						sHashA[SHA1SLen];
	}*PContext;

	inline void Reset(PContext pContext)
	{
		pContext->u64BitSize = 0;
		pContext->u64LeftSize = 0;

		ZeroMemory(pContext->cbBuffer, SHA1BlockSize);

		pContext->uHashs[0] = 0x67452301;
		pContext->uHashs[1] = 0xefcdab89;
		pContext->uHashs[2] = 0x98badcfe;
		pContext->uHashs[3] = 0x10325476;
		pContext->uHashs[4] = 0xc3d2e1f0;

		ZeroMemory(pContext->cbHash, SHA1HashLen);
		ZeroMemory(pContext->sHash, SHA1SLen);
	}

	inline void Encode(const puint pIn, pbyte cbBuffer, uint uLen)
	{
		for (uint i = 0, j = 0; j < uLen; i++, j += 4)
		{
			cbBuffer[j] = (byte)((pIn[i] >> 24) & 0xff);
			cbBuffer[j + 1] = (byte)((pIn[i] >> 16) & 0xff);
			cbBuffer[j + 2] = (byte)((pIn[i] >> 8) & 0xff);
			cbBuffer[j + 3] = (byte)(pIn[i] & 0xff);
		}
	}

	inline void Encode64(uint64 u64Value, pbyte cbBuffer)
	{
		cbBuffer[0] = (byte)((u64Value >> 56) & 0xff);
		cbBuffer[1] = (byte)((u64Value >> 48) & 0xff);
		cbBuffer[2] = (byte)((u64Value >> 40) & 0xff);
		cbBuffer[3] = (byte)((u64Value >> 32) & 0xff);
		cbBuffer[4] = (byte)((u64Value >> 24) & 0xff);
		cbBuffer[5] = (byte)((u64Value >> 16) & 0xff);
		cbBuffer[6] = (byte)((u64Value >> 8) & 0xff);
		cbBuffer[7] = (byte)((u64Value) & 0xff);
	}

	inline void Decode(const pbyte cbBuffer, puint pOut, uint uLen)
	{
		for (uint i = 0, j = 0; j < uLen; i++, j += 4)
		{
			pOut[i] = (((uint)cbBuffer[j]) << 24) |
				(((uint)cbBuffer[j + 1]) << 16) |
				(((uint)cbBuffer[j + 2]) << 8) |
				((uint)cbBuffer[j + 3]);
		}
	}

	inline void Transform(uint uHashs[SHA1HashLen / 4], byte cbBlocks[SHA1BlockSize])
	{
		uint a = uHashs[0], b = uHashs[1], c = uHashs[2], d = uHashs[3], e = uHashs[4], x[SHA1HashLen * 4], t = 0;

		Decode(cbBlocks, x, SHA1BlockSize);

		for (uint i = 16; i < SHA1HashLen*4; i++)
		{
			x[i] = SHA1ROTATE_LEFT(x[i - 3] ^ x[i - 8] ^ x[i - 14] ^ x[i - 16], 1);
		}

		/* Round 1 */
		SHA1ROUND(a, b, c, d, e, SHA1F, x[0], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[1], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[2], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[3], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[4], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[5], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[6], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[7], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[8], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[9], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[10], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[11], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[12], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[13], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[14], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[15], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[16], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[17], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[18], 0x5A827999);
		SHA1ROUND(a, b, c, d, e, SHA1F, x[19], 0x5A827999);

		/* Round 2 */
		SHA1ROUND(a, b, c, d, e, SHA1G, x[20], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[21], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[22], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[23], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[24], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[25], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[26], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[27], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[28], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[29], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[30], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[31], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[32], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[33], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[34], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[35], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[36], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[37], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[38], 0x6ED9EBA1);
		SHA1ROUND(a, b, c, d, e, SHA1G, x[39], 0x6ED9EBA1);

		/* Round 3 */
		SHA1ROUND(a, b, c, d, e, SHA1H, x[40], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[41], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[42], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[43], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[44], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[45], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[46], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[47], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[48], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[49], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[50], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[51], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[52], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[53], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[54], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[55], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[56], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[57], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[58], 0x8F1BBCDC);
		SHA1ROUND(a, b, c, d, e, SHA1H, x[59], 0x8F1BBCDC);

		/* Round 4 */
		SHA1ROUND(a, b, c, d, e, SHA1I, x[60], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[61], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[62], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[63], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[64], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[65], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[66], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[67], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[68], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[69], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[70], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[71], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[72], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[73], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[74], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[75], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[76], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[77], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[78], 0xCA62C1D6);
		SHA1ROUND(a, b, c, d, e, SHA1I, x[79], 0xCA62C1D6);

		uHashs[0] += a;
		uHashs[1] += b;
		uHashs[2] += c;
		uHashs[3] += d;
		uHashs[4] += e;
	}

	inline void Update(PContext pContext, pbyte cbBuffer, uint64 u64Size)
	{
		pContext->u64BitSize += (u64Size << 3);

		byte cbBlock[SHA1BlockSize] = { 0 };

		uint64 u64Offset = 0;

		if (pContext->u64LeftSize > 0)
		{
			uint64 u64Copy = SHA1BlockSize - pContext->u64LeftSize;

			if (u64Size < u64Copy)
			{
				u64Copy = u64Size;
			}

			u64Size -= u64Copy;
			CopyMemory(&pContext->cbBuffer[pContext->u64LeftSize], &cbBuffer[u64Offset], u64Copy);
			pContext->u64LeftSize += u64Copy;
			u64Offset += u64Copy;
		}

		if (pContext->u64LeftSize >= SHA1BlockSize)
		{
			Transform(pContext->uHashs, pContext->cbBuffer);
			pContext->u64LeftSize = 0;
		}

		uint64 u64Left = u64Size % SHA1BlockSize;
		uint64 u64Times = u64Size / SHA1BlockSize;

		for (uint64 i = 0; i < u64Times; i++)
		{
			Transform(pContext->uHashs, &cbBuffer[u64Offset]);

			u64Offset += SHA1BlockSize;
		}

		if (u64Left > 0)
		{
			CopyMemory(&pContext->cbBuffer[0], &cbBuffer[u64Offset], u64Left);
			pContext->u64LeftSize += u64Left;
		}
	}

	inline void MakeHex(PContext pContext)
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

		for (uint i = 0; i < SHA1HashLen; i++)
		{
			uint uHash = pContext->cbHash[i];
			int a = uHash / HexCharCodeCount;
			int b = uHash % HexCharCodeCount;
			pContext->sHash[i * 2] = (nchar)(HexTable[a]);
			pContext->sHash[i * 2 + 1] = (nchar)(HexTable[b]);

			pContext->sHashA[i * 2] = (char)(HexTableA[a]);
			pContext->sHashA[i * 2 + 1] = (char)(HexTableA[b]);
		}

		pContext->sHash[SHA1SLen - 1] = 0;
		pContext->sHashA[SHA1SLen - 1] = 0;
	}

	inline void Final(PContext pContext)
	{
		byte cbBlock[SHA1BlockSize] = { 0 };
		byte cbBits[8] = { 0 };

		Encode64(pContext->u64BitSize, cbBits);

		if (pContext->u64LeftSize > 0)
		{
			CopyMemory(cbBlock, pContext->cbBuffer, pContext->u64LeftSize);
		}

		cbBlock[pContext->u64LeftSize] = 0x80;

		if (pContext->u64LeftSize >= 56)
		{
			Transform(pContext->uHashs, cbBlock);
			ZeroMemory(cbBlock, SHA1BlockSize);
		}

		CopyMemory(&cbBlock[56], cbBits, 8);
		Transform(pContext->uHashs, cbBlock);

		Encode(pContext->uHashs, pContext->cbHash, SHA1HashLen);

		MakeHex(pContext);
	}

	inline void HMACSha1(pbyte cbText, int nTextLen, pbyte cbKey, int nKeyLen, pbyte cbDigest)
	{
		byte cbIPad[SHA1BlockSize];
		byte cbOPad[SHA1BlockSize];
		byte cbTempHash[SHA1HashLen] = { 0 };
		byte cbSha1Key[SHA1BlockSize] = { 0 };

		Context ctx;

		/* repeated 64 times for values in ipad and opad */
		memset(cbIPad, 0x36, sizeof(cbIPad));
		memset(cbOPad, 0x5c, sizeof(cbOPad));

		/* STEP 1 */
		if (nKeyLen > SHA1BlockSize)
		{
			Reset(&ctx);
			Update(&ctx, cbKey, nKeyLen);
			Final(&ctx);

			CopyMemory(cbSha1Key, ctx.cbHash, SHA1HashLen);
		}
		else
		{
			CopyMemory(cbSha1Key, cbKey, nKeyLen);
		}

		/* STEP 2 */
		for (int i = 0; i < SHA1BlockSize; i++)
		{
			cbIPad[i] ^= cbSha1Key[i];
		}

		/* STEP 3 */
		/* STEP 4 */
		Reset(&ctx);
		Update(&ctx, cbIPad, SHA1BlockSize);
		Update(&ctx, cbText, nTextLen);
		Final(&ctx);

		CopyMemory(cbTempHash, ctx.cbHash, SHA1HashLen);

		/* STEP 5 */
		for (int i = 0; i < SHA1BlockSize; i++)
		{
			cbOPad[i] ^= cbSha1Key[i];
		}

		/* STEP 6 */
		/* STEP 7 */
		Reset(&ctx);
		Update(&ctx, cbOPad, SHA1BlockSize);
		Update(&ctx, cbTempHash, SHA1HashLen);
		Final(&ctx);

		CopyMemory(cbDigest, ctx.cbHash, SHA1HashLen);
	}

}




#endif
