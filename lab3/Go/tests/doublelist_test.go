package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

func TestDoubleListCreateDL(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
	
	if Head, err := list.GetHead(); err != nil || Head != "A" {
		t.Errorf("Expected Head 'A', got %v", Head)
	}
	if Tail, err := list.GetTail(); err != nil || Tail != "A" {
		t.Errorf("Expected Tail 'A', got %v", Tail)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestDoubleListAddBegin(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("B")
	list.AddBegin("A")
	
	if Head, err := list.GetHead(); err != nil || Head != "A" {
		t.Errorf("Expected Head 'A', got %v", Head)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestDoubleListAddEnd(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
	list.AddEnd("B")
	
	if Tail, err := list.GetTail(); err != nil || Tail != "B" {
		t.Errorf("Expected Tail 'B', got %v", Tail)
	}
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
}

func TestDoubleListSearchNode(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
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

func TestDoubleListDeleteHead(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
	list.AddEnd("B")
	list.DeleteHead()
	
	if Head, err := list.GetHead(); err != nil || Head != "B" {
		t.Errorf("Expected Head 'B', got %v", Head)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestDoubleListDeleteTail(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
	list.AddEnd("B")
	list.DeleteTail()
	
	if Tail, err := list.GetTail(); err != nil || Tail != "A" {
		t.Errorf("Expected Tail 'A', got %v", Tail)
	}
	if list.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", list.GetLength())
	}
}

func TestDoubleListDeleteNode(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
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

func TestDoubleListAddAfter(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
	list.AddEnd("C")
	list.AddAfter("A", "B")
	
	if !list.SearchNode("B") {
		t.Error("Expected to find 'B'")
	}
	if list.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", list.GetLength())
	}
}

func TestDoubleListAddBefore(t *testing.T) {
    dl := structures.NewDoubleList()
    
    dl.AddBefore("target", "new")
    if dl.Head != nil {
        t.Errorf("Expected Head to be null after AddBefore on empty list")
    }
    
    dl.CreateDL("target")
    dl.AddBefore("target", "new_head")
    Head, err := dl.GetHead()
    if err != nil {
        t.Fatalf("GetHead failed: %v", err)
    }
    if Head != "new_head" {
        t.Errorf("Expected new_head as Head, got %s", Head)
    }
    
    dl.AddEnd("end")
    dl.AddBefore("end", "before_end")
    current, err := dl.GetHead()
    if err != nil {
        t.Fatalf("GetHead failed: %v", err)
    }
    if current != "new_head" {
        t.Fatalf("Expected new_head as first, got %s", current)
    }

    dl_temp := structures.NewDoubleList()
    dl_temp.CreateDL("A")
    dl_temp.AddEnd("B") 
    dl_temp.AddEnd("C")
    dl_temp.AddBefore("B", "NEW")
    current_node := dl_temp.Head
    if current_node.Street != "A" {
        t.Errorf("Expected A, got %s", current_node.Street)
    }
    current_node = current_node.Next
    if current_node.Street != "NEW" {
        t.Errorf("Expected NEW, got %s", current_node.Street)
    }
    current_node = current_node.Next
    if current_node.Street != "B" {
        t.Errorf("Expected B, got %s", current_node.Street)
    }
    current_node = current_node.Next
    if current_node.Street != "C" {
        t.Errorf("Expected C, got %s", current_node.Street)
    }
    
    dl.AddBefore("non_existent", "should_not_add")
    if dl.GetLength() != 4 {
        t.Errorf("Expected length 4 after adding non-existent, got %d", dl.GetLength())
    }
}

func TestDoubleListSerialization(t *testing.T) {
	list := structures.NewDoubleList()
	list.CreateDL("A")
	list.AddEnd("B")
	list.AddEnd("C")

	data := list.SerializeDoubleList()

	newList := structures.NewDoubleList()
	newList.DeserializeDoubleList(data)

	if newList.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", newList.GetLength())
	}
	if Head, err := newList.GetHead(); err != nil || Head != "A" {
		t.Errorf("Expected Head 'A', got %v", Head)
	}
	if Tail, err := newList.GetTail(); err != nil || Tail != "C" {
		t.Errorf("Expected Tail 'C', got %v", Tail)
	}
}

func TestDoubleListHeadTailExceptionsAndDeleteAll(t *testing.T) {
	empty := structures.NewDoubleList()
	
	if _, err := empty.GetHead(); err == nil {
		t.Error("Expected error when getting Head of empty list")
	}
	if _, err := empty.GetTail(); err == nil {
		t.Error("Expected error when getting Tail of empty list")
	}

	list := structures.NewDoubleList()
	list.CreateDL("A")
	list.AddEnd("B")
	if list.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", list.GetLength())
	}
	list.Delete()
	data := list.SerializeDoubleList()
	if data != nil {
		t.Error("Expected nil data after deleting all elements")
	}
	if list.GetLength() != 0 {
		t.Errorf("Expected length 0 after deleting all elements, got %d", list.GetLength())
	}
}

func TestDoubleListJSONBasicSerialization(t *testing.T) {
	jsonStr := `{"doublelists":{"testDoubleList":{"elements":["street1","street2","street3"]}}}`
	var testJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &testJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	dlist := structures.NewDoubleListFromJSON("testDoubleList", testJSON)

	if dlist.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", dlist.GetLength())
	}
	if Head, err := dlist.GetHead(); err != nil || Head != "street1" {
		t.Errorf("Expected Head 'street1', got %v", Head)
	}
	if Tail, err := dlist.GetTail(); err != nil || Tail != "street3" {
		t.Errorf("Expected Tail 'street3', got %v", Tail)
	}
	if !dlist.SearchNode("street2") {
		t.Error("Expected to find 'street2'")
	}

	output := make(map[string]interface{})
	dlist.DoubleListToJSON("testDoubleList", output)

	elements := output["doublelists"].(map[string]interface{})["testDoubleList"].(map[string]interface{})["elements"].([]interface{})
	if len(elements) != 3 {
		t.Errorf("Expected 3 elements, got %d", len(elements))
	}
	if elements[0] != "street1" {
		t.Errorf("Expected 'street1', got %v", elements[0])
	}
	if elements[1] != "street2" {
		t.Errorf("Expected 'street2', got %v", elements[1])
	}
	if elements[2] != "street3" {
		t.Errorf("Expected 'street3', got %v", elements[2])
	}
}

func TestDoubleListJSONEmptyList(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	dlist := structures.NewDoubleListFromJSON("nonExistent", emptyJSON)

	if dlist.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", dlist.GetLength())
	}
	if _, err := dlist.GetHead(); err == nil {
		t.Error("Expected error when getting Head of empty list")
	}
	if _, err := dlist.GetTail(); err == nil {
		t.Error("Expected error when getting Tail of empty list")
	}
}

func TestDoubleListJSONSingleElement(t *testing.T) {
	jsonStr := `{"doublelists":{"singleList":{"elements":["onlyStreet"]}}}`
	var singleJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &singleJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	dlist := structures.NewDoubleListFromJSON("singleList", singleJSON)

	if dlist.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", dlist.GetLength())
	}
	if Head, err := dlist.GetHead(); err != nil || Head != "onlyStreet" {
		t.Errorf("Expected Head 'onlyStreet', got %v", Head)
	}
	if Tail, err := dlist.GetTail(); err != nil || Tail != "onlyStreet" {
		t.Errorf("Expected Tail 'onlyStreet', got %v", Tail)
	}
}

func TestDoubleListJSONOrderPreservation(t *testing.T) {
	dlist := structures.NewDoubleList()
	dlist.CreateDL("first")
	dlist.AddEnd("second")
	dlist.AddEnd("third")

	output := make(map[string]interface{})
	dlist.DoubleListToJSON("testList", output)

	elements := output["doublelists"].(map[string]interface{})["testList"].(map[string]interface{})["elements"].([]interface{})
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

func TestDoubleListDeleteNonExistent(t *testing.T) {
    dl := structures.NewDoubleList()
    dl.CreateDL("A")
    dl.AddEnd("B")
    dl.DeleteNode("C") 
    if dl.GetLength() != 2 {
        t.Errorf("Expected length 2, got %d", dl.GetLength())
    }
}

func TestDoubleListDeleteHeadOnEmpty(t *testing.T) {
    dl := structures.NewDoubleList()
    dl.DeleteHead() 
}

func TestDoubleListDeleteTailOnEmpty(t *testing.T) {
    dl := structures.NewDoubleList()
    dl.DeleteTail() 
}

func TestDoubleListAddAfterNotFound(t *testing.T) {
    dl := structures.NewDoubleList()
    dl.CreateDL("A")
    dl.AddAfter("B", "C") 
}

func TestDoubleListAddBeforeNotFound(t *testing.T) {
    dl := structures.NewDoubleList()
    dl.CreateDL("A")
    dl.AddBefore("B", "C") 
}

func TestDoubleListPrintEmpty(t *testing.T) {
    dl := structures.NewDoubleList()
    dl.Print() 
}