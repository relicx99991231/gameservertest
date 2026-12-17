/*****************************************************************
* File Name		: FileSystem.h
* Description	: 
* Author		: 
* Date			: 2021-05-13 10:12:39
*****************************************************************/
#ifndef FileSystem_H_2021_05_13_10_12_39
#define FileSystem_H_2021_05_13_10_12_39

namespace FileSystem
{
#pragma warning(disable: 4996)
	inline bool CreateDirectory(const tchar* sPath)
	{
		if (tstrncmp(sPath, T("."), PathNameLen) == 0 ||
			tstrncmp(sPath, T(".."), PathNameLen) == 0 ||
			tstrncmp(sPath, T("./"), PathNameLen) == 0 ||
			tstrncmp(sPath, T(".\\"), PathNameLen) == 0 ||
			tstrncmp(sPath, T(".//"), PathNameLen) == 0 ||
			tstrncmp(sPath, T(".\\\\"), PathNameLen) == 0 ||
			tstrncmp(sPath, T("../"), PathNameLen) == 0 ||
			tstrncmp(sPath, T("..\\"), PathNameLen) == 0)
		{
			return true;
		}

		if (tmkdir(sPath) != 0 && errno != EEXIST)
		{
			if (errno == ENOENT)
			{
				tchar sPathTemp[PathNameLen] = { 0 };

				tstrncpy(sPathTemp, sPath, PathNameLen);

				uint uLen = (uint)tstrnlen(sPathTemp, PathNameLen);

				for (uint uPos = 2; uPos < uLen; uPos++)
				{
					if (sPathTemp[uPos] == T('/') || sPathTemp[uPos] == T('\\'))
					{
						sPathTemp[uPos] = T('\0');

						if (tstrncmp(sPath, T("."), PathNameLen) == 0 ||
							tstrncmp(sPath, T(".."), PathNameLen) == 0 ||
							tstrncmp(sPath, T("./"), PathNameLen) == 0 ||
							tstrncmp(sPath, T(".\\"), PathNameLen) == 0 ||
							tstrncmp(sPath, T(".//"), PathNameLen) == 0 ||
							tstrncmp(sPath, T(".\\\\"), PathNameLen) == 0 ||
							tstrncmp(sPath, T("../"), PathNameLen) == 0 ||
							tstrncmp(sPath, T("..\\"), PathNameLen) == 0)
						{
							sPathTemp[uPos] = T('/');
							break;
						}
						
						if (tmkdir(sPathTemp) != 0 && errno != EEXIST)
						{
							return false;
						}

						sPathTemp[uPos] = T('/');
					}
				}

				if (tmkdir(sPath) != 0 && errno != EEXIST)
				{
					return false;
				}
			}
			else
			{
				return false;
			}
		}

		return true;
	}

	inline bool CreateFileDirectory(const tchar* sFilePath)
	{
		uint uLen = (uint)tstrnlen(sFilePath, PathNameLen);

		tchar sPathTemp[PathNameLen] = { 0 };

		tstrncpy(sPathTemp, sFilePath, PathNameLen);

		bool bFound = false;

		for (uint uPos = uLen; uPos > 2; uPos--)
		{
			if (sPathTemp[uPos - 1] == T('/') ||
				sPathTemp[uPos - 1] == T('\\'))
			{
				sPathTemp[uPos - 1] = 0;
				bFound = true;
				break;
			}
		}

		if (bFound == false) return true;

		return CreateDirectory(sPathTemp);
	}

	inline bool DirectoryExists(const tchar* sPath)
	{
		struct STAT stFile;

		tchar sPathTemp[PathNameLen];

		uint uLen = (uint)tstrnlen(sPath, PathNameLen);

		tstrncpy(sPathTemp, sPath, PathNameLen);

		if (sPathTemp[uLen - 1] == L'/' ||
			sPathTemp[uLen - 1] == L'\\')
		{
			sPathTemp[uLen - 1] = 0;
		}

		sPathTemp[PathNameLen - 1] = 0;

		if (taccess(sPathTemp, 6) != -1)
		{
			if (tstat(sPathTemp, &stFile) == 0)
			{
				if (S_ISDIR(stFile.st_mode))
				{
					return true;
				}
				else
				{
					return false;
				}
			}
		}

		return false;
	}


