/*****************************************************************
* File Name		: PakFile.h
* Description	: 
* Author		: 
* Date			: 2021-07-21 21:53:07
*****************************************************************/
#ifndef PakFile_H_2021_07_21_21_53_07
#define PakFile_H_2021_07_21_21_53_07


namespace Pak
{
#define PakNameLen					(32)
#define PakPassLen					(32)
#define PakResNameLen				(128)
#define PakErrMsgLen				(128)
#define PakShiftsCount				(32)

#define PakHeadSize					(8192)
#define PakSearchHeadSize			(1024)
#define PakSearchBlockItemSize		(384)

#define PakHeadOffset				(0)
#define PakSearchBlockOffset		(PakHeadOffset + PakHeadSize)

#define PakFibonacciValue			(2654435769U)
#define PakHashSeedA				(0x67452301U)
#define PakHashSeedB				(0xefcdab89U)
#define PakHashSeedC				(0x98badcfeU)
#define PakHashSeedD				(0x10325476U)

#define PakSearchBlockCount			(32)


#pragma pack(push, 1)


	//PakHead 8192 bytes.
	typedef struct PakHead
	{
		uint						uVersion;
		uint						uSearchBlockSize;
		uint						uSearchBlockShift;
		uint64						u64DataSize;
		byte						cbEncrypt;
		nchar						sName[PakNameLen];
		nchar						sMD5[MD5SLen];
	}*PPakHead;

	//PakSearchBlockItem 256 bytes.
	typedef struct PakSearchBlockItemBase
	{
		uint						uVersion;
		uint64						u64ResSize;
		uint64						u64ResZippedSize;
		uint64						u64ResOffset;
		uint64						u64DataAddress;
		uint64						u64ResBlockSize;
		uint						uHashCodeA;
		uint						uHashCodeB;
		nchar						sName[PakResNameLen];
		nchar						sMd5Check[MD5SLen];
		byte						cbZipType;
	}*PPakSearchBlockItemBase;

	typedef struct PakSearchBlockItem : public PakSearchBlockItemBase
	{
		byte						keep[PakSearchBlockItemSize - sizeof(PakSearchBlockItemBase)];
	}*PPakSearchBlockItem;

	typedef struct PakSearchBlock
	{
		PakSearchBlockItem			items[PakSearchBlockCount];
	}*PPakSearchBlock;

	typedef struct PakSearchHeadBase
	{
		nchar						sMd5Check[MD5SLen];
	}*PPakSearchHeadBase;

	typedef struct PakSearchHead : public PakSearchHeadBase
	{
		byte						keep[PakSearchHeadSize - sizeof(PakSearchHeadBase)];
	}*PPakSearchHead;
#pragma pack(pop)

	typedef std::function<void(byte, pbyte, uint64, uint64&)>	PFNZipCallback;
	typedef std::function<void(byte, pbyte, uint64, uint64&)>	PFNUnZipCallback;

	enum PakError
	{
		PE_Success,
		PE_PakHeadCheckFailed,
		PE_PakHeadReadFailed,
		PE_PakHeadWriteFailed,
		PE_PakResSearchDataReadFailed,
		PE_PakResSearchDataWriteFailed,
		PE_PakResSearchDataDecodeFailed,
		PE_PakSearchBlockFull,
		PE_PakResDataReadFailed,
		PE_PakResDataWriteFailed,
		PE_PakResDataHashSame,
		PE_IncorrectPassword,
		PE_ResHasExists,
		PE_ResNotFound,
		PE_PakResDecodeFailed,
		PE_MemoryAllocateFailed
	};

