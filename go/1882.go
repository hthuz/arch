package main

import (
	"container/heap"
	"fmt"
)

func main() {

	servers := []int{3, 3, 2}
	tasks := []int{1, 2, 3, 2, 1, 2}

	// servers := []int{338, 890, 301, 532, 284, 930, 426, 616, 919, 267, 571, 140, 716, 859, 980, 469, 628, 490, 195, 664, 925, 652, 503, 301, 917, 563, 82, 947, 910, 451, 366, 190, 253, 516, 503, 721, 889, 964, 506, 914, 986, 718, 520, 328, 341, 765, 922, 139, 911, 578, 86, 435, 824, 321, 942, 215, 147, 985, 619, 865}
	//
	// tasks := []int{773, 537, 46, 317, 233, 34, 712, 625, 336, 221, 145, 227, 194, 693, 981, 861, 317, 308, 400, 2, 391, 12, 626, 265, 710, 792, 620, 416, 267, 611, 875, 361, 494, 128, 133, 157, 638, 632, 2, 158, 428, 284, 847, 431, 94, 782, 888, 44, 117, 489, 222, 932, 494, 948, 405, 44, 185, 587, 738, 164, 356, 783, 276, 547, 605, 609, 930, 847, 39, 579, 768, 59, 976, 790, 612, 196, 865, 149, 975, 28, 653, 417, 539, 131, 220, 325, 252, 160, 761, 226, 629, 317, 185, 42, 713, 142, 130, 695, 944, 40, 700, 122, 992, 33, 30, 136, 773, 124, 203, 384, 910, 214, 536, 767, 859, 478, 96, 172, 398, 146, 713, 80, 235, 176, 876, 983, 363, 646, 166, 928, 232, 699, 504, 612, 918, 406, 42, 931, 647, 795, 139, 933, 746, 51, 63, 359, 303, 752, 799, 836, 50, 854, 161, 87, 346, 507, 468, 651, 32, 717, 279, 139, 851, 178, 934, 233, 876, 797, 701, 505, 878, 731, 468, 884, 87, 921, 782, 788, 803, 994, 67, 905, 309, 2, 85, 200, 368, 672, 995, 128, 734, 157, 157, 814, 327, 31, 556, 394, 47, 53, 755, 721, 159, 843}
	//
	// fmt.Println(servers[36], servers[56])
	// servers := []int{5, 1, 4, 3, 2}
	// tasks := []int{2, 1, 2, 4, 5, 2, 1}
	// servers := []int{10, 63, 95, 16, 85, 57, 83, 95, 6, 29, 71}
	// tasks := []int{70, 31, 83, 15, 32, 67, 98, 65, 56, 48, 38, 90, 5}
	ans := assignTasks(servers, tasks)
	fmt.Println(ans)

}

type Server struct {
	idx         int
	weight      int
	finish_time int
}

type Heap struct {
	servers []*Server
	less    func(i, j *Server) bool
}

func (h Heap) Len() int { return len(h.servers) }

func (h Heap) Swap(i, j int) { h.servers[i], h.servers[j] = h.servers[j], h.servers[i] }

func (h Heap) Less(i, j int) bool { return h.less(h.servers[i], h.servers[j]) }

func (h *Heap) Push(x any) {
	(*h).servers = append((*h).servers, x.(*Server))
}

func (h *Heap) Pop() any {
	tail := (*h).servers[len((*h).servers)-1]
	(*h).servers = (*h).servers[:len((*h).servers)-1]
	return tail
}

func assignTasks(servers []int, tasks []int) []int {

	servers_heap := make([]*Server, len(servers))

	for i := 0; i < len(servers); i++ {
		servers_heap[i] = &Server{
			idx:         i,
			weight:      servers[i],
			finish_time: 0,
		}
	}

	idle := &Heap{
		servers: servers_heap,
		less: func(i, j *Server) bool {
			if i.weight == j.weight {
				return i.idx < j.idx
			}
			return i.weight < j.weight
		},
	}
	busy := &Heap{
		servers: make([]*Server, 0),
		less: func(i, j *Server) bool {
			return i.finish_time < j.finish_time
		},
	}

	heap.Init(idle)
	heap.Init(busy)

	ans := make([]int, len(tasks))
	cur_time := 0
	for i := 0; i < len(tasks); i++ {

		cur_time = max(cur_time, i)
		for len(busy.servers) > 0 {
			top := busy.servers[0]
			if top.finish_time <= cur_time {
				heap.Pop(busy)
				heap.Push(idle, top)
			} else {
				break
			}
		}

		// no idle available, wait, jump to next available time
		if len(idle.servers) == 0 {
			cur_time = busy.servers[0].finish_time
		}

		// check if some busy already finished
		for len(busy.servers) > 0 {
			top := busy.servers[0]
			if top.finish_time <= cur_time {
				heap.Pop(busy)
				heap.Push(idle, top)
			} else {
				break
			}
		}

		// idle, choose it
		if len(idle.servers) > 0 {

			top := idle.servers[0]
			top.finish_time = cur_time + tasks[i]
			ans[i] = top.idx

			heap.Push(busy, top)
			heap.Pop(idle)
		}

		cur_time += 1

	}
	return ans

}
