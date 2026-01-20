package main

import (
	"bytes"
	"encoding/binary"
	"fmt"
	"io/ioutil"
	"strings"
)

type SNode struct {
	Ingridient string
	Next       *SNode
}

type Stack struct {
	Head *SNode
}

func CreateStack() *Stack {
	return &Stack{Head: nil}
}

func CreateSNode(key string) *SNode {
	return &SNode{Ingridient: key, Next: nil}
}

func (st *Stack) Push(data string) {
	node := CreateSNode(data)
	node.Next = st.Head
	st.Head = node
}

func (st *Stack) Pop() {
	if st.Head == nil {
		fmt.Println("Стек пуст")
		return
	}
	st.Head = st.Head.Next
}

func (st *Stack) Peek() string {
	if st.Head == nil {
		return ""
	}
	return st.Head.Ingridient
}

func (st *Stack) Print() {
	fmt.Println("Идеальный бургер")
	for cur := st.Head; cur != nil; cur = cur.Next {
		fmt.Println(cur.Ingridient)
	}
	fmt.Println()
}

func (st *Stack) EatBurger() {
	for st.Head != nil {
		st.Pop()
	}
}

func (st *Stack) Serialize() []byte {
	var buf bytes.Buffer
	// Count nodes
	count := 0
	for cur := st.Head; cur != nil; cur = cur.Next {
		count++
	}
	binary.Write(&buf, binary.LittleEndian, int32(count))
	for cur := st.Head; cur != nil; cur = cur.Next {
		b := []byte(cur.Ingridient)
		binary.Write(&buf, binary.LittleEndian, int32(len(b)))
		buf.Write(b)
	}
	return buf.Bytes()
}

func DeserializeStack(data []byte) *Stack {
	buf := bytes.NewReader(data)
	var count int32
	binary.Read(buf, binary.LittleEndian, &count)
	tmp := make([]string, 0, count)
	for i := int32(0); i < count; i++ {
		var l int32
		binary.Read(buf, binary.LittleEndian, &l)
		b := make([]byte, l)
		buf.Read(b)
		tmp = append(tmp, string(b))
	}
	st := CreateStack()
	// Reverse order
	for i := len(tmp) - 1; i >= 0; i-- {
		st.Push(tmp[i])
	}
	return st
}

func isCorrect(xml string) bool {
	stack := CreateStack()
	i := 0
	n := len(xml)
	for i < n {
		if xml[i] != '<' {
			i++
			continue
		}
		i++
		if i >= n {
			stack.EatBurger()
			return false
		}
		isClosing := false
		if xml[i] == '/' {
			isClosing = true
			i++
		}
		name := ""
		for i < n && xml[i] != '>' {
			if xml[i] < 'a' || xml[i] > 'z' {
				stack.EatBurger()
				return false
			}
			name += string(xml[i])
			i++
		}
		if i >= n || xml[i] != '>' || name == "" {
			stack.EatBurger()
			return false
		}
		i++
		if isClosing {
			if stack.Head == nil || stack.Peek() != name {
				stack.EatBurger()
				return false
			}
			stack.Pop()
		} else {
			stack.Push(name)
		}
	}
	result := stack.Head == nil
	stack.EatBurger()
	return result
}

func fixXML(xml string) string {
	sim := "abcdefghijklmnopqrstuvwxyz</>"
	if isCorrect(xml) {
		return xml
	}
	for i := 0; i < len(xml); i++ {
		orig := xml[i]
		for _, replacement := range sim {
			if byte(replacement) == orig {
				continue
			}
			candidate := xml[:i] + string(replacement) + xml[i+1:]
			if isCorrect(candidate) {
				return candidate
			}
		}
	}
	return ""
}

func main() {
	var filename string
	fmt.Scanln(&filename)
	data, err := ioutil.ReadFile(filename)
	if err != nil {
		fmt.Println("Не удалось открыть файл:", filename)
		return
	}
	xml := strings.TrimSpace(string(data))
	fixed := fixXML(xml)
	if fixed != "" {
		fmt.Println(fixed)
	} else {
		fmt.Println("Не удалось восстановить XML-строку")
	}
}