	inline void ConvertError(PakError e, wchar * sMsg, uint uLen)
	{
#define ConvertErrorMacro(e, msg)					case e:{ wcsncpy(sMsg, msg, uLen); } break

		switch (e)
		{
#pragma warning(disable: 4996)
			ConvertErrorMacro(PE_Success, L"Success");
			ConvertErrorMacro(PE_PakHeadCheckFailed, L"PakHead check failed");
			ConvertErrorMacro(PE_PakHeadReadFailed, L"PakHead read failed");
			ConvertErrorMacro(PE_PakHeadWriteFailed, L"PakHead write failed");
			ConvertErrorMacro(PE_PakResSearchDataReadFailed, L"Pak search data read failed");
			ConvertErrorMacro(PE_PakResSearchDataWriteFailed, L"Pak search data write failed");
			ConvertErrorMacro(PE_PakResSearchDataDecodeFailed, L"Pak search data decode failed");
			ConvertErrorMacro(PE_PakSearchBlockFull, L"Pak search block full");
			ConvertErrorMacro(PE_PakResDataReadFailed, L"Pak res data read failed");
			ConvertErrorMacro(PE_PakResDataWriteFailed, L"Pak res data write failed");
			ConvertErrorMacro(PE_PakResDataHashSame, L"Pak res data hash same");
			ConvertErrorMacro(PE_IncorrectPassword, L"incorrect password");
			ConvertErrorMacro(PE_ResHasExists, L"res has exists");
			ConvertErrorMacro(PE_ResNotFound, L"res not found");
			ConvertErrorMacro(PE_PakResDecodeFailed, L"res decode failed");
			ConvertErrorMacro(PE_MemoryAllocateFailed, L"memory alloc failed");
		default:
			wcsncpy(sMsg, L"unknow error type", uLen);
			break;
#pragma warning(default: 4996)
		}
	}

	typedef struct PakErrorInfo
	{
		uint													uError;
		uint													uPos;
		uint													uExErr;
	}*PPakErrorInfo;
#define PakSetError(e, ex)										{this->m_Error.uError = e;this->m_Error.uPos = __LINE__;this->m_Error.uExErr=ex;}

	class PakFile
	{
	private:
		PakErrorInfo				m_Error;
		FileSystem::File			m_PakFile;
		PPakHead					m_pPakHead;
		PPakSearchHead				m_pPakSearchHead;
		PPakSearchBlock				m_pPakSearchBlocks;

	private:
		uint64						m_u64ResDataWriteOffset;
		uint						m_uPasswordLen;
		nchar						m_sPassword[PakPassLen];

		PFNZipCallback				m_pfnZip;
		PFNUnZipCallback			m_pfnUnZip;

	private:
		PakFile()
		{
			ZeroMemory(&this->m_Error, sizeof(this->m_Error));
			this->m_pPakHead = NULL;
			this->m_pPakSearchHead = NULL;
			this->m_pPakSearchBlocks = NULL;

			this->m_u64ResDataWriteOffset = 0;
			this->m_uPasswordLen = 0;
			ZeroMemory(this->m_sPassword, sizeof(this->m_sPassword));

			this->m_pfnZip = NULL;
			this->m_pfnUnZip = NULL;
		}

	public:
		~PakFile()
		{
			this->Release();
		}


	private:
		void DefaultZip(byte cbZipType, pbyte cbData, uint64 uSize, uint64& uZipSize)
		{
			if (this->m_pfnZip != NULL)
			{
				this->m_pfnZip(cbZipType, cbData, uSize, uZipSize);
			}
			else
			{
				uZipSize = uSize;
			}
		}

		void DefaultUnZip(byte cbZipType, pbyte cbData, uint64 uZipSize, uint64& uSize)
		{
			if (this->m_pfnUnZip != NULL)
			{
				this->m_pfnUnZip(cbZipType, cbData, uZipSize, uSize);
			}
			else
			{
				uSize = uZipSize;
			}
		}

		uint DefaultGetEncryptKey(uint uKey)
		{
			uKey = (uKey * 214013U + 2531011U) & 0x7fffffffU;

			return uKey;
		}

		void DefaultEncrypt(pbyte cbBuffer, uint64 u64Size)
		{
			if (this->m_uPasswordLen == 0) return;

			uint uEncryptKey = this->DefaultGetEncryptKey(this->m_sPassword[0]) + (uint)u64Size;

			for (uint64 i = 0; i < u64Size; i++)
			{
				uEncryptKey += this->m_sPassword[this->DefaultGetEncryptKey(uEncryptKey) % this->m_uPasswordLen];

				uEncryptKey += DefaultGetEncryptKey(uEncryptKey);

				cbBuffer[i] += (byte)uEncryptKey;

			}
		}

