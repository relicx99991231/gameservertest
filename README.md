# 游戏服务器源码导读

这是一套以 Windows C++ 为主的游戏服务器源码，包含网络与消息调度内核、多个服务器进程、游戏玩法模块和配套工具。**建议优先阅读 [内核引擎](src/内核引擎/)**，再用游戏服的登录流程和网关的分组广播理解内核接口是怎样被使用的。

> **仓库状态**　这份源码适合作为设计参考。部分工程和业务实现不完整，尚未验证整套系统能否编译、运行。本文依据源码和仓库内已有配置整理，不包含性能测试结果。

## 目录与工程入口

用 Visual Studio 浏览服务端时，从 [src/GamePlatform.sln](src/GamePlatform.sln) 开始。它包含内核、基础库相关项目，以及中心、网关、登录、游戏、数据库、短信、机器人 7 个服务器项目。玩法、配置工具和网站各有独立的解决方案。

| 目录 | 主要内容 | 建议先看 |
| --- | --- | --- |
| [全局定义](src/全局定义/) | 各模块共用的接口、数据类型、线程和链表工具 | [Events.h](src/全局定义/Events.h) 定义引擎接口和业务回调 |
| [内核引擎](src/内核引擎/) | 网络收发、事件调度、定时器、数据库、文件、日志和配置 | [BasesKernelEngine.cpp](src/内核引擎/BasesKernelEngine.cpp#L114) 组织各引擎的启动和停止 |
| [服务器组件](src/服务器组件/) | 各服务的业务代码、公共代码和通信协议 | [消息定义](src/服务器组件/消息定义/) 中的 `CMD_*.h` 与各服务的 `FrameNetwork.cpp` 对照阅读 |
| [基础库](src/基础库/) | 核心库、基础接口、脚本引擎及工具 | [核心库](src/基础库/核心库/) 随主方案加载，[Base.sln](src/基础库/Base.sln) 包含基础接口、脚本引擎和测试工程 |
| [游戏组件](src/游戏组件/) | 玩法模块、场景、角色和规则 | [GameModules.sln](src/游戏组件/GameModules.sln) 中的 [传奇工程](src/游戏组件/传奇类/传奇/ChuanQi.vcxproj) |
| [数据工具](src/数据工具/) | 用 TypeScript 生成物品、怪物、场景和掉落等 XML 配置 | [GameConfigures.sln](src/数据工具/GameConfigures.sln) 的入口 [app.ts](src/数据工具/配置生成/MakeConfigures/src/app.ts) |
| [网站模块](src/网站模块/) | C# WebGate 和字符串编码工具 | [PlatformWeb.sln](src/网站模块/PlatformWeb.sln) |

部分 C++ 文件使用简体中文 Windows 编码。如果注释显示乱码，可以尝试用 GBK（代码页 936）重新打开。

## 跟踪一次游戏服登录

先看 [游戏服的 FrameService::Start](src/服务器组件/游戏服务器/FrameService.cpp#L168)。它创建需要的引擎，传入配置，启动内核，再把网络、定时器、命令、数据库和文件事件绑定到业务回调。不同服务器中都有同名文件，跟读时注意所在目录。

下面跟踪网关转发给**游戏服务器**的登录请求。图中只展示校验和加载成功的路径。登录服务器处理账号登录时走的是另一套流程。

```text
网关转发登录消息
└─ 网络线程拆包，投递到业务队列
   └─ 业务线程校验请求，查找玩家
      ├─ 已有玩家 → 直接上线
      └─ 未找到玩家
         ① 数据库线程查询玩家资料
         ② 业务线程处理数据库回复，发起文件请求
         ③ 文件线程按需读取存档
         ④ 业务线程处理文件回复，再次查找或创建玩家，执行上线
```

1. **接收消息。** [NetWorker::WorkerThread](src/内核引擎/BasesNetWorker.cpp#L1815) 从 Windows I/O 完成端口（IOCP）获取完成通知。[NetConnection::OnRead](src/内核引擎/BasesConnection.cpp#L601) 解析完整包，将业务事件送入消息队列。
2. **找到登录处理函数。** [FrameNetwork.cpp](src/服务器组件/游戏服务器/FrameNetwork.cpp#L97) 将已注册网关的消息交给 [GateServer.cpp](src/服务器组件/游戏服务器/GateServer.cpp#L383)。登录校验通过后，若玩家已在内存中就直接上线，否则提交数据库请求。
3. **加载资料和存档。** [FrameDBRequest.cpp](src/服务器组件/游戏服务器/FrameDBRequest.cpp#L71) 查询玩家资料，[FrameDBResponse.cpp](src/服务器组件/游戏服务器/FrameDBResponse.cpp#L121) 处理回复并发起文件请求。[FrameFileRequest.cpp](src/服务器组件/游戏服务器/FrameFileRequest.cpp#L38) 根据玩法模块声明的数据大小决定是否读取存档。
4. **回到业务线程。** [FrameFileResponse.cpp](src/服务器组件/游戏服务器/FrameFileResponse.cpp#L5) 再次查找玩家，缺失时才创建对象，最后调用 `OnOnline`。等待异步结果时，另一次登录可能已经创建了对象，这正是第二次查找的意义。

这里的数据库队列和文件队列都在游戏服进程内。跟踪这条路径时，直接看游戏服的 `FrameDB*.cpp` 和 `FrameFile*.cpp` 即可。

## 值得借鉴的设计

### 1. 让慢操作离开业务线程，让结果回到业务线程

[RegisterContext](src/内核引擎/BasesMessageQueue.cpp#L76) 将数据库请求、文件请求分别交给专用队列，回复则和网络、定时器等事件一起进入普通业务队列。每类队列都支持单线程有序处理和多线程并行处理。

[游戏服默认配置](src/服务器组件/游戏服务器/StartParameter.cpp#L19) 为三类队列各开启一个有序线程。这样可以集中修改玩家状态，也能让数据库查询和文件读取各自推进。顺序只在各自的有序队列内成立。复用时还要处理旧请求迟到、队列积压和服务停止时的在途任务。

### 2. 一批消息只交接一次

[收包逻辑](src/内核引擎/BasesConnection.cpp#L706) 把本次解析出的业务事件串成环形链表，再由 [PushQueueEvent](src/内核引擎/BasesMessageQueue.cpp#L264) 一次挂入共享队列。[有序消费线程](src/内核引擎/BasesMessageQueue.cpp#L543) 整批摘下消息，释放队列锁后逐条处理。

关键在 [ListAddListTail](src/全局定义/ListHead.h#L63) 和 [ListRemoveAll](src/全局定义/ListHead.h#L137)。拼接和摘取只改首尾指针。即使一次解析出 100 个业务包，也只需一次共享队列加锁和一次通知。每个包仍有各自的分配、复制和处理成本。

### 3. 用轮次区分同一槽位上的两次连接

[SocketId](src/全局定义/Types.h#L31) 由 8 位监听器编号、8 位轮次和 16 位连接槽位组成。[连接断开](src/内核引擎/BasesConnection.cpp#L574) 后更新轮次，[单发消息真正发出前](src/内核引擎/BasesNetWorker.cpp#L702) 再检查一次。

例如 A 断开后，B 复用了第 42 个槽位。队列中原本发给 A 的消息仍带旧轮次，检查不通过就不会发给 B。同样的思路可以用于对象池和异步任务句柄。轮次只有 8 位，长期复用时要考虑回绕。

### 4. 让网关完成组内广播

[游戏服](src/服务器组件/游戏服务器/FrameNetwork.cpp#L513) 把目标组号写入消息，向所连接的网关各发一份。[网关](src/服务器组件/网关服务器/GameServerLogic.cpp#L65) 再通过 [本地分组链表](src/内核引擎/BasesNetWorker.cpp#L645) 逐个发给组内玩家。

假设游戏服连接 3 个网关，同一场景的 1,000 名玩家都收到相同公告，游戏服到网关这一段只需发送 3 份，网关到玩家仍需发送 1,000 份。复用时要特别留意组号校验，当前实现会将所有超过 `BatchIdMax` 的组号按全发处理。

### 5. 其他可以独立借鉴的实现

| 主题 | 阅读重点 |
| --- | --- |
| [连接状态](src/内核引擎/BasesConnection.h#L16) 与 [转换校验](src/内核引擎/BasesConnection.cpp#L153) | 枚举低字节标识当前状态，高字节用位掩码表示允许进入的下一状态 |
| [消息耗时](src/内核引擎/BasesMessageQueue.cpp#L808) | 同时记录事件总耗时和回调执行耗时，便于区分执行前等待和回调本身耗时 |
| [定时器](src/内核引擎/BasesTimer.cpp#L481) | 调度迟到后可逐次补发、跳过错过的周期并保持对齐，或从当前时间重新计时。[公开接口](src/内核引擎/TimerEngine.cpp#L36) 使用默认策略 |
| [玩法接口](src/全局定义/GameInterfaces.h#L79) 与 [模块装载](src/服务器组件/游戏服务器/TableFrameManager.h#L74) | 宿主通过 `ITableFrame` 提供发包和定时器等能力，玩法通过 `ITableFrameSink` 接收玩家事件和游戏消息 |
| [配置生成](src/数据工具/配置生成/MakeConfigures/src/Base/GlobalDefines.ts#L497) | [掉落表](src/数据工具/配置生成/MakeConfigures/src/Drop/Drop.ts#L67) 和 [怪物死亡事件](src/数据工具/配置生成/MakeConfigures/src/Monster/Monster.ts#L52) 共用 `MonsterDropId` 生成关联 ID，减少手工维护 |

## 复用前需要核对的地方

- **工程与数据库依赖。** [GameModules.sln](src/游戏组件/GameModules.sln#L38) 引用的 `XuNiXiuZhenJie.vcxproj` 在当前目录中缺失。服务端调用了多个数据库存储过程，仓库中未找到对应的 SQL 建库脚本。
- **内存池与停服顺序。** [MemoryPoolManager::Allocate](src/基础库/核心库/MemoryPool.cpp#L108) 命中空闲块时有一条未解锁就返回的路径。[内核停止流程](src/内核引擎/BasesKernelEngine.cpp#L136) 先释放数据库接口，随后才等待队列线程退出，应确认在途查询已经结束。
- **玩家存档。** [GameUser.cpp](src/服务器组件/游戏服务器/GameUser.cpp#L371) 会发起保存请求，但当前[文件请求分发](src/服务器组件/游戏服务器/FrameFileRequest.cpp#L91)与[回复分发](src/服务器组件/游戏服务器/FrameFileResponse.cpp#L74)中都缺少对应的保存处理。
- **配置读写。** [生成的 XML](src/数据工具/输出配置/Configures/Drop/DropTable.xml#L3) 把 `goods` 写在子节点 `Item` 上，按物品 ID、权重排列。[C++ 读取器](src/游戏组件/传奇类/传奇/功能模块/GameRules_DropTable.cpp#L14) 却向父节点取值，读取顺序也相反。可用首条数据 `20000|1|` 验证能否读出物品 20000、权重 1。
