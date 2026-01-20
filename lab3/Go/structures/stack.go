package structures

import (
	"errors"
	"fmt"
)

type SNode struct {
	Ingredient string
	next       *SNode
}

type Stack struct {
	head *SNode
}


func NewStack() *Stack {
	return &Stack{
		head: nil,
	}
}

func NewStackFromJSON(name string, input map[string]interface{}) *Stack {
    s := &Stack{
        head: nil,
    }

    if stacks, ok := input["stacks"].(map[string]interface{}); ok {
        if stackData, ok := stacks[name].(map[string]interface{}); ok {
            if elements, ok := stackData["elements"].([]interface{}); ok {
                
                for i := len(elements) - 1; i >= 0; i-- {
                    if str, ok := elements[i].(string); ok {
                        s.Push(str)
                    }
                }
            }
        }
    }

    return s
}

func (s *Stack) CreateSNode(key string) *SNode {
	return &SNode{
		Ingredient: key,
		next:       nil,
	}
}

func (s *Stack) Push(data string) {
	newNode := &SNode{
		Ingredient: data,
		next:       s.head,
	}
	s.head = newNode
}

func (s *Stack) Pop() {
	if s.head == nil {
		fmt.Println("Stack is empty")
		return
	}
	deleteNode := s.head
	s.head = deleteNode.next
	deleteNode = nil 
}

func (s *Stack) Print() {
	fmt.Println("Идеальный бургер")
	current := s.head
	for current != nil {
		fmt.Println(current.Ingredient)
		current = current.next
	}
	fmt.Println()
}

func (s *Stack) Peek() (string, error) {
	if s.head == nil {
		return "", errors.New("stack is empty")
	}
	return s.head.Ingredient, nil
}

func (s *Stack) Length() int {
	count := 0
	current := s.head
	for current != nil {
		count++
		current = current.next
	}
	return count
}

func (s *Stack) EatBurger() {
	for s.head != nil {
		s.Pop()
	}
}

func (s *Stack) SerializeStack() []byte {
	if s.head == nil {
		return nil
	}

	
	totalSize := 4
	current := s.head
	for current != nil {
		totalSize += 4 
		totalSize += len(current.Ingredient)
		current = current.next
	}

	buffer := make([]byte, totalSize)
	ptr := 0

	length := s.Length()
	for i := 0; i < 4; i++ {
		buffer[ptr+i] = byte(length >> (i * 8))
	}
	ptr += 4

	current = s.head
	for current != nil {
		strLen := len(current.Ingredient)
		for i := 0; i < 4; i++ {
			buffer[ptr+i] = byte(strLen >> (i * 8))
		}
		ptr += 4

		copy(buffer[ptr:], current.Ingredient)
		ptr += strLen

		current = current.next
	}

	return buffer
}

func (s *Stack) DeserializeStack(data []byte) {
	s.EatBurger()

	if len(data) == 0 {
		return
	}

	ptr := 0
	end := len(data)

	if ptr+4 > end {
		return
	}

	length := 0
	for i := 0; i < 4; i++ {
		length |= int(data[ptr+i]) << (i * 8)
	}
	ptr += 4

	tempStack := NewStack()

	for i := 0; i < length; i++ {
		if ptr+4 > end {
			break
		}

		strLen := 0
		for j := 0; j < 4; j++ {
			strLen |= int(data[ptr+j]) << (j * 8)
		}
		ptr += 4

		if ptr+strLen > end {
			break
		}

		val := string(data[ptr : ptr+strLen])
		ptr += strLen
		tempStack.Push(val)
	}

	for tempStack.head != nil {
		val, _ := tempStack.Peek()
		s.Push(val)
		tempStack.Pop()
	}
}

func (s *Stack) StackToJSON(name string, output map[string]interface{}) {
    if output["stacks"] == nil {
        output["stacks"] = make(map[string]interface{})
    }

    stacks := output["stacks"].(map[string]interface{})
    stackData := make(map[string]interface{})
    stackData["elements"] = make([]interface{}, 0)

    var elements []string
    current := s.head
    for current != nil {
        elements = append(elements, current.Ingredient)
        current = current.next
    }
    
    for i := len(elements) - 1; i >= 0; i-- {
        stackData["elements"] = append(stackData["elements"].([]interface{}), elements[i])
    }

    stacks[name] = stackData
}