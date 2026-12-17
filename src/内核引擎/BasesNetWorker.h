/*****************************************************************
* File Name		: BasesNetWorker.h
* Description	: Net Worker.
* Author		: 
* Date			: 2015-8-31 22:41:38
*****************************************************************/



#ifndef BasesNetWorker_H_2015_8_31_22_41_38
#define BasesNetWorker_H_2015_8_31_22_41_38

#pragma once

/*
每个连接 流量限制(上次时间秒 从上次时间秒开始的数据总量 数据总量) 缓冲区大小限制 数据包限制

收到数据，增加每秒流量，检查流量限制，0为不限制，

连接允许列表：针对IP|MAC
连接禁止列表：针对IP|MAC



连接中途可修改 数据缓冲队列大小
接收消息，组建数据包，发送到消息队列


收到数据：
加入消息队列
继续接收

发送数据：
放入消息发送缓冲区






时间是程序安装，第一次启动时生成的
密码：时间|MD5(随机(时间)+通信密码+版本号)|MD5(明文)|

当前时间：20201111111111999
进行一次随机（）
再进行一次md5




apk加密思路：
	绑定域名或者IP
	存在一个全局域名或者IP对象。
	访问服务器通过该对象访问。
	代码执行逻辑也通过该域名或者IP访问。

	编译时，将多个函数以函数指针的形式加密

	比如各种系统API，
		比如:
			gettickcount
			connect
			wcsncmp
			..
			disconnect
			...
			...
			以及自己的一些全局函数


			将这些函数进行排序
			然后根据一个密钥（手机端：域名或者IP进行MD5，服务器：机器码或者账号逻辑）
			利用密钥将这些接口乱序，每个需要调用接口的地方替换为函数指针。
			比如需要调用connect，利用密钥，生成一个索引，然后调用索引对应的函数。
			
			每个线程都需要一个接口调用表，线程创建需要传入一个随机数，与密钥进行匹配



			密钥保存也使用乱序方式保存
			生成一个65536的密码表，表里面随机数字
			程序只需要记录第一个字母以及长度，就能推导出其他字母。

			不用保存，只在需要的时候获取
			比如调用connect函数，正常位置为100，经过加密后位置为1024，那么1024怎么来的，是通过密钥与接口ID进行一次散列计算得来的。
			但是如果2个接口都散列到1个位置怎么办？
			那就扩大散列表。

			但是如果通过修改HOST来将IP地址跳转怎么办？
			那么就需要消息加密，怎么加密呢，消息也是同域名加密。然后服务器同时只能在线一台。



			。。。。写了这么多，最根本的问题是，有必要花时间做防破解吗？
			既然走免费引擎，只对手机端收费，那么就坚持那一条路。









		
注册程序：
	登陆：
		账号：手机号码
		密码：连接成功，获取一个连接KEY，客户端通过KEY与密码进行MD5，发送到服务器

	登陆成功：
		请求下载服务器执行程序。
		
			

		
	
	


最终加密：
	手机端：一个随机字符表。
	启动时根据一个随机码生成这个表。
	然后连接列表服务器时，访问这个表，根据地址长度，进行访问。


	[0] 11 x
	[1] 1 w

	第一列为当前字符位置校验
	第二列为当前字符

	当请求查表时，判断当前列，如果不正确，那么进行下一次随机，一直随机到找到匹配的为止。

	比如 http://www.baidu.com/name.txt

	
	通过远程编译的方式，将表生成到客户端。
	客户端请求列表，加密数据，以及访问某个接口的时候，都通过表操作。

	可以考虑将某个功能也绑定到表里面。


	这个随机码生成方式：
	将列表地址（http://xxxx.xxxx.xxxx/text.txt）进行一次MD5，再将这个MD5进行一次随机。每个字符都参与的随机。




	免费版为无限制程序，最高支持1000个客户端（同时在线）超过了就不能继续登陆。

	时间限制：
		在随机的接口里面，夹杂了检测超时的代码。如果时间超过当前时间，则程序直接崩溃。
		程序启动的时候，有一个基础的检测超时，还有破解的代码，如果这里校验不通过，那么就不启动程序，
		如果这里被跳过了，那么程序在内部检测超时的代码就会崩溃。






	环境部署工具：
		该工具用随机乱序代码编写，尽量让反汇编代码不容易阅读。
		该工具用于部署环境：
			首先用户登录（账号及密码），包括把当前设备信息提交到服务器。信息进行加密。
			然后用户能看到账号下面的设备列表，过期时间，以及当前设备信息（是否注册等等）。
			用户选择注册当前设备，使用充值的金额注册设备。
			工具往当前机器内写入一些基础数据。（注册表，文件等等，在用户找不到的地方写入数据。）

	下载器：
		保证每个下载器都不一致。


	每个下载器有一个唯一编号。





	远程加密：
		将主要逻辑用脚本代码实现，然后远程加载脚本。





	非正式版，全局变量限制10个
	正式版，全局变量无限制，但是当检测到破解时，则将全局变量限制为1个。





	创建一个异步消息队列处理线程。
	模拟一个 系列请求，  所谓系列请求，就是一个死循环请求，处理完一个，就发送另外一个。
	这些请求的处理里面需要包含正常的逻辑代码。如果没有执行这些代码，会导致程序运行不正常。
	当执行到N次的时候，做一个虚假的校验，就是调用某个接口，


	反调试。反破解
	设置一个定时器，每隔1秒发送一次，生成一个100万个switch的执行代码，都是函数指针，每个代码逻辑不同，然后每个代码里面都有检测时间是否正常的代码。
	并且这个定时器里面有程序正常运行的逻辑。同时程序里面有关于反破解的逻辑。

	最重要的，需要一个服务器，获取最新的时间，如果时间与GetTickCount返回的相差太大，那么证明是存在问题的。

	每个线程都有一个等待Wait(??),这个等待时间可以考虑每个线程都有一个变量，值默认为 rand(0-5).
	如果程序被破解，就将这个时间拉长到一定值maxvalue，使程序在不崩溃的时候出问题。
	同时为了避免出现批量替换，某些代码里面必须要有 校验是否被替换。 if(maxvalue < Networker.MaxConnect???) 一个安全的替代值，避免被找到。

	整个逻辑最大的问题就是时间的获取。

	还有，每个 timer触发都是一个循环调用的过程 timerexecute(id, index){ 逻辑块，index=x.  timerexecute(id,index);    } 
	当执行到最后一个的时候 timerexecute(id,index){ 代码为空}
	这种逻辑是一个正常逻辑，当为破解版的时候，会跳转到一个虚假逻辑，这个逻辑会是一个死循环。

	运行表动态生成，

	
*/

