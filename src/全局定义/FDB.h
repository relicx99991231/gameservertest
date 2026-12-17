/*****************************************************************
* File Name		: FDB.h
* Description	: 
* Author		: 
* Date			: 2021-09-08 15:33:34
*****************************************************************/
#ifndef FDB_H_2021_09_08_15_33_34
#define FDB_H_2021_09_08_15_33_34


namespace FileDB
{
#define FDBNameLen					(32)
#define FDBErrMsgLen				(128)

#define FDBHeadSize					(8192)
#define FDBSearchBlockItemSize		(32)

#define FDBHeadOffset				(0)
#define FDBSearchBlockOffset		(FDBHeadOffset + FDBHeadSize)

#define FDBFibonacciValue			(2654435769U)

#define FDBSearchBlockCount			(8)


#pragma pack(push, 1)

	//FDBHead 8192 bytes.
	typedef struct FDBHead
	{
		uint						uVersion;
		uint						uSearchBlockSize;
		uint						uSearchBlockShift;
		uint64						u64DataSize;
		uint						uBlockSize;
		nchar						sName[FDBNameLen];
	}*PFDBHead;

	typedef struct FDBSearchBlockItemBase
	{
		uint64						u64Offset;
		uint						uResId;
	}*PFDBSearchBlockItemBase;

	typedef struct FDBSearchBlockItem : public FDBSearchBlockItemBase
	{
		byte						keep[FDBSearchBlockItemSize - sizeof(FDBSearchBlockItemBase)];
	}*PFDBSearchBlockItem;

	typedef struct FDBSearchBlock
	{
		FDBSearchBlockItem			items[FDBSearchBlockCount];
	}*PFDBSearchBlock;

#pragma pack(pop)

	enum FDBError
	{
		FDBE_Success,
		FDBE_FDBHeadCheckFailed,
		FDBE_FDBHeadReadFailed,
		FDBE_FDBHeadWriteFailed,
		FDBE_FDBResSearchDataReadFailed,
		FDBE_FDBResSearchDataWriteFailed,
		FDBE_FDBResSearchDataDecodeFailed,
		FDBE_FDBSearchBlockFull,
		FDBE_FDBResDataReadFailed,
		FDBE_FDBResDataWriteFailed,
		FDBE_FDBResDataHashSame,
		FDBE_IncorrectPassword,
		FDBE_ResHasExists,
		FDBE_ResNotFound,
		FDBE_FDBResDecodeFailed,
		FDBE_MemoryAllocateFailed
	};

	inline void ConvertError(FDBError e, wchar * sMsg, uint uLen)
	{
#define ConvertErrorMacro(e, msg)					case e:{ wcsncpy(sMsg, msg, uLen); } break

		switch (e)
		{
#pragma warning(disable: 4996)
			ConvertErrorMacro(FDBE_Success, L"Success");
			ConvertErrorMacro(FDBE_FDBHeadCheckFailed, L"FDBHead check failed");
			ConvertErrorMacro(FDBE_FDBHeadReadFailed, L"FDBHead read failed");
			ConvertErrorMacro(FDBE_FDBHeadWriteFailed, L"FDBHead write failed");
			ConvertErrorMacro(FDBE_FDBResSearchDataReadFailed, L"FDB search data read failed");
			ConvertErrorMacro(FDBE_FDBResSearchDataWriteFailed, L"FDB search data write failed");
			ConvertErrorMacro(FDBE_FDBResSearchDataDecodeFailed, L"FDB search data decode failed");
			ConvertErrorMacro(FDBE_FDBSearchBlockFull, L"FDB search block full");
			ConvertErrorMacro(FDBE_FDBResDataReadFailed, L"FDB res data read failed");
			ConvertErrorMacro(FDBE_FDBResDataWriteFailed, L"FDB res data write failed");
			ConvertErrorMacro(FDBE_FDBResDataHashSame, L"FDB res data hash same");
			ConvertErrorMacro(FDBE_IncorrectPassword, L"incorrect password");
			ConvertErrorMacro(FDBE_ResHasExists, L"res has exists");
			ConvertErrorMacro(FDBE_ResNotFound, L"res not found");
			ConvertErrorMacro(FDBE_FDBResDecodeFailed, L"res decode failed");
			ConvertErrorMacro(FDBE_MemoryAllocateFailed, L"memory alloc failed");
		default:
			wcsncpy(sMsg, L"unknow error type", uLen);
			break;
#pragma warning(default: 4996)
		}
	}

