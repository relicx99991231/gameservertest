/*****************************************************************
* File Name		: String.h
* Description	: 
* Author		: 
* Date			: 2021-03-29 09:55:34
*****************************************************************/
#ifndef NString_H_2021_03_29_09_55_34
#define NString_H_2021_03_29_09_55_34


namespace NString
{
	template<typename T>
	inline void ncsncpy(pnchar sDest, T sSrc, int nLen)
	{
		while (nLen && (*sDest++ = (nchar)(*sSrc++)))
		{
			nLen--;
		}

		if (nLen)
		{
			while (--nLen)
			{
				*sDest++ = 0;
			}
		}
	}

	template<typename T>
	inline int ncsncmp(pnchar sA, T sB, int nLen)
	{
		if (nLen <= 0) return 0;

		while (--nLen && *sA && *sA == (nchar)(*sB))
		{
			sA++;
			sB++;
		}

		return(*sA - (nchar)(*sB));
	}

	inline int ncslen(pnchar s)
	{
		pnchar p = s;

		while (*p != 0)
		{
			p++;
		}

		return (int)(p - s);
	}

	inline std::wstring NumberToString(uint64 u64Value, int nRadix = 10, bool bAppendSign = false, bool bUpper = false)
	{
		wchar sOutTemp[Int64LenMax] = { 0 };
		wchar sOutReal[Int64LenMax] = { 0 };
		pwchar pOffsetWrite = sOutTemp;
		pwchar pOffsetOut = NULL;
		uint64 u64ValueTemp = u64Value;
		int nNum = 0;

		if (nRadix > 36 || nRadix <= 1)
		{
			return NULL;
		}

		while (u64ValueTemp || pOffsetWrite == sOutTemp)
		{
			nNum = u64ValueTemp % nRadix;
			u64ValueTemp = u64ValueTemp / nRadix;

			if (nNum < 10)
			{
				*pOffsetWrite++ = nNum + L'0';
			}
			else
			{
				if (bUpper)
				{
					*pOffsetWrite++ = nNum + L'A' - 10;
				}
				else
				{
					*pOffsetWrite++ = nNum + L'a' - 10;
				}
			}
		}

		pOffsetOut = sOutReal;

		if (bAppendSign)
		{
			*pOffsetOut++ = L'-';
		}

		while (pOffsetWrite > sOutTemp)
		{
			*pOffsetOut++ = *--pOffsetWrite;
		}

		*pOffsetOut = 0;

		return sOutReal;
	}

	inline std::wstring ItoA(int nValue, int nRadix = 10, bool bUpper = false)
	{
		uint64 u64Value = 0;

		uint uValue = 0;

		bool bSign = (nRadix == 10 && nValue < 0);

		if (bSign)
		{
			uValue = -1 * nValue;
		}
		else
		{
			uValue = (uint)nValue;
		}

		u64Value = uValue;

		return NString::NumberToString(u64Value, nRadix, bSign, bUpper);
	}

	inline std::wstring ItoA(uint uValue, int nRadix = 10, bool bUpper = false)
	{
		uint64 u64Value = uValue;

		return NString::NumberToString(u64Value, nRadix, false, bUpper);
	}

	inline std::wstring ItoA(int64 n64Value, int nRadix = 10, bool bUpper = false)
	{
		uint64 u64Value = 0;

		bool bSign = (nRadix == 10 && n64Value < 0);

		if (bSign)
		{
			u64Value = -1 * n64Value;
		}
		else
		{
			u64Value = (uint64)n64Value;
		}

		return NString::NumberToString(u64Value, nRadix, bSign, bUpper);
	}

	inline int64 AtoI(ptchar sNum, int64 n64Default)
	{
		int64 n64Result = 0;

		if (*sNum == 0) return n64Default;

		bool bNegative = false;

		if (*sNum == T('-'))
		{
			bNegative = true;
			sNum++;
		}

		while (*sNum != 0)
		{
			switch (*sNum)
			{
			case T('0'):
			case T('1'):
			case T('2'):
			case T('3'):
			case T('4'):
			case T('5'):
			case T('6'):
			case T('7'):
			case T('8'):
			case T('9'):
				n64Result = n64Result * 10 + (*sNum - T('0'));
				break;
			default:
				return n64Default;
				break;
			}

			sNum++;
		}

		if (bNegative)
		{
			n64Result = n64Result * (-1);
		}

		return n64Result;
	}

