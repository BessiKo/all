package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

func TestOpenHashTablePutFind(t *testing.T) {
	table := structures.NewOpenSet(5)
	key := "apple"
	table.Put(key)
	if !table.Find(key) {
		t.Errorf("Expected to find %s", key)
	}
}

func TestOpenHashTableDuplicates(t *testing.T) {
	table := structures.NewOpenSet(5)
	key := "apple"
	table.Put(key)
	table.Put(key)
	if table.Count != 1 {
		t.Errorf("Expected Count 1, got %d", table.Count)
	}
}

func TestOpenHashTableRemove(t *testing.T) {
	table := structures.NewOpenSet(5)
	key := "apple"
	table.Put(key)
	if !table.Del(key) {
		t.Error("Expected Del to return true")
	}
	if table.Find(key) {
		t.Errorf("Expected not to find %s", key)
	}
	if table.Count != 0 {
		t.Errorf("Expected Count 0, got %d", table.Count)
	}
}

func TestOpenHashTableMultipleElements(t *testing.T) {
	table := structures.NewOpenSet(5)
	table.Put("apple")
	table.Put("banana")
	table.Put("orange")
	if table.Count != 3 {
		t.Errorf("Expected Count 3, got %d", table.Count)
	}
	if !table.Find("apple") {
		t.Error("Expected to find apple")
	}
	if !table.Find("banana") {
		t.Error("Expected to find banana")
	}
	if !table.Find("orange") {
		t.Error("Expected to find orange")
	}
}

func TestOpenHashTableResize(t *testing.T) {
	table := structures.NewOpenSet(3)
	table.Put("a")
	table.Put("b")
	table.Put("c")
	if table.Size <= 3 {
		t.Error("Expected Size to be greater than 3 after resize")
	}
	if !table.Find("a") {
		t.Error("Expected to find a")
	}
	if !table.Find("b") {
		t.Error("Expected to find b")
	}
	if !table.Find("c") {
		t.Error("Expected to find c")
	}
}

func TestOpenHashTableCollisions(t *testing.T) {
	table := structures.NewOpenSet(5)
	table.Put("abc")
	table.Put("bca")
	table.Put("cab")
	if table.Count != 3 {
		t.Errorf("Expected Count 3, got %d", table.Count)
	}
	if !table.Find("abc") {
		t.Error("Expected to find abc")
	}
	if !table.Find("bca") {
		t.Error("Expected to find bca")
	}
	if !table.Find("cab") {
		t.Error("Expected to find cab")
	}
}

func TestOpenHashTableSerializeDeserialize(t *testing.T) {
	s := structures.NewOpenSet(7)
	s.Put("one")
	s.Put("two")
	s.Put("three")

	data := s.SerializeOpenSet()
	if data == nil {
		t.Error("Expected non-nil data")
	}

	s2 := structures.NewOpenSet(0)
	s2.DeserializeOpenSet(data)

	if s2.Count != 3 {
		t.Errorf("Expected Count 3, got %d", s2.Count)
	}
	if !s2.Find("one") {
		t.Error("Expected to find one")
	}
	if !s2.Find("two") {
		t.Error("Expected to find two")
	}
	if !s2.Find("three") {
		t.Error("Expected to find three")
	}
}

func TestOpenHashTableEmptyAndDeleteNonExisting(t *testing.T) {
	s := structures.NewOpenSet(0)
	if s.Find("missing") {
		t.Error("Expected not to find 'missing'")
	}
	if s.Del("missing") {
		t.Error("Expected Del to return false for non-existing element")
	}
	if s.Count != 0 {
		t.Errorf("Expected Count 0, got %d", s.Count)
	}
}

func TestOpenHashTableProbingCollisionsSmallTable(t *testing.T) {
	s := structures.NewOpenSet(1)
	s.Put("alpha")
	s.Put("beta")
	s.Put("gamma")
	if s.Count != 3 {
		t.Errorf("Expected Count 3, got %d", s.Count)
	}
	if !s.Find("alpha") {
		t.Error("Expected to find alpha")
	}
	if !s.Find("beta") {
		t.Error("Expected to find beta")
	}
	if !s.Find("gamma") {
		t.Error("Expected to find gamma")
	}
}

func TestOpenHashTableSerializeDeserializeEmpty(t *testing.T) {
	s := structures.NewOpenSet(0)
	data := s.SerializeOpenSet()
	if data != nil {
		t.Error("Expected nil data for empty set")
	}

	s2 := structures.NewOpenSet(0)
	s2.DeserializeOpenSet(data)
	if s2.Count != 0 {
		t.Errorf("Expected Count 0, got %d", s2.Count)
	}
}

