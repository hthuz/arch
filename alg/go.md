# Go



## 泛型

`comparable` 约束后，可以使用`==`, `!=` 但不支持大小比较

`constraints.Ordered` 约束后，可以使用 >, < 等

In newer versions of go, use `cmp.Ordered`

其他的约束

`constraints.Integer`

`constraints.Signed`

`constraints.Float`

`constraints.Unsigned`



用户态轻量级线程





## 队列实现

如果使用slice, 

q = q[1:] 的时候，只移动head pointer, 不会copy数据，但是底层数组原来的数据不会被释放，内存占用会越来越大

入队和出队都是O(1)



使用环形队列 ring buffer





使用双向链表



## Channel

```go
type hchan struct {
    
}
```





实现原理

**一个ring buffer 环形队列**，作为所有缓冲

**两个等待队列**, 用双向列表实现

sendq 等待发送的goroutine队列

recvq 等待接收的goroutine的队列

**互斥锁 mutex**





## select

```go
type scase struct {
    
}
```