	inline int64 HAtoI(ptchar sNum, int64 n64Default)
	{
		int64 n64Result = 0;

		if (*sNum == 0) return n64Default;

		bool bNegative = false;

		if (*sNum == T('-'))
		{
			bNegative = true;
			sNum++;
		}

		while (*sNum != 0)
		{
			switch (*sNum)
			{
			case T('0'):
			case T('1'):
			case T('2'):
			case T('3'):
			case T('4'):
			case T('5'):
			case T('6'):
			case T('7'):
			case T('8'):
			case T('9'):
				n64Result = n64Result * 16 + (*sNum - T('0'));
				break;
			case T('a'):
			case T('A'):
				n64Result = n64Result * 16 + 10;
				break;
			case T('b'):
			case T('B'):
				n64Result = n64Result * 16 + 11;
				break;
			case T('c'):
			case T('C'):
				n64Result = n64Result * 16 + 12;
				break;
			case T('d'):
			case T('D'):
				n64Result = n64Result * 16 + 13;
				break;
			case T('e'):
			case T('E'):
				n64Result = n64Result * 16 + 14;
				break;
			case T('f'):
			case T('F'):
				n64Result = n64Result * 16 + 15;
				break;
			default:
				return n64Default;
				break;
			}

			sNum++;
		}

		if (bNegative)
		{
			n64Result = n64Result * (-1);
		}

		return n64Result;
	}

	inline std::wstring ItoA(uint64 u64Value, int nRadix = 10, bool bUpper = false)
	{
		return NString::NumberToString(u64Value, nRadix, false, bUpper);
	}

	inline std::wstring S2WS(std::string sIn)
	{
		if (sIn.empty())
		{
			return L"";
		}

		size_t nLen = sIn.size() + 1;

		setlocale(LC_CTYPE, "");

		pwchar sTemp = GNew wchar[nLen];

		if (sTemp == NULL) return L"";

#pragma warning(disable: 4996)

		mbstowcs(sTemp, sIn.c_str(), nLen);

#pragma warning(default: 4996)

		std::wstring sOut(sTemp);

		SafeDeleteArray(sTemp);

		return sOut;
	}

	inline std::string WS2S(std::wstring sIn)
	{
		if (sIn.empty())
		{
			return "";
		}

		size_t nLen = (sIn.size() + 1) *2;

		setlocale(LC_CTYPE, "");

		pchar sTemp = GNew char[nLen];

		if (sTemp == NULL) return "";

#pragma warning(disable: 4996)

		wcstombs(sTemp, sIn.c_str(), nLen);

#pragma warning(default: 4996)

		std::string sOut(sTemp);

		SafeDeleteArray(sTemp);

		return sOut;
	}

