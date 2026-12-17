#ifndef Events_H
#define Events_H

#define KERNELDLL

interface IEvent
{

};

/*
 * 事件通知回调
 */


 //网络事件
interface INetworkEvent : public IEvent
{
public:
	virtual bool OnNetworkBindEvent(uint uSocketId, uint uRemoteAddr, ushort usRemotePort) = NULL;
	virtual void OnNetworkShutEvent(uint uSocketId, uint nReason, uint uErrCode) = NULL;
	virtual bool OnNetworkReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex) = NULL;
	virtual bool OnSocketBindEvent(uint uSocketId) = NULL;
	virtual void OnSocketShutEvent(uint uSocketId, uint nReason, uint uErrCode, bool bHasBind) = NULL;
	virtual bool OnSocketReadEvent(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uSendIndex, uint uRecvIndex) = NULL;
};

//定时器事件
interface ITimerEvent : public IEvent
{
public:
	virtual bool OnTimerEvent(uint uId, pvoid pvData, ushort usDataSize) = NULL;
};

//数据库请求事件
interface IDBRequestEvent : public IEvent
{
public:
	virtual bool OnDBRequestEvent(uint uThreadId, uint uId, pvoid pvData, ushort usDataSize) = NULL;
};

//数据库回复事件
interface IDBResponseEvent : public IEvent
{
public:
	virtual bool OnDBResponseEvent(uint uId, pvoid pvData, ushort usDataSize) = NULL;
};

//数据库请求事件
interface IFileRequestEvent : public IEvent
{
public:
	virtual bool OnFileRequestEvent(uint uThreadId, uint uId, pvoid pvData, uint uDataSize) = NULL;
};

//数据库回复事件
interface IFileResponseEvent : public IEvent
{
public:
	virtual bool OnFileResponseEvent(uint uId, pvoid pvData, uint uDataSize) = NULL;
};

//自定义命令事件
interface ICommandEvent : public IEvent
{
public:
	virtual bool OnCommandEvent(uint uId, pvoid pvData, ushort usDataSize) = NULL;
};


interface IEngineBase
{
public:
	virtual bool Start() = NULL;
	virtual void Stop() = NULL;
};

/*
 * 内核接口
 */
 //信息接口
interface IInformationEngine : public IEngineBase
{
public:
	virtual void GetNetInfo() = NULL;
};


//网络接口
interface INetworkEngine : public IEngineBase
{
public:
	virtual void SetInitParameters(PGlobalNetworkConfigure pNetworkConfigure) = NULL;

	virtual void BindEventHandler(IEvent* pIEvent) = NULL;

public:
	virtual bool StartListener(ushort usListenerId, ushort usPort, uint uLimit) = NULL;
	virtual bool StopListener(ushort usListenerId) = NULL;

	virtual bool Connect(wchar* sAddress, ushort usPort, uint uConnectionId) = NULL;
	virtual bool Disconnect(uint uSocketId) = NULL;

	virtual void SetBatchEnable(uint uSocketId, uint uBatchId, byte cbEnabel) = NULL;
	virtual bool SendData(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId = 0, uint uSendIndex = -1, uint uRecvIndex = -1) = NULL;

	virtual uint64 GetPing(uint uSocketId) = NULL;

	virtual int GetRandCode(uint uSocketId) = NULL;

public:
	virtual void UpdateNetSafeConfigure(PNetSafeConfigure pNetSafeConfigure) = NULL;
	virtual void UpdateBlackIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend = true) = NULL;
	virtual void UpdateWhiteIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend = true) = NULL;

	virtual void QueryIPList(std::function<bool(uint, uint64, byte)> pfEveryIP) = NULL;
	virtual void QueryListenerInfo(ushort usListenerId, PConnectionInfo pInfo) = NULL;
};

//定时器接口
interface ITimerEngine : public IEngineBase
{
public:
	virtual void BindEventHandler(IEvent* pIEvent) = NULL;

public:
	virtual bool SetTimer(uint uId, uint64 u64TimeMilliseconds, uint64 u64Times) = NULL;
	virtual bool KillTimer(uint uId) = NULL;
};

//数据库接口
interface IDBException
{
public:
	virtual wchar* GetExceptionDesc() = NULL;
	virtual int GetExceptionCode() = NULL;
};

interface IDBInterface
{
public:
	virtual bool Init(const wchar* sDBAddr, const ushort usDBPort, const wchar* sDBUser, const wchar* sDBPass, const wchar* sDBName) = NULL;
	virtual void OpenConnection() = NULL;

	virtual void ResetParameter() = NULL;

	virtual void AddParameter(const wchar* sName, char cValue) = NULL;
	virtual void AddParameter(const wchar* sName, uchar ucValue) = NULL;
	virtual void AddParameter(const wchar* sName, short sValue) = NULL;
	virtual void AddParameter(const wchar* sName, ushort usValue) = NULL;
	virtual void AddParameter(const wchar* sName, int nValue) = NULL;
	virtual void AddParameter(const wchar* sName, uint uValue) = NULL;
	virtual void AddParameter(const wchar* sName, int64 n64Value) = NULL;
	virtual void AddParameter(const wchar* sName, uint64 u64Value) = NULL;
	virtual void AddParameter(const wchar* sName, float fValue) = NULL;
	virtual void AddParameter(const wchar* sName, double dbValue) = NULL;
	virtual void AddParameter(const wchar* sName, wchar* sValue) = NULL;
	virtual void AddParameter(const wchar* sName, SYSTEMTIME& stValue) = NULL;
	virtual void AddParameterOutput(const wchar* sName, wchar* sValue, uint uSize) = NULL;

	virtual int ExecuteProcess(const wchar* sCmd) = NULL;

