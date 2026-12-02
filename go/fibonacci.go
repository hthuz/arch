package main

// 0: 0
// 1: 1
// 2: 1
// 3: 2
// 4: 3
// 5: 5
// 6: 8
// 7: 13
func main() {

	// fmt.Println(fib3(90))
	// fmt.Println(fib0(90))
}

func fib1(n int) int {
	if n == 0 {
		return 0
	}
	if n == 1 {
		return 1
	}

	return fib1(n-1) + fib1(n-2)
}

func fib2(n int) int {
	if n == 0 {
		return 0
	}
	if n == 1 {
		return 1
	}

	seq := make([]int, n+1)
	seq[0] = 0
	seq[1] = 1

	for i := 2; i < n+1; i++ {
		seq[i] = seq[i-1] + seq[i-2]
	}

	return seq[n]
}

func fib3(n int) int {
	if n == 0 {
		return 0
	}
	if n == 1 {
		return 1
	}

	prev := 0
	cur := 1

	for i := 2; i < n+1; i++ {
		// old := prev
		// prev = cur
		// cur = old + prev
		prev, cur = cur, prev+cur
	}

	return cur

}