	inline void FormatString(va_list ap, pwchar sOut, int nLen, const pwchar sFormat)
	{
		int nFormatOffset = 0;
		int nWriteOffset = 0;

		pwchar pCurr = (pwchar)&sFormat[nFormatOffset];

		while (pCurr[nFormatOffset] != 0)
		{
#define CheckOffsetB(off, x)		if ((off + (x)) >= nLen) goto _break;
#define CheckTFOffset(off, x)		((off + (x)) < nLen)

			if (nFormatOffset >= nLen) break;

			if (pCurr[nFormatOffset] == L'%')
			{
				//%d %u %lld %llu
				CheckOffsetB(nFormatOffset, 1);

#pragma warning(disable: 4996)

#define	VA_Format_GetNumber(type, radix, offset, upper)	\
					type tNumber = va_arg(ap, type); \
					std::wstring sNumStr = NString::ItoA(tNumber, radix, upper); \
					int nLenNum = (int)sNumStr.length(); \
					CheckOffsetB(nWriteOffset, nLenNum + 1); \
					wcsncpy(&sOut[nWriteOffset], sNumStr.c_str(), nLenNum); \
					nWriteOffset += nLenNum; \
					nFormatOffset += offset;

				wchar wcFormat = pCurr[nFormatOffset + 1];

				switch (wcFormat)
				{
				case L'd':
					{
						VA_Format_GetNumber(int, 10, 2, false);
					}
					break;
				case L'u':
					{
						VA_Format_GetNumber(uint, 10, 2, false);
					}
					break;
				case L'x':
					{
						VA_Format_GetNumber(uint, 16, 2, false);
					}
					break;
				case L'X':
					{
						VA_Format_GetNumber(uint, 16, 2, true);
					}
					break;
				case L'o':
					{
						VA_Format_GetNumber(uint, 8, 2, false);
					}
					break;
				case L'b':
					{
						VA_Format_GetNumber(uint, 2, 2, false);
					}
					break;
				case L'l':
					{
						if (CheckTFOffset(nFormatOffset, 3))
						{
							if (pCurr[nFormatOffset + 2] == L'l' &&
								pCurr[nFormatOffset + 3] == L'd')
							{
								VA_Format_GetNumber(int64, 10, 4, false);
							}
							else if (pCurr[nFormatOffset + 2] == L'l' &&
								pCurr[nFormatOffset + 3] == L'u')
							{
								VA_Format_GetNumber(uint64, 10, 4, false);
							}
							else if (pCurr[nFormatOffset + 2] == L'l' &&
								pCurr[nFormatOffset + 3] == L'x')
							{
								VA_Format_GetNumber(uint64, 16, 4, false);
							}
							else if (pCurr[nFormatOffset + 2] == L'l' &&
								pCurr[nFormatOffset + 3] == L'X')
							{
								VA_Format_GetNumber(uint64, 16, 4, true);
							}
							else if (pCurr[nFormatOffset + 2] == L'l' &&
								pCurr[nFormatOffset + 3] == L'o')
							{
								VA_Format_GetNumber(uint64, 8, 4, false);
							}
							else if (pCurr[nFormatOffset + 2] == L'l' &&
								pCurr[nFormatOffset + 3] == L'b')
							{
								VA_Format_GetNumber(uint64, 2, 4, false);
							}
							else
							{
								goto _break;
							}
						}
						else
						{
							goto _break;
						}
					}
					break;
				case L'n':
					{
						if (CheckTFOffset(nFormatOffset, 2))
						{
							if (pCurr[nFormatOffset + 2] == L's')
							{
								pnchar sArg = va_arg(ap, pnchar);
								int nLenStrArg = (int)ncslen(sArg);
								CheckOffsetB(nWriteOffset, nLenStrArg + 1);
								for (int nCount = 0; nCount < nLenStrArg; nCount++)
								{
									sOut[nWriteOffset + nCount] = sArg[nCount];
								}
								nWriteOffset += nLenStrArg;
								nFormatOffset += 3;
							}
							else
							{
								goto _break;
							}
						}
						else
						{
							goto _break;
						}
					}
					break;
				case L's':
					{
						pwchar sArg = va_arg(ap, pwchar);
						int nLenStrArg = (int)wcslen(sArg);
						CheckOffsetB(nWriteOffset, nLenStrArg + 1);
						wcsncpy(&sOut[nWriteOffset], sArg, nLenStrArg);
						nWriteOffset += nLenStrArg;
						nFormatOffset += 2;
					}
					break;
				case L'S':
					{
						char* sArg = va_arg(ap, char*);
						std::wstring sTemp = NString::S2WS(sArg);
						int nLenStrArg = (int)sTemp.length();
						CheckOffsetB(nWriteOffset, nLenStrArg + 1);
						wcsncpy(&sOut[nWriteOffset], sTemp.c_str(), nLenStrArg);
						nWriteOffset += nLenStrArg;
						nFormatOffset += 2;
					}
					break;
				case L'%':
					{
						CheckOffsetB(nWriteOffset, 1);

						sOut[nWriteOffset] = pCurr[nFormatOffset + 1];
						nFormatOffset += 2;
						nWriteOffset++;
					}
					break;
				default:
					{
						nFormatOffset += 1;
					}
					break;
				}

				continue;
			}

			CheckOffsetB(nWriteOffset, 1);

			sOut[nWriteOffset] = pCurr[nFormatOffset];
			nFormatOffset++;
			nWriteOffset++;

			continue;

		_break:
			break;
		}
#pragma warning(default: 4996)
	}


