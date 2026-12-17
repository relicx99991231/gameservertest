/*****************************************************************
* File Name		: Json.h
* Description	: 
* Author		: 
* Date			: 2021-05-13 15:08:45
*****************************************************************/
#ifndef Json_H_2021_05_13_15_08_45
#define Json_H_2021_05_13_15_08_45

/*
 * usage:
 *		wchar sJson[1024] = {"tObj": { "hello": "world"}, "tArr":[1,2,3,4]};
 *		std::tstring sErr = "";
 * 
 *		JReader jReader;
 *		
 *		JDocument * pDoc = jReader::Parse(sJson, LenOfJson, bAllocateMemory, sErr); //bAllocateMemory is allocate new memory to save json string.
 * 
 *		if(pDoc == NULL)
 *		{
 *			error.
 *		}
 * 
 *		JValue jValue = pDoc->GetRoot();
 * 
 *		jValue[TEXT("tObj")][TEXT("hello")].ToString() returns TEXT("world").
 *		jValue[TEXT("tArr")][1].ToString() returns TEXT("2").
 *		jValue[TEXT("tArr")][1].ToInt() returns 2.
 */


namespace Json
{
	enum ValueType
	{
		UnUse,
		Null,
		Bool,
		Int,
		UInt,
		Real,
		String,
		Array,
		Object
	};

	class JValue
	{
	private:
		ValueType								m_vt;

		pvoid									m_pV;

		using vecType							= std::vector<JValue>;
		using mapType							= std::map<std::tstring, JValue>;
		
	public:
		JValue() {
			this->m_vt = ValueType::UnUse;

			this->m_pV = NULL;
		}

		~JValue()
		{
			this->Release();
		}

		void Release()
		{
			if (this->IsArray())
			{
				vecType* pArr = (vecType*)this->m_pV;

				uint uSize = (uint)pArr->size();

				for (uint i = 0; i < uSize; i++)
				{
					pArr->at(i).Release();
				}

				pArr->clear();

				SafeDelete(pArr);
			}

			if (this->IsObject())
			{
				mapType* pMap = (mapType*)this->m_pV;

				for (auto iter = pMap->begin(); iter != pMap->end(); iter++)
				{
					iter->second.Release();
				}

				pMap->clear();

				SafeDelete(pMap);
			}

			this->m_vt = ValueType::Null;
			this->m_pV = NULL;

			return;
		}

	private:
		bool IsUnUse() { return this->m_vt == ValueType::UnUse; }

	public:
		bool IsNull() { return this->m_vt == ValueType::Null; }
		bool IsBool() { return this->m_vt == ValueType::Bool; }
		bool IsInt() { return this->m_vt == ValueType::Int; }
		bool IsUInt() { return this->m_vt == ValueType::UInt; }
		bool IsReal() { return this->m_vt == ValueType::Real; }
		bool IsString() { return this->m_vt == ValueType::String; }
		bool IsArray() { return this->m_vt == ValueType::Array; }
		bool IsObject() { return this->m_vt == ValueType::Object; }

	public:
		std::tstring ToString()
		{
			if (this->IsNull())
			{
				return TEXT("null");
			}

			if (this->IsString())
			{
				return (ptchar)this->m_pV;
			}

			if (this->IsBool())
			{
				return this->ToBool() == true ? TEXT("true") : TEXT("false");
			}

			if (this->IsInt())
			{
				int64 n64Value = this->ToInt();

				return std::to_tstring(n64Value);
			}

			if (this->IsUInt())
			{
				uint64 u64Value = this->ToUInt();
				
				return std::to_tstring(u64Value);
			}

			if (this->IsReal())
			{
				double dbValue = this->ToDouble();

				return std::to_tstring(dbValue);
			}

			if (this->IsArray())
			{
				std::tstring sOut = TEXT("[");

				vecType * pArr = (vecType *)this->m_pV;

				uint uSize = this->ArraySize();

				for (uint i = 0; i < uSize; i++)
				{
					if (i != 0) sOut += TEXT(", ");

					JValue& jTemp = pArr->at(i);

					if (jTemp.IsString())
					{
						sOut += TEXT("\"") + jTemp.ToString() + TEXT("\"");
					}
					else
					{
						sOut += jTemp.ToString();
					}
					
				}

				sOut += TEXT("]");

				return sOut;
			}

			if (this->IsObject())
			{
				std::tstring sOut = TEXT("{");

				mapType* pMap = (mapType*)this->m_pV;

				bool bAppendSep = false;

				for (auto iter = pMap->begin(); iter != pMap->end(); iter++)
				{
					if (iter->second.IsUnUse()) continue;

					if (bAppendSep)
					{
						sOut += TEXT(", ");
					}
					else
					{
						bAppendSep = true;
					}

					sOut += TEXT("\"") + iter->first + TEXT("\": ") + iter->second.ToString();
				}

				sOut += TEXT("}");

				return sOut;
			}

			return TEXT("");
		}