		void DefaultDecrypt(pbyte cbBuffer, uint64 u64Size)
		{
			if (this->m_uPasswordLen == 0) return;

			uint uEncryptKey = this->DefaultGetEncryptKey(this->m_sPassword[0]) + (uint)u64Size;

			for (uint64 i = 0; i < u64Size; i++)
			{
				uEncryptKey += this->m_sPassword[this->DefaultGetEncryptKey(uEncryptKey) % this->m_uPasswordLen];

				uEncryptKey += this->DefaultGetEncryptKey(uEncryptKey);

				cbBuffer[i] -= (byte)uEncryptKey;
			}
		}

	private:
		void Release()
		{
			ZeroMemory(&this->m_Error, sizeof(this->m_Error));
			SafeDeleteArray(this->m_pPakSearchHead);
			SafeDeleteArray(this->m_pPakHead);

			this->m_PakFile.CloseFile();

			this->m_u64ResDataWriteOffset = 0;
			this->m_uPasswordLen = 0;
			ZeroMemory(this->m_sPassword, sizeof(this->m_sPassword));

			this->m_pfnZip = NULL;
			this->m_pfnUnZip = NULL;
		}

		void GetResId(pnchar sResName, uint& uResId, uint& uHashCodeA, uint& uHashCodeB)
		{
			uint uKey = 0;
			uint uKeyA = 0;
			uint uKeyB = 0;

			for (uint i = 0; i < PakResNameLen; i++)
			{
				if (sResName[i] == 0) break;

				uKey = (uKey * PakFibonacciValue) + sResName[i];

				uKeyA = ((uKeyA + uKey) * PakFibonacciValue) + PakHashSeedA + sResName[i];
				uKeyB = ((uKeyB + uKey) * PakFibonacciValue) + PakHashSeedB + sResName[i];
			}

			uResId = uKey;
			uHashCodeA = uKeyA;
			uHashCodeB = uKeyB;
		}

		PPakSearchBlockItem AllocResSearchBlockItem(pnchar sResName)
		{
			uint uResId, uHashA, uHashB;

			this->GetResId(sResName, uResId, uHashA, uHashB);

			uint uSearchId = uResId % this->m_pPakHead->uSearchBlockSize;

			PPakSearchBlock pSearchBlock = &this->m_pPakSearchBlocks[uSearchId];

			PPakSearchBlockItem pIdleBlock = NULL;

			for (uint i = 0; i < PakSearchBlockCount; i++)
			{
				if (pSearchBlock->items[i].sName[0] == 0)
				{
					if (pIdleBlock == NULL)
					{
						pIdleBlock = &pSearchBlock->items[i];
					}

					continue;
				}

				if (pSearchBlock->items[i].uHashCodeA == uHashA && pSearchBlock->items[i].uHashCodeB == uHashB)
				{
					if (NString::ncsncmp(pSearchBlock->items[i].sName, sResName, PakResNameLen) == 0)
					{
						PakSetError(PE_ResHasExists, 0);
						return NULL;
					}
				}
			}

			if (pIdleBlock == NULL)
			{
				PakSetError(PE_PakSearchBlockFull, 0);
				return NULL;
			}

			ZeroMemory(pIdleBlock, sizeof(PakSearchBlockItem));

			pIdleBlock->uHashCodeA = uHashA;
			pIdleBlock->uHashCodeB = uHashB;
			NString::ncsncpy(pIdleBlock->sName, sResName, PakResNameLen);

			return pIdleBlock;
		}

		void ReleaseResSearchBlockItem(PPakSearchBlockItem pItem)
		{
			ZeroMemory(pItem, sizeof(PakSearchBlockItem));
		}

		PPakSearchBlockItem GetResSearchBlockItem(pnchar sResName)
		{
			uint uResId, uHashA, uHashB;

			this->GetResId(sResName, uResId, uHashA, uHashB);

			uint uSearchId = uResId % this->m_pPakHead->uSearchBlockSize;

			PPakSearchBlock pSearchBlock = &this->m_pPakSearchBlocks[uSearchId];
			PPakSearchBlockItem pItem = NULL;

			for (uint i = 0; i < PakSearchBlockCount; i++)
			{
				if (pSearchBlock->items[i].sName[0] == 0) continue;

				if (pSearchBlock->items[i].uHashCodeA == uHashA && pSearchBlock->items[i].uHashCodeB == uHashB)
				{
					if (NString::ncsncmp(pSearchBlock->items[i].sName, sResName, PakResNameLen) == 0)
					{
						pItem = &pSearchBlock->items[i];
						return pItem;
					}
				}
			}

			PakSetError(PE_ResNotFound, 0);

			return NULL;
		}
		