	inline void FormatString(pwchar sOut, int nLen, const pwchar sFormat, ...)
	{
		va_list ap;
		va_start(ap, sFormat);

		NString::FormatString(ap, sOut, nLen, sFormat);

		va_end(ap);

		return;
	}

	inline void BytesToHex(pbyte cbIn, uint uSize, ptchar sOut, int nRadix = 16)
	{
		const tchar sHexTable[36] = {
			T('0'), T('1'), T('2'), T('3'),
			T('4'), T('5'), T('6'), T('7'),
			T('8'), T('9'), T('A'), T('B'),
			T('C'), T('D'), T('E'), T('F'),
			T('G'), T('H'), T('I'), T('J'),
			T('K'), T('L'), T('M'), T('N'),
			T('O'), T('P'), T('Q'), T('R'),
			T('S'), T('T'), T('U'), T('V'),
			T('W'), T('X'), T('Y'), T('Z'),
		};

		for (uint i = 0; i < uSize; i++)
		{
			int t = cbIn[i];
			int a = t / nRadix;
			int b = t % nRadix;
			sOut[i * 2] = sHexTable[a];
			sOut[i * 2 + 1] = sHexTable[b];
		}

		sOut[uSize * 2] = 0;
	}

	inline bool HexToBytes(ptchar sHexIn, uint uHexLen, pbyte cbOut, int nRadix = 16)
	{
		uint uCount = uHexLen / 2;

		for (uint i = 0; i < uCount; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				byte cbValue = 0;

				wchar sCode = sHexIn[i * 2 + j];

				if (sCode >= T('0') && sCode <= T('9'))
				{
					cbValue = sCode - T('0');
				}
				else if (sCode >= T('A') && sCode <= T('Z'))
				{
					cbValue = sCode - L'A' + 10;
				}
				else if (sCode >= L'a' && sCode <= L'z')
				{
					cbValue = sCode - L'a' + 10;
				}
				else
				{
					return false;
				}

				if (j == 0)
				{
					cbOut[i] = cbValue;
				}
				else
				{
					cbOut[i] = cbOut[i] * nRadix + cbValue;
				}
			}
		}

		return true;
	}









