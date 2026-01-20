package structures

import (
	"errors"
	"fmt"
)

type QNode struct {
	film string
	next *QNode
}

type Queue struct {
	head *QNode
	tail *QNode
}

func NewQueue() *Queue {
	return &Queue{
		head: nil,
		tail: nil,
	}
}

func NewQueueFromJSON(name string, input map[string]interface{}) *Queue {
	q := &Queue{
		head: nil,
		tail: nil,
	}

	if queues, ok := input["queues"].(map[string]interface{}); ok {
		if queueData, ok := queues[name].(map[string]interface{}); ok {
			if elements, ok := queueData["elements"].([]interface{}); ok {
				for _, element := range elements {
					if str, ok := element.(string); ok {
						q.Push(str)
					}
				}
			}
		}
	}

	return q
}

func (q *Queue) CreateQNode(key string) *QNode {
	return &QNode{
		film: key,
		next: nil,
	}
}

func (q *Queue) Push(data string) {
	newNode := q.CreateQNode(data)
	if q.tail != nil {
		q.tail.next = newNode
	}
	q.tail = newNode

	if q.head == nil {
		q.head = newNode
	}
}

func (q *Queue) Pop() {
	if q.head == nil {
		fmt.Println("Queue is empty")
		return
	}

	deleteNode := q.head
	q.head = deleteNode.next

	if q.head == nil {
		q.tail = nil
	}

	deleteNode = nil 
}

func (q *Queue) Print() {
	fmt.Println("Расписание кино")
	current := q.head
	for current != nil {
		fmt.Println(current.film)
		current = current.next
	}
	fmt.Println()
}

func (q *Queue) Front() (string, error) {
	if q.head == nil {
		return "", errors.New("queue is empty")
	}
	return q.head.film, nil
}

func (q *Queue) Length() int {
	count := 0
	current := q.head
	for current != nil {
		count++
		current = current.next
	}
	return count
}

func (q *Queue) DeleteQueue() {
	current := q.head
	for current != nil {
		next := current.next
		current = nil 
		current = next
	}
	q.head = nil
	q.tail = nil
}

func (q *Queue) SerializeQueue() []byte {
	if q.head == nil {
		return nil
	}

	totalSize := 4
	current := q.head
	for current != nil {
		totalSize += 4
		totalSize += len(current.film)
		current = current.next
	}

	buffer := make([]byte, totalSize)
	ptr := 0

	length := q.Length()
	for i := 0; i < 4; i++ {
		buffer[ptr+i] = byte(length >> (i * 8))
	}
	ptr += 4

	current = q.head
	for current != nil {
		strLen := len(current.film)
		for i := 0; i < 4; i++ {
			buffer[ptr+i] = byte(strLen >> (i * 8))
		}
		ptr += 4

		copy(buffer[ptr:], current.film)
		ptr += strLen

		current = current.next
	}

	return buffer
}

func (q *Queue) DeserializeQueue(data []byte) {
	q.DeleteQueue()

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
		q.Push(val)
	}
}

func (q *Queue) QueueToJSON(name string, output map[string]interface{}) {
	if output["queues"] == nil {
		output["queues"] = make(map[string]interface{})
	}

	queues := output["queues"].(map[string]interface{})
	queueData := make(map[string]interface{})
	queueData["elements"] = make([]interface{}, 0)

	current := q.head
	for current != nil {
		queueData["elements"] = append(queueData["elements"].([]interface{}), current.film)
		current = current.next
	}

	queues[name] = queueData
}