		bool CheckPakHead()
		{
#define MinSearchBlockShift			(6)
#define MaxSearchBlockShift			(26)

			if (this->m_pPakHead->uSearchBlockShift > MaxSearchBlockShift ||
				this->m_pPakHead->uSearchBlockShift < MinSearchBlockShift)
			{
				PakSetError(PE_PakHeadCheckFailed, 0);
				return false;
			}

			uint uSearchBlockSize = (0xFFFFFFFFU >> this->m_pPakHead->uSearchBlockShift) + 1;

			if (this->m_pPakHead->uSearchBlockSize != uSearchBlockSize)
			{
				PakSetError(PE_PakHeadCheckFailed, 0);
				return false;
			}

			return true;
		}

		bool CheckSearchBlocks()
		{

			uint64 u64WriteOffset = PakSearchBlockOffset + PakSearchHeadSize + (sizeof(PakSearchBlock) * this->m_pPakHead->uSearchBlockSize);

			if (u64WriteOffset < (PakHeadOffset + PakHeadSize))
			{
				u64WriteOffset = PakHeadOffset + PakHeadSize;
			}

			for (uint i = 0; i < this->m_pPakHead->uSearchBlockSize; i++)
			{
				PPakSearchBlock pSearchBlock = &this->m_pPakSearchBlocks[i];

				for (uint i = 0; i < PakSearchBlockCount; i++)
				{
					PPakSearchBlockItem pItem = &pSearchBlock->items[i];

					if (pItem->sName[0] == 0) continue;

					pItem->u64DataAddress = 0;

					uint64 u64TempOffset = pItem->u64ResOffset + pItem->u64ResBlockSize;

					if (u64WriteOffset < u64TempOffset) u64WriteOffset = u64TempOffset;
				}
			}

			this->m_u64ResDataWriteOffset = u64WriteOffset;

			return true;
		}

		bool LoadPakHead(PPakHead pDefault = NULL)
		{
			this->m_pPakHead = (PPakHead)(GNew byte[PakHeadSize]);

			if (this->m_pPakHead == NULL)
			{
				PakSetError(PE_MemoryAllocateFailed, 0);
				return false;
			}

			if (pDefault != NULL)
			{
				ZeroMemory(this->m_pPakHead, PakHeadSize);

				*this->m_pPakHead = *pDefault;
			}
			else
			{
				uint64 u64Read = PakHeadSize;

				if (this->m_PakFile.Read((pbyte)this->m_pPakHead, PakHeadOffset, u64Read, true) == false)
				{
					PakSetError(PE_PakHeadReadFailed, this->m_PakFile.Error());
					return false;
				}
			}

			return true;
		}

		bool WritePakHead()
		{
			if (this->m_PakFile.Write((pbyte)this->m_pPakHead, PakHeadOffset, PakHeadSize) == false)
			{
				PakSetError(PE_PakHeadWriteFailed, this->m_PakFile.Error());
				return false;
			}

			return true;
		}

		bool LoadPakSearchData(bool bNew = false)
		{
			uint64 u64SearchBlockSize = (sizeof(PakSearchBlock) * this->m_pPakHead->uSearchBlockSize);
			uint64 u64Size = u64SearchBlockSize + PakSearchHeadSize;

			pbyte cbBuffer = GNew byte[u64Size];

			if (cbBuffer == NULL)
			{
				PakSetError(PE_MemoryAllocateFailed, 0);
				return false;
			}

			this->m_pPakSearchHead = (PPakSearchHead)cbBuffer;
			this->m_pPakSearchBlocks = (PPakSearchBlock)(cbBuffer + PakSearchHeadSize);

			if (bNew)
			{
				ZeroMemory(cbBuffer, u64Size);
			}
			else
			{
				uint64 u64Read = u64Size;

				if (this->m_PakFile.Read(cbBuffer, PakSearchBlockOffset, u64Read, true) == false)
				{
					PakSetError(PE_PakResSearchDataReadFailed, this->m_PakFile.Error());
					return false;
				}

				if (this->m_pPakHead->cbEncrypt)
				{
					this->DefaultDecrypt((pbyte)this->m_pPakSearchHead, u64Size);
				}

				MD5::Context ctx;
				MD5::Reset(&ctx);
				MD5::Update(&ctx, (pbyte)this->m_pPakSearchBlocks, u64SearchBlockSize);
				MD5::Final(&ctx);

				if (NString::ncsncmp(this->m_pPakSearchHead->sMd5Check, ctx.sHash, MD5SLen) != 0)
				{
					PakSetError(PE_PakResSearchDataDecodeFailed, 0);
					return false;
				}
			}

			return true;
		}