#pragma warning(disable:4996)

	class SplitString
	{
	private:
		uint							m_uBufferSize;
		ptchar							m_cbBuffer;
		tchar							m_split;
		ptchar							m_pBegin;
		ptchar							m_pEnd;
		ptchar							m_pPointer;

	public:
		SplitString()
		{
			this->m_cbBuffer = NULL;
			this->m_split = 0;
			this->m_pBegin = NULL;
			this->m_pEnd = NULL;
			this->m_pPointer = NULL;
		}

		~SplitString()
		{
			if (this->m_cbBuffer) free(this->m_cbBuffer);
		}

		void Load(ptchar cbBuffer, tchar split)
		{
			this->m_cbBuffer = cbBuffer;
			this->m_split = split;
			this->m_pBegin = NULL;
			this->m_pEnd = NULL;
			this->m_pPointer = NULL;

			this->SetString();
		}

		void UnLoad()
		{
			this->m_cbBuffer = NULL;
			this->m_split = 0;
			this->m_pBegin = NULL;
			this->m_pEnd = NULL;
			this->m_pPointer = NULL;
		}

		bool NextLine()
		{
			ptchar pNextLine = this->FindNextLine();

			if (!pNextLine) return false;

			this->m_pPointer = pNextLine;

			return true;
		}

		int64 GetNumber(int64 n64Default, int nR = 10)
		{
			ptchar pFirst = this->m_pPointer;
			ptchar pEnd = this->m_pPointer;

			while (*pEnd != 0)
			{
				if (*pEnd == this->m_split)
				{
					*pEnd = 0;
					pEnd++;
					break;
				}

				pEnd++;
			}

			int64 n64Result = 0;

			if (nR == 10)
			{
				n64Result = AtoI(pFirst, n64Default);
			}
			else
			{
				n64Result = HAtoI(pFirst, n64Default);
			}

			this->m_pPointer = pEnd;

			return n64Result;
		}

		void GetString(ptchar sOut, int nLen, const ptchar sDefault)
		{
			ptchar pFirst = this->m_pPointer;
			ptchar pEnd = this->m_pPointer;

			while (*pEnd != 0)
			{
				if (*pEnd == this->m_split)
				{
					*pEnd = 0;
					pEnd++;
					break;
				}

				pEnd++;
			}


			if (pFirst == pEnd)
			{
				tstrncpy(sOut, sDefault, nLen);
			}
			else
			{
				ptchar sResult = pFirst;

				this->m_pPointer = pEnd;

				tstrncpy(sOut, sResult, nLen);
			}


			sOut[nLen - 1] = 0;
		}

		bool IsEmpty()
		{
			if (this->m_pBegin == this->m_pEnd) return true;

			return false;
		}

	private:
		void SetString()
		{
			this->m_pBegin = this->m_cbBuffer;
			this->m_pEnd = this->m_pBegin + tstrlen(this->m_cbBuffer);

			this->m_pPointer = this->m_pBegin;

			while (this->m_pPointer != this->m_pEnd)
			{
				if (*this->m_pPointer == T('\r') || *this->m_pPointer == T('\n'))
				{
					*this->m_pPointer = 0;
				}

				this->m_pPointer++;
			}

			this->m_pPointer = this->m_pBegin;
		}

		ptchar FindNextLine()
		{
			ptchar pTemp = this->m_pPointer;

			while (pTemp != this->m_pEnd)
			{
				if (*pTemp == 0) break;

				pTemp++;
			}

			while (pTemp != this->m_pEnd)
			{
				if (*pTemp != 0) return pTemp;

				pTemp++;
			}

			return NULL;
		}
	};

	inline bool IsValidPhoneNum(ptchar sPhoneNum)
	{
		int i = 0;

		if (sPhoneNum[PhoneNumLen - 1] != 0) return false;

		while (i < (PhoneNumLen - 1))
		{
			if (sPhoneNum[i] == 0) return false;

			if (sPhoneNum[i] < T('0') || sPhoneNum[i] > T('9')) return false;

			i++;
		}

		return true;
	}

	inline bool IsValidAccount(ptchar sAccount)
	{
		int i = 0;

		if (sAccount[AccountLen - 1] != 0) return false;

		while (i < AccountLen)
		{
			if (sAccount[i] == 0) break;

			if ((sAccount[i] >= T('0') && sAccount[i] <= T('9')) ||
				(sAccount[i] >= T('a') && sAccount[i] <= T('z')) ||
				(sAccount[i] >= T('A') && sAccount[i] <= T('Z')))
			{
				i++;
				continue;
			}

			return false;
		}

		if (i < AccountLenMin) return false;

		return true;
	}

	inline bool IsValidHexString(ptchar sHexString, int nLenMin, int nLenMax)
	{
		int i = 0;

		while (i < nLenMax)
		{
			if (sHexString[i] == 0) break;

			if ((sHexString[i] >= T('0') && sHexString[i] <= T('9')) ||
				(sHexString[i] >= T('a') && sHexString[i] <= T('f')) ||
				(sHexString[i] >= T('A') && sHexString[i] <= T('F')))
			{
				i++;
				continue;
			}

			return false;
		}

		if (i < nLenMin) return false;

		return true;
	}

	inline bool IsValidMachineId(ptchar sMachineId)
	{
		if (sMachineId[MachineIdLen - 1] != 0) return false;

		return IsValidHexString(sMachineId, MachineIdLen - 1, MachineIdLen - 1);
	}

	inline bool IsValidPassword(ptchar sPassword)
	{
		if (sPassword[PasswordLen - 1] != 0) return false;

		return IsValidHexString(sPassword, PasswordLen - 1, PasswordLen - 1);
	}

#pragma warning(default:4996)
};







#endif
