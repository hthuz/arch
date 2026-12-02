# BitMap



位图， bloom filter布隆过滤器



一个uint64, 占64 bit, 用来表示64个数字的状态， 占16 B

如果我有1024 * 1024 = 1048576 个元素， 只需要1024 * 1024 bit, 对应128KB

如果我是用bool 数组，go内每个bool元素都是1 byte, 对应需要占 1024 KB, 相差8倍





```go
type BitMap struct {
	bits []uint64
}

func (b *BitMap) Set(x uint) {

	idx := x / 64
	offset := x % 64
	l := uint(len(b.bits))

    // 不够的话扩容
	if l <= idx {
		tail := make([]uint64, 1+idx-l)
		b.bits = append(b.bits, tail...)
	}

	// 这里不能用加法，如果我重复Set(1), Set(1)，会导致bit污染，得用或
	// b.bits[idx] += 1 << offset
	b.bits[idx] |= 1 << offset

}

func (b *BitMap) Get(x uint) bool {

	idx := x / 64
	offset := x % 64
	l := uint(len(b.bits))

	if l <= idx {
		return false
	}

	if b.bits[idx]&(1<<offset) == 0 {
		return false
	}

	return true

}

```





## Bloom Filter



bloom filter的元素限定固定有m个位置，k个哈希函数

对于一个新元素x, 用k个元素计算k个哈希值

对每个hash(x) % m 的位图都设置为1



如果发现一个元素，他经过计算后，有一个位置是0,那肯定不存在

如果k个位置都是1,他仍可能不存在，因为可能是其他元素导致的这个位为1





```go
func hash(s string, seed uint) uint64 {
	h := fnv.New64a()
	h.Write([]byte(s))
	h.Write([]byte{byte(seed)})
	return h.Sum64()
}

type BloomFilter struct {
	bits []uint64
	m    uint // size
	k    uint // number of hashes
}

func (bf *BloomFilter) Get(s string) bool {

	var i uint
	for i = 0; i < bf.k; i++ {
		x := hash(s, (i)) % uint64(bf.m)

		idx := x / 64
		offset := x % 64

		if bf.bits[idx]&(1<<offset) == 0 {
			return false
		}
	}

	return true
}

func (bf *BloomFilter) Set(s string) {
	var i uint
	for i = 0; i < bf.k; i++ {
		x := hash(s, uint(i)) % uint64(bf.m)

		idx := x / 64
		offset := x % 64

		bf.bits[idx] |= 1 << offset
	}

}

```