		bool WritePakSearchData()
		{
			uint64 u64SearchBlockSize = (sizeof(PakSearchBlock) * this->m_pPakHead->uSearchBlockSize);
			uint64 u64Size = u64SearchBlockSize + PakSearchHeadSize;

			pbyte cbBuffer = GNew byte[u64Size];

			if (cbBuffer == NULL)
			{
				PakSetError(PE_MemoryAllocateFailed, 0);
				return false;
			}

			MD5::Context ctx;
			MD5::Reset(&ctx);
			MD5::Update(&ctx, (pbyte)this->m_pPakSearchBlocks, u64SearchBlockSize);
			MD5::Final(&ctx);

			NString::ncsncpy(this->m_pPakSearchHead->sMd5Check, ctx.sHash, MD5SLen);

			CopyMemory(cbBuffer, this->m_pPakSearchHead, u64Size);

			if (this->m_pPakHead->cbEncrypt)
			{
				this->DefaultEncrypt((pbyte)this->m_pPakSearchHead, u64Size);
			}

			if (this->m_PakFile.Write(cbBuffer, PakSearchBlockOffset, u64Size) == false)
			{
				PakSetError(PE_PakResSearchDataWriteFailed, this->m_PakFile.Error());
				SafeDeleteArray(cbBuffer);
				return false;
			}

			SafeDeleteArray(cbBuffer);
			return true;
		}

		bool LoadAllRes()
		{
			for (uint i = 0; i < this->m_pPakHead->uSearchBlockSize; i++)
			{
				PPakSearchBlock pSearchBlock = &this->m_pPakSearchBlocks[i];
				
				for (uint i = 0; i < PakSearchBlockCount; i++)
				{
					if (pSearchBlock->items[i].sName[0] == 0) continue;

					PPakSearchBlockItem pItem = &pSearchBlock->items[i];

					if (pItem->u64DataAddress == 0)
					{
						if (LoadResData(pItem) == false)
						{
							return false;
						}
					}
				}
			}

			return true;
		}

		bool LoadResData(PPakSearchBlockItem pItem)
		{
			if (pItem->u64ResSize == 0) return true;

			pbyte cbData = GNew byte[pItem->u64ResSize];

			if (cbData == NULL)
			{
				PakSetError(PE_MemoryAllocateFailed, 0);
				return false;
			}

			uint64 u64ResOffset = pItem->u64ResOffset;

			uint64 u64Read = pItem->u64ResZippedSize;

			if (this->m_PakFile.Read(cbData, u64ResOffset, u64Read, true) == false)
			{
				PakSetError(PE_PakResDataReadFailed, this->m_PakFile.Error());
				SafeDeleteArray(cbData);
				return false;
			}

			pItem->u64DataAddress = (uint64)cbData;

			if (this->DecodeResData(pItem) == false)
			{
				SafeDeleteArray(cbData);
				pItem->u64DataAddress = 0;
				return false;
			}

			return true;
		}

