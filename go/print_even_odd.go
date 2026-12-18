package main

import (
	"fmt"
	"sync"
)

func main() {

	ch1 := make(chan int)
	ch2 := make(chan int)

	var wg sync.WaitGroup

	wg.Add(2)

	go print_odd(ch1, ch2, &wg)
	go print_even(ch1, ch2, &wg)

	ch1 <- 1
	wg.Wait()

	close(ch1)
	close(ch2)

}

func print_odd(ch1, ch2 chan int, wg *sync.WaitGroup) {

	defer wg.Done()
	for i := 1; i <= 100; i += 2 {
		<-ch1
		fmt.Println(i)
		if i < 100 {
			ch2 <- 1
		}
	}

}

func print_even(ch1, ch2 chan int, wg *sync.WaitGroup) {

	defer wg.Done()
	for i := 2; i <= 100; i += 2 {
		<-ch2
		fmt.Println(i)
		if i < 100 {
			ch1 <- 1
		}
	}

}