		bool ToBool()
		{
			return (bool)this->m_pV;
		}

		int64 ToInt()
		{
			return (int64)this->m_pV;
		}

		uint64 ToUInt()
		{
			return (uint64)this->m_pV;
		}

		double ToDouble()
		{
			double dbV = 0;

			memcpy(&dbV, &this->m_pV, sizeof(double));
			
			return dbV;
		}

		uint ArraySize()
		{
			if (IsArray() == false)
			{
				return 0;
			}

			vecType* pArr = (vecType*)this->m_pV;

			uint i = (uint)pArr->size();

			for (; i > 0; i--)
			{
				if (pArr->at(i - 1).IsUnUse()) continue;

				break;
			}

			pArr->resize(i);

			return (uint)pArr->size();
		}

		JValue& operator[](uint uPos) // array op.
		{
			if (this->IsUnUse())
			{
				this->m_pV = GNew vecType();

				if (this->m_pV == NULL)
				{
					throw "alloc memory failed.";
				}

				this->m_vt = ValueType::Array;
			}
			else
			{
				if (this->IsArray() == false)
				{
					throw "not array type.";
				}
			}

			vecType* pArr = (vecType*)this->m_pV;

			uint uSize = this->ArraySize();

			if (uPos > uSize)
			{
				throw "out of range";
			}
			else if (uPos == uSize)
			{
				JValue jTemp;
				pArr->push_back(jTemp);
			}

			return pArr->at(uPos);
		}

		JValue& operator[](std::tstring sKey)
		{
			if (this->IsUnUse())
			{
				this->m_pV = GNew mapType();

				if (this->m_pV == NULL)
				{
					throw "alloc memory failed.";
				}

				this->m_vt = ValueType::Object;
			}
			else
			{
				if (this->IsObject() == false)
				{
					throw "not object";
				}
			}

			mapType* pMap = (mapType*)this->m_pV;

			auto iter = pMap->find(sKey);

			if (iter == pMap->end())
			{
				JValue jTemp;
				pMap->operator [](sKey) = jTemp;

				iter = pMap->find(sKey);

				if (iter == pMap->end()) throw "insert object failed.";
			}

			return iter->second;
		}

		void SetNull()
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = NULL;
			this->m_vt = ValueType::Null;
		}

		void SetEmptyArray()
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = GNew vecType();

			if (this->m_pV == NULL)
			{
				throw "alloc memory failed.";
			}

			vecType* pV = (vecType *)this->m_pV;

			pV->clear();

