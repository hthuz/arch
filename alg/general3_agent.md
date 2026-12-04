
# Vector Database


输入某个input embedding后的vector， 和数据库中的对应vector field比较，返回score最高的

每次搜寻，指定index， metric, vector field

## 用于计算 similarity 的 metrics

Euclidean Distance (L2) = $||a-b||$ = $\sqrt{(ai-bi)^2}$

内积 Inner Product (IP) = $ab$ = $a1b1 + a2b2 +.. anbn$ = $||a||||b||cos\theta$
s
如果向量已经归一化，和cosine similarity 相同
$cos\theta=\frac{ab}{||a||||b||}$



cosine： 方向， 会缺少长度的信息，更关注语义方向，只文本语义是否相似的场景更适合使用

dot product：方向与长度，但向量长度可能影响效果，可能一个向量模长较大，就获得更高分数的情况。

Euclidean Distance： 距离，对模长比较敏感，



## Recall

$$
Recall@k = \frac{|ANN\ TopK \cap True\ TopK|}{K}
$$

例如：True Top100, 有 100 个结果。

ANN Top100：找回了 97 个

那么：Recall@100 = 97%

## Index

Data structure + Quantization + Refiner

KNN：FLAT
ANN（Approximate Nearest Neighbour）近似最近邻搜索，的实现：IVF，HNSW，PQ等

### FLAT
最简单的，暴力搜索，query vector和库中每个vector比较，因此100% recall

### IVF_FLAT

Inverted File: 数据库中的向量通过k-means聚类，分成几个region， 每个region由centroid代表. 
index: map centroid => vectors in that cluster

Flat: 每个cluster的vector没有任何修改

对于一个query vector，首先和各个centroid对比，找到最近的，然后和centroid对应region的vector对比，找到最相似的。


