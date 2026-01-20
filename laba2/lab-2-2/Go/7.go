package main

import (
	"fmt"
)

type Pair struct {
	First  int
	Second int
}

type Node struct {
	P    Pair
	Next *Node
}

type Queue struct {
	Cap  int
	Size int
	Head *Node
	Tail *Node
}

func NewQueue(size int) *Queue {
	return &Queue{Cap: 0, Size: size, Head: nil, Tail: nil}
}

func (q *Queue) findBeforeNode(access *Node) *Node {
	current := q.Head
	for current != nil {
		if current.Next == access {
			return current
		}
		current = current.Next
	}
	return nil
}

func (q *Queue) updateTail(access *Node) {
	if access == q.Tail {
		return
	} else if access == q.Head {
		q.push(q.Head.P.First, q.Head.P.Second)
	} else {
		beforeAccess := q.findBeforeNode(access)
		if beforeAccess != nil {
			accessNode := beforeAccess.Next
			beforeAccess.Next = accessNode.Next
			q.push(accessNode.P.First, accessNode.P.Second)
		}
	}
}

func (q *Queue) get(key int) int {
	current := q.Head
	for current != nil {
		if current.P.First == key {
			val := current.P.Second
			q.updateTail(current)
			return val
		}
		current = current.Next
	}
	return -1
}

func (q *Queue) push(key, value int) {
	q.Cap++
	newPair := Pair{key, value}
	newNode := &Node{P: newPair, Next: nil}
	if q.Tail != nil {
		q.Tail.Next = newNode
		q.Tail = newNode
	}
	if q.Head == nil {
		q.Head = q.Tail = newNode
	}
	if q.Cap > q.Size {
		q.pop()
	}
}

func (q *Queue) pop() {
	q.Cap--
	if q.Head == nil {
		fmt.Println("Очередь пуста")
		return
	}
	deleteNode := q.Head
	q.Head = deleteNode.Next
	if q.Head == nil {
		q.Tail = nil
	}
}

func (q *Queue) print() {
	current := q.Head
	fmt.Println("LRU elements:")
	for current != nil {
		fmt.Printf("%d : %d\n", current.P.First, current.P.Second)
		current = current.Next
	}
	fmt.Println()
}

func main() {
	fmt.Print("Enter capacity: ")
	var cap int
	fmt.Scan(&cap)
	q := NewQueue(cap)
	fmt.Print("Num of queries: ")
	var Q int
	fmt.Scan(&Q)
	for i := 0; i < Q; i++ {
		fmt.Printf("Query %d: ", i+1)
		var input string
		fmt.Scan(&input)
		if input == "SET" {
			var key, value int
			fmt.Scan(&key, &value)
			q.push(key, value)
			q.print()
		} else if input == "GET" {
			var key int
			fmt.Scan(&key)
			fmt.Println(q.get(key))
			q.print()
		} else {
			fmt.Println("Try again")
			i--
		}
	}
}
