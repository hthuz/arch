package main

import (
	"fmt"
	"hash/fnv"
)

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

func main() {

	var m, k uint
	m = 10
	k = 3
	bf := BloomFilter{
		bits: make([]uint64, (m-1)/64+1),
		m:    m,
		k:    k,
	}

	bf.Set("wowwowow")
	fmt.Println(bf.Get("amazing"))

}
