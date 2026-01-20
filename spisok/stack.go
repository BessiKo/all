package main

import (
	"bytes"
	"encoding/binary"
	"errors"
)

type SNode struct {
	Ingridient string
	Next       *SNode
}

type Stack struct {
	Head *SNode
}

func CreateStack() *Stack {
	return &Stack{}
}

func Push(st *Stack, data string) {
	st.Head = &SNode{Ingridient: data, Next: st.Head}
}

func Pop(st *Stack) {
	if st.Head == nil {
		println("Стек пуст")
		return
	}
	st.Head = st.Head.Next
}

func PrintStack(st *Stack) {
	println("Идеальный бургер")
	for cur := st.Head; cur != nil; cur = cur.Next {
		println(cur.Ingridient)
	}
}

func Peek(st *Stack) (string, error) {
	if st.Head == nil {
		return "", errors.New("Стек пуст")
	}
	return st.Head.Ingridient, nil
}

func EatBurger(st *Stack) {
	st.Head = nil
}

func SerializeStack(st *Stack) []byte {
	buf := new(bytes.Buffer)
	// Count length
	n := 0
	for cur := st.Head; cur != nil; cur = cur.Next {
		n++
	}
	binary.Write(buf, binary.LittleEndian, int32(n))
	// Save in direct order (top to bottom)
	var vals []string
	for cur := st.Head; cur != nil; cur = cur.Next {
		vals = append(vals, cur.Ingridient)
	}
	// Reverse for correct order
	for i := len(vals) - 1; i >= 0; i-- {
		b := []byte(vals[i])
		binary.Write(buf, binary.LittleEndian, int32(len(b)))
		buf.Write(b)
	}
	return buf.Bytes()
}

func DeserializeStack(data []byte) *Stack {
	st := CreateStack()
	if len(data) == 0 {
		return st
	}
	buf := bytes.NewReader(data)
	var n int32
	if err := binary.Read(buf, binary.LittleEndian, &n); err != nil {
		return st
	}
	vals := make([]string, n)
	for i := int32(0); i < n; i++ {
		var strlen int32
		if err := binary.Read(buf, binary.LittleEndian, &strlen); err != nil {
			break
		}
		b := make([]byte, strlen)
		if _, err := buf.Read(b); err != nil {
			break
		}
		vals[i] = string(b)
	}
	// Push in reverse order to restore stack
	for i := int(n) - 1; i >= 0; i-- {
		Push(st, vals[i])
	}
	return st
}
