package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

func TestForwardListCreateFL(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	
	if head, err := list.GetHead(); err != nil || head != "A" {
		t.Errorf("Expected head 'A', got %v", head)
	}
	if tail, err := list.GetTail(); err != nil || tail != "A" {
		t.Errorf("Expected tail 'A', got %v", tail)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestForwardListAddBegin(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("B")
	list.AddBegin("A")
	
	if head, err := list.GetHead(); err != nil || head != "A" {
		t.Errorf("Expected head 'A', got %v", head)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestForwardListAddEnd(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	
	if tail, err := list.GetTail(); err != nil || tail != "B" {
		t.Errorf("Expected tail 'B', got %v", tail)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestForwardListSearchNode(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	
	if !list.SearchNode("A") {
		t.Error("Expected to find 'A'")
	}
	if !list.SearchNode("B") {
		t.Error("Expected to find 'B'")
	}
	if list.SearchNode("C") {
		t.Error("Expected not to find 'C'")
	}
}

func TestForwardListDeleteHead(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.DeleteHead()
	
	if head, err := list.GetHead(); err != nil || head != "B" {
		t.Errorf("Expected head 'B', got %v", head)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestForwardListDeleteTail(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.DeleteTail()
	
	if tail, err := list.GetTail(); err != nil || tail != "A" {
		t.Errorf("Expected tail 'A', got %v", tail)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestForwardListDeleteNode(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.AddEnd("C")
	list.DeleteNode("B")
	
	if list.SearchNode("B") {
		t.Error("Expected not to find 'B'")
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestForwardListAddAfter(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("C")
	list.AddAfter("A", "B")
	
	if !list.SearchNode("B") {
		t.Error("Expected to find 'B'")
	}
	if list.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", list.GetLength())
	}
}

func TestForwardListAddBefore(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("B")
	list.AddBefore("B", "A")
	
	if head, err := list.GetHead(); err != nil || head != "A" {
		t.Errorf("Expected head 'A', got %v", head)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestForwardListSerialization(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.AddEnd("C")

	data := list.SerializeForwardList()

	newList := structures.NewForwardList()
	newList.DeserializeForwardList(data)

	if newList.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", newList.GetLength())
	}
	if head, err := newList.GetHead(); err != nil || head != "A" {
		t.Errorf("Expected head 'A', got %v", head)
	}
	if tail, err := newList.GetTail(); err != nil || tail != "C" {
		t.Errorf("Expected tail 'C', got %v", tail)
	}
}

func TestForwardListHeadTailExceptionsAndDeleteAll(t *testing.T) {
	empty := structures.NewForwardList()
	
	// In Go, we can't easily test for panic in the same way as C++
	// We'll check that the error is returned properly
	if _, err := empty.GetHead(); err == nil {
		t.Error("Expected error when getting head of empty list")
	}
	if _, err := empty.GetTail(); err == nil {
		t.Error("Expected error when getting tail of empty list")
	}

	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
	list.Delete()
	data := list.SerializeForwardList()
	if data != nil {
		t.Error("Expected nil data after deleting all elements")
	}
	if list.GetLength() != 0 {
		t.Errorf("Expected length 0 after deleting all elements, got %d", list.GetLength())
	}
}

func TestForwardListDeleteEndSingleElement(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("only")
	list.DeleteEnd()
	if list.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", list.GetLength())
	}
	if _, err := list.GetHead(); err == nil {
		t.Error("Expected error when getting head of empty list")
	}
}

func TestForwardListDeleteFrontNonEmpty(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.DeleteFront()
	if head, err := list.GetHead(); err != nil || head != "B" {
		t.Errorf("Expected head 'B', got %v", head)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestForwardListDeleteTailMultipleElements(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.AddEnd("C")
	list.DeleteTail()
	if tail, err := list.GetTail(); err != nil || tail != "B" {
		t.Errorf("Expected tail 'B', got %v", tail)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestForwardListDeleteTailSingleElement(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("solo")
	list.DeleteTail()
	if list.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", list.GetLength())
	}
	if _, err := list.GetHead(); err == nil {
		t.Error("Expected error when getting head of empty list")
	}
}

func TestForwardListDeleteEndMultipleElements(t *testing.T) {
	list := structures.NewForwardList()
	list.CreateFL("A")
	list.AddEnd("B")
	list.AddEnd("C")
	list.DeleteEnd()
	if tail, err := list.GetTail(); err != nil || tail != "B" {
		t.Errorf("Expected tail 'B', got %v", tail)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestForwardListJSONBasicSerialization(t *testing.T) {
	jsonStr := `{"forwardlists":{"testForwardList":{"elements":["person1","person2","person3"]}}}`
	var testJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &testJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	flist := structures.NewForwardListFromJSON("testForwardList", testJSON)

	if flist.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", flist.GetLength())
	}
	if head, err := flist.GetHead(); err != nil || head != "person1" {
		t.Errorf("Expected head 'person1', got %v", head)
	}
	if tail, err := flist.GetTail(); err != nil || tail != "person3" {
		t.Errorf("Expected tail 'person3', got %v", tail)
	}
	if !flist.SearchNode("person2") {
		t.Error("Expected to find 'person2'")
	}

	output := make(map[string]interface{})
	flist.ForwardListToJSON("testForwardList", output)

	elements := output["forwardlists"].(map[string]interface{})["testForwardList"].(map[string]interface{})["elements"].([]interface{})
	if len(elements) != 3 {
		t.Errorf("Expected 3 elements, got %d", len(elements))
	}
	if elements[0] != "person1" {
		t.Errorf("Expected 'person1', got %v", elements[0])
	}
	if elements[1] != "person2" {
		t.Errorf("Expected 'person2', got %v", elements[1])
	}
	if elements[2] != "person3" {
		t.Errorf("Expected 'person3', got %v", elements[2])
	}
}

func TestForwardListJSONEmptyList(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	flist := structures.NewForwardListFromJSON("nonExistent", emptyJSON)

	if flist.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", flist.GetLength())
	}
	if _, err := flist.GetHead(); err == nil {
		t.Error("Expected error when getting head of empty list")
	}
}

func TestForwardListJSONSingleElement(t *testing.T) {
	jsonStr := `{"forwardlists":{"singleList":{"elements":["onlyPerson"]}}}`
	var singleJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &singleJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	flist := structures.NewForwardListFromJSON("singleList", singleJSON)

	if flist.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", flist.GetLength())
	}
	if head, err := flist.GetHead(); err != nil || head != "onlyPerson" {
		t.Errorf("Expected head 'onlyPerson', got %v", head)
	}
	if tail, err := flist.GetTail(); err != nil || tail != "onlyPerson" {
		t.Errorf("Expected tail 'onlyPerson', got %v", tail)
	}
}

func TestForwardListJSONAddOperations(t *testing.T) {
	flist := structures.NewForwardList()
	flist.CreateFL("first")
	flist.AddEnd("second")
	flist.AddBegin("zero")

	output := make(map[string]interface{})
	flist.ForwardListToJSON("testList", output)

	elements := output["forwardlists"].(map[string]interface{})["testList"].(map[string]interface{})["elements"].([]interface{})
	if len(elements) != 3 {
		t.Errorf("Expected 3 elements, got %d", len(elements))
	}
	if elements[0] != "zero" {
		t.Errorf("Expected 'zero', got %v", elements[0])
	}
	if elements[1] != "first" {
		t.Errorf("Expected 'first', got %v", elements[1])
	}
	if elements[2] != "second" {
		t.Errorf("Expected 'second', got %v", elements[2])
	}
}

func TestForwardListDeleteFrontEmpty(t *testing.T) {
    fl := structures.NewForwardList()
    fl.DeleteFront() 
}

func TestForwardListDeleteEndEmpty(t *testing.T) {
    fl := structures.NewForwardList()
    fl.DeleteEnd() 
}

func TestForwardListAddAfterNotFound(t *testing.T) {
    fl := structures.NewForwardList()
    fl.CreateFL("A")
    fl.AddAfter("B", "C")
}

func TestForwardListAddBeforeNotFound(t *testing.T) {
    fl := structures.NewForwardList()
    fl.CreateFL("A")
    fl.AddBefore("B", "C")
}

func TestForwardListPrintEmpty(t *testing.T) {
    fl := structures.NewForwardList()
    fl.Print()
}