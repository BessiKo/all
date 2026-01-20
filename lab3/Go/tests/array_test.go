package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

// Тест конструктора массива
func TestArrayConstructor(t *testing.T) {
	arr := structures.NewArray(0)
	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}
	if !arr.IsHeadNull() {
		t.Error("Expected head to be null")
	}
}

// Тест получения длины массива
func TestArrayGetLength(t *testing.T) {
	arr := structures.NewArray(0)
	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}

	arr.AddToEnd("test1")
	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", arr.GetLength())
	}

	arr.AddToEnd("test2")
	if arr.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", arr.GetLength())
	}

	arr.DeleteIndex(0)
	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", arr.GetLength())
	}
}

// Тест добавления элементов в конец массива
func TestArrayAddToEnd(t *testing.T) {
	arr := structures.NewArray(0)

	arr.AddToEnd("first")
	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}

	arr.AddToEnd("second")
	arr.AddToEnd("third")
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "second" {
		t.Errorf("Expected 'second', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "third" {
		t.Errorf("Expected 'third', got %v", val)
	}
}

// Тест получения элементов по индексу
func TestArrayGetIndex(t *testing.T) {
	arr := structures.NewArray(0)

	arr.AddToEnd("first")
	arr.AddToEnd("second")
	arr.AddToEnd("third")

	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "second" {
		t.Errorf("Expected 'second', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "third" {
		t.Errorf("Expected 'third', got %v", val)
	}

	if _, err := arr.GetIndex(-1); err == nil {
		t.Error("Expected error for negative index")
	}
	if _, err := arr.GetIndex(3); err == nil {
		t.Error("Expected error for out of bounds index")
	}
}

// Тест замены элемента по индексу
func TestArrayReplaceIndex(t *testing.T) {
	arr := structures.NewArray(0)

	arr.AddToEnd("original")
	err := arr.ReplaceIndex("replaced", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val, err := arr.GetIndex(0); err != nil || val != "replaced" {
		t.Errorf("Expected 'replaced', got %v", val)
	}

	arr.AddToEnd("second")
	err = arr.ReplaceIndex("modified", 1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "modified" {
		t.Errorf("Expected 'modified', got %v", val)
	}

	if err := arr.ReplaceIndex("test", -1); err == nil {
		t.Error("Expected error for negative index")
	}
	if err := arr.ReplaceIndex("test", 2); err == nil {
		t.Error("Expected error for out of bounds index")
	}
}

// Тест вставки элемента по указанному индексу
func TestArrayAddIndex(t *testing.T) {
	arr := structures.NewArray(0)

	err := arr.AddIndex("middle", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "middle" {
		t.Errorf("Expected 'middle', got %v", val)
	}

	err = arr.AddIndex("first", 0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "middle" {
		t.Errorf("Expected 'middle', got %v", val)
	}

	err = arr.AddIndex("last", 2)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "middle" {
		t.Errorf("Expected 'middle', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "last" {
		t.Errorf("Expected 'last', got %v", val)
	}

	err = arr.AddIndex("new_middle", 1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 4 {
		t.Errorf("Expected length 4, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "new_middle" {
		t.Errorf("Expected 'new_middle', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "middle" {
		t.Errorf("Expected 'middle', got %v", val)
	}
	if val, err := arr.GetIndex(3); err != nil || val != "last" {
		t.Errorf("Expected 'last', got %v", val)
	}

	if err := arr.AddIndex("test", -1); err == nil {
		t.Error("Expected error for negative index")
	}
	if err := arr.AddIndex("test", 5); err == nil {
		t.Error("Expected error for out of bounds index")
	}
}

// Тест удаления элемента по индексу
func TestArrayDeleteIndex(t *testing.T) {
	arr := structures.NewArray(0)

	arr.AddToEnd("first")
	arr.AddToEnd("second")
	arr.AddToEnd("third")
	arr.AddToEnd("fourth")

	err := arr.DeleteIndex(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "first" {
		t.Errorf("Expected 'first', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "third" {
		t.Errorf("Expected 'third', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "fourth" {
		t.Errorf("Expected 'fourth', got %v", val)
	}

	err = arr.DeleteIndex(0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "third" {
		t.Errorf("Expected 'third', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "fourth" {
		t.Errorf("Expected 'fourth', got %v", val)
	}

	err = arr.DeleteIndex(1)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "third" {
		t.Errorf("Expected 'third', got %v", val)
	}

	err = arr.DeleteIndex(0)
	if err != nil {
		t.Errorf("Unexpected error: %v", err)
	}
	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}
	if !arr.IsHeadNull() {
		t.Error("Expected head to be null")
	}

	if err := arr.DeleteIndex(0); err == nil {
		t.Error("Expected error for out of bounds index")
	}

	arr.AddToEnd("test")
	if err := arr.DeleteIndex(-1); err == nil {
		t.Error("Expected error for negative index")
	}
	if err := arr.DeleteIndex(1); err == nil {
		t.Error("Expected error for out of bounds index")
	}
}

// Тест сериализации и десериализации пустого массива
func TestArraySerializeDeserializeEmpty(t *testing.T) {
	arr1 := structures.NewArray(0)
	data1 := arr1.SerializeArray()

	if data1 != nil {
		t.Error("Expected nil data for empty array")
	}
}

// Тест сериализации и десериализации массива с данными
func TestArraySerializeDeserializeWithData(t *testing.T) {
	arr1 := structures.NewArray(0)
	arr1.AddToEnd("Hello")
	arr1.AddToEnd("World")
	arr1.AddToEnd("Test Song")

	data2 := arr1.SerializeArray()
	if data2 == nil {
		t.Error("Expected non-nil data")
	}

	arr3 := structures.NewArray(0)
	arr3.DeserializeArray(data2)

	if arr3.GetLength() != 3 {
		t.Errorf("Expected length 3, got %d", arr3.GetLength())
	}
	if val, err := arr3.GetIndex(0); err != nil || val != "Hello" {
		t.Errorf("Expected 'Hello', got %v", val)
	}
	if val, err := arr3.GetIndex(1); err != nil || val != "World" {
		t.Errorf("Expected 'World', got %v", val)
	}
	if val, err := arr3.GetIndex(2); err != nil || val != "Test Song" {
		t.Errorf("Expected 'Test Song', got %v", val)
	}
}

// Интеграционный тест множественных операций с массивом
func TestArrayIntegration(t *testing.T) {
	arr := structures.NewArray(0)

	arr.AddToEnd("Start")
	arr.AddIndex("Real Start", 0)
	arr.AddToEnd("Middle")
	arr.AddIndex("Before End", arr.GetLength()-1)
	arr.AddToEnd("End")

	if arr.GetLength() != 5 {
		t.Errorf("Expected length 5, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "Real Start" {
		t.Errorf("Expected 'Real Start', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "Start" {
		t.Errorf("Expected 'Start', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "Before End" {
		t.Errorf("Expected 'Before End', got %v", val)
	}
	if val, err := arr.GetIndex(3); err != nil || val != "Middle" {
		t.Errorf("Expected 'Middle', got %v", val)
	}
	if val, err := arr.GetIndex(4); err != nil || val != "End" {
		t.Errorf("Expected 'End', got %v", val)
	}

	arr.ReplaceIndex("Modified Start", 1)
	arr.DeleteIndex(2)

	if arr.GetLength() != 4 {
		t.Errorf("Expected length 4, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "Real Start" {
		t.Errorf("Expected 'Real Start', got %v", val)
	}
	if val, err := arr.GetIndex(1); err != nil || val != "Modified Start" {
		t.Errorf("Expected 'Modified Start', got %v", val)
	}
	if val, err := arr.GetIndex(2); err != nil || val != "Middle" {
		t.Errorf("Expected 'Middle', got %v", val)
	}
	if val, err := arr.GetIndex(3); err != nil || val != "End" {
		t.Errorf("Expected 'End', got %v", val)
	}

	data := arr.SerializeArray()
	if data == nil {
		t.Error("Expected non-nil data")
	}

	newArr := structures.NewArray(0)
	newArr.DeserializeArray(data)

	if newArr.GetLength() != 4 {
		t.Errorf("Expected length 4, got %d", newArr.GetLength())
	}
	if val, err := newArr.GetIndex(0); err != nil || val != "Real Start" {
		t.Errorf("Expected 'Real Start', got %v", val)
	}
	if val, err := newArr.GetIndex(1); err != nil || val != "Modified Start" {
		t.Errorf("Expected 'Modified Start', got %v", val)
	}
	if val, err := newArr.GetIndex(2); err != nil || val != "Middle" {
		t.Errorf("Expected 'Middle', got %v", val)
	}
	if val, err := newArr.GetIndex(3); err != nil || val != "End" {
		t.Errorf("Expected 'End', got %v", val)
	}
}

// Тест работы с JSON форматом
func TestArrayJSON(t *testing.T) {
    jsonStr := `{"arrays":{"testArray":{"length":3,"elements":["apple","banana","cherry"]}}}`
    var testJSON map[string]interface{}
    err := json.Unmarshal([]byte(jsonStr), &testJSON)
    if err != nil {
        t.Fatalf("Failed to unmarshal JSON: %v", err)
    }

    arr := structures.NewArrayFromJSON("testArray", testJSON)

    if arr.GetLength() != 3 {
        t.Errorf("Expected length 3, got %d", arr.GetLength())
    }
    
    if val, err := arr.GetIndex(0); err != nil || val != "apple" {
        t.Errorf("Expected 'apple', got %v", val)
    }
    if val, err := arr.GetIndex(1); err != nil || val != "banana" {
        t.Errorf("Expected 'banana', got %v", val)
    }
    if val, err := arr.GetIndex(2); err != nil || val != "cherry" {
        t.Errorf("Expected 'cherry', got %v", val)
    }

    output := make(map[string]interface{})
    arr.ArrayToJSON("testArray", output)

    // Проверить, что length - это число (float64 или int)
    arrays := output["arrays"].(map[string]interface{})
    testArray := arrays["testArray"].(map[string]interface{})
    
    var length int
    switch v := testArray["length"].(type) {
    case float64:
        length = int(v)
    case int:
        length = v
    case int64:
        length = int(v)
    default:
        t.Fatalf("Expected 'length' to be a number, got %T", v)
    }
    
    if length != 3 {
        t.Errorf("Expected length 3, got %d", length)
    }
    
    elements := testArray["elements"].([]interface{})
    if len(elements) != 3 {
        t.Errorf("Expected 3 elements, got %d", len(elements))
    }
    if elements[0] != "apple" {
        t.Errorf("Expected 'apple', got %v", elements[0])
    }
    if elements[1] != "banana" {
        t.Errorf("Expected 'banana', got %v", elements[1])
    }
    if elements[2] != "cherry" {
        t.Errorf("Expected 'cherry', got %v", elements[2])
    }
}

// Тест создания массива из пустого JSON
func TestArrayEmptyJSON(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	arr := structures.NewArrayFromJSON("nonExistent", emptyJSON)

	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}
	if !arr.IsHeadNull() {
		t.Error("Expected head to be null")
	}
}

// Тест массива с одним элементом из JSON
func TestArraySingleElement(t *testing.T) {
	jsonStr := `{"arrays":{"singleArray":{"length":1,"elements":["onlyOne"]}}}`
	var singleJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &singleJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	arr := structures.NewArrayFromJSON("singleArray", singleJSON)

	if arr.GetLength() != 1 {
		t.Errorf("Expected length 1, got %d", arr.GetLength())
	}
	if val, err := arr.GetIndex(0); err != nil || val != "onlyOne" {
		t.Errorf("Expected 'onlyOne', got %v", val)
	}
}

// Тест большого массива из JSON
func TestArrayLargeArray(t *testing.T) {
	const LARGE_SIZE = 100
	largeJSON := make(map[string]interface{})
	arrData := make(map[string]interface{})
	arrData["length"] = float64(LARGE_SIZE)
	elements := make([]interface{}, 0)
	for i := 0; i < LARGE_SIZE; i++ {
		elements = append(elements, "elem_"+string(rune(i+'0')))
	}
	arrData["elements"] = elements
	arrs := make(map[string]interface{})
	arrs["largeArray"] = arrData
	largeJSON["arrays"] = arrs

	largeArr := structures.NewArrayFromJSON("largeArray", largeJSON)
	if largeArr.GetLength() != LARGE_SIZE {
		t.Errorf("Expected length %d, got %d", LARGE_SIZE, largeArr.GetLength())
	}

	output := make(map[string]interface{})
	largeArr.ArrayToJSON("largeArray", output)

	elementsCount := len(output["arrays"].(map[string]interface{})["largeArray"].(map[string]interface{})["elements"].([]interface{}))
	if elementsCount != LARGE_SIZE {
		t.Errorf("Expected %d elements, got %d", LARGE_SIZE, elementsCount)
	}
}

// Тест согласованности данных при полном цикле JSON преобразования
func TestArrayRoundTripConsistency(t *testing.T) {
	originalArr := structures.NewArray(0)
	originalArr.AddToEnd("one")
	originalArr.AddToEnd("two")
	originalArr.AddToEnd("three")

	output := make(map[string]interface{})
	originalArr.ArrayToJSON("test", output)

	restoredArr := structures.NewArrayFromJSON("test", output)

	if originalArr.GetLength() != restoredArr.GetLength() {
		t.Errorf("Length mismatch: original %d, restored %d", originalArr.GetLength(), restoredArr.GetLength())
	}

	for i := 0; i < originalArr.GetLength(); i++ {
		origVal, _ := originalArr.GetIndex(i)
		restVal, _ := restoredArr.GetIndex(i)
		if origVal != restVal {
			t.Errorf("Value mismatch at index %d: original %v, restored %v", i, origVal, restVal)
		}
	}
}

// Тест десериализации пустых данных
func TestArrayDeserializeEmptyData(t *testing.T) {
	arr := structures.NewArray(0)
	arr.DeserializeArray(nil)
	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}
}

// Тест создания массива из пустого JSON ввода
func TestArrayJSONEmptyInput(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	arr := structures.NewArrayFromJSON("none", emptyJSON)
	if arr.GetLength() != 0 {
		t.Errorf("Expected length 0, got %d", arr.GetLength())
	}
}

// Тест создания массива из валидных JSON данных
func TestArrayJSONValidData(t *testing.T) {
	jsonStr := `{"arrays":{"test":{"length":2,"elements":["a","b"]}}}`
	var validJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &validJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	arr := structures.NewArrayFromJSON("test", validJSON)
	if arr.GetLength() != 2 {
		t.Errorf("Expected length 2, got %d", arr.GetLength())
	}
}

// Тест удаления из пустого массива
func TestArrayDeleteIndexEmpty(t *testing.T) {
    arr := structures.NewArray(0)
    err := arr.DeleteIndex(0)
    if err == nil {
        t.Error("Expected error for deleting from empty array")
    }
}

// Тест вывода массива (визуальная проверка)
func TestArrayPrint(t *testing.T) {
    arr := structures.NewArray(0)
    arr.Print() // Печать пустого массива
    arr.AddToEnd("test")
    arr.Print() // Печать массива с одним элементом
}