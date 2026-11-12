package main

import (
	"fmt"
	"time"
)

func main() {

	ch := make(chan int)

	go func() {

		for i := 0; i < 10; i++ {
			ch <- 1
			if i%2 == 0 {
				fmt.Println("even", i)
			}
		}
	}()
	go func() {
		for i := 0; i < 10; i++ {
			<-ch
			if i%2 == 1 {
				fmt.Println("odd", i)
			}
		}
	}()

	time.Sleep(10 * time.Second)

	// select {
	// case <-time.After(10 * time.Second):
	//
	// }

}