	typedef struct FDBErrorInfo
	{
		uint													uError;
		uint													uPos;
		uint													uExErr;
	}*PFDBErrorInfo;
#define FDBSetError(e, ex)										{this->m_Error.uError = e;this->m_Error.uPos = __LINE__;this->m_Error.uExErr=ex;}

	class FDB
	{
	private:
		FDBErrorInfo				m_Error;
		FileSystem::File			m_FFDB;
		PFDBHead					m_pFDBHead;
		PFDBSearchBlock				m_pFDBSearchBlocks;

	private:
		uint64						m_u64DBWriteOffset;

	private:
		FDB()
		{
			ZeroMemory(&this->m_Error, sizeof(this->m_Error));
			this->m_pFDBHead = NULL;
			this->m_pFDBSearchBlocks = NULL;

			this->m_u64DBWriteOffset = 0;
		}

	public:
		~FDB()
		{
			this->Release();
		}

	private:
		void Release()
		{
			ZeroMemory(&this->m_Error, sizeof(this->m_Error));
			SafeDeleteArray(this->m_pFDBHead);

			this->m_FFDB.CloseFile();

			this->m_u64DBWriteOffset = 0;
		}

		PFDBSearchBlockItem AllocResSearchBlockItem(uint uResId)
		{
			uint uSearchId = uResId % this->m_pFDBHead->uSearchBlockSize;

			PFDBSearchBlock pSearchBlock = &this->m_pFDBSearchBlocks[uSearchId];

			PFDBSearchBlockItem pIdleBlock = NULL;

			for (uint i = 0; i < FDBSearchBlockCount; i++)
			{
				if (pSearchBlock->items[i].uResId == 0)
				{
					if (pIdleBlock == NULL)
					{
						pIdleBlock = &pSearchBlock->items[i];
					}

					continue;
				}

				if (pSearchBlock->items[i].uResId == uResId)
				{
					FDBSetError(FDBE_ResHasExists, 0);
					return NULL;
				}
			}

			if (pIdleBlock == NULL)
			{
				FDBSetError(FDBE_FDBSearchBlockFull, 0);
				return NULL;
			}

			ZeroMemory(pIdleBlock, sizeof(FDBSearchBlockItem));

			pIdleBlock->uResId = uResId;
			
			return pIdleBlock;
		}

		void ReleaseResSearchBlockItem(PFDBSearchBlockItem pItem)
		{
			ZeroMemory(pItem, sizeof(FDBSearchBlockItem));
		}

		PFDBSearchBlockItem GetResSearchBlockItem(uint uResId)
		{
			uint uSearchId = uResId % this->m_pFDBHead->uSearchBlockSize;

			PFDBSearchBlock pSearchBlock = &this->m_pFDBSearchBlocks[uSearchId];
			PFDBSearchBlockItem pItem = NULL;

			for (uint i = 0; i < FDBSearchBlockCount; i++)
			{
				if (pSearchBlock->items[i].uResId == 0) continue;

				if (pSearchBlock->items[i].uResId == uResId)
				{
					pItem = &pSearchBlock->items[i];
					return pItem;
				}
			}

			FDBSetError(FDBE_ResNotFound, 0);

			return NULL;
		}
		

