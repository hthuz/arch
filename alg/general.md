## Database



### 回表查询

**回表的根源**：普通索引的叶子节点不存储完整数据，只存储主键ID。

就是先通过普通索引（也叫二级索引）找到主键值，再根据这个主键值回到主键索引（也叫聚簇索引）的叶子节点中，去查找完整数据行的一个过程。

假设我们有一张用户表 `user`：

sql

```sql
CREATE TABLE user (
  id INT PRIMARY KEY,          -- 主键
  name VARCHAR(50),            -- 姓名
  age INT,                     -- 年龄
  INDEX idx_name (name)        -- 为name字段创建了一个普通索引
);
```

执行如下查询：**

sql

```sql
SELECT * FROM user WHERE name = 'Alice';
```



这个查询的流程如下：

1. **在普通索引 `idx_name` 中查找：**
   - 数据库在 `idx_name` 这棵 B+Tree 里搜索 `name = 'Alice'`。
   - 在叶子节点找到了记录：`('Alice', 主键ID=18)`。
   - **注意：** 这里只拿到了 `name` 和 `id`，但 `SELECT *` 要求所有字段（比如 `age`）。
2. **“回表”到主键索引：**
   - 数据库拿着上一步得到的主键值 `id = 18`。
   - 回到主键索引的 B+Tree 中，去查找 `id = 18` 的这条记录。
3. **在主键索引中获取完整数据：**
   - 在主键索引的叶子节点中，找到了 `id = 18` 对应的**完整数据行** (`id=18, name='Alice', age=25`)。
   - 将这条完整的数据行返回。



避免回表需要**覆盖索引**

### 主从复制

### 读写分离





### 事务ACID *

原子性

一致性， 事务前后数据库都满足完整性约束

隔离性 isolation

持久性 durability



如果不设置事务

- 可能table 1 changed，但table 2 unchanged, 造成问题
- race condition, 查询时两线程都发现库存 = 1, 因此两次操作，导致库存更新为-1
- 执行了一半，发现问题了，但无法回滚，只能自己手动补偿，但很易错



事务并发可能的问题：

- 更新丢失：两个tx, 后tx覆盖先tx的结果
- **脏读 (dirty read)**：一个tx读了另一个tx未提交的数据， tx1修改数据，tx2读取数据，此时tx1未结束但数据已被修改，此时tx1回滚，导致tx2读的数据和数据库的数据不一致
- **不可重复读 (non-repeatable read)**：one tx读两次相同数据，结果不一致，因为后tx进行了更新操作

​	T1 第一次读到 A=100，T2 改成 A=200 并提交，T1 再读 A=200

- **幻象读（phantom read）**:事务A在读取数据后，事务B向事务A多次读取的数据中插入了几条数据，事务A再次读取数据是发现多了几条数据，和之前读取的数据不一致



数据库隔离级别

- 未提交读 (read uncommitted)：一个事务在提交前，它的修改对其他事务也是可见的  => 直接读最新数据

- 提交读 (read committed)：一个事务提交之后，它的修改才能被其他事务看到   => 每个语句执行前重新构建Read View

- 可重复读 (repeatable read)：在同一个事务中多次读取到的数据是一致的 =>  事务开始时构建Read View, 然后都从这个read view snapshot读

- 串行化 (serializable)：需要加锁实现，会强制事务串行执行 => 加读写锁



| 隔离级别 | 脏读   | 不可重复读 | 幻读   |
| -------- | ------ | ---------- | ------ |
| 未提交读 | 允许   | 允许       | 允许   |
| 提交读   | 不允许 | 允许       | 允许   |
| 可重复读 | 不允许 | 不允许     | 允许   |
| 串行化   | 不允许 | 不允许     | 不允许 |

| Isolation Level      | Dirty Read  | Non-repeatable Read | Phantom Read | Concurrency | Performance |
| -------------------- | ----------- | ------------------- | ------------ | ----------- | ----------- |
| **READ UNCOMMITTED** | ❌ Allowed   | ❌ Allowed           | ❌ Allowed    | Highest     | Best        |
| **READ COMMITTED**   | ✅ Prevented | ❌ Allowed           | ❌ Allowed    | High        | Good        |
| **REPEATABLE READ**  | ✅ Prevented | ✅ Prevented         | ❌ Allowed*   | Medium      | Fair        |
| **SERIALIZABLE**     | ✅ Prevented | ✅ Prevented         | ✅ Prevented  | Lowest      | Worst       |

MySQL的默认隔离级别是可重复读

*MySQL's InnoDB default with REPEATABLE READ also prevents Phantom Reads.*

隔离级别是通过MVCC或者锁来实现

| 隔离级别 | 实现方式                                 |
| -------- | ---------------------------------------- |
| 未提交读 | 总是读取最新的数据，无需加锁             |
| 提交读   | 读取数据时加共享锁，读取数据后释放       |
| 可重复读 | 读取数据时加共享锁，事务结束后释放共享锁 |
| 串行化   | 锁定整个范围的键，一直持有锁直到事结束   |









参考完整性 reference integrity

索引创建在

- 经常需要搜索的列
- 作为主键的列
- 常用于join的列（foreign key）
- 常需要范围搜索的列 （如block num）
- 常需要排序的列，加快排序
- 常用于where的列
- 





## HTTPS (SSL/TLS)

SSL: Secure Sockets Layer

TLS: Transport Layer Security



Client symmetric key X)

