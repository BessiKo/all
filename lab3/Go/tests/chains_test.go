package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

func TestChainsHashTablePutContains(t *testing.T) {
	table := structures.NewSet(5)
	key := "apple"
	table.Put(key)
	if !table.Contains(key) {
		t.Errorf("Expected to contain %s", key)
	}
}

func TestChainsHashTableDuplicates(t *testing.T) {
	table := structures.NewSet(5)
	key := "apple"
	table.Put(key)
	table.Put(key)
	if table.Count != 1 {
		t.Errorf("Expected Count 1, got %d", table.Count)
	}
}

func TestChainsHashTableRemove(t *testing.T) {
	table := structures.NewSet(5)
	key := "apple"
	table.Put(key)
	if !table.Del(key) {
		t.Error("Expected Del to return true")
	}
	if table.Contains(key) {
		t.Errorf("Expected to not contain %s", key)
	}
	if table.Count != 0 {
		t.Errorf("Expected Count 0, got %d", table.Count)
	}
}

func TestChainsHashTableMultipleElements(t *testing.T) {
	table := structures.NewSet(5)
	table.Put("apple")
	table.Put("banana")
	table.Put("orange")
	if table.Count != 3 {
		t.Errorf("Expected Count 3, got %d", table.Count)
	}
	if !table.Contains("apple") {
		t.Error("Expected to contain apple")
	}
	if !table.Contains("banana") {
		t.Error("Expected to contain banana")
	}
	if !table.Contains("orange") {
		t.Error("Expected to contain orange")
	}
}

func TestChainsHashTableResize(t *testing.T) {
	table := structures.NewSet(3)
	table.Put("a")
	table.Put("b")
	table.Put("c")
	if table.Size <= 3 {
		t.Error("Expected Size to be greater than 3 after resize")
	}
	if !table.Contains("a") {
		t.Error("Expected to contain a")
	}
	if !table.Contains("b") {
		t.Error("Expected to contain b")
	}
	if !table.Contains("c") {
		t.Error("Expected to contain c")
	}
}

func TestChainsHashTableSerializeDeserialize(t *testing.T) {
	s := structures.NewSet(5)
	s.Put("apple")
	s.Put("banana")
	s.Put("orange")

	data := s.SerializeSet()
	if data == nil {
		t.Error("Expected non-nil data")
	}

	s2 := structures.NewSet(0)
	s2.DeserializeSet(data)

	if s2.Count != 3 {
		t.Errorf("Expected Count 3, got %d", s2.Count)
	}
	if !s2.Contains("apple") {
		t.Error("Expected to contain apple")
	}
	if !s2.Contains("banana") {
		t.Error("Expected to contain banana")
	}
	if !s2.Contains("orange") {
		t.Error("Expected to contain orange")
	}
}

func TestChainsHashTableEmptyBehaviors(t *testing.T) {
	s := structures.NewSet(0)
	if s.Contains("nope") {
		t.Error("Expected to not contain 'nope'")
	}
	if s.Del("nope") {
		t.Error("Expected Del to return false")
	}
	if s.Count != 0 {
		t.Errorf("Expected Count 0, got %d", s.Count)
	}
}

func TestChainsHashTableCollisionsInSingleBucket(t *testing.T) {
	s := structures.NewSet(1)
	s.Put("a")
	s.Put("b")
	s.Put("c")
	if s.Count != 3 {
		t.Errorf("Expected Count 3, got %d", s.Count)
	}
	if !s.Contains("a") {
		t.Error("Expected to contain a")
	}
	if !s.Contains("b") {
		t.Error("Expected to contain b")
	}
	if !s.Contains("c") {
		t.Error("Expected to contain c")
	}
}

func TestChainsHashTableSerializeDeserializeEmpty(t *testing.T) {
	s := structures.NewSet(0)
	data := s.SerializeSet()
	if data != nil {
		t.Error("Expected nil data for empty set")
	}

	s2 := structures.NewSet(0)
	s2.DeserializeSet(data)
	if s2.Count != 0 {
		t.Errorf("Expected Count 0, got %d", s2.Count)
	}
}

func TestChainsHashTableStressTestWithCollisions(t *testing.T) {
	s := structures.NewSet(2)
	for i := 0; i < 100; i++ {
		s.Put(string(rune((i % 3) + '0')))
	}
	if s.Count != 3 {
		t.Errorf("Expected Count 3, got %d", s.Count)
	}
	if s.Size <= 2 {
		t.Error("Expected Size to be greater than 2 after resize")
	}
	for i := 0; i < 3; i++ {
		if !s.Contains(string(rune(i + '0'))) {
			t.Errorf("Expected to contain %c", rune(i + '0'))
		}
	}
}

func TestSetJSONDuplicateHandling(t *testing.T) {
    set := structures.NewSet(10)
    set.Put("a")
    set.Put("b")
    set.Put("a") // дубликат
    set.Put("c")
    set.Put("b") // дубликат

    output := make(map[string]interface{})
    set.SetToJSON("dupSet", output)

    sets, ok := output["sets"].(map[string]interface{})
    if !ok {
        t.Fatal("Expected 'sets' to be a map")
    }
    
    dupSet, ok := sets["dupSet"].(map[string]interface{})
    if !ok {
        t.Fatal("Expected 'dupSet' to be a map")
    }
    
    elements, ok := dupSet["elements"].([]interface{})
    if !ok {
        t.Fatal("Expected 'elements' to be a slice")
    }
    
    countA, countB, countC := 0, 0, 0
    for _, elem := range elements {
        if str, ok := elem.(string); ok {
            if str == "a" {
                countA++
            } else if str == "b" {
                countB++
            } else if str == "c" {
                countC++
            }
        }
    }

    if countA != 1 {
        t.Errorf("Expected Count of 'a' to be 1, got %d", countA)
    }
    if countB != 1 {
        t.Errorf("Expected Count of 'b' to be 1, got %d", countB)
    }
    if countC != 1 {
        t.Errorf("Expected Count of 'c' to be 1, got %d", countC)
    }
}