		bool WriteResData(PPakSearchBlockItem pItem)
		{
			if (pItem->u64ResSize == 0)
			{
				pItem->u64ResOffset = 0;
				pItem->u64ResBlockSize = 0;

				return true;
			}

			uint64 u64Size = pItem->u64ResSize;

			pbyte cbBuffer = GNew byte[u64Size];

			if (cbBuffer == NULL)
			{
				PakSetError(PE_MemoryAllocateFailed, 0);
				return false;
			}

			this->EncodeResData(pItem, cbBuffer);

			if (pItem->u64ResOffset == 0)
			{
				pItem->u64ResOffset = this->m_u64ResDataWriteOffset;
				pItem->u64ResBlockSize = pItem->u64ResSize;
				this->m_u64ResDataWriteOffset += pItem->u64ResSize;
			}
			else
			{
				if (pItem->u64ResZippedSize > pItem->u64ResBlockSize)
				{
					if ((pItem->u64ResOffset + pItem->u64ResBlockSize) != this->m_u64ResDataWriteOffset)
					{
						pItem->u64ResOffset = this->m_u64ResDataWriteOffset;
					}
					
					pItem->u64ResBlockSize = pItem->u64ResSize;
					this->m_u64ResDataWriteOffset = pItem->u64ResOffset + pItem->u64ResSize;
				}
			}

			if (this->m_PakFile.Write(cbBuffer, pItem->u64ResOffset, pItem->u64ResZippedSize) == false)
			{
				SafeDeleteArray(cbBuffer);
				return false;
			}

			SafeDeleteArray(cbBuffer);
			return true;
		}

		void UnLoadResData(PPakSearchBlockItem pItem)
		{
			pbyte cbData = (pbyte)pItem->u64DataAddress;

			SafeDeleteArray(cbData);

			pItem->u64DataAddress = 0;
		}

		void EncodeResData(PPakSearchBlockItem pItem, pbyte cbBuffer)
		{
			CopyMemory(cbBuffer, (pbyte)pItem->u64DataAddress, pItem->u64ResSize);
			//make md5.
			//zip.
			//encrypt.
			MD5::Context ctx;
			MD5::Reset(&ctx);
			MD5::Update(&ctx, cbBuffer, pItem->u64ResSize);
			MD5::Final(&ctx);

			NString::ncsncpy(pItem->sMd5Check, ctx.sHash, MD5SLen);

			this->DefaultZip(pItem->cbZipType, cbBuffer, pItem->u64ResSize, pItem->u64ResZippedSize);

			if (this->m_pPakHead->cbEncrypt)
			{
				this->DefaultEncrypt(cbBuffer, pItem->u64ResZippedSize);
			}
		}

		bool DecodeResData(PPakSearchBlockItem pItem)
		{
			if (this->m_pPakHead->cbEncrypt)
			{
				this->DefaultDecrypt((pbyte)(pItem->u64DataAddress), pItem->u64ResZippedSize);
			}

			uint64 u64ResSize = 0;
			this->DefaultUnZip(pItem->cbZipType, (pbyte)pItem->u64DataAddress, pItem->u64ResZippedSize, u64ResSize);

			if (u64ResSize != pItem->u64ResSize)
			{
				PakSetError(PE_PakResDecodeFailed, 0);
				return false;
			}

			MD5::Context ctx;
			MD5::Reset(&ctx);
			MD5::Update(&ctx, (pbyte)(pItem->u64DataAddress), pItem->u64ResSize);
			MD5::Final(&ctx);

			if (NString::ncsncmp(pItem->sMd5Check, ctx.sHash, MD5SLen) != 0)
			{
				PakSetError(PE_PakResDecodeFailed, 0);
				return false;
			}

			return true;
		}

		bool BuildNewPakHead(PPakHead pHead)
		{
			pHead->uVersion = 0;
			pHead->uSearchBlockShift = 21;
			pHead->uSearchBlockSize = ((0xFFFFFFFFU) >> pHead->uSearchBlockShift) + 1;
			pHead->cbEncrypt = 0;
			pHead->sName[0] = 0;
			pHead->sMD5[0] = 0;

			return true;
		}


