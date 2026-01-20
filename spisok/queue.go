package main

import (
	"bytes"
	"encoding/binary"
	"errors"
)

type QNode struct {
	Film string
	Next *QNode
}

type Queue struct {
	Head *QNode
	Tail *QNode
}

func CreateQueue() *Queue {
	return &Queue{}
}

func PushQ(q *Queue, data string) {
	node := &QNode{Film: data}
	if q.Tail != nil {
		q.Tail.Next = node
	}
	q.Tail = node
	if q.Head == nil {
		q.Head = node
	}
}

func PopQ(q *Queue) {
	if q.Head == nil {
		println("Очередь пуста")
		return
	}
	q.Head = q.Head.Next
	if q.Head == nil {
		q.Tail = nil
	}
}

func PrintQueue(q *Queue) {
	println("Расписание кино")
	for cur := q.Head; cur != nil; cur = cur.Next {
		println(cur.Film)
	}
}

func Front(q *Queue) (string, error) {
	if q.Head == nil {
		return "", errors.New("Очередь пуста")
	}
	return q.Head.Film, nil
}

func DeleteQueue(q *Queue) {
	q.Head = nil
	q.Tail = nil
}

func SerializeQueue(q *Queue) []byte {
	buf := new(bytes.Buffer)
	n := 0
	for cur := q.Head; cur != nil; cur = cur.Next {
		n++
	}
	binary.Write(buf, binary.LittleEndian, int32(n))
	for cur := q.Head; cur != nil; cur = cur.Next {
		b := []byte(cur.Film)
		binary.Write(buf, binary.LittleEndian, int32(len(b)))
		buf.Write(b)
	}
	return buf.Bytes()
}

func DeserializeQueue(data []byte) *Queue {
	q := CreateQueue()
	if len(data) == 0 {
		return q
	}
	buf := bytes.NewReader(data)
	var n int32
	if err := binary.Read(buf, binary.LittleEndian, &n); err != nil {
		return q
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
		PushQ(q, string(b))
	}
	return q
}
