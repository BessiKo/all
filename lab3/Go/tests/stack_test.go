package tests

import (
	"Go/structures"
	"encoding/json"
	"testing"
)

func TestStackPushPeek(t *testing.T) {
	stack := structures.NewStack()
	stack.Push("A")
	stack.Push("B")
	
	if peek, err := stack.Peek(); err != nil || peek != "B" {
		t.Errorf("Expected peek 'B', got %v", peek)
	}
}

func TestStackPop(t *testing.T) {
	stack := structures.NewStack()
	stack.Push("A")
	stack.Push("B")
	stack.Pop()
	
	if peek, err := stack.Peek(); err != nil || peek != "A" {
		t.Errorf("Expected peek 'A', got %v", peek)
	}
}

func TestStackMultipleOperations(t *testing.T) {
	stack := structures.NewStack()
	for i := 0; i < 5; i++ {
		stack.Push("Ingredient " + string(rune(i+'0')))
	}
	for i := 4; i >= 0; i-- {
		if peek, err := stack.Peek(); err != nil || peek != "Ingredient "+string(rune(i+'0')) {
			t.Errorf("Expected peek 'Ingredient %d', got %v", i, peek)
		}
		stack.Pop()
	}
}

func TestStackEmptyStack(t *testing.T) {
	stack := structures.NewStack()
	
	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack")
	}
	
	stack.Push("A")
	stack.Pop()
	
	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack after pop")
	}
}

func TestStackEatBurger(t *testing.T) {
	stack := structures.NewStack()
	stack.Push("A")
	stack.Push("B")
	stack.EatBurger()
	
	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack after EatBurger")
	}
}

func TestStackSerialization(t *testing.T) {
	stack := structures.NewStack()
	stack.Push("A")
	stack.Push("B")
	stack.Push("C")

	data := stack.SerializeStack()

	newStack := structures.NewStack()
	newStack.DeserializeStack(data)

	if peek, err := newStack.Peek(); err != nil || peek != "C" {
		t.Errorf("Expected peek 'C', got %v", peek)
	}
	newStack.Pop()
	if peek, err := newStack.Peek(); err != nil || peek != "B" {
		t.Errorf("Expected peek 'B', got %v", peek)
	}
}

func TestStackJSONEmptyStack(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	stack := structures.NewStackFromJSON("nonExistent", emptyJSON)

	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack")
	}
}

func TestStackJSONSingleElement(t *testing.T) {
	jsonStr := `{"stacks":{"singleStack":{"elements":["onlyIngredient"]}}}`
	var singleJSON map[string]interface{}
	err := json.Unmarshal([]byte(jsonStr), &singleJSON)
	if err != nil {
		t.Fatalf("Failed to unmarshal JSON: %v", err)
	}

	stack := structures.NewStackFromJSON("singleStack", singleJSON)

	if peek, err := stack.Peek(); err != nil || peek != "onlyIngredient" {
		t.Errorf("Expected peek 'onlyIngredient', got %v", peek)
	}
	stack.Pop()
	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack after pop")
	}
}

func TestStackSerializeEmptyStack(t *testing.T) {
	stack := structures.NewStack()
	data := stack.SerializeStack()
	if data != nil {
		t.Error("Expected nil data for empty stack")
	}
}

func TestStackDeserializeEmptyData(t *testing.T) {
	stack := structures.NewStack()
	stack.DeserializeStack(nil)
	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack")
	}
}

func TestStackJSONEmptyStackJSON(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	stack := structures.NewStackFromJSON("none", emptyJSON)
	if _, err := stack.Peek(); err == nil {
		t.Error("Expected error when peeking empty stack")
	}
}

func TestStackPrint(t *testing.T) {
	stack := structures.NewStack()
	stack.Push("A")
	stack.Push("B")
	stack.Push("C")

	stack.Print()
}

func TestCreateSNode(t *testing.T) {
	stack := structures.NewStack()
	node := stack.CreateSNode("test")
	if node.Ingredient != "test" {
		t.Error("Error while creating SNode")
	}
}

func TestStackStackToJSON(t *testing.T) {
    s := structures.NewStack()
    s.Push("bottom")
    s.Push("middle")
    s.Push("top")

    output := make(map[string]interface{})
    s.StackToJSON("testStack", output)

    stacks, ok := output["stacks"].(map[string]interface{})
    if !ok {
        t.Fatalf("Expected 'stacks' to be a map, got %T", output["stacks"])
    }

    testStack, ok := stacks["testStack"].(map[string]interface{})
    if !ok {
        t.Fatalf("Expected 'testStack' to be a map, got %T", stacks["testStack"])
    }

    elements, ok := testStack["elements"].([]interface{})
    if !ok {
        t.Fatalf("Expected 'elements' to be a slice, got %T", testStack["elements"])
    }

    expectedElements := []string{"bottom", "middle", "top"} 
    if len(elements) != len(expectedElements) {
        t.Errorf("Expected %d elements, got %d", len(expectedElements), len(elements))
    }

    for i, expected := range expectedElements {
        if elem, ok := elements[i].(string); ok {
            if elem != expected {
                t.Errorf("Element at index %d: expected '%s', got '%s'", i, expected, elem)
            }
        } else {
            t.Errorf("Element at index %d is not a string: %T", i, elements[i])
        }
    }
}

func TestStackStackToJSONEmpty(t *testing.T) {
    s := structures.NewStack()

    output := make(map[string]interface{})
    s.StackToJSON("emptyStack", output)

    stacks, ok := output["stacks"].(map[string]interface{})
    if !ok {
        t.Fatalf("Expected 'stacks' to be a map, got %T", output["stacks"])
    }

    emptyStack, ok := stacks["emptyStack"].(map[string]interface{})
    if !ok {
        t.Fatalf("Expected 'emptyStack' to be a map, got %T", stacks["emptyStack"])
    }

    elements, ok := emptyStack["elements"].([]interface{})
    if !ok {
        t.Fatalf("Expected 'elements' to be a slice, got %T", emptyStack["elements"])
    }

    if len(elements) != 0 {
        t.Errorf("Expected 0 elements for empty stack, got %d", len(elements))
    }
}