Server (private key A, public key A, 

对X进行非加密传输后，Client Server都知道X的信息，之后的内容都用X加密进行传输

Client -> request -> server	

Server -> public key A -> client

client -> pubA(X) -> server

server  decrypt, get X



需要认证公钥A是CA认证的（数字证书），才能防止man in the middle attack,因为middle man可以欺骗伪造其自己的公钥和私钥



但是数字证书也可能被篡改，因此需要digital signature 数字签名 = privateCA(hash(plain text))



digital certificate = 明文 + 数字签名， 用数字签名验证明文hash是否与数字签名解密后的hash一致



验证过程

->浏览器用公钥对签名进行解密，获取hash(plain text)

->对hash对plain text进行, 获取hash(plain text)

验证两个是否相等，不相等，说明签名或明文被篡改





浏览器保有CA的公钥

![https](img/https.jpg)

整体流程

1. Client向server发送https请求
2. server向client发送数字证书（公钥，企业信息等）
3. 客户端验证数字证书（用公钥解密并对比hash）
4. server生成会话密钥（symmetric key）
5. client server加密会话





| Layer       | Items                                                        | Unit                                |
| ----------- | ------------------------------------------------------------ | ----------------------------------- |
| Application |                                                              | Message/Data                        |
| Transport   | 端口，网关，端到端                                           | segment段 - TCP；datagram数据报-UDP |
| Network     | IP, 路由器，ARP (Address Resolution Protocol translate from IP to MAC )， ICMP （用于ping） | packet包；数据报datagram            |
| Link        | MAC.  交换器， , LAN， CSMA/CD， MTU, Etherenet, WiFi        | Frame 帧                            |
| Physics     | 集线器hub,中继器repeater                                     | 比特bit                             |

路由器：NAT，访问控制，连接不同网络，寻址

router: 

- Distance Vector 距离矢量  （bellman ford）
  - RIP, BGP,IGRP

- Link State 链路状态 （dijkstra）

  - OSPF，IS-IS

  



选择重传：selective repeat protocols



## 交换变量

```
a = 5, b = 15
a = a + b
b = a - b
a = a - b

and presentation editors
a = a * b
b = a / b
a = a / b

a = a ^ b
b = a ^ b
a = a ^ b

(a ^ a = 0, a ^ 0 = a)

```





## OSI

Open System Interconnection

application layer

presentation layer 表示层：不同终端的上层用户提供数据和信息正确的语法表示变换方法

session layer 会话层：opening, closing and managing a [session](https://en.wikipedia.org/wiki/Session_(computer_science)) between end-user application processes， 认证，权限

transport layer 



## What happens after you request sth

你在浏览器中访问 `http://example.com/index.html`

你的电脑 IP：`192.168.1.10`，源端口：`50000`

服务器 IP：`93.184.216.34`（example.com 真实 IP 之一），目的端口：`80`

MAC：

- 你的网卡 MAC：`AA:BB:CC:DD:EE:FF`
- 网关 MAC：`11:22:33:44:55:66`



**HTTP Payload**

```
GET /index.html HTTP/1.1\r\n
Host: example.com\r\n
User-Agent: curl/8.0\r\n
Accept: */*\r\n
\r\n
```

**TCP Segment: TCP header + [HTTP Payload]**

```
c3 50         # 源端口 0xC350 = 50000
00 50         # 目的端口 0x0050 = 80
00 00 00 01   # 序列号
00 00 00 00   # 确认号
50 18         # Data Offset=5, Flags=PSH+ACK
72 10         # 窗口大小
12 34         # 校验和
00 00         # 紧急指针
```

**IPv4 Packet: IP Header + [TCP Segment]**

```
45 00 00 7A   # 版本4+首部长度5，Total Length=0x007A
1c 46 40 00   # 标识与分片
40 06 a6 ec   # TTL=64, Protocol=6(TCP), Header Checksum
c0 a8 01 0a   # 源IP 192.168.1.10
5d b8 d8 22   # 目的IP 93.184.216.34
```

**WiFi/Ethernet Frame: Frame Header + IPv4 Packet**

```
08 01              # Frame Control: Type=Data, Subtype=Data, ToDS=1
00 00              # Duration
11 22 33 44 55 66  # Addr1: 接入点(AP)MAC — 接收方
aa bb cc dd ee ff  # Addr2: 你的设备MAC — 发送方
11 22 33 44 55 66  # Addr3: BSSID/路由器MAC
10 86              # Sequence Control
AA AA 03 00 00 00  # LLC/SNAP Header
08 00              # EtherType = IPv4
...                # 这里是整个 IPv4 包 (包含TCP+HTTP数据)
f1 e2 d3 c4        # Frame Check Sequence (CRC-32)
```





```
┌─Ethernet Header (Dst MAC | Src MAC | 0x0800)
│   ┌─IPv4 Header (src 192.168.1.10 | dst 93.184.216.34 | proto 6)
│   │   ┌─TCP Header (src port 50000 | dst port 80)
│   │   │   └─HTTP Request Payload ("GET /index.html ...")
│   │   └─TCP Options/Flags
│   └─IP checksum
└─Ethernet FCS
```











## GRPC



gRPC server: grpc server port

gRPB stub: grpc client port



proto buf:数据描述语言

数据构造称为 message



grpc四种服务提供方法

- Unary RPC， 

```protobuf
rpc SayHello(HelloRequest) returns (HelloResponse);
```

- server streaming rpc

客户端向服务器请求，客户端从流中一直读取返回信息

```
rpc LotsOfReplies(HelloRequest) returns (stream HelloResponse);
```

- client streaming rpc

客户端写入一系列信息到服务器，返回服务器的响应

```
rpc LotsOfGreetings(stream HelloRequest) returns (HelloResponse);
```

- bidirectional streaming rpc

两个流独立，可以交替读取消息然后写入消息

```protobuf
rpc BidiHello(stream HelloRequest) returns (stream HelloResponse)
```

基于http2， 二进制传输

通道 channel，RPC， 消息 message

metadata + channel



protobuf type: 

double, float, int32, int64, uint32, uint64, sint32, sint64, fixed32, fixed64, sfixed32, sfixed64, bool, string, bytes

field number: 1 到536,870,911的值，不应该被重用，低field number的应该占更少空间



protobuf wire format：











## ICMP(ping/traceroute)

ping， traceroute, both use ICMP protocol  (**Internet Control Message Protocol**)



ICMP

当网络层有问题，两个设备无法连接时，可以用ICMP用来诊断

TCP: connection-oriented，通过handshake建立连接，但 ICMP: connectionless protocol，不需要建立连接



**Packet: IP Header + [ICMP datagram]**

 ICMP datagram as follows: 

| 8 bit | 8 bit | 16 bit   | 32 bit          | variable length |
| ----- | ----- | -------- | --------------- | --------------- |
| Type  | Code  | CheckSum | Extended Header | Data/Payload    |



## ML DL

check notion





## Synchronization

- MuTex （Semaphore = 1）
- Semaphore
- SpinLock
- conditional variable
- Read Write Lock

进程

最短时间

最高优先级

**资源分配的基本单位** PCB （PID, 进程描述信息， 分配的内存，IO文件，CPU 寄存器信息） round robin

- 



线程

共享进程的资源

进程的创建和撤销，调度都需要较大的开销，为减小切换开销，使线程作为**调度的基本单位**

引入线程前，进程是资源分配和独立调度的基本单位。引入线程后，**进程是资源分配的基本单位，线程是独立调度的基本单位**。





## TCP

包可能有错误，包可能丢失

在unreliable的基础上，pkt**增加序列号， 增加ack，增加timeout**

每个包有seq_num, ack_num, msg_type (URG, ACK, PSH, RST, SYN, FIN)



**naive approach**

每个pkt都需要一个ack,序列号对应并且如果timeout了则重传，但效率会很低

因此两种优化



**Go-back-N:** 

sender每次可以发送至多N个packet without ack

recevier 如果发现pkg有gap, 则不会ack

sender设置timer给**oldest unacked packek**,如果 超时，重发所有unacked packet



**Selective Repeat **算法

sender每次可以发送至多N个packet without ack

recevier对每个packet独立发送ack

sender设置timer给**each unacked packet**, 如果超时，重发对应的unacked packet



**TCP**算法

**flow control: 流量控制**， 通过滑动窗口实现 rwnd

rwnd： receive window, 接收窗口大小，接收方告诉发送方最多还能接受多少

send_window = min(rwnd, cwnd)





**congestion control: 拥塞控制** - 在slow start, congestion avoidance, fast recovery状态中改变

ssthreash 初始阈值

cwnd: congestion window 拥塞窗口， 一次能发送多少数据而不等待确认

MSS: Maximum Segment Size 最大报文段长度





**慢启动（Slow Start）**

初始：`cwnd = 1 MSS`，`ssthresh = 初始阈值`（通常是 64KB 或动态计算）。

每收到一个 ACK：`cwnd += 1 MSS`。

所以增长速度,是 **指数型（2^n）**。一个RTT内cwnd翻倍

转换条件：

- 如果 `cwnd >= ssthresh` → 进入 **拥塞避免**
- 如果发生超时（RTO） → 回到 **慢启动**，`ssthresh = cwnd / 2`



 **拥塞避免（Congestion Avoidance）**

每收到一个ACK: cwnd += MSS * (MSS / cwnd)

一个RTT内 cwnd 加一个MSS

转换条件：

- 超时：`ssthresh = cwnd / 2`，`cwnd = 1 MSS` → 回到 **慢启动 **  （可能网络崩了，直接重新检测）
- 收到 3 个重复 ACK：进入 **快速重传 + 快速恢复**  （大部分还通，丢失了几个，重来即可）



**快恢复 （Fast Recovery)**

 ssthresh = cwnd/2，cwnd = ssthresh

更像一个过渡态

转化条件：

- 收到新ack -> **阻塞避免**
- 超时 -> **慢启动**





拥塞避免 -> slow start时，cwnd归为1， 然后指数增长

拥塞避免 -> fast recovery时，cwnd减半，fast recovey快速收新ack, 回到拥塞避免，走线性增长









**三握四挥**

握手：确定发送端和接收端具备收发信息的能力

客户端发送SYN

服务端发送SYN + ACK

客户端收到后，进入ESTABLISHED状态，发送给服务端ACK, 服务端也进入established



挥手: 确保通信双方都能通知对方释放连接

client: FIN, seq = u

server: ACK, ack = u + 1, seq = v

server: FIN + ACK ack = u + 1, seq = w

client: ACK, ack = w + 1, seq = u + 1



## 决策树





## goroutine泄露



## LRU算法

用hash + 双向链表实现





## RNN

RNN对具有序列特性的数据非常有效，它能挖掘数据中的时序信息以及语义信息

https://zhuanlan.zhihu.com/p/123211148





## RAG





## TPS QPS

数据库，搜索引擎等每秒请求次数

QPS:  Query per Second 

TPS: Transaction per Second

RT: Response Time 响应时间

Concurrency: 并发数





## 如何设计一个高并发服务



- 使用负载均衡，将请求均匀分发到后端多个实例上
- 服务本身无状态话，可以方便集群化处理，多地部署
- 使用缓存技术，对于经常使用的数据，缓存，快速返回
- 数据库，分库分表，索引优化
- 系统容灾，配备监控系统
- 熔断：防治一个服务故障导致整个系统崩塌





## 如何debug一个并发过程中的内存访问错误这样的问题



## 实现读写锁



## defer的调用顺序, defer 和return

defer在return后执行



## data race

一个简单的情况，两个线程，同时对一个变量进行不断+1操作，循环结束后变量的值？



## GMP

coroutine在用户态线程换成切换，不会陷入内核态

goroutine 需要的栈非常小，只有几KB, 并且可以根据实际进行伸缩

可以记住调度方式：队列



M:N 模型

G: goroutine

M: thread 		内核线程

P: Processor	逻辑处理器



一个全局队列，以及每个M有局部队列

自己话概括：G由队列管理，分配到各个M的队列上以及全局队列上，然后M运行M, M不够就新开M, 然后运行各个G



阻塞情况：

- 系统调用 `conn.Read(buf), http.Get(url)`
- channel 等待
- 锁竞争，waitgroup
- time.sleep



当 goroutine 阻塞时：

- 调度器把它从当前 P 的可运行队列中移除；
- 把当前 M 释放，去执行其他 G。

当阻塞条件解除（比如 I/O 完成、channel 有值）：

- runtime 把该 goroutine 放回可运行队列；
- 等待被分配给某个 M 执行。





## go gc

三色标记法

| **白色** | 未访问过（可能是垃圾） |
| -------- | ---------------------- |
|          |                        |

| **灰色** | 已发现但子对象还没扫描完 |
| -------- | ------------------------ |
|          |                          |

| **黑色** | 已扫描完，确认是活的 |
| -------- | -------------------- |
|          |                      |



1. 首先所有对象都是白色。

2. 从根对象（root set，比如全局变量、栈上的引用）开始标记为灰色。

3. 从灰色对象出发，扫描它引用的对象，把引用的对象也标成灰色，然后自身标成黑色。

4. 循环，直到没有灰色对象。

   > 此时，所有“被引用着的”对象都是黑色。

剩下的白色对象就是没有被引用的垃圾，直接释放回内存池。





## channel 有无缓冲

- 无缓冲时

发送方一直阻塞，直到接收方接收

接收方一直阻塞，直到发送方发送





- 有缓冲时

发送方只要缓冲未满就不会阻塞

接收方只要缓冲非空就不会阻塞



## RWLock简单实现



## 生产者消费者模型

https://oyto.github.io/2023/11/09/Go/%E9%A1%B9%E7%9B%AE%E5%AE%9E%E6%88%98/go%E8%AF%AD%E8%A8%80%E5%AE%9E%E7%8E%B0%E7%94%9F%E4%BA%A7%E8%80%85%E6%B6%88%E8%B4%B9%E8%80%85%E6%A8%A1%E5%BC%8F/

生产者将数据放入缓冲区，消费者从缓冲区中获取数据

- 生产者主要的职责是生成数据并将数据放入共享的缓冲区，并在缓冲区已满时进行等待。
- 消费者主要的职责是从共享的缓冲区中获取数据并进行处理，并在缓冲区为空时进行等待。

缓冲区：解耦和同步



四种模式

- 一对一
- 一对多
- 多对一
- 多对多



## 限流算法

**计数器（固定窗口）算法**

通过维护一个单位时间内的计数值，每当一个请求通过时，就将计数值加1，当计数值超过预先设定的阈值时，就拒绝单位时间内的其他请求。如果单位时间已经结束，则将计数器清零，开启下一轮的计数。

在**临界处**会有问题，假设我们设定1s内允许通过的请求阈值是100，如果在时间窗口的最后几毫秒发送了99个请求，紧接着又在下一个时间窗口开始时发送了99个请求，那么这个用户其实在一秒显然超过了阈值但并不会被限流。其实这就是临界值问题



**滑动时间窗口算法**：解决临界值问题



**漏桶算法**



**令牌桶算法**





## CDN



## 倒排索引



## 缓存穿透，缓存雪崩

**缓存穿透**：指查询一个一定不存在的数据，由于缓存是不命中时需要从数据库查询，查不到数据则不写入缓存，这将导致这个不存在的数据每次请求都要到数据库去查询，进而给数据库带来压力。

**缓存雪奔：** 指缓存中数据大批量到过期时间，而查询数据量巨大，请求都直接访问数据库，引起数据库压力过大甚至宕机。

**缓存击穿：** 指热点key在某个时间点过期的时候，而恰好在这个时间点对这个Key有大量的并发请求过来，从而大量的请求打到db。



## 有序集合



## Redis持久化

- RDB (Redis Database Backup), snapshot 生成`dump.rds` ，定期的snapshot
- AOF (Append Only File) change log style



## redis 主从模式， 哨兵模式， 集群模式



## MySQL与Redis双写一致性



### 读多写少时

最常见的情况下，只有在读的时候才会访问redis, 其他情况（写，更新）都是访问的mysql，不会将数据更新在redis上，

对于写的请求，使用旁路缓存 cache aside， 写mysql, 写完后从redis删除

1. 写mysql,还没有删除redis的时候，获取到的仍可能是redis的old value，如果业务允许最终一致性是可行的
2. 如果redis删除失败，解决方案就是重试 + MQ、
3. 如果amount 是强一致数据，读必须拿到最新值，那就直接只用mysql, 不用redis
4. 如果一定要保证强一致性，但也要增加并发，就水平扩展，
5. 如果有同一个product的大量请求，得保证其有序，用队列做串行有序化 ，不同product可以并行处理







### 写多的时候

写多的场景，用缓存也不是很划算。只有在读多写少的情况下使用缓存才会发挥更大的价值

https://www.cnblogs.com/coderacademy/p/18137480

问题：

- 写数据库后，缓存没有更新
- 删除缓存，数据库更新失败
- 





## write-through, write-back

CPU 写数据时，不会只写 cache 或只写内存，而是遵循一种**写策略**（常见两种）：

• **Write-through（直写）**：写 cache 的同时写回内存 

• **Write-back（回写）**：先只写 cache，等 cache 被替换或刷新时再写回内存





## 进程间通信方法

- 管道

- 消息队列

- 共享内存

- 信号量semaphore

- 信号signal

- socket

  



## 消息队列

- 异步
- 削峰
- 降低系统耦合性



## 乐观锁和悲观锁



乐观锁的实现：1） CAS （Compare And Swap） 2）版本号机制

悲观锁：总是获取锁



## 高并发时频繁内存new & delete

- 对锁的竞争会很激烈，cache频繁失效，让CPU缓存命中率下降

- 内存碎片化，生成很多大小不同的内存块，内存空间被分为很多小块，无法满足大内存需求
- 容易有一致性问题，内存泄露问题，比如忘记释放或者重复释放

解决方案：

对于内存泄露：进行实时的监控和检测，定期dump离线分析，让不同业务使用独立的内存池

高并发时的new & delete策略

- 每个线程维护独立的内存池，完全避免锁竞争

- 不立即释放内存，而是积累到一定数量后批量释放
- 使用带引用计数的智能指针，自动管理生命周期
- 对于频繁创建销毁的同类型对象，采用对象复用



## 内存池/对象池

内存池：向系统申请一大块内存，然后按需从这块内存里切分小块给程序使用；释放时回收到池中，而不是立刻还给操作系统

=> 减少malloc/new/free/delete 频率

适用高频小块的内存分配，同时可以做到线程本地缓存，减少锁的竞争



对象池：预先创建一批对象实例，需要是从池中借一个，不用时把对象归还



## leveldb



## 传统odps问题， delta table的特点

delta table：离线 近实时一体化

传统需求：对时效性要求低的离线数据进行全量批处理

新需求：近实时和增量处理链路



如果纯离线批处理，每隔一段时间进行全量写读，那么其时效性差，出错时回溯链路很长，且数据合并会造成冗余的存储计算成本



delta table: 自动优化编排数据存储结构，治理小文件问题

delta table实现**分钟级近实时增量数据**导入， 可以直接进行upsert，结合maxcompute flink connector, 而不需要隔一段时间将增量数据放到新表，然后将增量数据和全量数据执行join merge操作。

但这个问题是，delta table不支持自定义upsert逻辑，因此比较那啥。





## lambda 架构 kappa架构

lambda： 流处理 + 批处理，流处理获取最新的数据，但一致性是一个问题

kappa:  只使用流处理





## clickhouse

列式存储

压缩率更高

向量化执行SIMD

为聚合优化的执行引擎

扫描解压和过滤并行化

LSM-like, 顺序读



part 合并类似于LSM tree， part的合并是通过多线程并发的，

合并大体过程：1. 解压列 2. 按照order by key在全局排序顺序下合并 3. 生成新的稀疏主索引 4 将合并后的列文件和索引压缩后作为新的part存储在磁盘



clickhouse distributed例子，也是说明在海量数据下如何选取最大的值的一个好例子

![clickhouse-shard](https://clickhouse.com/docs/assets/ideal-img/shards_04.be5c8f7.2048.png)



primary index

granules: blocks of rows

每个列的数据在不同的文件，



## 列式存储 & 行式存储



列式： 

1. 涉及列比较少，
2. 数据分析场景时，数据重复多，压缩率高。
3. 适合向量化计算，一次处理一批数据





## 单例模式



一个类只创造一个实例，提供一个全局访问该实例的方式

多线程时需要保证只创建一次

构造函数不能被外部调用

```c++
class Singleton {
    private:
    	Singleton() = default;  // 禁止外部构造''
    	Singleton(const SIngleton&) = delete;
    	Singleton& operator=(const Singleton&) = delete; // 禁止赋值，复制给其他变量，重载实现
   	public:
    	Singleton& getInstance() {
            // 懒加载
            static Singleton& instance;  // static保证初始化时线程并发安全
            return instance
        }
    	int count = 0; //成员变量， s.count获取
}
```

饿汉式单例，程序启动就创建对象





# Thinking part

这些也最好还是自己思考过，印象深刻一点



## 虚拟内存 *



一个是虚拟内存本身

一个是虚拟内存的实现方式，考虑虚拟内存的实现方式的时候，再去想page table,不然理解成virtual -> physical address即可



然后每个进程都有其对应的page table，

地址的低12 bit, 4KB 就是一个page的大小单位， 高位bit才用来在page table里映射



malloc后，实际只在page table里面，对应的page table entry 有效位标志为0, 并不会立刻分配物理页

当需要对分配的内存读写时，访问page table发现valid = 0, 缺页，才进行物理分配内存



然后TLB就是CPU里面一个高速缓存，存少部分page table entry



### 常见缺页

1. 所有程序，申请完内存后（page table entry valid = 0），第一次读写，触发缺页，不过OS只需要找一个空闲物理页分配一下就好，（valid也要更新为1），开销不会很大
2. 物理内存不够，page table 指向的是disk, 这个也算缺页，需要选一个旧page淘汰，旧page 如果dirty还得写回磁盘，然后把磁盘加载到physical memory, 开销更大。



### 这一块常见的类似问题

1. 系统调用的过程，read, write什么的
2. malloc, 首先从用户内存池哪，然后在申请虚拟内存， **写触发缺页的时候，才分配物理页（lazy allocation, 需要用的时候才分配）**
3. 如果频繁申请内存释放内存，会导致什么，解决方案。多线程高并发场景下又如何处理？
4. 如果我申请的内存超出了物理内存，会怎么样
5. Out Of Memory 的情况

​	



### OOM

OOM： 物理内存 + Swap都耗尽了，当触发缺页的时候，内核也拿不出物理页了

OOM时，

1. 先尝试内存回收，如果仍没有足够内存
2. 计算oom_score, 找oom_score最大的进程，然后发送SIGKILL
3. 释放出的物理内存用来满足缺页的内存申请



### 频繁 malloc + free造成的问题

**外部碎片**：虚拟地址不连续了

虚拟地址：`0 ~ 3`

- `0~1`：空闲
- `1~2`：正在使用
- `2~3`：空闲

如果我想再mallock(2), 虽然空闲的还有2,但是也无法继续分配了

注意这里就不是物理内存碎片，物理内存本来就可以随便打散，有page table映射的。



**内部碎片：**

每次分配内存，实际分配的比你需求的更大，比如**对齐要求**，即使你只申请了1,但也有可能有2字节对齐要求，实际给你2

剩下这个1, 你不用，别人也用不到，就属于内部碎片



解决方案：

应用层内存池；批量大分配而不是频繁小分配；减少创建销毁，尽量复用



### copy on write

读的时候共享同一份物理内存；只有任何一方要修改页面的时候，才真正复制一份物理页





## 后端架构设计 * 

1. 负载均衡时，把查询请求尽量给缓存了相关词条的副本，减少缓存未命中
2. 降级思维，
3. 对非法请求/DOS攻击请求，分层防范，**网络 → 防火墙 → 负载均衡 → 后端业务** 比如**网络层清洗中心**先做SYN洪水防范，防火墙， 对网络层进行防范。 防火墙低于应用层， 比如 http洪水， 人机识别爬虫机器人识别，单IP请求速率限制。负载均衡做简单的防范，限流等等， 后端业务负责业务层，做token校验，接口校验，业务层限流
4. 同个会话保持问题，一个是根据hash(srcIP)定点达到目标机器，粘会话，如果需要websocket长连接才需要，现在一般不太推荐，更推荐的是会话不在单机内存保存，而保存在redis里，拓展能力更好
5. LB负载均衡节点也不能单机设置，需要集群设置



### DOS

DOS分为网络层和应用层，网络层比如 SYN Flood, UDP Flood, ICMP flood, 数据包本身不完整

由前置清洗中心处理

应用层，请求合法但，看起来和真实用户浏览器访问几乎一模一样 HTTP flood, WAF 防火墙兜底





### 服务降级 & 服务熔断

这两个不一样

degrade, 就是压力大的时候，我response把非必要字段不返回，比如评论，猜你喜欢，保留商品价格等核心功能，或者返回旧的缓存数据

熔断 比如我服务需求请求 **评论服务**接口，但是这个接口失败率超过50%, 那么我就不再请求这个评论服务接口，不再等超时之类的





### 服务端连接数耗尽

比如我服务端，listen 8080,， 但是**每一个收到的 TCP 连接 socket，都会占用 1 个文件描述符 (fd)**。 linux默认最大ulimit -n = 1024

如果比如我有1000+ 个长连接，这个时候就无法accept new connection，connection refused， 老连接不受影响

对策就是：设置fd上限到65535， 设置连接超时，水平扩容





## cookie session

session 需要在session库里面查询验证 （一般redis）





JWT 每个服务能自己验证签名，不需要额外存储 （更好的支持多端登录， header里放即可）

JWT: header.payload.signature 

使用服务端内部密钥对header.payload进行计算，和signature进行比较， 最终也能对用户进行身份认证。

对应的，JWT**撤销和更新权限比较麻烦**



比如签发token

```go
package main

import (
	"time"

	"github.com/golang-jwt/jwt/v5"
)

// 密钥：只有服务端知道。生产环境从配置/环境变量读取，不要硬编码
var secretKey = []byte("my-super-secret-key-change-me")

// 自定义 claims（除了标准字段，还可以加业务字段）
type MyClaims struct {
	UserID int64  `json:"user_id"`
	Role   string `json:"role"`
	jwt.RegisteredClaims // 内嵌标准字段：exp, iat, sub 等
}

func GenerateToken(userID int64, role string) (string, error) {
	claims := MyClaims{
		UserID: userID,
		Role:   role,
		RegisteredClaims: jwt.RegisteredClaims{
			ExpiresAt: jwt.NewNumericDate(time.Now().Add(15 * time.Minute)), // 15分钟过期
			IssuedAt:  jwt.NewNumericDate(time.Now()),
			Issuer:    "my-app",
		},
	}

	// 用 HS256 对称算法签名
	token := jwt.NewWithClaims(jwt.SigningMethodHS256, claims)
	return token.SignedString(secretKey) // 这一步内部就是：base64(header)+"."+base64(payload) 后做 HMAC
}
```



验证token

```go
package main

import (
	"errors"
	"net/http"
	"strings"

	"github.com/golang-jwt/jwt/v5"
)

func AuthMiddleware(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		// 1. 从 Header 取 token
		authHeader := r.Header.Get("Authorization")
		if !strings.HasPrefix(authHeader, "Bearer ") {
			http.Error(w, "missing token", http.StatusUnauthorized)
			return
		}
		tokenStr := strings.TrimPrefix(authHeader, "Bearer ")

		// 2. 解析 + 验签（核心就这一句）
		claims := &MyClaims{}
		token, err := jwt.ParseWithClaims(tokenStr, claims, func(t *jwt.Token) (interface{}, error) {
			// ⚠️ 必须校验算法，防止 alg=none 攻击
			if _, ok := t.Method.(*jwt.SigningMethodHMAC); !ok {
				return nil, errors.New("unexpected signing method")
			}
			return secretKey, nil // 返回密钥，库内部用它重算签名并比对
		})

		// 3. 判断结果：签名不对 / 过期 / 格式错 都会在这里返回 err
		if err != nil || !token.Valid {
			http.Error(w, "invalid token", http.StatusUnauthorized)
			return
		}

		// 4. 验签通过，直接信任 claims 里的数据（全程没查库！）
		// 可以把用户信息塞进 context 传给后续 handler
		ctx := context.WithValue(r.Context(), "userID", claims.UserID)
		ctx = context.WithValue(ctx, "role", claims.Role)
		next.ServeHTTP(w, r.WithContext(ctx))
	})
}
```



登录的过程

```

① 用户提交账号密码
        ↓
② 服务端验证密码正确
        ↓
③ 服务端生成凭证（session 或 jwt）
   - Session：生成随机 sessionId，把用户数据存 Redis，返回 sessionId
   - JWT：把 userId 写进 payload 并签名，返回整个 token
        ↓
④ 客户端保存凭证
   - Session：存 Cookie（HttpOnly）
   - JWT：存内存 / HttpOnly Cookie
        ↓
⑤ 后续每次请求自动/手动带上凭证
   - Session：浏览器自动带 Cookie
   - JWT：代码加 Authorization: Bearer <token>
        ↓
⑥ 服务端验证凭证
   - Session：拿 sessionId 查 Redis，查到 = 已登录
   - JWT：验签 + 查过期，通过 = 已登录
        ↓
⑦ 验证通过 → 识别出用户身份 → 放行


登出要能失效	Session 删 Redis 即可；JWT 需黑名单或短过期 + refresh token
```



TODO： 记录一下XSS, HttpOnly, Secure, SameSite





## 并发同步



原子操作 atomic action, 要么完全执行，要么完全不执行， **其他线程无法观察到中间状态**

临界区 critical section, 同一时刻只允许一个线程进入 

（代码层面，加锁）

（CPU那里， CLI xxx STI ） IF = 0, IF = 1 Interrupt enable flag 防止中断，无时钟中断，无法切换线程



原子操作 实现，CAS

**只有当内存中的值仍然等于我预期的旧值时，才把它更新成新值**；否则不修改，并告诉我操作失败了

```python

# expected: 预期的旧值
CAS(address, expected, newValue):
	atomically: # CPU层面实现，单次CAS得保持原子语义
	if *address == expected:
        *address = newValue
        return true
    else:
        return false

```

比如counter += 1

实际一般使用**CAS循环** CAS(&counter, 10, 11)

```go
for {
    old := atomic.LoadInt(&counter)
    newValue := old + 1
    
    if atomic.CompareAndSwapInt(&counter, old, newValue) {
        break
    }
}
```

**CPU 指令层面**：硬件保证单次 CAS 的原子语义。

**软件算法层面**：CAS 失败后，程序决定是否重试，以及如何重新计算。





原子： 比如单个变量

锁：比如多个步骤

假设操作是balance变化

```go
atomic.AddInt64(&a.Balance, -30)
atomic.AddInt64(&b.Balance, 30)

// 其他线程可能观察到的状态是a 扣款了，但b没有扣款，这是一个中间状态
```







## 分布式锁

用redis

比如key是leader_flush_job 某个特定人物， value是某个uuid



```bash
SET leader_flush_job UNIQUE_KEY NX PX 5000 
```

这里设置NX和 PX 都是原子性的，避免两个机器同时获取到distributed lock



比如说是获取某个锁，如果获取失败就不做

释放锁删除key的时候，校验UNIQUE_KEY是自己的才删除  （万一比如说锁已经过期了，然后锁被其他进程拿去了，不校验的话我这里就误删除了）

```lua
if redis.call('get', KEYS[1]) == ARGV[1] then
    return redis.call('del', KEYS[1])
end
return 0
```



问题1： 如果锁过期了，但是业务任务还没做完怎么搞  => watch dog, 按照固定时间检查，如果业务还在运行，就比如增加expire time 30秒

问题2： 锁只在一个redis上，如果单个redis崩了，那锁都无法获取到了 => redlock算法，设置5个redis 集群，至少获取一半以上的锁才可以执行任务





## 海量数据

第k个最大的元素，和所有元素里top K个频率的元素，都可以用quick select （topK得找边界然后再扫描一遍）, 都是用**最小堆**，如果当前元素比堆顶更优，就pop堆顶并push进去 复杂度是O(nlogk)， 适合流式数据

第k个最大的元素，也可以直接**用最大堆**，把所有元素都放进堆里，然后不断pop, pop k次 复杂度是O(klogn), 适合一次性的全量数据离线处理



两类，一类是top K, 一类是是否有重复

Q1 有一个包含100亿整数的文件，机器内存只有1G, 如何找出其中频率最高的top 100个整数

分成M个桶/M个字文件， 对数x，根据 hash(x) % M 分配桶，相同的数会落地到相同的文件中

对每个文件，在内存中用hashmap计数， 用一个大小为100 的最小堆，保留出现频率最高的100个元素

对每个文件的堆，进行合并，找到全局频率的top 100个

如果某个桶过大，放不仅内存，增加桶的数量或者递归分桶



Q2 10亿条URL, 每条URL长度不固定，内存只有100MB, 如何判断一个URL已经出现过

会有hash冲突

用bloom filter, 刚好够100MB大小， 对应有8亿+ bit 但是这个不是精确去重，



精确去重

把10亿条数据，根据hash 取模，分成多个部分，每个部分，不能单独用hash来判断是否出现过，而改成使用排序，排序后相邻比较判断是否有重复





## 幂等键

客户端请求时，http header里面带一个X-Request-Id 或者Idempotency-Key, 

服务受到时，对这个X-Request-Id, 在Redis里面，SETNX key-xxxx EX 300, 如果成功set了，就处理这个请求，如果没有成功set, 那就直接跳过这个请求

如果用redis set, 用SADD keys key-xxxx, 先判断SISMEMBER(), 不是member再去处理, 这种方法不可行 （一般更多使用SETNX）

比如两个并发的请求A， B，都是SISMEMBER来判断，然后发现都不是member, 就都处理一遍，导致重复处理了，如果非要用set, 得用lua脚本保证原子性。



实际格式比如 idempotency:order:create:8f4e92a0-1234-5678-9abc-def012345678, TTL设置1-5分钟



在数据库层面，可能是一个UNIQUE KEY order_id/idempotency_key

先insert xxx, 如果有DuplicateKeyException， 则不再继续重复处理。





## linux 权限代码

drwxrwxrwx

第一个，d表示目录， -表示普通文件， l表示软链接

rwx分别对应对应的二进制

rwx -> 111 -> 7

顺序分别所属用户，所属用户组，其他用户的权限



chmod 750 xxx



chmod u 单个用户

chmod g 单个用户组

chmod o 其他人

chmod a 所有人

```shell
drwxr-xr-x  6 autentico arch 4.0K Jun 17 11:41 agent-demo
```

6是硬链接数link count， 目录表示包含的子目录树，包括., .. 所以出去本身和父目录，包含4个子目录

autentico是所属者， arch是所属组





## 订阅流

如果stream断了怎么办

server如何知道client有没有收到client信息

stream确保消息有序吗

同时很多client订阅server的流，需要维护大量链接怎么处理





HTTP SSE 不断发送event, event包含(data, event, id, retry),  UTF-8纯文本而不是二进制，每个event格式固定不支持自己定义



gRPC， 主要面向后端微服务的订阅流，marshall成二进制后，底层实际上用HTTP/2连接， 一个长连接的HTTP/2, 然后一直在这个长连接http/2上持续发送消息



gRPC的流量控制，用window

还可以通过metadata附带header信息，比如用户id认证等等 (deadline / cancellation / metadata)







## IO 多路复用



首先是HTTP/1.1的请求过程 + TCP

如果没有Keep-Alive, 过程就是 客户端先发起 TCP SYN, SYN + ACK, ACK, 然后不断传 request message, request message传完后，server在这个基础上不断传response message. 最后client 主动fin发起挥手 （client发起挥手了，不代表server不能继续发，client还可以继续接受数据）

一般来说就是session.close() 客户端就会主动关闭连接（发起挥手）



server端，bind对应一个ip + port, 然后listen进行监听， accept函数，从TCP全连接队列里取出一个socket， 后续传数据都是在socket上操作，每个socket对应一个fd



如果需要支持多个请求同时处理，方法一是多进程模型，

accept对每一个返回的socket, 都fork一个子进程处理



方法二是多线程模型

对每一个socket, pthread_create一个来处理



每个进程线程都会阻塞在自己的read()上



方法三是IO多路复用



select, select主要负责了多个socket IO阻塞的问题，直接对多个socket监听，当一个socket ready的时候，就去read(), 避免的是，起多个线程，然后每个线程结果都在阻塞等待read()



对个这fd_set 内核会进行检查（遍历），如果fd_set 有socket有数据，则用户可以直接读这个socket（不过需要用户自己遍历一边），但如果fd_set都没有数据，那么就schedule()让出cpu进入睡眠，等到fd有数据到达再唤醒



poll和select类似，但是用的是动态数组，不用bitmap

```c


fd_set read_fds, all_fds; // select 用bitmap来存储关注的文件描述符， 只有设置为1的对应的fd， select才会关注， 需要手动把需要监听的fd设置为1
int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
max_fd = listen_fd;

for (;;) {
    
    // 这里是copy
    read_fds = all_fds;
    n = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
    
    // 返回后 read_fds 里只剩"就绪"的 fd
    if (FD_ISSET(listen_fd, &read_fds)) { ... }   // 新连接

    for (i = 0; i <= max_fd; i++) {               // 已连接客户端
        if (FD_ISSET(i, &read_fds)) { ... }       // 哪个就绪处理哪个
    }
}

```





epoll





level-triggered, 会不断苏醒，直到缓冲区数据被read完结束

edge-triggered, 只会苏醒一次，所以你需要手动一次性读完





## kafka













