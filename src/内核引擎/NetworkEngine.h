/*****************************************************************
* File Name		: NetworkEngine.h
* Description	: 
* Author		: 
* Date			: 2020-05-25 10:01:28
*****************************************************************/
#ifndef NetworkEngine_H_2020_05_25_10_01_28
#define NetworkEngine_H_2020_05_25_10_01_28



class NetworkEngine : public INetworkEngine
{
private:
	GlobalNetworkConfigure					m_NetworkConfig;

public:
	NetworkEngine();
	~NetworkEngine();

public:
	virtual bool Start();

	virtual void Stop();

	virtual void BindEventHandler(IEvent* pIEvent);

public:
	virtual void SetInitParameters(PGlobalNetworkConfigure pNetworkConfigure);

public:
	virtual bool StartListener(ushort usIndex, ushort usPort, uint uLimit);

	virtual bool StopListener(ushort usIndex);

	virtual bool Connect(wchar* sAddress, ushort usPort, uint uConnId);

	virtual bool Disconnect(uint uSocketId);

	virtual void SetBatchEnable(uint uSocketId, uint uBatchId, byte cbEnabel);
	virtual bool SendData(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId, uint uSendIndex, uint uRecvIndex);

	virtual uint64 GetPing(uint uSocketId);
	virtual int GetRandCode(uint uSocketId);

public:
	virtual void UpdateNetSafeConfigure(PNetSafeConfigure pNetSafeConfigure);
	virtual void UpdateBlackIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend = true);
	virtual void UpdateWhiteIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend = true);

	virtual void QueryIPList(std::function<bool(uint, uint64, byte)> pfEveryIP);
	virtual void QueryListenerInfo(ushort usListenerId, PConnectionInfo pInfo);
};



#endif