		bool CheckFDBHead()
		{
#define MinSearchBlockShift			(6)
#define MaxSearchBlockShift			(26)

			if (this->m_pFDBHead->uSearchBlockShift > MaxSearchBlockShift ||
				this->m_pFDBHead->uSearchBlockShift < MinSearchBlockShift)
			{
				FDBSetError(FDBE_FDBHeadCheckFailed, 0);
				return false;
			}

			uint uSearchBlockSize = (0xFFFFFFFFU >> this->m_pFDBHead->uSearchBlockShift) + 1;

			if (this->m_pFDBHead->uSearchBlockSize != uSearchBlockSize)
			{
				FDBSetError(FDBE_FDBHeadCheckFailed, 0);
				return false;
			}

			return true;
		}

		bool CheckSearchBlocks()
		{
			uint64 u64WriteOffset = FDBSearchBlockOffset + (sizeof(FDBSearchBlock) * this->m_pFDBHead->uSearchBlockSize);

			if (u64WriteOffset < (FDBHeadOffset + FDBHeadSize))
			{
				u64WriteOffset = FDBHeadOffset + FDBHeadSize;
			}

			for (uint i = 0; i < this->m_pFDBHead->uSearchBlockSize; i++)
			{
				PFDBSearchBlock pSearchBlock = &this->m_pFDBSearchBlocks[i];

				for (uint i = 0; i < FDBSearchBlockCount; i++)
				{
					PFDBSearchBlockItem pItem = &pSearchBlock->items[i];

					if (pItem->uResId == 0) continue;

					uint64 u64TempOffset = pItem->u64Offset + this->m_pFDBHead->uBlockSize;

					if (u64WriteOffset < u64TempOffset) u64WriteOffset = u64TempOffset;
				}
			}

			this->m_u64DBWriteOffset = u64WriteOffset;

			return true;
		}

		bool LoadFDBHead(PFDBHead pDefault = NULL)
		{
			this->m_pFDBHead = (PFDBHead)(GNew byte[FDBHeadSize]);

			if (this->m_pFDBHead == NULL)
			{
				FDBSetError(FDBE_MemoryAllocateFailed, 0);
				return false;
			}

			if (pDefault != NULL)
			{
				ZeroMemory(this->m_pFDBHead, FDBHeadSize);

				*this->m_pFDBHead = *pDefault;
			}
			else
			{
				uint64 u64Read = FDBHeadSize;

				if (this->m_FFDB.Read((pbyte)this->m_pFDBHead, FDBHeadOffset, u64Read, true) == false)
				{
					FDBSetError(FDBE_FDBHeadReadFailed, this->m_FFDB.Error());
					return false;
				}
			}

			return true;
		}

		bool WriteFDBHead()
		{
			if (this->m_FFDB.Write((pbyte)this->m_pFDBHead, FDBHeadOffset, FDBHeadSize) == false)
			{
				FDBSetError(FDBE_FDBHeadWriteFailed, this->m_FFDB.Error());
				return false;
			}

			return true;
		}

		bool LoadFDBSearchData(bool bNew = false)
		{
			uint64 u64SearchBlockSize = (sizeof(FDBSearchBlock) * this->m_pFDBHead->uSearchBlockSize);
			uint64 u64Size = u64SearchBlockSize;

			pbyte cbBuffer = GNew byte[u64Size];

			if (cbBuffer == NULL)
			{
				FDBSetError(FDBE_MemoryAllocateFailed, 0);
				return false;
			}

			this->m_pFDBSearchBlocks = (PFDBSearchBlock)(cbBuffer);

			if (bNew)
			{
				ZeroMemory(cbBuffer, u64Size);
			}
			else
			{
				uint64 u64Read = u64Size;

				if (this->m_FFDB.Read(cbBuffer, FDBSearchBlockOffset, u64Read, true) == false)
				{
					FDBSetError(FDBE_FDBResSearchDataReadFailed, this->m_FFDB.Error());
					return false;
				}
			}

			return true;
		}

