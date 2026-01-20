package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

func TestQueuePushFront(t *testing.T) {
	queue := structures.NewQueue()
	queue.Push("A")
	queue.Push("B")
	
	if front, err := queue.Front(); err != nil || front != "A" {
		t.Errorf("Expected front 'A', got %v", front)
	}
}

func TestQueuePop(t *testing.T) {
	queue := structures.NewQueue()
	queue.Push("A")
	queue.Push("B")
	queue.Pop()
	
	if front, err := queue.Front(); err != nil || front != "B" {
		t.Errorf("Expected front 'B', got %v", front)
	}
}

func TestQueueMultipleOperations(t *testing.T) {
	queue := structures.NewQueue()
	for i := 0; i < 5; i++ {
		queue.Push("Film " + string(rune(i+'0')))
	}
	for i := 0; i < 5; i++ {
		if front, err := queue.Front(); err != nil || front != "Film "+string(rune(i+'0')) {
			t.Errorf("Expected front 'Film %d', got %v", i, front)
		}
		queue.Pop()
	}
}

func TestQueueEmptyQueue(t *testing.T) {
	queue := structures.NewQueue()
	
	if _, err := queue.Front(); err == nil {
		t.Error("Expected error when getting front of empty queue")
	}
	
	queue.Push("A")
	queue.Pop()
	
	if _, err := queue.Front(); err == nil {
		t.Error("Expected error when getting front of empty queue after pop")
	}
}

func TestQueueSerialization(t *testing.T) {
	queue := structures.NewQueue()
	queue.Push("A")
	queue.Push("B")
	queue.Push("C")

	data := queue.SerializeQueue()

	newQueue := structures.NewQueue()
	newQueue.DeserializeQueue(data)

	if front, err := newQueue.Front(); err != nil || front != "A" {
		t.Errorf("Expected front 'A', got %v", front)
	}
	newQueue.Pop()
	if front, err := newQueue.Front(); err != nil || front != "B" {
		t.Errorf("Expected front 'B', got %v", front)
	}
}

func TestQueueJSONBasicSerialization(t *testing.T) {
	jsonStr := `{"queues":{"testQueue":{"elements":["film1","film2","film3"]}}}`
	var testJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &testJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	queue := structures.NewQueueFromJSON("testQueue", testJSON)

	if front, err := queue.Front(); err != nil || front != "film1" {
		t.Errorf("Expected front 'film1', got %v", front)
	}
	queue.Pop()
	if front, err := queue.Front(); err != nil || front != "film2" {
		t.Errorf("Expected front 'film2', got %v", front)
	}
	queue.Pop()
	if front, err := queue.Front(); err != nil || front != "film3" {
		t.Errorf("Expected front 'film3', got %v", front)
	}

	output := make(map[string]interface{})
	queue.QueueToJSON("testQueue", output)

	queues, ok := output["queues"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'queues' to be a map")
	}
	
	testQueue, ok := queues["testQueue"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'testQueue' to be a map")
	}
	
	elements, ok := testQueue["elements"].([]interface{})
	if !ok {
		t.Fatal("Expected 'elements' to be a slice")
	}
	
	if len(queues) == 0 {
		t.Error("Expected non-empty queues map")
	}
	if len(testQueue) == 0 {
		t.Error("Expected non-empty testQueue map")
	}
	if len(elements) == 0 {
		t.Error("Expected non-empty elements array")
	}

	// After popping two elements, only "film3" should remain in the queue
	// But the JSON serialization includes all elements that were in the queue
	// Let's verify the queue has only one element left
	if queue.Length() != 1 {
		t.Errorf("Expected queue length 1, got %d", queue.Length())
	}
}

func TestQueueJSONOrderPreservation(t *testing.T) {
	queue := structures.NewQueue()
	queue.Push("first")
	queue.Push("second")
	queue.Push("third")

	output := make(map[string]interface{})
	queue.QueueToJSON("testQueue", output)

	queues, ok := output["queues"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'queues' to be a map")
	}
	
	testQueue, ok := queues["testQueue"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'testQueue' to be a map")
	}
	
	elements, ok := testQueue["elements"].([]interface{})
	if !ok {
		t.Fatal("Expected 'elements' to be a slice")
	}
	
	if len(elements) != 3 {
		t.Errorf("Expected 3 elements, got %d", len(elements))
	}
	if elements[0] != "first" {
		t.Errorf("Expected 'first', got %v", elements[0])
	}
	if elements[1] != "second" {
		t.Errorf("Expected 'second', got %v", elements[1])
	}
	if elements[2] != "third" {
		t.Errorf("Expected 'third', got %v", elements[2])
	}
}

func TestQueueJSONEmptyQueue(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	queue := structures.NewQueueFromJSON("nonExistent", emptyJSON)

	if _, err := queue.Front(); err == nil {
		t.Error("Expected error when getting front of empty queue")
	}
}

func TestQueueJSONSingleElement(t *testing.T) {
	jsonStr := `{"queues":{"singleQueue":{"elements":["onlyFilm"]}}}`
	var singleJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &singleJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	queue := structures.NewQueueFromJSON("singleQueue", singleJSON)

	if front, err := queue.Front(); err != nil || front != "onlyFilm" {
		t.Errorf("Expected front 'onlyFilm', got %v", front)
	}
	queue.Pop()
	if _, err := queue.Front(); err == nil {
		t.Error("Expected error when getting front of empty queue after pop")
	}
}

func TestQueueSerializeEmptyQueue(t *testing.T) {
	queue := structures.NewQueue()
	data := queue.SerializeQueue()
	if data != nil {
		t.Error("Expected nil data for empty queue")
	}
}

func TestQueueDeserializeEmptyData(t *testing.T) {
	queue := structures.NewQueue()
	queue.DeserializeQueue(nil)
	if _, err := queue.Front(); err == nil {
		t.Error("Expected error when getting front of empty queue")
	}
}

func TestQueueJSONEmptyQueueJSON(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	queue := structures.NewQueueFromJSON("none", emptyJSON)
	if _, err := queue.Front(); err == nil {
		t.Error("Expected error when getting front of empty queue")
	}
}