/*****************************************************************
* File Name		: DatabaseEngine.h
* Description	: 
* Author		: 
* Date			: 2020-05-25 09:37:13
*****************************************************************/
#ifndef DatabaseEngine_H_2020_05_25_09_37_13
#define DatabaseEngine_H_2020_05_25_09_37_13




class DBInterface : public IDBInterface
{
private:
	DBConnection									m_DBConnection;

public:
	DBInterface()
	{

	}

	~DBInterface()
	{

	}

public:
	virtual bool Init(const wchar* sDBAddr, const ushort usDBPort, const wchar* sDBUser, const wchar* sDBPass, const wchar* sDBName)
	{
		wchar szConnectionString[ConnectionStringLen];

		swprintf_s(szConnectionString, L"Provider=SQLOLEDB.1;Persist Security Info=True;User ID=%s;Password=%s;Initial Catalog=%s;Data Source=%s,%lu;", sDBUser, sDBPass, sDBName, sDBAddr, usDBPort);

		return this->m_DBConnection.Initialize(szConnectionString);
	}

	virtual void OpenConnection()
	{
		this->m_DBConnection.OpenConnection();
	}

	virtual void ResetParameter()
	{
		this->m_DBConnection.ResetParameter();
	}

	virtual void AddParameter(const wchar* sName, char cValue)
	{
		this->m_DBConnection.AddParameter(sName, cValue);
	}
	virtual void AddParameter(const wchar* sName, uchar ucValue)
	{
		this->m_DBConnection.AddParameter(sName, ucValue);
	}
	virtual void AddParameter(const wchar* sName, short sValue)
	{
		this->m_DBConnection.AddParameter(sName, sValue);
	}
	virtual void AddParameter(const wchar* sName, ushort usValue)
	{
		this->m_DBConnection.AddParameter(sName, usValue);
	}
	virtual void AddParameter(const wchar* sName, int nValue)
	{
		this->m_DBConnection.AddParameter(sName, nValue);
	}
	virtual void AddParameter(const wchar* sName, uint uValue)
	{
		this->m_DBConnection.AddParameter(sName, uValue);
	}
	virtual void AddParameter(const wchar* sName, int64 n64Value)
	{
		this->m_DBConnection.AddParameter(sName, n64Value);
	}
	virtual void AddParameter(const wchar* sName, uint64 u64Value)
	{
		this->m_DBConnection.AddParameter(sName, u64Value);
	}
	virtual void AddParameter(const wchar* sName, float fValue)
	{
		this->m_DBConnection.AddParameter(sName, fValue);
	}
	virtual void AddParameter(const wchar* sName, double dbValue)
	{
		this->m_DBConnection.AddParameter(sName, dbValue);
	}
	virtual void AddParameter(const wchar* sName, wchar* sValue)
	{
		this->m_DBConnection.AddParameter(sName, sValue);
	}
	virtual void AddParameter(const wchar* sName, SYSTEMTIME& stValue)
	{
		this->m_DBConnection.AddParameter(sName, stValue);
	}
	virtual void AddParameterOutput(const wchar* sName, wchar* sValue, uint uSize)
	{
		this->m_DBConnection.AddParameterOutput(sName, sValue, uSize);
	}

	virtual int ExecuteProcess(const wchar* sCmd)
	{
		this->m_DBConnection.ExecuteProcess(sCmd);

		return this->m_DBConnection.GetReturnValue();
	}

	virtual char GetValueChar(const wchar* sName)
	{
		char cResult = 0;
		this->m_DBConnection.GetRecordValuechar(sName, cResult, 0);
		return cResult;
	}

	virtual byte GetValueByte(const wchar* sName)
	{
		byte cbResult = 0;
		this->m_DBConnection.GetRecordValueuchar(sName, cbResult, 0);
		return cbResult;
	}

	virtual short GetValueShort(const wchar* sName)
	{
		short sResult = 0;
		this->m_DBConnection.GetRecordValueshort(sName, sResult, 0);
		return sResult;
	}

	virtual ushort GetValueUShort(const wchar* sName)
	{
		ushort usResult = 0;
		this->m_DBConnection.GetRecordValueushort(sName, usResult, 0);
		return usResult;
	}

	virtual int GetValueInt(const wchar* sName)
	{
		int nResult = 0;
		this->m_DBConnection.GetRecordValueint(sName, nResult, 0);
		return nResult;
	}

	virtual uint GetValueUInt(const wchar* sName)
	{
		uint uResult = 0;
		this->m_DBConnection.GetRecordValueuint(sName, uResult, 0);
		return uResult;
	}

	virtual int64 GetValueInt64(const wchar* sName)
	{
		int64 n64Result = 0;
		this->m_DBConnection.GetRecordValueint64(sName, n64Result, 0);
		return n64Result;
	}

	virtual uint64 GetValueUInt64(const wchar* sName)
	{
		uint64 u64Result = 0;
		this->m_DBConnection.GetRecordValueuint64(sName, u64Result, 0);
		return u64Result;
	}

	virtual float GetValueFloat(const wchar* sName)
	{
		float fResult = 0;
		this->m_DBConnection.GetRecordValuefloat(sName, fResult, 0);
		return fResult;
	}

	virtual double GetValueDouble(const wchar* sName)
	{
		double dbResult = 0;
		this->m_DBConnection.GetRecordValuedouble(sName, dbResult, 0);
		return dbResult;
	}

	virtual void GetValueSystemTime(const wchar* sName, SYSTEMTIME& stTime)
	{
		this->m_DBConnection.GetRecordValuetime(sName, stTime);
	}

	virtual void GetValueString(const wchar* sName, wchar* sOutput, uint uLen)
	{
		this->m_DBConnection.GetRecordValueString(sName, sOutput, uLen);
	}

	virtual void GetValueBinary(const wchar* sName, pvoid pvOutput, uint uLen)
	{
		this->m_DBConnection.GetRecordValueBinary(sName, pvOutput, uLen);
	}

	virtual bool IsRecordSetEnd()
	{
		return this->m_DBConnection.IsRecordSetEnd();
	}

	virtual int GetRecordCount()
	{
		return this->m_DBConnection.GetRecordCount();
	}

	virtual void MoveToNext()
	{
		this->m_DBConnection.MoveToNext();
	}

	virtual void MoveToFirst()
	{
		this->m_DBConnection.MoveToFirst();
	}
};

class DBEngine : public IDBEngine
{
private:
	GlobalDBConfigure						m_DBConfig;
	DBInterface*							m_pDBInterface[ContextThreadMax];

public:
	DBEngine();

	~DBEngine();

	virtual bool Start();

	virtual void Stop();

	virtual void SetInitParameters(PGlobalDBConfigure pDBConfig)
	{
		if (pDBConfig->usDBUnOrderedThreadCount >= ContextThreadMax) pDBConfig->usDBUnOrderedThreadCount = ContextThreadMax;

		this->m_DBConfig = *pDBConfig;
	}

	virtual void BindRequestEventHandler(IEvent* pIEvent)
	{
		MessageQueueManager::GetInstance()->BindEventHandler(QET_DBRequest, pIEvent);
		
	}

	virtual void BindResponseEventHandler(IEvent* pIEvent)
	{
		MessageQueueManager::GetInstance()->BindEventHandler(QET_DBResponse, pIEvent);
	}

	void Init();

public:
	virtual bool SendDBRequest(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered = true);

	virtual bool SendDBResponse(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered = true);

	virtual IDBInterface* GetDBInterface(uint uDBThreadIndex = 0);
};




#endif