	virtual char GetValueChar(const wchar* sName) = NULL;
	virtual byte GetValueByte(const wchar* sName) = NULL;
	virtual short GetValueShort(const wchar* sName) = NULL;
	virtual ushort GetValueUShort(const wchar* sName) = NULL;
	virtual int GetValueInt(const wchar* sName) = NULL;
	virtual uint GetValueUInt(const wchar* sName) = NULL;
	virtual int64 GetValueInt64(const wchar* sName) = NULL;
	virtual uint64 GetValueUInt64(const wchar* sName) = NULL;
	virtual float GetValueFloat(const wchar* sName) = NULL;
	virtual double GetValueDouble(const wchar* sName) = NULL;
	virtual void GetValueSystemTime(const wchar* sName, SYSTEMTIME& stTime) = NULL;
	virtual void GetValueString(const wchar* sName, wchar* sOutput, uint uLen) = NULL;
	virtual void GetValueBinary(const wchar* sName, pvoid pvOutput, uint uLen) = NULL;

	virtual bool IsRecordSetEnd() = NULL;
	virtual int GetRecordCount() = NULL;
	virtual void MoveToNext() = NULL;
	virtual void MoveToFirst() = NULL;
};

interface IDBEngine : public IEngineBase
{
public:
	virtual void SetInitParameters(PGlobalDBConfigure pDBConfig) = NULL;

	virtual void BindRequestEventHandler(IEvent* pIEvent) = NULL;
	virtual void BindResponseEventHandler(IEvent* pIEvent) = NULL;

public:
	virtual bool SendDBRequest(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered = true) = NULL;
	virtual bool SendDBResponse(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered = true) = NULL;
	virtual IDBInterface* GetDBInterface(uint uDBThreadIndex = 0) = NULL;
};

interface IFileEngine : public IEngineBase
{
public:
	virtual void BindRequestEventHandler(IEvent* pIEvent) = NULL;
	virtual void BindResponseEventHandler(IEvent* pIEvent) = NULL;

public:
	virtual bool SendFileRequest(uint uId, pvoid pvData, uint uDataSize, bool bOrdered = true) = NULL;
	virtual bool SendFileResponse(uint uId, pvoid pvData, uint uDataSize, bool bOrdered = true) = NULL;
};

//自定义命令接口
interface ICommandEngine : public IEngineBase
{
public:
	virtual void BindEventHandler(IEvent* pIEvent) = NULL;

public:
	virtual bool SendCommand(uint uId, pvoid pvData, ushort usDataSize, bool bOrdered = true) = NULL;
};

//日志接口
interface ILoggerEngine : public IEngineBase
{
public:
	virtual void InitLogCtrl(CRichEditCtrl* pCtrl) = NULL;
	virtual bool InitLogFile(wchar* sAppName) = NULL;
	virtual void ChangeLogLevel(uint uFileLogLevel, uint uConsoleLogLevel, pbyte cbLogOpened) = NULL;

public:
	virtual void WriteLog(uint uLevel, uint uLogType, COLORREF clr, const wchar* sFile, int nLine, const wchar* sFormat, ...) = NULL;
};

interface IConfigureEngine : public IEngineBase
{
public:
	virtual void SafeClearConfigure() = NULL;
	virtual int64 GetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Default, pwchar sFileName, uint uEncryptKey) = NULL;
	virtual bool SetConfigureInt(pwchar sAppName, pwchar sKeyName, int64 n64Value, pwchar sFileName, uint uEncryptKey) = NULL;
	virtual bool GetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sReturnedString, uint uSize, pwchar sDefault, pwchar sFileName, uint uEncryptKey) = NULL;
	virtual bool SetConfigureString(pwchar sAppName, pwchar sKeyName, pwchar sString, pwchar sFileName, uint uEncryptKey) = NULL;
	virtual bool GetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructOut, uint uStructSize, pbyte pbDefault, pwchar sFileName, uint uEncryptKey) = NULL;
	virtual bool SetConfigureStruct(pwchar sAppName, pwchar sKeyName, pbyte pbStructIn, uint uStructSize, pwchar sFileName, uint uEncryptKey) = NULL;
};



interface IDllLoaderEngine : public IEngineBase
{
public:
	virtual void Initialize() = NULL;

	virtual HINSTANCE NLoadLibraryF(LPCTSTR sPath, BOOL bCallEntry, BOOL bFromFile = FALSE) = NULL;
	virtual HINSTANCE NLoadLibraryEx(LPVOID lpMemoryBuffer, DWORD dwSize, BOOL bCallEntry, BOOL bFromFile = FALSE) = NULL;
	virtual FARPROC NGetProcAddress(HINSTANCE hInstance, LPCSTR sProcName) = NULL;
	virtual void NFreeLibraryEx(HINSTANCE hInstance) = NULL;
};

#define DefineInterface(ret, name, args)						typedef ret (*LPFN_##name)args
#define DefineLibInterface(ret, name, args)						ret name args
#define DeclareInterface(name, var)								LPFN_##name var = NULL
#define DeclareInterfaceCls(name, var)							LPFN_##name var
#define DeclareLibInterface(name, var)							LPFN_##name var = name;
#define LoadLibF(x)												DllLoaderEngine->NLoadLibraryF(x, FALSE, TRUE)
#define LoadLib(x, size)										DllLoaderEngine->NLoadLibraryEx(x, size, FALSE, TRUE)
#define FreeLib(x)												DllLoaderEngine->NFreeLibraryEx(x)
#define LoadInterface(inst, name, var)							var = (LPFN_##name)DllLoaderEngine->NGetProcAddress(inst, #name)
#define ExecInterface(var, args)								var args




#endif