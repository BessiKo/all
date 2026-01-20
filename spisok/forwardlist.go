package main

import (
	"bytes"
	"encoding/binary"
	"errors"
)

type Node struct {
	Person string
	Next   *Node
}

type ForwardList struct {
	Head *Node
}

func CreateFL(keyBegin string) *ForwardList {
	return &ForwardList{Head: &Node{Person: keyBegin}}
}

func AddBegin(f *ForwardList, key string) {
	f.Head = &Node{Person: key, Next: f.Head}
}

func AddEnd(f *ForwardList, key string) {
	newNode := &Node{Person: key}
	if f.Head == nil {
		f.Head = newNode
		return
	}
	cur := f.Head
	for cur.Next != nil {
		cur = cur.Next
	}
	cur.Next = newNode
}

func PrintForwardList(f *ForwardList) {
	print("Happy friend\n")
	for cur := f.Head; cur != nil; cur = cur.Next {
		print(cur.Person, " ")
	}
	println("\n")
}

func GetHead(f *ForwardList) (string, error) {
	if f.Head == nil {
		return "", errors.New("Список пуст")
	}
	return f.Head.Person, nil
}

func GetForwardListLength(f *ForwardList) int {
	cnt := 0
	for cur := f.Head; cur != nil; cur = cur.Next {
		cnt++
	}
	return cnt
}

func SearchNode(f *ForwardList, name string) bool {
	for cur := f.Head; cur != nil; cur = cur.Next {
		if cur.Person == name {
			return true
		}
	}
	return false
}

func DeleteHead(f *ForwardList) {
	if f.Head != nil {
		f.Head = f.Head.Next
	}
}

func DeleteNode(f *ForwardList, name string) {
	if f.Head == nil {
		return
	}
	if f.Head.Person == name {
		DeleteHead(f)
		return
	}
	cur := f.Head
	for cur.Next != nil && cur.Next.Person != name {
		cur = cur.Next
	}
	if cur.Next != nil && cur.Next.Person == name {
		cur.Next = cur.Next.Next
	}
}

func DeleteForwardList(f *ForwardList) {
	f.Head = nil // GC handles memory
}

func AddAfter(f *ForwardList, target, newVal string) {
	for cur := f.Head; cur != nil; cur = cur.Next {
		if cur.Person == target {
			cur.Next = &Node{Person: newVal, Next: cur.Next}
			return
		}
	}
}

func AddToForwardListEnd(f *ForwardList, value string) {
	AddEnd(f, value)
}

func DeleteFront(f *ForwardList) {
	DeleteHead(f)
}

func DeleteEnd(f *ForwardList) {
	if f.Head == nil {
		return
	}
	if f.Head.Next == nil {
		f.Head = nil
		return
	}
	cur := f.Head
	for cur.Next.Next != nil {
		cur = cur.Next
	}
	cur.Next = nil
}

func SerializeForwardList(f *ForwardList) []byte {
	buf := new(bytes.Buffer)
	n := int32(GetForwardListLength(f))
	binary.Write(buf, binary.LittleEndian, n)
	for cur := f.Head; cur != nil; cur = cur.Next {
		b := []byte(cur.Person)
		binary.Write(buf, binary.LittleEndian, int32(len(b)))
		buf.Write(b)
	}
	return buf.Bytes()
}

func DeserializeForwardList(data []byte) *ForwardList {
	f := &ForwardList{}
	if len(data) == 0 {
		return f
	}
	buf := bytes.NewReader(data)
	var n int32
	if err := binary.Read(buf, binary.LittleEndian, &n); err != nil {
		return f
	}
	var prev *Node
	for i := int32(0); i < n; i++ {
		var strlen int32
		if err := binary.Read(buf, binary.LittleEndian, &strlen); err != nil {
			break
		}
		b := make([]byte, strlen)
		if _, err := buf.Read(b); err != nil {
			break
		}
		node := &Node{Person: string(b)}
		if prev == nil {
			f.Head = node
		} else {
			prev.Next = node
		}
		prev = node
	}
	return f
}