func TestOpenHashTableDeletedSlotProbing(t *testing.T) {
	s := structures.NewOpenSet(5)
	s.Put("first")
	s.Put("second")
	s.Del("first")
	s.Put("third")
	if !s.Find("second") {
		t.Error("Expected to find second")
	}
	if !s.Find("third") {
		t.Error("Expected to find third")
	}
	if s.Find("first") {
		t.Error("Expected not to find first")
	}
	if s.Count != 2 {
		t.Errorf("Expected Count 2, got %d", s.Count)
	}
}

func TestOpenHashTableResizeWithDeletedSlots(t *testing.T) {
	s := structures.NewOpenSet(3)
	s.Put("a")
	s.Put("b")
	s.Del("a")
	s.Put("c")
	s.Put("d")
	if s.Size <= 3 {
		t.Error("Expected Size to be greater than 3 after resize")
	}
	if s.Find("a") {
		t.Error("Expected not to find a")
	}
	if !s.Find("b") {
		t.Error("Expected to find b")
	}
	if !s.Find("c") {
		t.Error("Expected to find c")
	}
	if !s.Find("d") {
		t.Error("Expected to find d")
	}
}

func TestOpenSetJSONBasicSerialization(t *testing.T) {
	jsonStr := `{"opensets":{"testOpenSet":{"elements":["value1","value2","value3"]}}}`
	var testJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &testJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	openSet := structures.NewOpenSetFromJSON("testOpenSet", testJSON)

	if !openSet.Find("value1") {
		t.Error("Expected to find value1")
	}
	if !openSet.Find("value2") {
		t.Error("Expected to find value2")
	}
	if !openSet.Find("value3") {
		t.Error("Expected to find value3")
	}
	if openSet.Find("value4") {
		t.Error("Expected not to find value4")
	}

	output := make(map[string]interface{})
	openSet.OpenSetToJSON("testOpenSet", output)

	opensets, ok := output["opensets"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'opensets' to be a map")
	}
	
	testOpenSet, ok := opensets["testOpenSet"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'testOpenSet' to be a map")
	}
	
	elements, ok := testOpenSet["elements"].([]interface{})
	if !ok {
		t.Fatal("Expected 'elements' to be a slice")
	}
	
	found1, found2, found3 := false, false, false
	for _, elem := range elements {
		if str, ok := elem.(string); ok {
			if str == "value1" {
				found1 = true
			} else if str == "value2" {
				found2 = true
			} else if str == "value3" {
				found3 = true
			}
		}
	}

	if !found1 {
		t.Error("Expected to find value1")
	}
	if !found2 {
		t.Error("Expected to find value2")
	}
	if !found3 {
		t.Error("Expected to find value3")
	}
}

func TestOpenSetJSONEmptySet(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	openSet := structures.NewOpenSetFromJSON("nonExistent", emptyJSON)

	if openSet.Find("anything") {
		t.Error("Expected not to find anything")
	}
}

func TestOpenSetJSONDeleteOperations(t *testing.T) {
	openSet := structures.NewOpenSet(10)
	openSet.Put("one")
	openSet.Put("two")
	openSet.Put("three")

	if !openSet.Del("two") {
		t.Error("Expected Del to return true")
	}
	if openSet.Find("two") {
		t.Error("Expected not to find 'two' after deletion")
	}

	output := make(map[string]interface{})
	openSet.OpenSetToJSON("testSet", output)

	opensets, ok := output["opensets"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'opensets' to be a map")
	}
	
	testSet, ok := opensets["testSet"].(map[string]interface{})
	if !ok {
		t.Fatal("Expected 'testSet' to be a map")
	}
	
	elements, ok := testSet["elements"].([]interface{})
	if !ok {
		t.Fatal("Expected 'elements' to be a slice")
	}
	
	foundOne, foundThree, foundTwo := false, false, false
	for _, elem := range elements {
		if str, ok := elem.(string); ok {
			if str == "one" {
				foundOne = true
			} else if str == "three" {
				foundThree = true
			} else if str == "two" {
				foundTwo = true
			}
		}
	}

	if !foundOne {
		t.Error("Expected to find 'one'")
	}
	if !foundThree {
		t.Error("Expected to find 'three'")
	}
	if foundTwo {
		t.Error("Expected not to find 'two'")
	}
}

func TestOpenSetEmptyConstructor(t *testing.T) {
    s := structures.NewOpenSet(0)
    if s.Count != 0 {
        t.Errorf("Expected count 0, got %d", s.Count)
    }
    if s.Size == 0 {
        t.Error("Expected default size to be set")
    }
}

func TestOpenSetFindNonExistent(t *testing.T) {
    s := structures.NewOpenSet(5)
    if s.Find("nonexistent") {
        t.Error("Expected to not find non-existent key")
    }
}

func TestOpenSetDelNonExistent(t *testing.T) {
    s := structures.NewOpenSet(5)
    if s.Del("nonexistent") {
        t.Error("Expected Del to return false for non-existent key")
    }
}

func TestOpenSetPrint(t *testing.T) {
    s := structures.NewOpenSet(5)
    s.Put("test")
    s.Print() 
}