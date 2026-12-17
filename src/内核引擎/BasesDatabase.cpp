#include "BasesIncludes.h"


#define CheckHResultError(hResult)			{ if (FAILED(hResult)) _com_issue_error(hResult); }


#define DBActiveTimeOutTick					24*3600*1000							// 连接失效时间



void DBException::SetExceptionInfo(_com_error * pError, const wchar * sDesc, const wchar * sProcessName)
{
	this->m_nResult = pError->Error();

	if (sDesc == NULL)
	{
		swprintf_s(this->m_sError, L"数据库异常[%s]：%s [ 0x%8x ]", sProcessName, (LPCWSTR)pError->Description(), this->m_nResult);
	}
	else
	{
		swprintf_s(this->m_sError, L"数据库异常[%s]：%s [ 0x%8x ] %s", sProcessName, (LPCWSTR)pError->Description(), this->m_nResult, sDesc);
	}
}


DBConnection::DBConnection()
{
	ZeroMemory(this->m_sConnectionString, sizeof(this->m_sConnectionString));
	ZeroMemory(this->m_sProcessCommandCurrent, sizeof(this->m_sProcessCommandCurrent));

	this->m_pDBCommand = NULL;
	this->m_pDBRecordset = NULL;
	this->m_pDBConnection = NULL;

	this->m_u64DBActiveTimeOut = 0;
}

DBConnection::~DBConnection()
{
	//关闭连接
	this->CloseConnection();

	//释放对象
	if (this->m_pDBCommand != NULL) this->m_pDBCommand.Release();
	if (this->m_pDBRecordset != NULL) this->m_pDBRecordset.Release();
	if (this->m_pDBConnection != NULL) this->m_pDBConnection.Release();
}

bool DBConnection::Initialize(const wchar * sConnectionString)
{
	if (wcscmp(sConnectionString, L"") == 0)
	{
		ErrorLog(L"数据库初始化失败，无效的参数.");
		return false;
	}

	try
	{
		if (this->m_pDBConnection == NULL)
		{
			CheckHResultError(this->m_pDBConnection.CreateInstance(__uuidof(Connection)));
		}

		if (this->m_pDBCommand == NULL)
		{
			CheckHResultError(this->m_pDBCommand.CreateInstance(__uuidof(Command)));
		}

		if (this->m_pDBRecordset == NULL)
		{
			CheckHResultError(this->m_pDBRecordset.CreateInstance(__uuidof(Recordset)));
		}

		this->m_pDBCommand->CommandType = adCmdStoredProc;
	}
	catch (_com_error &e)
	{
		ErrorLog(L"数据库初始化异常(0x%8x): %s ", e.Error(), (wchar *)e.Description());
		return false;
	}
	
	swprintf_s(this->m_sConnectionString, L"%s", sConnectionString);

	this->m_u64DBActiveTimeOut = 0;
	
	return true;
}


void DBConnection::SetActiveTimeOut()
{
	this->m_u64DBActiveTimeOut = GetTickCount64R() + DBActiveTimeOutTick;
}

bool DBConnection::IsConnectionOpened()
{
	uint64 u64TickCurrent = GetTickCount64R();

	if (u64TickCurrent > this->m_u64DBActiveTimeOut)
	{
		ErrorLog(L"数据库检测连接状态，连接长时间未做任何操作.");
	}

	if (this->m_pDBConnection == NULL ||
		this->m_pDBConnection->GetState() == adStateClosed)
	{
		ErrorLog(L"数据库检测连接状态，连接已经被关闭.");
		return false;
	}

	long lErrorCount = this->m_pDBConnection->Errors->Count;
	if (lErrorCount > 0)
	{
		ErrorPtr pError = NULL;
		for (long i = 0; i < lErrorCount; i++)
		{
			pError = m_pDBConnection->Errors->GetItem(i);

			ErrorLog(L"数据库检测连接状态，存在错误: 0x%8x", pError->Number);

			if (pError->Number == E_FAIL)
			{
				return false;
			}
		}
	}

	return true;
}

bool DBConnection::IsRecordSetOpened()
{
	if (this->m_pDBRecordset == NULL ||
		this->m_pDBRecordset->GetState() == adStateClosed)
	{
		return false;
	}

	return true;
}

