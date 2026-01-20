package structures

import (
	"errors"
	"fmt"
)

type Node struct {
	person string
	next   *Node
}

type ForwardList struct {
	head *Node
}

func NewForwardList() *ForwardList {
	return &ForwardList{
		head: nil,
	}
}

func (fl *ForwardList) GetAllElements() []string {
    var elements []string
    current := fl.head
    for current != nil {
        elements = append(elements, current.person)
        current = current.next
    }
    return elements
}

func NewForwardListFromJSON(name string, input map[string]interface{}) *ForwardList {
	fl := &ForwardList{
		head: nil,
	}

	if forwardlists, ok := input["forwardlists"].(map[string]interface{}); ok {
		if listData, ok := forwardlists[name].(map[string]interface{}); ok {
			if elements, ok := listData["elements"].([]interface{}); ok {
				first := true
				for _, element := range elements {
					if str, ok := element.(string); ok {
						if first {
							fl.CreateFL(str)
							first = false
						} else {
							fl.AddEnd(str)
						}
					}
				}
			}
		}
	}

	return fl
}

func (fl *ForwardList) CreateFL(keyBegin string) {
	fl.head = &Node{
		person: keyBegin,
		next:   nil,
	}
}

func (fl *ForwardList) AddBegin(key string) {
	newNode := &Node{
		person: key,
		next:   fl.head,
	}
	fl.head = newNode
}

func (fl *ForwardList) AddEnd(key string) {
	newNode := &Node{
		person: key,
		next:   nil,
	}

	if fl.head == nil {
		fl.head = newNode
		return
	}

	current := fl.head
	for current.next != nil {
		current = current.next
	}
	current.next = newNode
}

func (fl *ForwardList) Print() {
	fmt.Println("Happy friend")
	current := fl.head
	for current != nil {
		fmt.Print(current.person, " ")
		current = current.next
	}
	fmt.Println()
	fmt.Println()
}

func (fl *ForwardList) GetHead() (string, error) {
	if fl.head == nil {
		return "", errors.New("list is empty")
	}
	return fl.head.person, nil
}

func (fl *ForwardList) GetTail() (string, error) {
	if fl.head == nil {
		return "", errors.New("list is empty")
	}

	current := fl.head
	for current.next != nil {
		current = current.next
	}
	return current.person, nil
}

func (fl *ForwardList) GetLength() int {
	count := 0
	current := fl.head
	for current != nil {
		count++
		current = current.next
	}
	return count
}

func (fl *ForwardList) SearchNode(name string) bool {
	current := fl.head
	for current != nil {
		if current.person == name {
			return true
		}
		current = current.next
	}
	return false
}

func (fl *ForwardList) DeleteHead() {
	if fl.head == nil {
		return
	}

	newHead := fl.head.next
	fl.head = newHead
}

func (fl *ForwardList) DeleteTail() {
	if fl.head == nil {
		return
	}

	if fl.head.next == nil {
		fl.head = nil
		return
	}

	current := fl.head
	for current.next.next != nil {
		current = current.next
	}
	current.next = nil
}

func (fl *ForwardList) DeleteNode(name string) {
	if fl.head == nil {
		return
	}

	if fl.head.person == name {
		fl.DeleteHead()
		return
	}

	current := fl.head
	for current.next != nil && current.next.person != name {
		current = current.next
	}

	if current.next != nil && current.next.person == name {
		nodeToDelete := current.next
		current.next = nodeToDelete.next
		nodeToDelete = nil 
	}
}

func (fl *ForwardList) Delete() {
	current := fl.head
	for current != nil {
		next := current.next
		current = nil 
		current = next
	}
	fl.head = nil
}

func (fl *ForwardList) AddToEnd(value string) {
	newNode := &Node{
		person: value,
		next:   nil,
	}

	if fl.head == nil {
		fl.head = newNode
	} else {
		current := fl.head
		for current.next != nil {
			current = current.next
		}
		current.next = newNode
	}
}

func (fl *ForwardList) DeleteFront() {
	if fl.head == nil {
		fmt.Println("Error: list is empty")
		return
	}
	fl.head = fl.head.next
}

func (fl *ForwardList) DeleteEnd() {
	if fl.head == nil {
		fmt.Println("Error: list is empty")
		return
	}

	if fl.head.next == nil {
		fl.head = nil
		return
	}

	current := fl.head
	for current.next.next != nil {
		current = current.next
	}

	current.next = nil
}

func (fl *ForwardList) AddAfter(targetValue, newValue string) {
	if fl.head == nil {
		fmt.Println("Error: list is empty, cannot add after element")
		return
	}

	current := fl.head
	for current != nil {
		if current.person == targetValue {
			newNode := &Node{
				person: newValue,
				next:   current.next,
			}
			current.next = newNode
			return
		}
		current = current.next
	}

	fmt.Printf("Error: element '%s' not found in list\n", targetValue)
}

func (fl *ForwardList) AddBefore(targetValue, newValue string) {
	if fl.head == nil {
		fmt.Println("Error: list is empty, cannot add before element")
		return
	}

	if fl.head.person == targetValue {
		newNode := &Node{
			person: newValue,
			next:   fl.head,
		}
		fl.head = newNode
		return
	}

	current := fl.head
	for current.next != nil {
		if current.next.person == targetValue {
			newNode := &Node{
				person: newValue,
				next:   current.next,
			}
			current.next = newNode
			return
		}
		current = current.next
	}

	fmt.Printf("Error: element '%s' not found in list\n", targetValue)
}

func (fl *ForwardList) SerializeForwardList() []byte {
	if fl.head == nil {
		return nil
	}

	totalSize := 4 
	current := fl.head
	for current != nil {
		totalSize += 4 
		totalSize += len(current.person)
		current = current.next
	}

	buffer := make([]byte, totalSize)
	ptr := 0

	length := fl.GetLength()
	for i := 0; i < 4; i++ {
		buffer[ptr+i] = byte(length >> (i * 8))
	}
	ptr += 4

	current = fl.head
	for current != nil {
		strLen := len(current.person)
		for i := 0; i < 4; i++ {
			buffer[ptr+i] = byte(strLen >> (i * 8))
		}
		ptr += 4

		copy(buffer[ptr:], current.person)
		ptr += strLen

		current = current.next
	}

	return buffer
}

func (fl *ForwardList) DeserializeForwardList(data []byte) {
	fl.Delete()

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

	if length == 0 {
		return
	}

	if ptr+4 > end {
		return
	}

	strLen := 0
	for i := 0; i < 4; i++ {
		strLen |= int(data[ptr+i]) << (i * 8)
	}
	ptr += 4

	if ptr+strLen > end {
		return
	}

	first := string(data[ptr : ptr+strLen])
	ptr += strLen

	fl.CreateFL(first)

	for i := 1; i < length; i++ {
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
		fl.AddEnd(val)
	}
}

func (fl *ForwardList) ForwardListToJSON(name string, output map[string]interface{}) {
	if output["forwardlists"] == nil {
		output["forwardlists"] = make(map[string]interface{})
	}

	forwardlists := output["forwardlists"].(map[string]interface{})
	listData := make(map[string]interface{})
	listData["elements"] = make([]interface{}, 0)

	current := fl.head
	for current != nil {
		listData["elements"] = append(listData["elements"].([]interface{}), current.person)
		current = current.next
	}

	forwardlists[name] = listData
}