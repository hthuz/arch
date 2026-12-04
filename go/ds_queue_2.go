package main

import (
	"container/heap"
	"fmt"
)

type Item struct {
	L int // number of people
}
type MaxHeap struct {
	items []*Item
}

func (h MaxHeap) Len() int {
	return len(h.items)
}

func (h MaxHeap) Swap(i, j int) {
	h.items[i], h.items[j] = h.items[j], h.items[i]
}

func (h MaxHeap) Less(i, j int) bool {
	return h.items[i].L > h.items[j].L

}

func (h *MaxHeap) Push(x any) {
	h.items = append(h.items, x.(*Item))
}

func (h *MaxHeap) Pop() any {
	tail := h.items[len(h.items)-1]
	h.items = h.items[:len(h.items)-1]
	return tail
}

func wait_time(L int) int {
	return L * (L + 1) / 2
}

func get_delta(L int) int {

	a := L / 2
	b := L - a

	return wait_time(L) - wait_time(a) - wait_time(b)

}

func main() {
	ans := solve()
	fmt.Println(ans)
}

func solve() int {

	N := 2

	peoples := []int{5, 3}

	Q := 3 // max queue num

	K := 10 // max waiting time

	total_time := 0

	items := make([]*Item, 0)

	for i := 0; i < len(peoples); i++ {
		total_time += wait_time(peoples[i])
		items = append(items, &Item{L: peoples[i]})
	}

	h := &MaxHeap{
		items: items,
	}

	heap.Init(h)

	ans := 0

	for total_time > K {
		cur := heap.Pop(h).(*Item)

		if cur.L == 1 {
			break
		}

		a := (cur.L) / 2
		b := (cur.L + 1) / 2
		heap.Push(h, &Item{
			L: a,
		})

		heap.Push(h, &Item{
			L: b,
		})

		total_time -= wait_time(cur.L)
		total_time += wait_time(a) + wait_time(b)
		ans += 1

		if ans+N > Q {
			return -1
		}
	}

	return ans

}