func TestSetJSONEmptySet(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	set := structures.NewSetFromJSON("nonExistent", emptyJSON)

	if set.Contains("anything") {
		t.Error("Expected to not contain anything")
	}
}

func TestSetJSONLargeSet(t *testing.T) {
    const LARGE_SIZE = 50
    set := structures.NewSet(LARGE_SIZE)
    
    for i := 0; i < LARGE_SIZE; i++ {
        set.Put("set_elem_" + string(rune(i+'0')))
    }

    output := make(map[string]interface{})
    set.SetToJSON("largeSet", output)

    sets, ok := output["sets"].(map[string]interface{})
    if !ok {
        t.Fatal("Expected 'sets' to be a map")
    }
    
    largeSet, ok := sets["largeSet"].(map[string]interface{})
    if !ok {
        t.Fatal("Expected 'largeSet' to be a map")
    }
    
    elements, ok := largeSet["elements"].([]interface{})
    if !ok {
        t.Fatal("Expected 'elements' to be a slice")
    }
    
    if len(elements) < LARGE_SIZE {
        t.Errorf("Expected at least %d elements, got %d", LARGE_SIZE, len(elements))
    }
}

func TestChainsHashTableEmptyConstructor(t *testing.T) {
    table := structures.NewSet(0)
    if table.Count != 0 {
        t.Errorf("Expected count 0, got %d", table.Count)
    }
    if table.Size == 0 {
        t.Error("Expected default size to be set")
    }
}

func TestChainsHashTableFindNonExistent(t *testing.T) {
    table := structures.NewSet(5)
    if table.Contains("nonexistent") {
        t.Error("Expected to not find non-existent key")
    }
}

func TestChainsHashTableDeleteNonExistent(t *testing.T) {
    table := structures.NewSet(5)
    table.Put("test")
    if !table.Del("test") {
        t.Error("Expected Del to return true for existing key")
    }
    if table.Del("test") {
        t.Error("Expected Del to return false for deleted key")
    }
    if table.Del("nonexistent") {
        t.Error("Expected Del to return false for non-existent key")
    }
}

func TestChainsHashTablePrint(t *testing.T) {
    table := structures.NewSet(5)
    table.Put("test")
    table.Print() 
}

func TestChainsHashTableResizeEmpty(t *testing.T) {
    table := structures.NewSet(1)
    table.Resize(2) 
    if table.Size != 2 {
        t.Errorf("Expected size 2, got %d", table.Size)
    }
}

func TestSetJSONEmptyInput(t *testing.T) {
    emptyJSON := make(map[string]interface{})
    set := structures.NewSetFromJSON("nonExistent", emptyJSON)

    if set.Count != 0 {
        t.Errorf("Expected count 0, got %d", set.Count)
    }
    if set.Size != 10 { 
        t.Errorf("Expected size 10, got %d", set.Size)
    }
}

func TestSetJSONNonExistentSet(t *testing.T) {
    jsonStr := `{"sets":{"otherSet":{"elements":["a","b"]}}}`
    var testJSON map[string]interface{}
    err := json.Unmarshal([]byte(jsonStr), &testJSON)
    if err != nil {
        t.Fatalf("Failed to unmarshal JSON: %v", err)
    }

    set := structures.NewSetFromJSON("nonExistent", testJSON)

    if set.Count != 0 {
        t.Errorf("Expected count 0, got %d", set.Count)
    }
}

func TestChainsHashTableEmptyInput(t *testing.T) {
    emptyJSON := make(map[string]interface{})
    set := structures.NewSetFromJSON("nonExistent", emptyJSON)

    if set.Count != 0 {
        t.Errorf("Expected count 0, got %d", set.Count)
    }
    if set.Size != 10 {
        t.Errorf("Expected size 10, got %d", set.Size)
    }
}

func TestChainsHashTableNonExistentSet(t *testing.T) {
    jsonStr := `{"sets":{"otherSet":{"elements":["a","b"]}}}`
    var testJSON map[string]interface{}
    err := json.Unmarshal([]byte(jsonStr), &testJSON)
    if err != nil {
        t.Fatalf("Failed to unmarshal JSON: %v", err)
    }

    set := structures.NewSetFromJSON("nonExistent", testJSON)

    if set.Count != 0 {
        t.Errorf("Expected count 0, got %d", set.Count)
    }
}

func TestChainsHashTableEmptyElementsArray(t *testing.T) {
    jsonStr := `{"sets":{"testSet":{"elements":[]}}}` 
    var testJSON map[string]interface{}
    err := json.Unmarshal([]byte(jsonStr), &testJSON)
    if err != nil {
        t.Fatalf("Failed to unmarshal JSON: %v", err)
    }

    set := structures.NewSetFromJSON("testSet", testJSON)

    if set.Count != 0 {
        t.Errorf("Expected count 0 for empty elements array, got %d", set.Count)
    }
    if set.Size != 10 {
        t.Errorf("Expected size 10, got %d", set.Size)
    }
}