			this->m_vt = ValueType::Array;
		}

		void SetEmptyObject()
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = GNew mapType();

			if (this->m_pV == NULL)
			{
				throw "alloc memory failed.";
			}

			mapType* pV = (mapType*)this->m_pV;

			pV->clear();

			this->m_vt = ValueType::Object;
		}

		void operator = (bool bV)
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = (pvoid)bV;
			this->m_vt = ValueType::Bool;
		}

		void operator = (int64 n64V)
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = (pvoid)n64V;
			this->m_vt = ValueType::Int;
		}

		void operator = (uint64 u64V)
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = (pvoid)u64V;
			this->m_vt = ValueType::UInt;
		}

		void operator = (double dbV)
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			memcpy(&this->m_pV, &dbV, sizeof(dbV));
			this->m_vt = ValueType::Real;
		}

		void operator = (ptchar sV)
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = sV;
			this->m_vt = ValueType::String;
		}

		void operator = (JValue &jV)
		{
			if (this->IsUnUse() == false)
			{
				this->Release();
			}

			this->m_pV = jV.m_pV;
			this->m_vt = jV.m_vt;

			jV.m_vt = ValueType::UnUse;
			jV.m_pV = NULL;
		}
	};

	enum Stage
	{
		JS_None,
		JS_Object,
		JS_ObjectValue,
		JS_Array,
		JS_ArrayItem,
		JS_EOF
	};

	class JDocument
	{
	private:
		pvoid									m_pData;

		JValue									m_root;

	public:
		JDocument(pvoid pData)
		{
			this->m_pData = pData;
		}

		~JDocument()
		{
			this->Release();
		}

		void Release()
		{
			this->m_root.Release();

			SafeDeleteArray(this->m_pData);
		}

		JValue& GetRoot()
		{
			return this->m_root;
		}
	};

	class JReader
	{
	public:
		JDocument * Parse(ptchar sDoc, uint uLen, bool bAllocate, std::tstring &sErr)
		{
			ptchar sData = sDoc;

			if (bAllocate)
			{
				sData = GNew tchar[uLen];

				if (sData == NULL)
				{
					sErr = TEXT("alloc memory failed.");
					return NULL;
				}

				memcpy(sData, sDoc, uLen);
			}

			JDocument* pDocument = GNew JDocument(bAllocate ? sData : NULL);

			if (pDocument == NULL)
			{
				sErr = TEXT("alloc memory failed.");

				if (bAllocate) SafeDeleteArray(sData);

				return NULL;
			}
			
			JValue jRoot = pDocument->GetRoot();

			ptchar pCurr = sData;
			ptchar pEnd = &sData[uLen - 1];

			if (this->Parsing(&jRoot, Stage::JS_None, pCurr, pEnd, sErr) == false)
			{
				uint64 uPos = pCurr - sData;
				sErr += TEXT(" Pos:") + std::to_tstring(uPos);
				SafeDelete(pDocument);

				return NULL;
			}

			return pDocument;
		}

	private:
#define JsonError(x)				{sErr = x; ASSERT(0); return false;}

		bool GetString(ptchar& sOut, ptchar &sCurr, ptchar sEnd, std::tstring& sErr)
		{
			bool bFirstFind = false;
			ptchar sWriteOffset = NULL;

			while (sCurr <= sEnd && sCurr[0] != 0)
			{
				if (bFirstFind == false)
				{
					if (sCurr[0] == TEXT(' '))
					{
						sCurr++;
						continue;
					}

					if (*sCurr != TEXT('\"'))
					{
						JsonError(TEXT("string invalid."));
					}

					sCurr++;

					bFirstFind = true;

					sOut = sCurr;
					sWriteOffset = sOut;
					continue;
				}

				switch (sCurr[0])
				{
				case TEXT('\"'):
					{
						//end.
						sWriteOffset[0] = 0;
						sCurr++;
						return true;
					}
					break;
				default:
					sWriteOffset[0] = sCurr[0];
					sWriteOffset++;
					sCurr++;
					break;
				}
			}

			JsonError(TEXT("string invalid."));
		}

		bool GetNumber(JValue &jValue, ptchar& sCurr, ptchar sEnd, std::tstring& sErr)
		{
			int64 nValue = 0;
			uint64 uValue = 0;
			double dbValue = 0.0;
			double dbDotValue = 0.0;
			int nDotValueCount = 0;

			bool bSign = false;
			bool bFirstNumber = false;
			bool bHasDot = false;
			bool bHasSign = false;

			while (sCurr <= sEnd)
			{
				switch (sCurr[0])
				{
				case TEXT('-'):
					{
						if (bHasSign || bFirstNumber) JsonError(TEXT("number invalid."));

						bHasSign = true;

						bSign = true;
					}
					break;
				case TEXT('.'):
					{
						if(bFirstNumber == false) JsonError(TEXT("number invalid."));

						if(bHasDot) JsonError(TEXT("number invalid."));

						bHasDot = true;
					}
					break;
				case TEXT('0'):
				case TEXT('1'):
				case TEXT('2'):
				case TEXT('3'):
				case TEXT('4'):
				case TEXT('5'):
				case TEXT('6'):
				case TEXT('7'):
				case TEXT('8'):
				case TEXT('9'):
					{
						if (bFirstNumber == false) bFirstNumber = true;

						if (bHasDot == false)
						{
							uValue = uValue * 10;
							uValue += sCurr[0] - TEXT('0');

							dbValue = dbValue * 10;
							dbValue += sCurr[0] - TEXT('0');
						}
						else
						{
							dbDotValue = dbDotValue * 10;
							dbDotValue += sCurr[0] - TEXT('0');
							nDotValueCount++;
						}
					}
					break;
				case TEXT('}'):
				case TEXT(']'):
				case TEXT('\0'):
				case TEXT(','):
					break;
				default:
					{
						JsonError(TEXT("number invalid."));
					}
				}

				if ((sCurr + 1 > sEnd) || sCurr[0] == TEXT('}') || sCurr[0] == TEXT(']') || sCurr[0] == TEXT(',') || sCurr[0] == 0)
				{
					if (bFirstNumber == false) JsonError(TEXT("number invalid."));

					if (bHasDot == false)
					{
						if (bSign)
						{
							nValue = -1 * uValue;

							jValue = nValue;
						}
						else
						{
							jValue = uValue;
						}
					}
					else
					{
						double dbDiv = 1;
						for (int i = 0; i < nDotValueCount; i++)
						{
							dbDiv *= 10;
						}

						dbDotValue /= dbDiv;

						dbValue += dbDotValue;

						if (bHasSign) dbValue *= -1;

						jValue = dbValue;
					}
					//eof.
					return true;
				}

				sCurr++;
			}

			JsonError(TEXT("number invalid."));
		}

		bool GetBoolNull(JValue& jValue, ptchar& sCurr, ptchar sEnd, std::tstring& sErr)
		{
			if (sCurr[0] == TEXT('t'))
			{
				if (sCurr + 3 > sEnd) JsonError(TEXT("Invalid json string."));

				if (sCurr[1] != TEXT('r') ||
					sCurr[2] != TEXT('u') ||
					sCurr[3] != TEXT('e'))
				{
					JsonError(TEXT("Invalid json string."));
				}

				sCurr += 4;

				if (sCurr > sEnd || sCurr[0] == TEXT('}') || sCurr[0] == TEXT(']') || sCurr[0] == TEXT(',') || sCurr[0] == 0)
				{
					jValue = true;
					return true;
				}
			}
			else if (sCurr[0] == TEXT('f'))
			{
				if (sCurr + 4 > sEnd) JsonError(TEXT("Invalid json string."));

				if (sCurr[1] != TEXT('a') ||
					sCurr[2] != TEXT('l') ||
					sCurr[3] != TEXT('s') ||
					sCurr[4] != TEXT('e'))
				{
					JsonError(TEXT("Invalid json string."));
				}

				sCurr += 5;

				if (sCurr > sEnd || sCurr[0] == TEXT('}') || sCurr[0] == TEXT(']') || sCurr[0] == TEXT(',') || sCurr[0] == 0)
				{
					jValue = false;
					return true;
				}
			}
			else if (sCurr[0] == TEXT('n'))
			{
				if (sCurr + 4 > sEnd) JsonError(TEXT("Invalid json string."));

				if (sCurr[1] != TEXT('u') ||
					sCurr[2] != TEXT('l') ||
					sCurr[3] != TEXT('l'))
				{
					JsonError(TEXT("Invalid json string."));
				}

				sCurr += 4;

				if (sCurr > sEnd || sCurr[0] == TEXT('}') || sCurr[0] == TEXT(']') || sCurr[0] == TEXT(',') || sCurr[0] == 0)
				{
					jValue.SetNull();
					return true;
				}
			}
			else
			{
				
			}

			JsonError(TEXT("Invalid json string."));
		}

		

		bool Parsing(JValue * pValue, Stage eStage, ptchar &sCurr, ptchar sEnd, std::tstring &sErr)
		{
			ptchar sFirst = NULL;

			uint uIndex = 0;
			bool bSepPass = false;

#define CheckItemSepPass(x)				if((uIndex == 0 && bSepPass == true) || (uIndex != 0 && bSepPass == false)) { JsonError(x); }

			while (sCurr <= sEnd && sCurr[0] != 0)
			{
				if (eStage == Stage::JS_None)
				{
					if (sCurr[0] == TEXT('\r') || sCurr[0] == TEXT('\t') || sCurr[0] == TEXT('\n') || sCurr[0] == TEXT(' ')) { sCurr++; continue; }

					switch (sCurr[0])
					{
					case TEXT('\"'):
						{
							ptchar sOut = NULL;

							JValue jvTemp;

							if (this->GetString(sOut, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							jvTemp = sOut;

							pValue->operator =(jvTemp);
						}
						break;
					case TEXT('-'):
					case TEXT('0'):
					case TEXT('1'):
					case TEXT('2'):
					case TEXT('3'):
					case TEXT('4'):
					case TEXT('5'):
					case TEXT('6'):
					case TEXT('7'):
					case TEXT('8'):
					case TEXT('9'):
						{
							JValue jvTemp;
							if (this->GetNumber(jvTemp, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator =(jvTemp);
						}
						break;
					case TEXT('t'):
					case TEXT('f'):
					case TEXT('n'):
						{
							JValue jvTemp;
							if (this->GetBoolNull(jvTemp, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator =(jvTemp);
						}
						break;
					case TEXT('{'):
						{
							sCurr++;

							if (this->Parsing(pValue, Stage::JS_Object, sCurr, sEnd, sErr) == false)
							{
								return false;
							}
						}
						break;
					case TEXT('['):
						{
							sCurr++;

							if (this->Parsing(pValue, Stage::JS_Array, sCurr, sEnd, sErr) == false)
							{
								return false;
							}
						}
						break;
					default:
						{
							return false;
						}
					}

					if (this->Parsing(NULL, Stage::JS_EOF, sCurr, sEnd, sErr) == false)
					{
						return false;
					}

					return true;
				}
				else if (eStage == Stage::JS_Object)
				{
					if (sCurr[0] == TEXT('\r') || sCurr[0] == TEXT('\t') || sCurr[0] == TEXT('\n') || sCurr[0] == TEXT(' ')) { sCurr++; continue; }

					switch (sCurr[0])
					{
					case TEXT('\"'):
						{
							CheckItemSepPass(TEXT("Invalid json string."));

							ptchar sOut = NULL;

							if (this->GetString(sOut, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							std::tstring sKey = sOut;

							JValue jvTemp;
							if (this->Parsing(&jvTemp, Stage::JS_ObjectValue, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator [](sKey) = jvTemp;

							uIndex++;

							bSepPass = false;
						}
						break;
					case TEXT('}'):
						{
							if (bSepPass)
							{
								JsonError(TEXT("Invalid json string."));
							}

							if (uIndex == 0)
							{
								pValue->SetEmptyObject();
							}
							
							sCurr++;
							return true;
						}
						break;
					case TEXT(','):
						{
							if (uIndex == 0)
							{
								JsonError(TEXT("Invalid json string."));
							}

							if (bSepPass)
							{
								JsonError(TEXT("Invalid json string."));
							}

							bSepPass = true;

							sCurr++;
						}
						break;
					default:
						{
							JsonError(TEXT("Invalid json string."));
						}
						break;
					}
					
				}
				else if (eStage == Stage::JS_ObjectValue)
				{
					if (sCurr[0] == TEXT('\r') || sCurr[0] == TEXT('\n') || sCurr[0] == TEXT('\t') || sCurr[0] == TEXT(' ')) { sCurr++; continue; }

					if (sCurr[0] == TEXT(':'))
					{
						if (bSepPass == true)
						{
							JsonError(TEXT("Invalid json string."));
						}

						bSepPass = true;
						sCurr++;
						continue;
					}

					if (bSepPass == false)
					{
						JsonError(TEXT("Invalid json string."));
					}

					switch (sCurr[0])
					{
					case TEXT('\"'):
						{
							ptchar sOut = NULL;

							JValue jvTemp;

							if (this->GetString(sOut, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							jvTemp = sOut;

							pValue->operator =(jvTemp);
						}
						break;
					case TEXT('-'):
					case TEXT('0'):
					case TEXT('1'):
					case TEXT('2'):
					case TEXT('3'):
					case TEXT('4'):
					case TEXT('5'):
					case TEXT('6'):
					case TEXT('7'):
					case TEXT('8'):
					case TEXT('9'):
						{
							JValue jvTemp;
							if (this->GetNumber(jvTemp, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator =(jvTemp);
						}
						break;
					case TEXT('t'):
					case TEXT('f'):
					case TEXT('n'):
						{
							JValue jvTemp;
							if (this->GetBoolNull(jvTemp, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator =(jvTemp);
						}
						break;
					case TEXT('{'):
						{
							sCurr++;

							if (this->Parsing(pValue, Stage::JS_Object, sCurr, sEnd, sErr) == false)
							{
								return false;
							}
						}
						break;
					case TEXT('['):
						{
							sCurr++;

							if (this->Parsing(pValue, Stage::JS_Array, sCurr, sEnd, sErr) == false)
							{
								return false;
							}
						}
						break;
					default:
						{
							return false;
						}
					}

					return true;
				}
				else if (eStage == Stage::JS_Array)
				{
					if (sCurr[0] == TEXT('\r') || sCurr[0] == TEXT('\n') || sCurr[0] == TEXT('\t') || sCurr[0] == TEXT(' ')) { sCurr++; continue; }

					switch (sCurr[0])
					{
					case TEXT('\"'):
						{
							CheckItemSepPass(TEXT("Invalid json string."));

							ptchar sOut = NULL;

							JValue jvTemp;

							if (this->GetString(sOut, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							jvTemp = sOut;

							pValue->operator [](uIndex) = jvTemp;

							uIndex++;

							bSepPass = false;
						}
						break;
					case TEXT('-'):
					case TEXT('0'):
					case TEXT('1'):
					case TEXT('2'):
					case TEXT('3'):
					case TEXT('4'):
					case TEXT('5'):
					case TEXT('6'):
					case TEXT('7'):
					case TEXT('8'):
					case TEXT('9'):
						{
							CheckItemSepPass(TEXT("Invalid json string."));

							JValue jvTemp;

							if (this->GetNumber(jvTemp, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator [](uIndex) = jvTemp;

							uIndex++;

							bSepPass = false;
						}
						break;
					case TEXT('t'):
					case TEXT('f'):
					case TEXT('n'):
						{
							CheckItemSepPass(TEXT("Invalid json string."));

							JValue jvTemp;
							if (this->GetBoolNull(jvTemp, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator [](uIndex) = jvTemp;

							uIndex++;

							bSepPass = false;
						}
						break;
					case TEXT('{'):
						{
							CheckItemSepPass(TEXT("Invalid json string."));

							sCurr++;

							JValue jvTemp;

							if (this->Parsing(&jvTemp, Stage::JS_Object, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator [](uIndex) = jvTemp;

							uIndex++;

							bSepPass = false;
						}
						break;
					case TEXT('['):
						{
							CheckItemSepPass(TEXT("Invalid json string."));

							sCurr++;

							JValue jvTemp;

							if (this->Parsing(&jvTemp, Stage::JS_Array, sCurr, sEnd, sErr) == false)
							{
								return false;
							}

							pValue->operator [](uIndex) = jvTemp;

							uIndex++;

							bSepPass = false;
						}
						break;
					case TEXT(']'):
						{
							if (bSepPass)
							{
								JsonError(TEXT("Invalid json string."));
							}

							if (uIndex == 0)
							{
								pValue->SetEmptyArray();
							}
							
							sCurr++;
							return true;
						}
						break;
					case TEXT(','):
						{
							if (uIndex == 0)
							{
								JsonError(TEXT("Invalid json string."));
							}

							if (bSepPass)
							{
								JsonError(TEXT("Invalid json string."));
							}

							bSepPass = true;

							sCurr++;
						}
						break;
					default:
						{
							JsonError(TEXT("Invalid json string."));
						}
						break;
					}
				}
				else if (eStage == Stage::JS_EOF)
				{
					if (sCurr[0] == TEXT('\r') || sCurr[0] == TEXT('\n') || sCurr[0] == TEXT('\t') || sCurr[0] == TEXT(' '))
					{
						sCurr++;
						continue;
					}

					if (sCurr[0] == 0) return true;

					JsonError(TEXT("Invalid json string."));
				}
			}

			if (eStage == Stage::JS_EOF)
			{
				return true;
			}

			JsonError(TEXT("Invalid json string."));
		}
	};
};


#endif