![workflow](https://milvus-docs.s3.us-west-2.amazonaws.com/assets/IVF-FLAT-workflow.png)

但是如果找到的cluster，和目标vector不在同一个region，可能无法成功召回
![drawback](https://milvus-docs.s3.us-west-2.amazonaws.com/assets/IVF-FLAT-workflow-2.png)

### IVF_SQ8
Inverted File + Scalar Quantization 

SQ8: 32 bit float => 8-bit integer （0-255）

首先通过$normalized = \frac{val-min}{max-min}$归一化至0-1返回内，然后成255并四舍五入

### HNSW

Hierarchical Navigable Small World





## RAG

分成离线阶段 + 在线阶段

### Chunking

 chunk过大，过多无关内容，chunk过小，语义不完整，chunk最好有重叠

每个chunk: id, 向量值，原始值，元数据

chunk的方法

1. 固定切割 + overlap
2. 根据语义切割， 比如自然段之类的，内部过大再分割
3. 特殊内容固定切割，比如函数和类一定在一个chunk里
4. 父子切割，比如检索先定位到小chunk, 从小chunk关联到包含小chunk内容的大chunk, 把大chunk返回，避免chunk语义不完整



### Embedding

语义相近的文本，相似度高

embedding通过对应的模型来实现

算法，word2vec, bert



Embedding: 把文字转化为一个高维向量，





粗排（向量化召回/BM25搜索） + 精排 （rerank）







召回是，输入是query keyword for user query,  data_set_id_list

**指标metric，维度dimension，维度值，维度指标描述** （name, value, description	）

name的向量化：包括name，alias, description

value的向量化：只对维度值向量化，过滤空值，一些纯数字的可以不向量化，因为意义不大等等，可以只向量化高频值，记录格式{data_set_id: xxx, dim_id: 678, dim_name: "城市", dim_value: "北京", value_vector: "xxx"}

还有一个专门的knowledge base： 比如GMV =xxx



向量化后，定期重新向量化（高频数据集向量化频率设置更高），或者用户手动触发向量化，或者监控schema变化事件，当监控到schema变化时，重新出发向量化









# 大模型



## Temperature, top-k, top-p

top-k 只限制前k个概率最高的词

top-p 只限制累计概率刚好达到p的词, 比如 top-p = 0.8, 只会保留它会包括沙拉（0.4）、汉堡（0.3）、意面（0.1）,后面的不再选择

temperature 缩放对数概率, 比如温度较低, 倾向于选择更确定、更常见的词汇, 能更加准确地描述数据趋势和结论

0.8, 所有对数概率除以0.8, 更高的对数概率变得更高,更低的对数概率变得更低

温度较高,则可能更加不连贯,但更加具有创意性

有些范围0-1, 有些范围0-2

如果temperature = 0, 直接贪婪采样,直接选概率最高的, 不过也会因为浮点计算误差, topp topk参数导致有差别, 一些对temperature取0有限制.





## 幻觉

为什么会有幻觉,可以从三个角度理解

训练数据本身可能有错误, 

模型本身就是next token prediction, 没有显式表明自己是否真的知道,

微调的时候,更加偏好自信详细的回答,而不会选择 我不知道这种选择.





## Agent FSM

如果我要设计一个处理生产场景的agent, 采用llm + tool calling能力，打算使用一个FSM mealy machine, 支持用户中断当前任务，我目前是这样设计，

状态是

IDLE 表示空闲状态

GENERATING, 表示llm 正在生成message

TOOL EXECUTING, 表示工具正在执行

CANCELLED, 表示取消状态

FINISHED, 表示任务结束状态



| 当前状态           | 触发输入 (Input)             | 下一状态 (Next State)     | 输出/动作 (Output/Action - Mealy)                            |
| ------------------ | ---------------------------- | ------------------------- | ------------------------------------------------------------ |
| **IDLE**           | `user_req`                   | **GENERATING**            | `call_llm()`                                                 |
| **GENERATING**     | `llm_done` (含 tool_call)    | **TOOL_EXECUTING**        | `parse_tool()` 并 `call_tool()`                              |
| **GENERATING**     | `llm_done` (含 final_answer) | **FINISHED**              | `output_answer()`                                            |
| **GENERATING**     | `llm_error` / `timeout`      | **ERROR_HANDLING**        | `log_error()` 并 `retry_or_fallback()`                       |
| **GENERATING**     | `user_cancel`                | **CANCELLED**             | 保存 buffer + <user_cancel>标识至上下文，终止 LLM 请求       |
| **GENERATING**     | `user_req` (干预)            | **GENERATING**            | **终止**当前 LLM 流式请求 2. 将 buffer 内容标记为 `[Interrupted]` 存入上下文 3. 将 `user_req` 作为新指令存入上下文 4. `call_llm()` (带新上下文) |
| **TOOL_EXECUTING** | `tool_done`                  | **GENERATING**            | 结果放入上下文，`call_llm()`                                 |
| **TOOL_EXECUTING** | `tool_error` / `timeout`     | **ERROR_HANDLING**        | `log_error()` 并 `retry_or_fallback()`                       |
| **TOOL_EXECUTING** | `user_cancel`                | **CANCELLED**             | 终止工具执行（如取消 API 请求）                              |
| **TOOL_EXECUTING** | `user_req` (干预)            | **GENERATING**            | 1. **标记**当前工具任务为“已废弃” (忽略后续返回) 2. (可选) 触发工具的 `rollback()` 3. 将 `user_req` 存入上下文 4. `call_llm()` (带新上下文) |
| **ERROR_HANDLING** | `retry` / `fallback`         | **GENERATING** / **IDLE** | 根据重试策略决定重新生成或结束                               |
| **CANCELLED**      | `auto` (内部触发)            | **IDLE**                  | 清理临时变量，释放资源                                       |
| **FINISHED**       | `auto` (内部触发)            | **IDLE**                  | 清理临时变量，释放资源                                       |



可以补充上role, "system", content: “用户在你执行任务时发送了新指令。请忽略之前的未完成动作，根据新指令重新规划”