enum ProtocolType
{
	PT_Unknown,
	PT_SocketStream,
	PT_WebSocket
};


#define BackLogDefault							5

#define ListenNumIncrease						1000

typedef struct tagIPInfo
{
	byte			cbInWhiteList;
	uint64			uConnectedCount;
	uint64			u64BlackListTick;
}IPInfo, *PIPInfo;

typedef HashTable<uint, IPInfo>					IPInfoMap;


class NetWorker;

typedef struct tagListenerInfo
{
	ushort										usListenPort;											// 端口
	int											nBackLog;												// Backlog
	ushort										usListenNumCur;											// 当前监听数量
	ushort										usListenNumMax;											// 最大监听数量
	ProtocolType								eProtocolType;											// 协议类型

	ConnectionInfo								connInfo;
}ListenerInfo, *PListenerInfo;

typedef struct tagSendDataInfo
{
	ListHead									list;
	uint										uSocketId;												// 往某个连接发送消息（当SOCKETID为0时，该消息为批量发送）
	uint										uBatchId;												// 批次Id（如果批次为0，那么则为向所有连接，否则为指定批次发送）
	ushort										usMainId;												// 主Id
	ushort										usSubId;												// 子Id
	uint										uSendIndex;
	uint										uRecvIndex;
	ushort										usDataSize;												// 数据大小
	byte										cbData[TransCacheLen];									// 数据
}SendDataInfo, *PSendDataInfo;

typedef struct BatchIter
{
	ListHead									list;
	NetConnection *								pConn;
}*PBatchIter;


class NetListener : public Module
{
public:
	ListHead									m_ListHead;												// 链表

private:
	SOCKET										m_sListenSocket;										// 监听Socket

	ListHead									m_lhConnections;										// 所有连接