	public:
		static PakFile* LoadPak(const tchar* sFile, const pnchar sPassword, PFNZipCallback pfnZip, pwchar sErr, bool bCreate = false)
		{
			PakFile* pPak = GNew PakFile();

			if (pPak == NULL)
			{
				NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, alloc pak obj failed."), sFile);
				return NULL;
			}

			if (FileSystem::FileExists(sFile) == false)
			{
				if (bCreate == false)
				{
					NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, file not exists."), sFile);
					SafeDelete(pPak);
					return NULL;
				}
				else
				{
					if (FileSystem::CreateFile(sFile) == false)
					{
						NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, file create failed, code: %d"), sFile, errno);
						SafeDelete(pPak);
						return NULL;
					}
				}
			}

			if (pPak->m_PakFile.OpenFile(sFile, T("rb+")) == false)
			{
				NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, file open failed. code: %d"), sFile, pPak->m_PakFile.Error());
				SafeDelete(pPak);
				return NULL;
			}

			

			uint64 u64FileSize = 0;
			if (pPak->m_PakFile.GetFileSize(u64FileSize) == false)
			{
				NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, get file size failed. code: %d"), sFile, pPak->m_PakFile.Error());
				SafeDelete(pPak);
				return NULL;
			}

			byte cbPakData[PakHeadSize] = { 0 };

			PPakHead pDefaultHead = NULL;

			if (u64FileSize == 0)
			{
				if (pPak->BuildNewPakHead((PPakHead)cbPakData) == false)
				{
					NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, build new pak failed."), sFile);
					SafeDelete(pPak);
					return NULL;
				}

				pDefaultHead = (PPakHead)cbPakData;
			}

			pPak->m_pfnZip = pfnZip;

			bool bRet = pPak->LoadPakHead(pDefaultHead)
				&& pPak->CheckPakHead();

			if (bRet == false)
			{
				PakErrorInfo e = pPak->GetError();
				NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, pos:%d code: %d excode:%d"), sFile, e.uPos, e.uError, e.uExErr);
				SafeDelete(pPak);
				return NULL;
			}

			pPak->SetPassword(sPassword);

			bRet = pPak->LoadPakSearchData(pDefaultHead != NULL)
				&& pPak->CheckSearchBlocks();

			if (bRet == false)
			{
				PakErrorInfo e = pPak->GetError();
				NString::FormatString(sErr, PakErrMsgLen, (const pwchar)TEXT("load pakfile(" SFormatQuote ") error, pos:%d code: %d excode:%d"), sFile, e.uPos, e.uError, e.uExErr);
				SafeDelete(pPak);
				return NULL;
			}

			return pPak;
		}

	public:
		const PakErrorInfo GetError()
		{
			return this->m_Error;
		}

		pnchar GetPakName()
		{
			return this->m_pPakHead->sName;
		}

		void SetPakName(const pnchar sName)
		{
			NString::ncsncpy(this->m_pPakHead->sName, sName, PakNameLen);
		}

		void SetPassword(const pnchar sPassword)
		{
			if (sPassword == NULL) return;

			NString::ncsncpy(this->m_sPassword, sPassword, PakPassLen);

			if (this->m_sPassword[0] != 0)
			{
				this->m_pPakHead->cbEncrypt = 1;
			}
			else
			{
				this->m_pPakHead->cbEncrypt = 0;
			}
		}

		PPakSearchBlockItemBase GetResInfo(const pnchar sName)
		{
			PPakSearchBlockItem pItem = this->GetResSearchBlockItem(sName);

			return pItem;
		}

		void EnumReses(std::function<void(PPakSearchBlockItem)> pfnOnResItem, bool bLoadResData = false)
		{
			int nPathLen = 0;

			for (uint i = 0; i < this->m_pPakHead->uSearchBlockSize; i++)
			{
				PPakSearchBlock pSearchBlock = &this->m_pPakSearchBlocks[i];

				for (uint i = 0; i < PakSearchBlockCount; i++)
				{
					if (pSearchBlock->items[i].sName[0] == 0) continue;

					PPakSearchBlockItem pItem = &pSearchBlock->items[i];

					if (bLoadResData)
					{
						this->LoadResData(pItem);
					}

					pfnOnResItem(pItem);

					if (bLoadResData) this->UnLoadResData(pItem);
				}
			}
		}

		bool LoadRes(const pnchar sName, pbyte &pData, uint64 &u64Size)
		{
			PPakSearchBlockItem pItem = this->GetResSearchBlockItem(sName);

			if (pItem == NULL)
			{
				return false;
			}

			if (pItem->u64DataAddress == 0)
			{
				if (this->LoadResData(pItem) == false)
				{
					return false;
				}
			}

			if (pData != NULL)
			{
				CopyMemory(pData, (pbyte)pItem->u64DataAddress, pItem->u64ResSize);
			}
			else
			{
				pData = (pbyte)pItem->u64DataAddress;
			}

			u64Size = pItem->u64ResSize;

			return true;
		}

