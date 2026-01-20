package structures

import (
	"errors"
	"fmt"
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

func NewDoubleList() *DoubleList {
	return &DoubleList{
		Head: nil,
		Tail: nil,
	}
}

func NewDoubleListFromJSON(name string, input map[string]interface{}) *DoubleList {
	dl := &DoubleList{
		Head: nil,
		Tail: nil,
	}

	if doublelists, ok := input["doublelists"].(map[string]interface{}); ok {
		if listData, ok := doublelists[name].(map[string]interface{}); ok {
			if elements, ok := listData["elements"].([]interface{}); ok {
				for _, element := range elements {
					if str, ok := element.(string); ok {
						if dl.Head == nil {
							dl.CreateDL(str)
						} else {
							dl.AddEnd(str)
						}
					}
				}
			}
		}
	}

	return dl
}

func (dl *DoubleList) CreateDL(keyBegin string) {
	newNode := &DNode{
		Street: keyBegin,
		Prev:   nil,
		Next:   nil,
	}
	dl.Head = newNode
	dl.Tail = newNode
}

func (dl *DoubleList) AddBegin(key string) {
	newNode := &DNode{
		Street: key,
		Prev:   nil,
		Next:   dl.Head,
	}

	if dl.Head != nil {
		dl.Head.Prev = newNode
	}
	dl.Head = newNode

	if dl.Tail == nil {
		dl.Tail = newNode
	}
}

func (dl *DoubleList) AddEnd(key string) {
	newNode := &DNode{
		Street: key,
		Prev:   dl.Tail,
		Next:   nil,
	}

	if dl.Tail != nil {
		dl.Tail.Next = newNode
	}
	dl.Tail = newNode

	if dl.Head == nil {
		dl.Head = newNode
	}
}

func (dl *DoubleList) Print() {
	fmt.Println("Streets list:")
	current := dl.Head
	for current != nil {
		fmt.Print(current.Street, " ")
		current = current.Next
	}
	fmt.Println()
	fmt.Println()
}

func (dl *DoubleList) GetHead() (string, error) {
	if dl.Head == nil {
		return "", errors.New("list is empty")
	}
	return dl.Head.Street, nil
}

func (dl *DoubleList) GetTail() (string, error) {
	if dl.Tail == nil {
		return "", errors.New("list is empty")
	}
	return dl.Tail.Street, nil
}

func (dl *DoubleList) GetLength() int {
	count := 0
	current := dl.Head
	for current != nil {
		count++
		current = current.Next
	}
	return count
}

func (dl *DoubleList) SearchNode(name string) bool {
	current := dl.Head
	for current != nil {
		if current.Street == name {
			return true
		}
		current = current.Next
	}
	return false
}

func (dl *DoubleList) DeleteHead() {
	if dl.Head == nil {
		return
	}

	dl.Head = dl.Head.Next

	if dl.Head != nil {
		dl.Head.Prev = nil
	} else {
		dl.Tail = nil
	}
}

func (dl *DoubleList) DeleteTail() {
	if dl.Tail == nil {
		return
	}

	dl.Tail = dl.Tail.Prev

	if dl.Tail != nil {
		dl.Tail.Next = nil
	} else {
		dl.Head = nil
	}
}

func (dl *DoubleList) DeleteNode(name string) {
	if dl.Head == nil {
		return
	}

	if dl.Head.Street == name {
		dl.DeleteHead()
		return
	}

	if dl.Tail.Street == name {
		dl.DeleteTail()
		return
	}

	current := dl.Head.Next
	for current != nil && current != dl.Tail {
		if current.Street == name {
			current.Prev.Next = current.Next
			if current.Next != nil {
				current.Next.Prev = current.Prev
			}
			current = nil
			return
		}
		current = current.Next
	}
}

func (dl *DoubleList) Delete() {
	current := dl.Head
	for current != nil {
		Next := current.Next
		current = nil 
		current = Next
	}
	dl.Head = nil
	dl.Tail = nil
}

func (dl *DoubleList) AddAfter(targetValue, newValue string) {
	if dl.Head == nil {
		fmt.Println("Error: list is empty, cannot add after element")
		return
	}

	current := dl.Head
	for current != nil {
		if current.Street == targetValue {
			newNode := &DNode{
				Street: newValue,
				Prev:   current,
				Next:   current.Next,
			}

			if current.Next != nil {
				current.Next.Prev = newNode
			} else {
				dl.Tail = newNode
			}

			current.Next = newNode
			return
		}
		current = current.Next
	}

	fmt.Printf("Error: element '%s' not found in list\n", targetValue)
}

func (dl *DoubleList) AddBefore(targetValue, newValue string) {
	if dl.Head == nil {
		fmt.Println("Error: list is empty, cannot add before element")
		return
	}

	if dl.Head.Street == targetValue {
		dl.AddBegin(newValue)
		return
	}

	current := dl.Head
	for current != nil {
		if current.Street == targetValue {
			newNode := &DNode{
				Street: newValue,
				Prev:   current.Prev,
				Next:   current,
			}

			current.Prev.Next = newNode
			current.Prev = newNode
			return
		}
		current = current.Next
	}

	fmt.Printf("Error: element '%s' not found in list\n", targetValue)
}

func (dl *DoubleList) SerializeDoubleList() []byte {
	if dl.Head == nil {
		return nil
	}

	totalSize := 4 
	current := dl.Head
	for current != nil {
		totalSize += 4 
		totalSize += len(current.Street)
		current = current.Next
	}

	buffer := make([]byte, totalSize)
	ptr := 0

	length := dl.GetLength()
	for i := 0; i < 4; i++ {
		buffer[ptr+i] = byte(length >> (i * 8))
	}
	ptr += 4

	current = dl.Head
	for current != nil {
		strLen := len(current.Street)
		for i := 0; i < 4; i++ {
			buffer[ptr+i] = byte(strLen >> (i * 8))
		}
		ptr += 4

		copy(buffer[ptr:], current.Street)
		ptr += strLen

		current = current.Next
	}

	return buffer
}

func (dl *DoubleList) DeserializeDoubleList(data []byte) {
	dl.Delete()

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

		if i == 0 {
			dl.CreateDL(val)
		} else {
			dl.AddEnd(val)
		}
	}
}

func (dl *DoubleList) DoubleListToJSON(name string, output map[string]interface{}) {
	if output["doublelists"] == nil {
		output["doublelists"] = make(map[string]interface{})
	}

	doublelists := output["doublelists"].(map[string]interface{})
	listData := make(map[string]interface{})
	listData["elements"] = make([]interface{}, 0)

	current := dl.Head
	for current != nil {
		listData["elements"] = append(listData["elements"].([]interface{}), current.Street)
		current = current.Next
	}

	doublelists[name] = listData
}