	inline bool FileExists(const tchar* sPath)
	{
		struct STAT stFile;

		tchar sPathTemp[PathNameLen];

		uint uLen = (uint)tstrnlen(sPath, PathNameLen);

		tstrncpy(sPathTemp, sPath, PathNameLen);

		if (sPathTemp[uLen - 1] == L'/' ||
			sPathTemp[uLen - 1] == L'\\')
		{
			sPathTemp[uLen - 1] = 0;
		}

		sPathTemp[PathNameLen - 1] = 0;

		if (taccess(sPathTemp, 6) != -1)
		{
			if (tstat(sPathTemp, &stFile) == 0)
			{
				if (S_ISFILE(stFile.st_mode))
				{
					return true;
				}
				else
				{
					return false;
				}
			}
		}

		return false;
	}

	inline bool DeleteDirectory(const tchar* sPath)
	{
		if (trmdir(sPath) == 0)
		{
			return true;
		}

		return false;
	}

	inline bool CreateFile(const tchar* sFile)
	{
#pragma warning(disable: 4996)
		FILE* pFile = tfopen(sFile, T("a+"));
#pragma warning(default: 4996)

		if (pFile == NULL)
		{
			return false;
		}

		fclose(pFile);

		return true;
	}

	class File
	{
	private:
		FILE *							m_pFile;

		int								m_nErr;

	public:
		File()
		{
			this->m_pFile = NULL;
			this->m_nErr = 0;
		}
		~File()
		{
			SafeCloseFile(this->m_pFile);
		}

	public:
		int Error() { return this->m_nErr; }
		bool IsOpen() { return (this->m_pFile != NULL); }

	public:
		bool OpenFile(const tchar* sFile, const tchar * sMode)
		{
#pragma warning(disable: 4996)
			FILE* pFile = tfopen(sFile, sMode);
#pragma warning(default: 4996)

			if (pFile == NULL)
			{
				this->m_nErr = errno;
				return false;
			}

			SafeCloseFile(this->m_pFile);

			this->m_pFile = pFile;

			return true;
		}

		void CloseFile()
		{
			SafeCloseFile(this->m_pFile);
		}

		bool GetFileSize(uint64 &u64Size)
		{
			int64 n64Offset = _ftelli64(this->m_pFile);

			if (n64Offset < 0)
			{
				this->m_nErr = errno;
				return false;
			}

			int nRet = _fseeki64(this->m_pFile, 0, SEEK_END);

			if (nRet != 0)
			{
				this->m_nErr = errno;
				return false;
			}

			int64 n64FileSize = _ftelli64(this->m_pFile);

			if (n64FileSize < 0)
			{
				this->m_nErr = errno;
				return false;
			}

			_fseeki64(this->m_pFile, n64Offset, SEEK_SET);

			u64Size = n64FileSize;
			return true;
		}

		bool Read(pbyte cbData, uint64& u64Size, bool bFull = false)
		{
			uint64 u64Read = fread(cbData, 1, u64Size, this->m_pFile);

			if (u64Read != u64Size)
			{
				if (bFull) return false;

				if (feof(this->m_pFile) == 1)
				{
					ferror(this->m_pFile);
					return false;
				}
			}

			u64Size = u64Read;

			return true;
		}

		bool Read(pbyte cbData, uint64 uOffset, uint64& u64Size, bool bFull = false)
		{
			int nRet = _fseeki64(this->m_pFile, uOffset, SEEK_SET);

			if (nRet != 0)
			{
				this->m_nErr = errno;
				return false;
			}

			
			return this->Read(cbData, u64Size, bFull);
		}

		bool Write(pbyte cbData, uint64 u64Size)
		{
			uint64 u64Write = fwrite(cbData, 1, u64Size, this->m_pFile);

			if (u64Write != u64Size)
			{
				this->m_nErr = errno;
				return false;
			}

			return true;
		}

		bool Write(pbyte cbData, uint64 uOffset, uint64 u64Size)
		{
			int nRet = _fseeki64(this->m_pFile, uOffset, SEEK_SET);

			if (nRet != 0)
			{
				this->m_nErr = errno;
				return false;
			}

			return this->Write(cbData, u64Size);
		}
	};

#pragma warning(default: 4996)
}


#endif