	ConditionVariable							m_cv;
	ListHead									m_lhSendCache;											// 发送缓存

	std::thread *								m_pThread;												// 线程
	std::thread *								m_pSendDataThread;										// 发送消息线程

	ListenerInfo								m_ListenerInfo;											// 监听器信息

	ushort										m_usListenerId;											// 索引
	NetConnection *								m_pConnections[NetConnectionMax];						// 连接索引

	ListHead									m_lhIdleBatchIter;
	ListHead									m_lhBatchInfos[BatchIdMax];

	Locker										m_locker;												// 互斥锁

public:
	NetListener();

	~NetListener();

	//初始化
	void Initialize(ushort usListenerId, ushort usPort, ProtocolType eProtocolType, int nBackLog = BackLogDefault, ushort usListenNumMax = NetConnectionMax);

	bool OnStart();

	bool OnStop();

	void Thread();
	void ThreadSendData();

	//连接状态处理
	bool StatusCheck();

	void CheckAcceptCount();
	
	SOCKET GetListenSocket() { return this->m_sListenSocket; }

	bool ComparePort(ushort usPort)
	{
		if (this->m_ListenerInfo.usListenPort == usPort) return true;

		return false;
	}

	ushort GetListenerId()
	{
		return this->m_usListenerId;
	}

	bool Disconnect(ushort usRoundId, ushort usConnId, bool bWithoutNotice);

	void PushSendData(PSendDataInfo pSendData);

	PBatchIter AllocBatchIter();
	void ReleaseBatchIter(PBatchIter pIter);
	void EnableBatch(NetConnection* pConn, PListHead pBatchIterList, uint uBatchId, byte cbEnable);
	void ClearBatch(NetConnection* pConn);
	void CheckBatch();

	void SetBatchEnable(ushort usRoundId, ushort usConnId, uint uBatchId, byte cbEnable);
	bool SendData(ushort usRoundId, ushort usConnId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId, uint uSendIndex, uint uRecvIndex);

	int GetRandCode(ushort usRoundId, ushort usConnId);

	void QueryConnectionInfo(PConnectionInfo pInfo)
	{
		*pInfo = this->m_ListenerInfo.connInfo;
	}
};

class NetWorker : public Module
{
private:
	std::thread **									m_pWorkerThreads;									// IOCP工作线程
	uint											m_uWorkerThreadNum;									// IOCP工作线程数量
	uint											m_uEncryptKey;										// 加密密钥

	bool											m_bWorkerNeedQuit;

	HANDLE											m_hIOCompletionPort;								// IOCP完成端口

public:
	LPFN_ACCEPTEX									m_pfnAcceptEx;										// socket call acceptex.
	LPFN_CONNECTEX									m_pfnConnectEx;										// socket call connectex.
	LPFN_DISCONNECTEX								m_pfnDisconnectEx;									// socket call disconnectex.
	LPFN_GETACCEPTEXSOCKADDRS						m_pfnGetAcceptExSockaddrs;							// socket call getacceptexsockaddrs.

private:
	std::thread *									m_pStatusThread;									// 状态检测线程
	std::thread *									m_pIPListThread;									// IP列表线程

	ConnectionInfo									m_ConnectionInfo;									// 本地连接-连接信息

	NetConnection *									m_pNetConnections[NetClientMax];					// 本地连接

	ListHead										m_lhConnectionsIdle;								// 连接池-空闲连接
	ListHead										m_lhConnectionsUsed;								// 连接池-正在使用

	ListHead										m_lhListeners;										// 监听池
	NetListener *									m_pListeners[NetListenerMax];						// 监听器索引

	Locker											m_locker;											// 互斥锁
	Locker											m_lockerIPList;

	IPInfoMap										m_IPList;

	NetSafeConfigure								m_NetSafeConfigure;

public:
	NetWorker();
	~NetWorker();

	//静态接口
public:
	//获取句柄
	static NetWorker * GetInstance();

	//基础接口
public:
	//初始化
	bool Initialize(uint uWorkerThreadNum, uint uEncryptKey);

	//获取完成端口句柄
	HANDLE GetCompletionPort() { return this->m_hIOCompletionPort; }

	//安全相关
public:
	void UpdateNetSafeConfigure(PNetSafeConfigure pNetSafeConfigure);