void DBConnection::OpenConnection()
{
	if (this->m_sConnectionString[0] == 0)
	{
		ErrorLog(L"数据库连接异常: 尚未初始化.");
	}

	try
	{
		this->CloseConnection();

		CheckHResultError(this->m_pDBConnection->Open(_bstr_t(this->m_sConnectionString), L"", L"", adConnectUnspecified));

		this->m_pDBConnection->CursorLocation = adUseClient;
		this->m_pDBCommand->ActiveConnection = this->m_pDBConnection;

		this->SetActiveTimeOut();
	}
	catch (_com_error &e)
	{
		this->OnException(&e, NULL);
	}
}

void DBConnection::CloseConnection()
{
	try
	{
		this->CloseRecordSet();

		if (this->m_pDBConnection != NULL)
		{
			if (this->m_pDBConnection->GetState() != adStateClosed)
			{
				CheckHResultError(this->m_pDBConnection->Close());
			}
		}
	}
	catch (_com_error &e)
	{
		this->OnException(&e, NULL);
	}
}

void DBConnection::CloseRecordSet()
{
	try
	{
		if (this->IsRecordSetOpened())
		{
			CheckHResultError(m_pDBRecordset->Close());
		}
	}
	catch (_com_error &e)
	{
		this->OnException(&e, NULL);
	}
}

void DBConnection::ExecuteProcess( const wchar * pszCmd )
{
	wcsncpy_s(this->m_sProcessCommandCurrent, pszCmd, ProcessCommandLen);
	try
	{
		this->CloseRecordSet();

		if (this->IsConnectionOpened() == false)
		{
			this->OpenConnection();
		}

		this->m_pDBCommand->CommandText = pszCmd;
		wcsncpy_s(this->m_sConnectionString, pszCmd, ConnectionStringLen);

		//执行命令
		this->m_pDBRecordset->PutRefSource(this->m_pDBCommand);
		this->m_pDBRecordset->CursorLocation = adUseClient;

		CheckHResultError(m_pDBRecordset->Open((IDispatch *)this->m_pDBCommand, vtMissing, adOpenForwardOnly, adLockReadOnly, adOptionUnspecified));
	}
	catch(_com_error &e)
	{
		this->OnException(&e, NULL);
	}
}

void DBConnection::CreateParameter(const wchar * sParameterName, DataTypeEnum eParameterType, ParameterDirectionEnum eParameterInOut, int nParameterSize, _variant_t dbVarValue)
{
	try
	{
		_ParameterPtr Parameter = this->m_pDBCommand->CreateParameter(sParameterName, eParameterType, eParameterInOut, nParameterSize, dbVarValue);
		this->m_pDBCommand->Parameters->Append(Parameter);
	}
	catch (_com_error &e)
	{
		wchar sErr[ExceptionStringLen];
		swprintf_s(sErr, L"添加参数[%s]", sParameterName);
		this->OnException(&e, sErr);
	}
}

void DBConnection::ResetParameter()
{
	try
	{
		LONG nParameterCount = this->m_pDBCommand->Parameters->Count;

		if (nParameterCount > 0L)
		{
			for (LONG i = nParameterCount; i > 0; i--)
			{
				this->m_pDBCommand->Parameters->Delete(i - 1);
			}
		}

		this->AddParameter(L"RETURN_VALUE", (int)0, adParamReturnValue);
	}
	catch (_com_error &e)
	{
		this->OnException(&e, L"重置参数");
	}

	return;
}

void DBConnection::AddParameter(const wchar * sName, char cValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adTinyInt, eDirection, sizeof(cValue), _variant_t((char)cValue));
}

void DBConnection::AddParameter(const wchar * sName, uchar ucValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adUnsignedTinyInt, eDirection, sizeof(ucValue), _variant_t((uchar)ucValue));
}

void DBConnection::AddParameter(const wchar * sName, short sValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adSmallInt, eDirection, sizeof(sValue), _variant_t((short)sValue));
}

void DBConnection::AddParameter(const wchar * sName, ushort usValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adUnsignedSmallInt, eDirection, sizeof(usValue), _variant_t((ushort)usValue));
}

void DBConnection::AddParameter(const wchar * sName, int nValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adInteger, eDirection, sizeof(nValue), _variant_t((int)nValue));
}

void DBConnection::AddParameter(const wchar * sName, uint uValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adUnsignedInt, eDirection, sizeof(uValue), _variant_t((uint)uValue));
}

void DBConnection::AddParameter(const wchar * sName, int64 n64Value, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adBigInt, eDirection, sizeof(n64Value), _variant_t((int64)n64Value));
}

void DBConnection::AddParameter(const wchar * sName, uint64 u64Value, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adUnsignedBigInt, eDirection, sizeof(u64Value), _variant_t((uint64)u64Value));
}

