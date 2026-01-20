package main

import (
	"bytes"
	"encoding/binary"
	"errors"
)

type DNode struct {
	Street string
	Prev   *DNode
	Next   *DNode
}

type DoubleList struct {
	Head *DNode
	Tail *DNode
}

func CreateDL(keyBegin string) *DoubleList {
	node := &DNode{Street: keyBegin}
	return &DoubleList{Head: node, Tail: node}
}

func AddToDoubleListBegin(d *DoubleList, key string) {
	node := &DNode{Street: key, Next: d.Head}
	if d.Head != nil {
		d.Head.Prev = node
	}
	d.Head = node
	if d.Tail == nil {
		d.Tail = node
	}
}

func AddToDoubleListEnd(d *DoubleList, key string) {
	node := &DNode{Street: key, Prev: d.Tail}
	if d.Tail != nil {
		d.Tail.Next = node
	}
	d.Tail = node
	if d.Head == nil {
		d.Head = node
	}
}

func PrintDoubleList(d *DoubleList) {
	print("Streets list:\n")
	for cur := d.Head; cur != nil; cur = cur.Next {
		print(cur.Street, " ")
	}
	println("\n")
}

func GetHeadDL(d *DoubleList) (string, error) {
	if d.Head == nil {
		return "", errors.New("Список пуст")
	}
	return d.Head.Street, nil
}

func GetTailDL(d *DoubleList) (string, error) {
	if d.Tail == nil {
		return "", errors.New("Список пуст")
	}
	return d.Tail.Street, nil
}

func GetLengthDL(d *DoubleList) int {
	cnt := 0
	for cur := d.Head; cur != nil; cur = cur.Next {
		cnt++
	}
	return cnt
}

func SearchNodeDL(d *DoubleList, name string) bool {
	for cur := d.Head; cur != nil; cur = cur.Next {
		if cur.Street == name {
			return true
		}
	}
	return false
}

func DeleteHeadDL(d *DoubleList) {
	if d.Head == nil {
		return
	}
	d.Head = d.Head.Next
	if d.Head != nil {
		d.Head.Prev = nil
	} else {
		d.Tail = nil
	}
}

func DeleteTailDL(d *DoubleList) {
	if d.Tail == nil {
		return
	}
	d.Tail = d.Tail.Prev
	if d.Tail != nil {
		d.Tail.Next = nil
	} else {
		d.Head = nil
	}
}

func DeleteNodeDL(d *DoubleList, name string) {
	if d.Head == nil {
		return
	}
	if d.Head.Street == name {
		DeleteHeadDL(d)
		return
	}
	if d.Tail.Street == name {
		DeleteTailDL(d)
		return
	}
	cur := d.Head.Next
	for cur != nil && cur != d.Tail {
		if cur.Street == name {
			cur.Prev.Next = cur.Next
			cur.Next.Prev = cur.Prev
			return
		}
		cur = cur.Next
	}
}

func DeleteDoubleList(d *DoubleList) {
	d.Head = nil
	d.Tail = nil
}

func AddAfterDL(d *DoubleList, target, newVal string) {
	for cur := d.Head; cur != nil; cur = cur.Next {
		if cur.Street == target {
			node := &DNode{Street: newVal, Prev: cur, Next: cur.Next}
			if cur.Next != nil {
				cur.Next.Prev = node
			} else {
				d.Tail = node
			}
			cur.Next = node
			return
		}
	}
}

func AddBeforeDL(d *DoubleList, target, newVal string) {
	if d.Head == nil {
		return
	}
	if d.Head.Street == target {
		AddToDoubleListBegin(d, newVal)
		return
	}
	for cur := d.Head; cur != nil; cur = cur.Next {
		if cur.Street == target {
			node := &DNode{Street: newVal, Prev: cur.Prev, Next: cur}
			cur.Prev.Next = node
			cur.Prev = node
			return
		}
	}
}

func SerializeDoubleList(d *DoubleList) []byte {
	buf := new(bytes.Buffer)
	n := int32(GetLengthDL(d))
	binary.Write(buf, binary.LittleEndian, n)
	for cur := d.Head; cur != nil; cur = cur.Next {
		b := []byte(cur.Street)
		binary.Write(buf, binary.LittleEndian, int32(len(b)))
		buf.Write(b)
	}
	return buf.Bytes()
}

func DeserializeDoubleList(data []byte) *DoubleList {
	d := &DoubleList{}
	if len(data) == 0 {
		return d
	}
	buf := bytes.NewReader(data)
	var n int32
	if err := binary.Read(buf, binary.LittleEndian, &n); err != nil {
		return d
	}
	for i := int32(0); i < n; i++ {
		var strlen int32
		if err := binary.Read(buf, binary.LittleEndian, &strlen); err != nil {
			break
		}
		b := make([]byte, strlen)
		if _, err := buf.Read(b); err != nil {
			break
		}
		if i == 0 {
			d = CreateDL(string(b))
		} else {
			AddToDoubleListEnd(d, string(b))
		}
	}
	return d
}