		bool UnLoadRes(const pnchar sName)
		{
			PPakSearchBlockItem pItem = this->GetResSearchBlockItem(sName);

			if (pItem == NULL) return false;
			
			this->UnLoadResData(pItem);

			return true;
		}

		bool AddRes(const pnchar sName, pbyte cbData, uint64 u64Size, bool bDelayFlushHead = false)
		{
			PPakSearchBlockItem pItem = this->AllocResSearchBlockItem(sName);

			if (pItem == NULL)
			{
				return false;
			}
			
			pbyte cbBuffer = NULL;
			
			if (u64Size != 0)
			{
				cbBuffer = GNew byte[u64Size];

				if (cbBuffer == NULL)
				{
					PakSetError(PE_MemoryAllocateFailed, 0);
					ZeroMemory(pItem, sizeof(PakSearchBlockItem));
					return false;
				}

				CopyMemory(cbBuffer, cbData, u64Size);
			}

			pItem->uVersion = 1;
			pItem->u64ResSize = u64Size;

			pItem->u64DataAddress = (uint64)cbBuffer;
			//pItem->cbZipType = 

			if (this->WriteResData(pItem) == false) return false;

			this->UnLoadResData(pItem);

			if (bDelayFlushHead == false)
			{
				if (this->FlushHead() == false) return false;
			}

			return true;
		}

		bool DelRes(const pnchar sName, bool bDelayFlushHead = false)
		{
			PPakSearchBlockItem pItem = this->GetResSearchBlockItem(sName);

			if (pItem == NULL)
			{
				return false;
			}

			this->UnLoadResData(pItem);

			if ((pItem->u64ResOffset + pItem->u64ResBlockSize) >= this->m_u64ResDataWriteOffset)
			{
				if ((pItem->u64ResOffset + pItem->u64ResBlockSize) > this->m_u64ResDataWriteOffset)
				{
					ASSERT(0);
				}

				this->m_u64ResDataWriteOffset = pItem->u64ResOffset;
			}

			this->ReleaseResSearchBlockItem(pItem);

			if (bDelayFlushHead == false)
			{
				if (this->FlushHead() == false) return false;
			}

			return true;
		}

		bool UpdateRes(const pnchar sName, pbyte cbData, uint64 u64Size, bool bDelayFlushHead = false)
		{
			PPakSearchBlockItem pItem = this->GetResSearchBlockItem(sName);

			if (pItem == NULL) return false;

			pbyte cbBuffer = NULL;

			if (pItem->u64ResSize < u64Size)
			{
				this->UnLoadResData(pItem);
			}

			if (pItem->u64ResSize == u64Size)
			{
				if (pItem->u64ResSize == 0)
				{
					PakSetError(PE_PakResDataHashSame, 0);
					return false;
				}

				MD5::Context ctx;
				MD5::Reset(&ctx);
				MD5::Update(&ctx, (pbyte)cbData, u64Size);
				MD5::Final(&ctx);

				if (NString::ncsncmp(pItem->sMd5Check, ctx.sHash, MD5SLen) == 0)
				{
					PakSetError(PE_PakResDataHashSame, 0);
					return false;
				}
			}

			if (u64Size > 0)
			{
				if (pItem->u64DataAddress == 0)
				{
					cbBuffer = GNew byte[u64Size];

					if (cbBuffer == NULL)
					{
						PakSetError(PE_MemoryAllocateFailed, 0);
						return false;
					}
				}
				else
				{
					cbBuffer = (pbyte)pItem->u64DataAddress;
				}

				CopyMemory(cbBuffer, cbData, u64Size);
			}
			
			pItem->uVersion++;
			pItem->u64ResSize = u64Size;

			pItem->u64DataAddress = (uint64)cbBuffer;
			//pItem->cbZipType = 

			this->WriteResData(pItem);

			if (bDelayFlushHead == false)
			{
				if (this->FlushHead() == false) return false;
			}

			return true;
		}

		bool FlushHead(bool bUpdateVersion = false)
		{
			if (bUpdateVersion)
			{
				this->m_pPakHead->uVersion++;
			}

			bool bRet = this->WritePakSearchData() &&
				this->WritePakHead();

			return bRet;
		}
	};
};



#endif