		bool WriteFDBSearchData()
		{
			uint64 u64SearchBlockSize = (sizeof(FDBSearchBlock) * this->m_pFDBHead->uSearchBlockSize);
			uint64 u64Size = u64SearchBlockSize;

			pbyte cbBuffer = GNew byte[u64Size];

			if (cbBuffer == NULL)
			{
				FDBSetError(FDBE_MemoryAllocateFailed, 0);
				return false;
			}

			if (this->m_FFDB.Write(cbBuffer, FDBSearchBlockOffset, u64Size) == false)
			{
				FDBSetError(FDBE_FDBResSearchDataWriteFailed, this->m_FFDB.Error());
				SafeDeleteArray(cbBuffer);
				return false;
			}

			SafeDeleteArray(cbBuffer);
			return true;
		}

		bool LoadResData(PFDBSearchBlockItem pItem, pbyte cbData)
		{
			uint64 u64ResOffset = pItem->u64Offset;

			uint64 u64Read = this->m_pFDBHead->uBlockSize;

			if (this->m_FFDB.Read(cbData, u64ResOffset, u64Read, true) == false)
			{
				FDBSetError(FDBE_FDBResDataReadFailed, this->m_FFDB.Error());
				return false;
			}

			return true;
		}

		bool WriteResData(PFDBSearchBlockItem pItem, pbyte cbData)
		{
			uint64 u64Size = this->m_pFDBHead->uBlockSize;

			if (pItem->u64Offset == 0)
			{
				pItem->u64Offset = this->m_u64DBWriteOffset;
				this->m_u64DBWriteOffset += this->m_pFDBHead->uBlockSize;
			}

			if (this->m_FFDB.Write(cbData, pItem->u64Offset, u64Size) == false)
			{
				FDBSetError(FDBE_FDBResDataWriteFailed, this->m_FFDB.Error());
				return false;
			}

			return true;
		}

		bool BuildNewFDBHead(PFDBHead pHead, uint uBlockSize, uint uShift)
		{
			pHead->uVersion = 0;
			pHead->uSearchBlockShift = uShift;
			pHead->uSearchBlockSize = ((0xFFFFFFFFU) >> pHead->uSearchBlockShift) + 1;
			pHead->uBlockSize = uBlockSize;
			pHead->sName[0] = 0;

			return true;
		}


	public:
		static FDB* LoadFDB(const tchar* sFile, pwchar sErr, bool bCreate = false, uint uBlockSize = 1024, uint uShift = 12)
		{
			FDB* pFDB = GNew FDB();

			if (pFDB == NULL)
			{
				NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, alloc FDB obj failed."), sFile);
				return NULL;
			}

			if (FileSystem::FileExists(sFile) == false)
			{
				if (bCreate == false)
				{
					NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, file not exists."), sFile);
					SafeDelete(pFDB);
					return NULL;
				}
				else
				{
					if (FileSystem::CreateFile(sFile) == false)
					{
						NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, file create failed, code: %d"), sFile, errno);
						SafeDelete(pFDB);
						return NULL;
					}
				}
			}

			if (pFDB->m_FFDB.OpenFile(sFile, T("rb+")) == false)
			{
				NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, file open failed. code: %d"), sFile, pFDB->m_FFDB.Error());
				SafeDelete(pFDB);
				return NULL;
			}

			uint64 u64FileSize = 0;
			if (pFDB->m_FFDB.GetFileSize(u64FileSize) == false)
			{
				NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, get file size failed. code: %d"), sFile, pFDB->m_FFDB.Error());
				SafeDelete(pFDB);
				return NULL;
			}

			byte cbFDBData[FDBHeadSize] = { 0 };

			PFDBHead pDefaultHead = NULL;

			if (u64FileSize == 0)
			{
				if (pFDB->BuildNewFDBHead((PFDBHead)cbFDBData, uBlockSize, uShift) == false)
				{
					NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, build new FDB failed."), sFile);
					SafeDelete(pFDB);
					return NULL;
				}

				pDefaultHead = (PFDBHead)cbFDBData;
			}

			bool bRet = pFDB->LoadFDBHead(pDefaultHead)
				&& pFDB->CheckFDBHead();

			if (bRet == false)
			{
				FDBErrorInfo e = pFDB->GetError();
				NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, pos:%d code: %d excode:%d"), sFile, e.uPos, e.uError, e.uExErr);
				SafeDelete(pFDB);
				return NULL;
			}

			bRet = pFDB->LoadFDBSearchData(pDefaultHead != NULL)
				&& pFDB->CheckSearchBlocks();

			if (bRet == false)
			{
				FDBErrorInfo e = pFDB->GetError();
				NString::FormatString(sErr, FDBErrMsgLen, (const pwchar)TEXT("load FFDB(" SFormatQuote ") error, pos:%d code: %d excode:%d"), sFile, e.uPos, e.uError, e.uExErr);
				SafeDelete(pFDB);
				return NULL;
			}

			return pFDB;
		}