void DBConnection::AddParameter(const wchar * sName, float fValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adSingle, eDirection, sizeof(fValue), _variant_t((float)fValue));
}

void DBConnection::AddParameter(const wchar * sName, double dbValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	this->CreateParameter(sName, adDouble, eDirection, sizeof(dbValue), _variant_t((double)dbValue));
}

void DBConnection::AddParameter(const wchar * sName, wchar * sValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	uint uLen = (uint)wcslen(sValue);

	if (uLen == 0)
	{
		this->CreateParameter(sName, adWChar, eDirection, uLen + 1, _variant_t(sValue));
	}
	else
	{
		this->CreateParameter(sName, adWChar, eDirection, uLen, _variant_t(sValue));
	}
}

void DBConnection::AddParameter(const wchar * sName, SYSTEMTIME &stValue, ParameterDirectionEnum eDirection /*= adParamInput*/)
{
	double dbValue = 0.0;
	SystemTimeToVariantTime(&stValue, &dbValue);

	this->CreateParameter(sName, adDBDate, eDirection, sizeof(dbValue), _variant_t((double)dbValue));
}

void DBConnection::AddParameterOutput(const wchar * sName, wchar * sValue, uint uSize, ParameterDirectionEnum eDirection /*= adParamInputOutput*/)
{
	this->CreateParameter(sName, adVarWChar, eDirection, uSize, _variant_t(sValue));
}

int DBConnection::GetReturnValue()
{
	try
	{
		_ParameterPtr Parameter;
		long lParameterCount = this->m_pDBCommand->Parameters->Count;
		for (long i = 0; i < lParameterCount; i++)
		{
			Parameter = this->m_pDBCommand->Parameters->Item[i];

			if (Parameter->Direction == adParamReturnValue)
			{
				return Parameter->Value.lVal;
			}
		}
	}
	catch (_com_error &e)
	{
		this->OnException(&e, L"获取返回值");
	}

	return -1;
}

void DBConnection::GetRecordValuetime(const wchar* sName, SYSTEMTIME& stResult)
{
	try
	{
		_variant_t vtRecord = this->m_pDBRecordset->Fields->GetItem(sName)->Value;

		if (vtRecord.vt != NULL || vtRecord.vt != VT_EMPTY)
		{
			vtRecord.ChangeType(VT_DATE);

			DATE date = vtRecord.date;
			VariantTimeToSystemTime(date, &stResult);
		}
	}
	catch (_com_error& e)
	{
		wchar sErr[ExceptionStringLen];
		swprintf_s(sErr, L"获取结果[%s]", sName);
		this->OnException(&e, sErr);
	}
}

void DBConnection::GetRecordValueString(const wchar* sName, wchar* sResult, uint uSize, const wchar* sDefault /*= L""*/)
{
#pragma warning(disable:4996)
	try
	{
		_variant_t vtRecord = this->m_pDBRecordset->Fields->GetItem(sName)->Value;

		if (vtRecord.vt != VT_BSTR)
		{
			wcsncpy(sResult, sDefault, uSize);

		}
		else
		{
			wcsncpy(sResult, (wchar*)(_bstr_t)vtRecord, uSize);
		}

		sResult[uSize - 1] = 0;
	}
	catch (_com_error& e)
	{
		wcsncpy(sResult, sDefault, uSize);
		sResult[uSize - 1] = 0;

		wchar sErr[ExceptionStringLen];
		swprintf_s(sErr, L"获取结果[%s]", sName);
		this->OnException(&e, sErr);

#pragma warning(default:4996)
	}
}

void DBConnection::GetRecordValueBinary(const wchar* sName, pvoid pvData, uint uLen)
{
	try
	{
		_variant_t vtRecord = this->m_pDBRecordset->Fields->GetItem(sName)->Value;

		if (vtRecord.vt == (VT_UI1 | VT_ARRAY))
		{
			/*
			HRESULT hr;
			long UpperBounds;
			long LowerBounds;

			hr = SafeArrayGetLBound(vtRecord.parray, 1, &LowerBounds);
			hr = SafeArrayGetUBound(vtRecord.parray, 1, &UpperBounds);

			if (UpperBounds + LowerBounds < uLen)
			{

			}
			*/
		}
	}
	catch (_com_error& e)
	{
		wchar sErr[ExceptionStringLen];
		swprintf_s(sErr, L"获取结果[%s]", sName);
		this->OnException(&e, sErr);
	}
}
