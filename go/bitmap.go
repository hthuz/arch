package main

import "fmt"

type BitMap struct {
	bits []uint64
}

func (b *BitMap) Set(x uint) {

	idx := x / 64
	offset := x % 64
	l := uint(len(b.bits))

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

func main() {

	bm := &BitMap{}

	bm.Set(30)
	fmt.Println(bm.Get(30))
	fmt.Println(bm.Get(40))

}
