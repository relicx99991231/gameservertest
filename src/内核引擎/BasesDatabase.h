/*****************************************************************
* File Name		: Database.h
* Description	: Database.
* Author		: 
* Date			: 2014-11-26 17:57:25
*****************************************************************/

#ifndef Database_H_2014_11_26_17_57_25
#define Database_H_2014_11_26_17_57_25

#pragma once


#define ConnectionStringLen			1024
#define ExceptionStringLen			1024
#define ProcessCommandLen			128

class DBException : public IDBException
{
private:
	int								m_nResult;						//异常代码
	wchar							m_sError[ExceptionStringLen];	//异常信息

	//功能接口
public:
	virtual wchar * GetExceptionDesc() { return this->m_sError; }
	virtual int GetExceptionCode() { return this->m_nResult; }

public:
	void SetExceptionInfo(_com_error * pError, const wchar * sDesc, const wchar * sProcessName);
};



class DBConnection
{
public:
	DBConnection();
	~DBConnection();

private:
	void SetActiveTimeOut();

	bool IsConnectionOpened();
	bool IsRecordSetOpened();

	void CloseConnection();
	void CloseRecordSet();

	void OnException(_com_error * pError, const wchar * sErr)
	{
		//设置异常
		this->m_DBException.SetExceptionInfo(pError, sErr, this->m_sProcessCommandCurrent);

		//抛出异常
		throw &this->m_DBException;
	}

public:
	//初始化连接
	bool Initialize(const wchar * sConnectionString);

	//连接
	void OpenConnection();

	//执行存储过程
	void ExecuteProcess(const wchar * pszCmd);

private:
	//创建参数
	void CreateParameter(const wchar * sParameterName, DataTypeEnum eParameterType, ParameterDirectionEnum eParameterInOut, int nParameterSize, _variant_t dbVarValue);

public:
	//重置参数
	void ResetParameter();

	//参数接口
	void AddParameter(const wchar * sName, char cValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, uchar ucValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, short sValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, ushort usValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, int nValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, uint uValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, int64 n64Value, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, uint64 u64Value, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, float fValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, double dbValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, wchar * sValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameter(const wchar * sName, SYSTEMTIME &stValue, ParameterDirectionEnum eDirection = adParamInput);
	void AddParameterOutput(const wchar * sName, wchar * sValue, uint uSize, ParameterDirectionEnum eDirection = adParamInputOutput);

	//获取返回值
	int GetReturnValue();


#define GetRecordValueNumber(type, vType, vValue, defaultvalue)	\
															void GetRecordValue##type##(const wchar * sName, type &tResult, type tDefault = defaultvalue) \
															{ \
																tResult = tDefault; \
																\
																try \
																{ \
																	_variant_t vtRecord = this->m_pDBRecordset->Fields->GetItem(sName)->Value; \
																	\
																	if ((vtRecord.vt != VT_NULL) && (vtRecord.vt != VT_EMPTY)) \
																	{ \
																		vtRecord.ChangeType(vType); \
																		\
																		tResult = (type)vtRecord.vValue; \
																	} \
																} \
																catch (_com_error &e) \
																{ \
																	wchar sErr[ExceptionStringLen]; \
																	swprintf_s(sErr, L"获取结果[%s]", sName); \
																	this->OnException(&e, sErr); \
																} \
															}

	//获取结果集值
	GetRecordValueNumber(char, VT_I1, cVal, 0)
	GetRecordValueNumber(uchar, VT_UI1, bVal, 0)
	GetRecordValueNumber(short, VT_I2, iVal, 0)
	GetRecordValueNumber(ushort, VT_UI2, uiVal, 0)
	GetRecordValueNumber(int, VT_I4, lVal, 0)
	GetRecordValueNumber(uint, VT_UI4, ulVal, 0)
	GetRecordValueNumber(int64, VT_I8, llVal, 0)
	GetRecordValueNumber(uint64, VT_UI8, ullVal, 0)
	GetRecordValueNumber(float, VT_R4, fltVal, 0)
	GetRecordValueNumber(double, VT_R8, dblVal, 0);

	void GetRecordValuetime(const wchar * sName, SYSTEMTIME &stResult);

	void GetRecordValueString(const wchar * sName, wchar * sResult, uint uSize, const wchar * sDefault = L"");

	void GetRecordValueBinary(const wchar* sName, pvoid pvData, uint uLen);

	bool IsRecordSetEnd()
	{
		try
		{
			return (this->m_pDBRecordset->adoEOF == VARIANT_TRUE);
		}
		catch (_com_error &e)
		{
			this->OnException(&e, NULL);
		}

		return true;
	}

	int GetRecordCount()
	{
		try
		{
			return this->m_pDBRecordset->GetRecordCount();
		}
		catch (_com_error &e)
		{
			this->OnException(&e, NULL);
		}

		return 0;
	}

	void MoveToNext()
	{
		try
		{
			this->m_pDBRecordset->MoveNext();
		}
		catch (_com_error &e)
		{
			this->OnException(&e, NULL);
		}
	}

	void MoveToFirst()
	{
		try
		{
			this->m_pDBRecordset->MoveFirst();
		}
		catch (_com_error &e)
		{
			this->OnException(&e, NULL);
		}
	}

protected:
	_CommandPtr						m_pDBCommand;										//命令对象
	_RecordsetPtr					m_pDBRecordset;										//记录集对象
	_ConnectionPtr					m_pDBConnection;									//数据库对象

	DBException						m_DBException;										//异常结构

	wchar							m_sConnectionString[ConnectionStringLen];			//连接字符串
	wchar							m_sProcessCommandCurrent[ProcessCommandLen];		//当前执行的存储过程

	uint64							m_u64DBActiveTimeOut;								//上次连接活动时间
};



#endif