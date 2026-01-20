package main

import (
	"fmt"
)

type Node struct {
	Value string
	Next  *Node
}

type ForwardList struct {
	Head *Node
}

func PrintList(fList *ForwardList) {
	current := fList.Head
	for current != nil {
		fmt.Printf("%s -> ", current.Value)
		current = current.Next
	}
	fmt.Println()
}

func SearchNode(fList *ForwardList, value string) bool {
	current := fList.Head
	for current != nil {
		if current.Value == value {
			return true
		}
		current = current.Next
	}
	return false
}

func DeleteHead(fList *ForwardList) {
	if fList.Head == nil {
		return
	}
	newHead := fList.Head.Next
	fList.Head = newHead
}

func DeleteNode(fList *ForwardList, value string) {
	if fList.Head == nil {
		return
	}
	if fList.Head.Value == value {
		DeleteHead(fList)
		return
	}
	current := fList.Head
	for current.Next != nil && current.Next.Value != value {
		current = current.Next
	}
	if current.Next != nil && current.Next.Value == value {
		current.Next = current.Next.Next
	}
}

func AddToEnd(fList *ForwardList, value string) {
	newNode := &Node{Value: value, Next: nil}
	if fList.Head == nil {
		fList.Head = newNode
	} else {
		current := fList.Head
		for current.Next != nil {
			current = current.Next
		}
		current.Next = newNode
	}
}

func ClearList(fList *ForwardList) {
	for fList.Head != nil {
		DeleteHead(fList)
	}
}

type Array[T any] struct {
	Head []T
	Len  int
}

func NewArray[T any](size int) *Array[T] {
	return &Array[T]{Head: make([]T, size), Len: size}
}

type Set struct {
	Buckets *Array[ForwardList]
	Size    int
	Count   int
}

func strHash(key string) int {
	sum := 0
	for i := 0; i < len(key); i++ {
		sum = (sum*31 + int(key[i])) % 1000000007
	}
	return sum
}

func (s *Set) hash(key string) int {
	return (strHash(key) % s.Size + s.Size) % s.Size
}

func NewSet(size int) *Set {
	buckets := NewArray[ForwardList](size)
	for i := 0; i < size; i++ {
		buckets.Head[i] = ForwardList{Head: nil}
	}
	return &Set{Buckets: buckets, Size: size, Count: 0}
}

func (s *Set) contains(key string) bool {
	index := s.hash(key)
	return SearchNode(&s.Buckets.Head[index], key)
}

func (s *Set) get(key string) *string {
	index := s.hash(key)
	current := s.Buckets.Head[index].Head
	for current != nil {
		if current.Value == key {
			return &current.Value
		}
		current = current.Next
	}
	return nil
}

func (s *Set) put(key string) {
	if s.contains(key) {
		return
	}
	if s.Size == s.Count {
		s.resize(2 * s.Size)
	}
	index := s.hash(key)
	AddToEnd(&s.Buckets.Head[index], key)
	s.Count++
}

func (s *Set) del(key string) bool {
	index := s.hash(key)
	current := s.Buckets.Head[index].Head
	var prev *Node
	for current != nil {
		if current.Value == key {
			if prev == nil {
				s.Buckets.Head[index].Head = current.Next
			} else {
				prev.Next = current.Next
			}
			s.Count--
			return true
		}
		prev = current
		current = current.Next
	}
	return false
}

func (s *Set) resize(newSize int) {
	oldBuckets := s.Buckets
	oldSize := s.Size
	s.Buckets = NewArray[ForwardList](newSize)
	s.Size = newSize
	s.Count = 0
	for i := 0; i < newSize; i++ {
		s.Buckets.Head[i] = ForwardList{Head: nil}
	}
	for i := 0; i < oldSize; i++ {
		current := oldBuckets.Head[i].Head
		for current != nil {
			s.put(current.Value)
			current = current.Next
		}
	}
}

func (s *Set) print() {
	for i := 0; i < s.Buckets.Len; i++ {
		fmt.Printf("[%d]: ", i)
		PrintList(&s.Buckets.Head[i])
	}
	fmt.Printf("Total elements: %d\n", s.Count)
}

func main() {
	newSet := NewSet(10)
	fmt.Print("Num of queries: ")
	var Q int
	fmt.Scan(&Q)
	for i := 0; i < Q; i++ {
		fmt.Printf("Query %d: ", i+1)
		var command string
		fmt.Scan(&command)
		switch command {
		case "put":
			var key string
			fmt.Scan(&key)
			newSet.put(key)
			fmt.Println("Added:", key)
			newSet.print()
		case "del":
			var key string
			fmt.Scan(&key)
			if newSet.del(key) {
				fmt.Println("Deleted:", key)
			} else {
				fmt.Println("Not found:", key)
			}
			newSet.print()
		case "get":
			var key string
			fmt.Scan(&key)
			result := newSet.get(key)
			if result != nil {
				fmt.Println("Found:", *result)
			} else {
				fmt.Println("Not found:", key)
			}
		case "find":
			var key string
			fmt.Scan(&key)
			if newSet.contains(key) {
				fmt.Println("find:", key)
			} else {
				fmt.Println("not find:", key)
			}
		default:
			fmt.Println("not command")
			i--
		}
	}
}