	public:
		const FDBErrorInfo GetError()
		{
			return this->m_Error;
		}

		pnchar GetFDBName()
		{
			return this->m_pFDBHead->sName;
		}

		void SetFDBName(const pnchar sName)
		{
			NString::ncsncpy(this->m_pFDBHead->sName, sName, FDBNameLen);
		}

		PFDBSearchBlockItem GetResInfo(uint uResId)
		{
			PFDBSearchBlockItem pItem = this->GetResSearchBlockItem(uResId);

			return pItem;
		}

		void EnumReses(std::function<void(PFDBSearchBlockItem, pbyte)> pfnOnResItem, pbyte cbItemData, bool bLoadResData = false)
		{
			int nPathLen = 0;

			for (uint i = 0; i < this->m_pFDBHead->uSearchBlockSize; i++)
			{
				PFDBSearchBlock pSearchBlock = &this->m_pFDBSearchBlocks[i];

				for (uint i = 0; i < FDBSearchBlockCount; i++)
				{
					if (pSearchBlock->items[i].uResId == 0) continue;

					PFDBSearchBlockItem pItem = &pSearchBlock->items[i];

					if (bLoadResData)
					{
						this->LoadResData(pItem, cbItemData);
					}

					pfnOnResItem(pItem, cbItemData);
				}
			}
		}

		bool LoadRes(uint uResId, pbyte cbData)
		{
			PFDBSearchBlockItem pItem = this->GetResSearchBlockItem(uResId);

			if (pItem == NULL)
			{
				return false;
			}

			if (this->LoadResData(pItem, cbData) == false)
			{
				return false;
			}
			
			return true;
		}

		bool AddRes(uint uResId, pbyte cbData, bool bDelayFlushHead = false)
		{
			PFDBSearchBlockItem pItem = this->AllocResSearchBlockItem(uResId);

			if (pItem == NULL)
			{
				return false;
			}
			
			if (this->WriteResData(pItem, cbData) == false) return false;

			if (bDelayFlushHead == false)
			{
				if (this->FlushHead() == false) return false;
			}

			return true;
		}

		bool DelRes(uint uResId, bool bDelayFlushHead = false)
		{
			PFDBSearchBlockItem pItem = this->GetResSearchBlockItem(uResId);

			if (pItem == NULL)
			{
				return false;
			}

			if ((pItem->u64Offset + this->m_pFDBHead->uBlockSize) >= this->m_u64DBWriteOffset)
			{
				if ((pItem->u64Offset + this->m_pFDBHead->uBlockSize) > this->m_u64DBWriteOffset)
				{
					ASSERT(0);
				}

				this->m_u64DBWriteOffset = pItem->u64Offset;
			}

			this->ReleaseResSearchBlockItem(pItem);

			if (bDelayFlushHead == false)
			{
				if (this->FlushHead() == false) return false;
			}

			return true;
		}

		bool UpdateRes(uint uResId, pbyte cbData, bool bDelayFlushHead = false)
		{
			PFDBSearchBlockItem pItem = this->GetResSearchBlockItem(uResId);

			if (pItem == NULL) return false;

			this->WriteResData(pItem, cbData);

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
				this->m_pFDBHead->uVersion++;
			}

			bool bRet = this->WriteFDBSearchData() &&
				this->WriteFDBHead();

			return bRet;
		}
	};
};



#endif
