package main

import (
	"bytes"
	"encoding/binary"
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

func strHash(key string) int {
	sum := 0
	for i := 0; i < len(key); i++ {
		sum = (sum*31 + int(key[i])) % 1000000007
	}
	return sum
}

func hash1(key string, size int) int {
	return (strHash(key) % size + size) % size
}

func hash2(key string, size int) int {
	if size <= 2 {
		return 1
	}
	h := (strHash(key) % (size - 1) + size - 1) % (size - 1)
	if h%2 == 0 {
		return h + 1
	}
	return h
}

func (s *Set) findIndex(key string) int {
	h1 := hash1(key, s.Size)
	h2 := hash2(key, s.Size)
	for i := 0; i < s.Size; i++ {
		index := (h1 + i*h2) % s.Size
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
	h1 := hash1(key, s.Size)
	h2 := hash2(key, s.Size)
	firstDeleted := -1
	for i := 0; i < s.Size; i++ {
		index := (h1 + i*h2) % s.Size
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

func (s *Set) Del(key string) {
	idx := s.findIndex(key)
	if idx != -1 {
		s.State.Head[idx] = DELETED
		s.Count--
	}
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
			slot := s.findSlot(key)
			s.Table.Head[slot] = key
			s.State.Head[slot] = OCCUPIED
			s.Count++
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

func (s *Set) Serialize() []byte {
	var buf bytes.Buffer
	binary.Write(&buf, binary.LittleEndian, int32(s.Size))
	binary.Write(&buf, binary.LittleEndian, int32(s.Count))
	for i := 0; i < s.Size; i++ {
		binary.Write(&buf, binary.LittleEndian, int32(s.State.Head[i]))
	}
	for i := 0; i < s.Size; i++ {
		if s.State.Head[i] == OCCUPIED {
			b := []byte(s.Table.Head[i])
			binary.Write(&buf, binary.LittleEndian, int32(len(b)))
			buf.Write(b)
		}
	}
	return buf.Bytes()
}

func DeserializeSet(data []byte) *Set {
	buf := bytes.NewReader(data)
	var size, count int32
	binary.Read(buf, binary.LittleEndian, &size)
	binary.Read(buf, binary.LittleEndian, &count)
	set := NewSet(int(size))
	set.Count = int(count)
	for i := 0; i < int(size); i++ {
		var state int32
		binary.Read(buf, binary.LittleEndian, &state)
		set.State.Head[i] = SlotState(state)
	}
	for i := 0; i < int(size); i++ {
		if set.State.Head[i] == OCCUPIED {
			var l int32
			binary.Read(buf, binary.LittleEndian, &l)
			b := make([]byte, l)
			buf.Read(b)
			set.Table.Head[i] = string(b)
		}
	}
	return set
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
			set.Del(key)
			fmt.Println("Deleted:", key)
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