	void QueryIPList(std::function<bool(uint, uint64, byte)> pfEveryIP);

	void QueryListenerInfo(ushort usListenerId, PConnectionInfo pInfo);

	void UpdateBlackIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend = true);

	void UpdateWhiteIPList(uint uIPAddress, uint64 u64BlackTime, bool bAppend = true);

	void UpdateIPConnList(uint uIPAddress, bool bAppend);

	void ClearBlackIPList();

	void ClearWhiteIPList();

	bool IsCanAcceptAddress(uint uAddress);

	bool CheckNetSafeConfigSend(uint64 u64SendCacheLeft, uint uIPAddress);

	bool CheckNetSafeConfigRecv(uint64 u64RecvPacket, uint64 u64RecvDataSize, uint uIPAddress);
	
	inline uint GetEncKey() { return this->m_uEncryptKey; }

	//模块接口
private:
	//启动
	bool OnStart();
	//停止
	bool OnStop();

	NetListener * FindListenerWithPort(ushort usPort)
	{
		ListHead * plhListener = this->m_lhListeners.Next;

		while (plhListener != &this->m_lhListeners)
		{
			NetListener * pListener = ListEntry(plhListener, NetListener, m_ListHead);

			if (pListener->ComparePort(usPort))
			{
				return pListener;
			}

			plhListener = plhListener->Next;
		}

		return NULL;
	}

	NetListener * FindListenerWithIndex(ushort usListenerId)
	{
		return this->m_pListeners[usListenerId];
	}

public:
	SOCKET GetListenerSocket(ushort usListenerId)
	{
		if (this->m_pListeners[usListenerId])
		{
			return this->m_pListeners[usListenerId]->GetListenSocket();
		}

		ErrorLog(L"获取监听器SOCKET异常，未找到指定的监听器[%u].", usListenerId);

		return INVALID_SOCKET;
	}

	//创建监听
	bool StartListener(ushort usListenerId, ushort usPort, ProtocolType eProtocolType = PT_SocketStream, int nBacklog = BackLogDefault, uint uListenLimit = NetConnectionMax);

	bool StopListener(ushort usListenerId);

	void StopAllListener();

	bool Connect(wchar * sAddress, ushort usPort, uint uConnectionId);

	bool Disconnect(uint uSocketId, bool bWithoutNotice);

	void SetBatchEnable(uint uSocketId, uint uBatchId, byte cbEnable);
	bool SendData(uint uSocketId, ushort usMainId, ushort usSubId, pvoid pvData, ushort usDataSize, uint uBatchId, uint uSendIndex, uint uRecvIndex);

	uint64 GetPing(uint uSocketId);

	int GetRandCode(uint uSocketId);

private:
	NetConnection * AllocateConnection();

	void ReleaseConnection(NetConnection * pConnection);

private:
	// IOCP工作线程
	void WorkerThread();

	// 连接状态处理线程
	void StatusThread();

	// IP管理
	void IPListThread();

	//连接状态处理
	bool StatusCheck();

	void DeleteIdleConnections();
};



/*
 连接池使用情况：100/1000

 客户端总连接：3
		连接中：1
		已连接：1
		断开中：1
		发送流量(字节)：1000000			接收流量(字节)：1000000
		发送数据包(个)：1000			接收数据包(个)：1000
		发送流量速度(字节/秒)：1000		接收流量速度(字节/秒)：1000
		发送数据包速度(个/秒)：10		接收数据包速度(个/秒)：10
 服务端总连接(192.168.1.1:1000)：100
		侦听中：90
		已连接：9
		断开中：1
		发送流量(字节)：1000000			接收流量(字节)：1000000
		发送数据包(个)：1000			接收数据包(个)：1000
		发送流量速度(字节/秒)：1000		接收流量速度(字节/秒)：1000
		发送数据包速度(个/秒)：10		接收数据包速度(个/秒)：10
		
 服务端总连接(192.168.1.2:1001)：100
		侦听中：90
		已连接：9
		断开中：1
		发送流量(字节)：1000000			接收流量(字节)：1000000
		发送数据包(个)：1000			接收数据包(个)：1000
		发送流量速度(字节/秒)：1000		接收流量速度(字节/秒)：1000
		发送数据包速度(个/秒)：10		接收数据包速度(个/秒)：10
*/



#endif