package main

import (
	"fmt"
)

type SlotState int

const (
	EMPTY SlotState = iota
	OCCUPIED
	DELETED
)

type Array[T any] struct {
	Head []T
	Len  int
}

func NewArray[T any](size int) *Array[T] {
	return &Array[T]{Head: make([]T, size), Len: size}
}

type Set struct {
	Table *Array[string]
	State *Array[SlotState]
	Size  int
	Count int
}

func NewSet(size int) *Set {
	s := &Set{
		Table: NewArray[string](size),
		State: NewArray[SlotState](size),
		Size:  size,
		Count: 0,
	}
	for i := 0; i < size; i++ {
		s.State.Head[i] = EMPTY
	}
	return s
}

func hash(key string, size int) int {
	sum := 0
	for i := 0; i < len(key); i++ {
		sum = (sum*31 + int(key[i])) % 1000000007
	}
	return (sum % size + size) % size
}

func (s *Set) findIndex(key string) int {
	h := hash(key, s.Size)
	for i := 0; i < s.Size; i++ {
		index := (h + i) % s.Size
		if s.State.Head[index] == EMPTY {
			return -1
		}
		if s.State.Head[index] == OCCUPIED && s.Table.Head[index] == key {
			return index
		}
	}
	return -1
}

func (s *Set) findSlot(key string) int {
	h := hash(key, s.Size)
	firstDeleted := -1
	for i := 0; i < s.Size; i++ {
		index := (h + i) % s.Size
		if s.State.Head[index] == OCCUPIED && s.Table.Head[index] == key {
			return -1
		}
		if s.State.Head[index] == EMPTY {
			if firstDeleted != -1 {
				return firstDeleted
			}
			return index
		}
		if s.State.Head[index] == DELETED && firstDeleted == -1 {
			firstDeleted = index
		}
	}
	return -2
}

func (s *Set) Put(key string) {
	for {
		slot := s.findSlot(key)
		if slot >= 0 {
			s.Table.Head[slot] = key
			s.State.Head[slot] = OCCUPIED
			s.Count++
			return
		} else if slot == -2 {
			s.Resize(s.Size * 2)
		} else {
			return
		}
	}
}

func (s *Set) Find(key string) bool {
	return s.findIndex(key) != -1
}

func (s *Set) Del(key string) bool {
	idx := s.findIndex(key)
	if idx != -1 {
		s.State.Head[idx] = DELETED
		s.Count--
		return true
	}
	return false
}

func (s *Set) Resize(newSize int) {
	oldTable := s.Table
	oldState := s.State
	oldSize := s.Size
	s.Table = NewArray[string](newSize)
	s.State = NewArray[SlotState](newSize)
	s.Size = newSize
	s.Count = 0
	for i := 0; i < newSize; i++ {
		s.State.Head[i] = EMPTY
	}
	for i := 0; i < oldSize; i++ {
		if oldState.Head[i] == OCCUPIED {
			key := oldTable.Head[i]
			s.Put(key)
		}
	}
}

func (s *Set) Print() {
	for i := 0; i < s.Size; i++ {
		fmt.Printf("%d: ", i)
		switch s.State.Head[i] {
		case OCCUPIED:
			fmt.Printf("[%s]", s.Table.Head[i])
		case DELETED:
			fmt.Print("[DELETED]")
		default:
			fmt.Print("[EMPTY]")
		}
		fmt.Println()
	}
}

func main() {
	set := NewSet(10)
	var Q int
	fmt.Print("Num of queries: ")
	fmt.Scan(&Q)
	for i := 0; i < Q; i++ {
		fmt.Printf("Query %d: ", i+1)
		var cmd, key string
		fmt.Scan(&cmd)
		switch cmd {
		case "put":
			fmt.Scan(&key)
			set.Put(key)
			fmt.Println("Added:", key)
			set.Print()
		case "del":
			fmt.Scan(&key)
			if set.Del(key) {
				fmt.Println("Deleted:", key)
			} else {
				fmt.Println("Not found:", key)
			}
			set.Print()
		case "find":
			fmt.Scan(&key)
			if set.Find(key) {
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
