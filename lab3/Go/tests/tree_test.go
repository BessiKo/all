package tests

import (
	"Go/structures"
	"testing"
    "fmt"
)

func TestRBTreeConstructor(t *testing.T) {
	tree := structures.NewRBTree()
	if tree.GetTreeSize() != 0 {
		t.Errorf("Expected tree size 0, got %d", tree.GetTreeSize())
	}
}

func TestRBTreeInsertValue(t *testing.T) {
	tree := structures.NewRBTree()

	tree.InsertValue(10)
	if tree.GetTreeSize() != 1 {
		t.Errorf("Expected tree size 1, got %d", tree.GetTreeSize())
	}
	if !tree.IsFind(10) {
		t.Error("Expected to find 10")
	}

	tree.InsertValue(5)
	if tree.GetTreeSize() != 2 {
		t.Errorf("Expected tree size 2, got %d", tree.GetTreeSize())
	}
	if !tree.IsFind(5) {
		t.Error("Expected to find 5")
	}

	tree.InsertValue(15)
	if tree.GetTreeSize() != 3 {
		t.Errorf("Expected tree size 3, got %d", tree.GetTreeSize())
	}
	if !tree.IsFind(15) {
		t.Error("Expected to find 15")
	}
}

func TestRBTreeDeleteValueSimple(t *testing.T) {
	tree := structures.NewRBTree()

	tree.DeleteValue(10)
	if tree.GetTreeSize() != 0 {
		t.Errorf("Expected tree size 0, got %d", tree.GetTreeSize())
	}

	tree.InsertValue(10)
	tree.DeleteValue(10)
	if tree.GetTreeSize() != 0 {
		t.Errorf("Expected tree size 0, got %d", tree.GetTreeSize())
	}
	if tree.IsFind(10) {
		t.Error("Expected not to find 10 after deletion")
	}

	tree.InsertValue(20)
	tree.DeleteValue(30)
	if tree.GetTreeSize() != 1 {
		t.Errorf("Expected tree size 1, got %d", tree.GetTreeSize())
	}
	if !tree.IsFind(20) {
		t.Error("Expected to find 20")
	}
}

func TestRBTreeDeleteValueBasic(t *testing.T) {
	tree := structures.NewRBTree()

	tree.InsertValue(50)
	tree.InsertValue(25)
	tree.InsertValue(75)

	initialSize := tree.GetTreeSize()

	tree.DeleteValue(25)
	if tree.GetTreeSize() != initialSize-1 {
		t.Errorf("Expected tree size %d, got %d", initialSize-1, tree.GetTreeSize())
	}
	if tree.IsFind(25) {
		t.Error("Expected not to find 25 after deletion")
	}
	if !tree.IsFind(50) {
		t.Error("Expected to find 50")
	}
	if !tree.IsFind(75) {
		t.Error("Expected to find 75")
	}

	tree.DeleteValue(75)
	if tree.GetTreeSize() != initialSize-2 {
		t.Errorf("Expected tree size %d, got %d", initialSize-2, tree.GetTreeSize())
	}
	if tree.IsFind(75) {
		t.Error("Expected not to find 75 after deletion")
	}
	if !tree.IsFind(50) {
		t.Error("Expected to find 50")
	}
}

func TestRBTreeIsFind(t *testing.T) {
	tree := structures.NewRBTree()

	if tree.IsFind(10) {
		t.Error("Expected not to find 10 in empty tree")
	}

	tree.InsertValue(10)
	if !tree.IsFind(10) {
		t.Error("Expected to find 10")
	}
	if tree.IsFind(5) {
		t.Error("Expected not to find 5")
	}

	tree.InsertValue(5)
	tree.InsertValue(15)
	if !tree.IsFind(5) {
		t.Error("Expected to find 5")
	}
	if !tree.IsFind(15) {
		t.Error("Expected to find 15")
	}
	if tree.IsFind(20) {
		t.Error("Expected not to find 20")
	}

	tree.DeleteValue(5)
	if tree.IsFind(5) {
		t.Error("Expected not to find 5 after deletion")
	}
}

func TestRBTreeMergeTrees(t *testing.T) {
	tree1 := structures.NewRBTree()
	tree1.InsertValue(10)
	tree1.InsertValue(5)
	tree1.InsertValue(15)

	tree2 := structures.NewRBTree()
	tree2.InsertValue(20)
	tree2.InsertValue(25)
	tree2.InsertValue(18)

	tree1.MergeTrees(tree2)

	if !tree1.IsFind(10) {
		t.Error("Expected to find 10")
	}
	if !tree1.IsFind(5) {
		t.Error("Expected to find 5")
	}
	if !tree1.IsFind(15) {
		t.Error("Expected to find 15")
	}
	if !tree1.IsFind(20) {
		t.Error("Expected to find 20")
	}
	if !tree1.IsFind(25) {
		t.Error("Expected to find 25")
	}
	if !tree1.IsFind(18) {
		t.Error("Expected to find 18")
	}
}

func TestRBTreeOrderedInsert(t *testing.T) {
	tree := structures.NewRBTree()

	for i := 1; i <= 5; i++ {
		tree.InsertValue(i)
	}

	if tree.GetTreeSize() != 5 {
		t.Errorf("Expected tree size 5, got %d", tree.GetTreeSize())
	}
	for i := 1; i <= 5; i++ {
		if !tree.IsFind(i) {
			t.Errorf("Expected to find %d", i)
		}
	}
}

func TestRBTreeEdgeCaseDeletionsSafe(t *testing.T) {
	tree := structures.NewRBTree()
	tree.InsertValue(50)
	tree.DeleteValue(50)
	if tree.GetTreeSize() != 0 {
		t.Errorf("Expected tree size 0, got %d", tree.GetTreeSize())
	}
	if tree.IsFind(50) {
		t.Error("Expected not to find 50 after deletion")
	}

	tree.InsertValue(50)
	tree.InsertValue(25)
	tree.DeleteValue(50)
	if tree.GetTreeSize() != 1 {
		t.Errorf("Expected tree size 1, got %d", tree.GetTreeSize())
	}
	if tree.IsFind(50) {
		t.Error("Expected not to find 50 after deletion")
	}
	if !tree.IsFind(25) {
		t.Error("Expected to find 25")
	}
}

func TestRBTreeJSONEmptyTree(t *testing.T) {
	emptyJSON := make(map[string]interface{})
	tree := structures.NewRBTreeFromJSON("nonExistent", emptyJSON)

	if tree.IsFind(1) {
		t.Error("Expected not to find 1 in empty tree")
	}
	if tree.GetTreeSize() != 0 {
		t.Errorf("Expected tree size 0, got %d", tree.GetTreeSize())
	}
}

func TestRBTreeRotateLeft(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(10)
    tree.InsertValue(20)
    tree.InsertValue(30) 
    
    if !tree.IsFind(10) || !tree.IsFind(20) || !tree.IsFind(30) {
        t.Error("Expected all values to be present after rotations")
    }
    if tree.GetTreeSize() != 3 {
        t.Errorf("Expected tree size 3, got %d", tree.GetTreeSize())
    }
}

func TestRBTreeRotateRight(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(30)
    tree.InsertValue(20)
    tree.InsertValue(10) 
    
    if !tree.IsFind(10) || !tree.IsFind(20) || !tree.IsFind(30) {
        t.Error("Expected all values to be present after rotations")
    }
    if tree.GetTreeSize() != 3 {
        t.Errorf("Expected tree size 3, got %d", tree.GetTreeSize())
    }
}

func TestRBTreeFindRecursive(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    
    Root := tree.GetNodePtr(10)
    if Root == nil {
        t.Fatal("Root node not found")
    }
    
    foundNode := tree.Find(Root, 5)
    if foundNode == nil {
        t.Error("Expected to find node with value 5")
    } else if foundNode.Data != 5 {
        t.Errorf("Expected node with value 5, got %d", foundNode.Data)
    }
    
    defer func() {
        if r := recover(); r == nil {
            t.Error("Expected panic for non-existent node in Find")
        }
    }()
    
    tree.Find(Root, 100)
}

func TestRBTreeMergeHelper(t *testing.T) {
    tree1 := structures.NewRBTree()
    tree1.InsertValue(10)
    tree1.InsertValue(5)
    
    tree2 := structures.NewRBTree()
    tree2.InsertValue(15)
    tree2.InsertValue(12)
    
    tree1.MergeHelper(tree2.Root)
    
    expectedValues := []int{10, 5, 15, 12}
    for _, val := range expectedValues {
        if !tree1.IsFind(val) {
            t.Errorf("Expected to find value %d after merge", val)
        }
    }
}

func TestRBTreePreorderInorderPostorder(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    tree.InsertValue(3)
    tree.InsertValue(7)
    
    tree.PreoderPrintPublic() 
    tree.InorderPrintPublic() 
    tree.PostorderPrintPublic() 
}

func TestRBTreeFixDeleteRBTreeDoubleBlack(t *testing.T) {
    tree := structures.NewRBTree()
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    tree.InsertValue(3) 
    tree.InsertValue(7) 
    tree.DeleteValue(3)
    
    remainingValues := []int{10, 5, 15, 7}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
    if tree.GetTreeSize() != len(remainingValues) {
        t.Errorf("Expected tree size %d, got %d", len(remainingValues), tree.GetTreeSize())
    }
}

func TestRBTreeFixDeleteRBTreeRoot(t *testing.T) {
    tree := structures.NewRBTree()
    
    tree.InsertValue(10)
    
    tree.DeleteValue(10)
    
    if tree.GetTreeSize() != 0 {
        t.Errorf("Expected tree size 0 after deleting Root, got %d", tree.GetTreeSize())
    }
    if tree.IsFind(10) {
        t.Error("Expected not to find Root value after deletion")
    }
}

func TestRBTreeFixDeleteRBTreeNilParent(t *testing.T) {
    tree := structures.NewRBTree()
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    
    tree.DeleteValue(5)
    tree.DeleteValue(15)
    tree.DeleteValue(10)
    
    if tree.GetTreeSize() != 0 {
        t.Errorf("Expected tree size 0 after deleting all nodes, got %d", tree.GetTreeSize())
    }
}

func TestRBTreeEmptyTreeOperations(t *testing.T) {
    tree := structures.NewRBTree()
    
    if tree.GetTreeSize() != 0 {
        t.Errorf("Expected size 0 for empty tree, got %d", tree.GetTreeSize())
    }
    
    if tree.IsFind(10) {
        t.Error("Expected not to find any value in empty tree")
    }
    
    tree.DeleteValue(10) 
    tree.MergeTrees(structures.NewRBTree()) 
    
    node := tree.GetNodePtr(10)
    if node != nil {
        t.Error("Expected nil node for non-existent value in empty tree")
    }
}

func TestRBTreeRotateLeftRight(t *testing.T) {
    tree := structures.NewRBTree()
    tree.RotateLeft(nil)
    tree.RotateRight(nil)
    
    tree.InsertValue(10)
    Root := tree.GetNodePtr(10)
    tree.RotateLeft(Root) 
    tree.RotateRight(Root)
    
    tree.InsertValue(20)
    tree.RotateLeft(tree.Root) 
    tree.RotateRight(tree.Root)
}

func TestRBTreeFixInsertRBTree(t *testing.T) {
    tree := structures.NewRBTree()
    
    values := []int{10, 5, 15, 3, 7, 12, 20, 1, 4, 6, 8, 11, 13, 17, 25}
    for _, val := range values {
        tree.InsertValue(val)
    }
    
    for _, val := range values {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after insertions", val)
        }
    }
    if tree.GetTreeSize() != len(values) {
        t.Errorf("Expected tree size %d, got %d", len(values), tree.GetTreeSize())
    }
}

func TestRBTreeFixDeleteRBTree(t *testing.T) {
    tree := structures.NewRBTree()
    values := []int{10, 5, 15, 3, 7, 12, 20}
    for _, val := range values {
        tree.InsertValue(val)
    }
    tree.DeleteValue(3) 
    tree.DeleteValue(7) 
    
    remainingValues := []int{10, 5, 12, 15, 20}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
    if tree.GetTreeSize() != len(remainingValues) {
        t.Errorf("Expected tree size %d, got %d", len(remainingValues), tree.GetTreeSize())
    }
}

func TestRBTreeFindNode(t *testing.T) {
    tree := structures.NewRBTree()
    node := tree.FindNode(10)
    if node != nil {
        t.Error("Expected nil for non-existent node in empty tree")
    }
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    
    node = tree.FindNode(5)
    if node == nil || node.Data != 5 {
        t.Errorf("Expected node with value 5, got %v", node)
    }
    
    node = tree.FindNode(100)
    if node != nil {
        t.Error("Expected nil for non-existent node")
    }
}

func TestRBTreeFind(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    
    Root := tree.GetNodePtr(10)
    if Root == nil {
        t.Fatal("Root node not found")
    }
    
    node := tree.Find(Root, 5)
    if node == nil || node.Data != 5 {
        t.Errorf("Expected node with value 5, got %v", node)
    }
    
    defer func() {
        if r := recover(); r == nil {
            t.Error("Expected panic for non-existent node in Find")
        }
    }()
    
    tree.Find(Root, 100)
}

func TestRBTreeMinValueNode(t *testing.T) {
    tree := structures.NewRBTree()
    minNode := tree.MinValueNode(nil)
    if minNode != nil {
        t.Error("Expected nil for MinValueNode on nil")
    }
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    tree.InsertValue(3)
    
    minNode = tree.MinValueNode(tree.Root)
    if minNode == nil || minNode.Data != 3 {
        t.Errorf("Expected min value 3, got %v", minNode)
    }
}

func TestRBTreeTransplant(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    
    node10 := tree.GetNodePtr(10)
    node5 := tree.GetNodePtr(5)
    
    tree.Transplant(node10, node5)
    
    if tree.Root != node5 {
        t.Error("Expected Root to be node5 after transplant")
    }
}

func TestRBTreePrintMethods(t *testing.T) {
    tree := structures.NewRBTree()
    tree.PreoderPrintPublic()
    tree.InorderPrintPublic()
    tree.PostorderPrintPublic()
    tree.PrintWidth()
    tree.PrintTreePretty()
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    tree.InsertValue(3)
    tree.InsertValue(7)
    tree.InsertValue(12)
    tree.InsertValue(20)
    
    tree.PreoderPrintPublic()
    tree.InorderPrintPublic()
    tree.PostorderPrintPublic()
    tree.PrintWidth()
    tree.PrintTreePretty()
}

func TestRBTreeGetTreeSize(t *testing.T) {
    tree := structures.NewRBTree()
    if tree.GetTreeSize() != 0 {
        t.Errorf("Expected size 0 for empty tree, got %d", tree.GetTreeSize())
    }
    
    tree.InsertValue(10)
    if tree.GetTreeSize() != 1 {
        t.Errorf("Expected size 1, got %d", tree.GetTreeSize())
    }
    
    tree.InsertValue(5)
    tree.InsertValue(15)
    if tree.GetTreeSize() != 3 {
        t.Errorf("Expected size 3, got %d", tree.GetTreeSize())
    }
    
    tree.DeleteValue(5)
    if tree.GetTreeSize() != 2 {
        t.Errorf("Expected size 2 after deletion, got %d", tree.GetTreeSize())
    }
}

func TestRBTreeGetNodePtr(t *testing.T) {
    tree := structures.NewRBTree()
    node := tree.GetNodePtr(10)
    if node != nil {
        t.Error("Expected nil for non-existent node in empty tree")
    }
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    
    node = tree.GetNodePtr(5)
    if node == nil || node.Data != 5 {
        t.Errorf("Expected node with value 5, got %v", node)
    }
    
    node = tree.GetNodePtr(100)
    if node != nil {
        t.Error("Expected nil for non-existent node")
    }
}

func TestRBTreeTreeToJSON(t *testing.T) {
    tree := structures.NewRBTree()
    output := make(map[string]interface{})
    tree.TreeToJSON("emptyTree", output)
    
    elements, ok := output["trees"].(map[string]interface{})["emptyTree"].(map[string]interface{})["elements"].([]interface{})
    if !ok || len(elements) != 0 {
        t.Error("Expected empty elements array for empty tree")
    }
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.InsertValue(15)
    tree.InsertValue(3)
    tree.InsertValue(7)
    tree.InsertValue(12)
    tree.InsertValue(20)
    
    output = make(map[string]interface{})
    tree.TreeToJSON("testTree", output)
    
    elements, ok = output["trees"].(map[string]interface{})["testTree"].(map[string]interface{})["elements"].([]interface{})
    if !ok {
        t.Fatal("Expected elements array in JSON output")
    }
    
    if len(elements) != 7 {
        t.Errorf("Expected 7 elements, got %d", len(elements))
    }
}

func TestRBTreeGetColor(t *testing.T) {
    tree := structures.NewRBTree()
    color := tree.GetColor(nil)
    if color != structures.Black {
        t.Errorf("Expected Black color for nil node, got %v", color)
    }
    
    tree.InsertValue(10)
    node := tree.GetNodePtr(10)
    if node == nil {
        t.Fatal("Node not found")
    }
    
    color = tree.GetColor(node)
}

func TestRBTreeSetColor(t *testing.T) {
    tree := structures.NewRBTree()
    tree.SetColor(nil, structures.Red)
    
    tree.InsertValue(10)
    node := tree.GetNodePtr(10)
    if node == nil {
        t.Fatal("Node not found")
    }
    
    tree.SetColor(node, structures.Red)
    if node.Color != structures.Red {
        t.Error("Expected node color to be Red")
    }
}

func TestRBTreeFixDeleteRBTreeLeftCase1(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) 
    tree.InsertValue(10) 
    tree.InsertValue(30) 
    tree.InsertValue(25) 
    tree.InsertValue(35) 
    
    tree.DeleteValue(25)
    tree.DeleteValue(35)
    
    tree.DeleteValue(10)
    
    if !tree.IsFind(20) || !tree.IsFind(30) {
        t.Error("Expected remaining values to still be present")
    }
}

func TestRBTreeFixDeleteRBTreeLeftCase2(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) // корень
    tree.InsertValue(10) // x (удаляемый узел)
    tree.InsertValue(30) // w (брат x)
    tree.InsertValue(25) // w.Left (черный)
    tree.InsertValue(35) // w.Right (черный)
    
    tree.DeleteValue(10)
    
    remainingValues := []int{20, 30, 25, 35}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
}

func TestRBTreeFixDeleteRBTreeLeftCase3(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) // корень
    tree.InsertValue(10) // x (удаляемый узел)
    tree.InsertValue(30) // w (брат x)
    tree.InsertValue(25) // w.Left (красный) - для этой ветки
    tree.InsertValue(35) // w.Right (черный)
    
    tree.DeleteValue(10)
    
    remainingValues := []int{20, 30, 25, 35}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
}

func TestRBTreeFixDeleteRBTreeLeftCase4(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) // корень
    tree.InsertValue(10) // x (удаляемый узел)
    tree.InsertValue(30) // w (брат x)
    tree.InsertValue(25) // w.Left (черный)
    tree.InsertValue(35) // w.Right (красный)
    
    tree.DeleteValue(10)
    
    remainingValues := []int{20, 30, 25, 35}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
}

func TestRBTreeFixDeleteRBTreeRightCase1(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) // корень
    tree.InsertValue(10) // левый потомок
    tree.InsertValue(30) // правый потомок x
    tree.InsertValue(5)  // левый от 10
    tree.InsertValue(15) // правый от 10
    
    tree.DeleteValue(5)
    tree.DeleteValue(15)
    tree.InsertValue(25) // левый от 30
    tree.InsertValue(35) // правый от 30
    
    tree2 := structures.NewRBTree()
    tree2.InsertValue(10) // корень
    tree2.InsertValue(5)  // левый
    tree2.InsertValue(20) // правый (x)
    tree2.InsertValue(15) // левый от 20
    tree2.InsertValue(25) // правый от 20
    tree2.InsertValue(30) // правый от 25 (красный через вставку)
    
    tree2.InsertValue(35)
    
    tree2.DeleteValue(15) 
    tree2.DeleteValue(25) 
    if tree2.GetTreeSize() < 3 {
        t.Errorf("Tree size seems incorrect: %d", tree2.GetTreeSize())
    }
}

func TestRBTreeFixDeleteRBTreeRightCase2(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) // корень
    tree.InsertValue(10) // левый потомок (w)
    tree.InsertValue(30) // правый потомок (x - удаляемый)
    tree.InsertValue(5)  // левый от w
    tree.InsertValue(15) // правый от w
    
    tree.DeleteValue(30)
    
    remainingValues := []int{20, 10, 5, 15}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
}

func TestRBTreeFixDeleteRBTreeRightCase3(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20) // корень
    tree.InsertValue(10) // левый потомок (w)
    tree.InsertValue(30) // правый потомок (x - удаляемый)
    tree.InsertValue(5)  // левый от w (черный)
    tree.InsertValue(15) // правый от w (красный)
    
    tree.DeleteValue(30)
    
    remainingValues := []int{20, 10, 5, 15}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
}

func TestRBTreeFixDeleteRBTreeRightCase4(t *testing.T) {
    tree := structures.NewRBTree()
    tree.InsertValue(20)
    tree.InsertValue(10) 
    tree.InsertValue(30)
    tree.InsertValue(5) 
    tree.InsertValue(15) 
    
    tree.DeleteValue(30)
    
    remainingValues := []int{20, 10, 5, 15}
    for _, val := range remainingValues {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after deletion", val)
        }
    }
}

func TestRBTreeFixDeleteRBTreeNilW(t *testing.T) {
    tree := structures.NewRBTree()
    
    tree.InsertValue(10)
    tree.InsertValue(5)
    tree.DeleteValue(5)
    tree.DeleteValue(10)
    if tree.GetTreeSize() != 0 {
        t.Errorf("Expected size 0, got %d", tree.GetTreeSize())
    }
}

func TestRBTreeFixDeleteRBTreeNilWComplex(t *testing.T) {
    tree := structures.NewRBTree()
    values := []int{10, 5, 15, 3, 7, 12, 20, 2, 4, 6, 8, 11, 13, 18, 25}
    for _, v := range values {
        tree.InsertValue(v)
    }
    
    for _, v := range []int{2, 4, 11, 13, 18, 25} {
        tree.DeleteValue(v)
    }
    
    tree.DeleteValue(3)
    
    remaining := []int{10, 5, 15, 7, 12, 20, 6, 8}
    for _, val := range remaining {
        if !tree.IsFind(val) {
            t.Errorf("Expected to find value %d after complex deletions", val)
        }
    }
}

func NewTestNode(data int, color structures.Color, parent, left, right *structures.TNode) *structures.TNode {
	node := &structures.TNode{
		Data:   data,
		Color:  color,
		Parent: parent,
		Left:   left,
		Right:  right,
	}
	if left != nil {
		left.Parent = node
	}
	if right != nil {
		right.Parent = node
	}
	return node
}

func validateNodeColors(tree *structures.RBTree, node *structures.TNode) error {
	if node == nil {
		return nil
	}

	if node.Color == structures.Red {
		if node.Left != nil && node.Left.Color == structures.Red {
			return fmt.Errorf("красный узел %d имеет красного левого потомка %d", node.Data, node.Left.Data)
		}
		if node.Right != nil && node.Right.Color == structures.Red {
			return fmt.Errorf("красный узел %d имеет красного правого потомка %d", node.Data, node.Right.Data)
		}
	}

	if err := validateNodeColors(tree, node.Left); err != nil {
		return err
	}
	return validateNodeColors(tree, node.Right)
}

func setupLeftCaseTree(rootValue, xValue int, pColor structures.Color, wColor structures.Color) (*structures.RBTree, *structures.TNode, *structures.TNode) {
	wL := NewTestNode(15, structures.Black, nil, nil, nil)
	wR := NewTestNode(25, structures.Black, nil, nil, nil)

	w := NewTestNode(20, wColor, nil, wL, wR)

	x := NewTestNode(xValue, structures.Black, nil, nil, nil)

	p := NewTestNode(rootValue, pColor, nil, x, w)

	w.Parent = p
	x.Parent = p

	return &structures.RBTree{Root: p}, x, w
}

func setupRightCaseTree(rootValue, xValue int, pColor structures.Color, wColor structures.Color) (*structures.RBTree, *structures.TNode, *structures.TNode) {
	wL := NewTestNode(1, structures.Black, nil, nil, nil)
	wR := NewTestNode(8, structures.Black, nil, nil, nil)

	w := NewTestNode(5, wColor, nil, wL, wR)

	x := NewTestNode(xValue, structures.Black, nil, nil, nil)

	p := NewTestNode(rootValue, pColor, nil, w, x)

	w.Parent = p
	x.Parent = p

	return &structures.RBTree{Root: p}, x, w
}


func TestFixDelete_Case1_Left(t *testing.T) {
	tree, x, _ := setupLeftCaseTree(10, 5, structures.Black, structures.Red)

	tree.FixDeleteRBTree(x)

	if tree.Root.Data != 20 || tree.Root.Color != structures.Black {
		t.Errorf("Нарушение Case 1: Ожидался корень 20(B)")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 1: %v", err)
	}
}

func TestFixDelete_Case2_Left(t *testing.T) {
	tree, x, w := setupLeftCaseTree(10, 5, structures.Red, structures.Black)

	tree.FixDeleteRBTree(x)

	if w.Color != structures.Red {
		t.Errorf("Нарушение Case 2: Брат w (20) должен стать Красным")
	}
	if tree.Root.Color != structures.Black {
		t.Errorf("Нарушение Case 2: P (10) должен стать Черным")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 2: %v", err)
	}
}

func TestFixDelete_Case3_Left(t *testing.T) {
	tree, x, w := setupLeftCaseTree(10, 5, structures.Black, structures.Black)
	tree.SetColor(w.Left, structures.Red)

	tree.FixDeleteRBTree(x)

	if tree.Root.Data != 15 || tree.Root.Color != structures.Black {
		t.Errorf("Нарушение Case 3/4. Ожидался корень 15(B)")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 3: %v", err)
	}
}

func TestFixDelete_Case4_Left(t *testing.T) {
	tree, x, w := setupLeftCaseTree(10, 5, structures.Black, structures.Black)
	tree.SetColor(w.Right, structures.Red)

	tree.FixDeleteRBTree(x)

	if tree.Root.Data != 20 {
		t.Errorf("Нарушение Case 4. Ожидался корень 20")
	}
	if tree.Root.Right.Color != structures.Black {
		t.Errorf("Нарушение Case 4. w.R (25) должен быть Черным")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 4: %v", err)
	}
}


func TestFixDelete_Case5_Right(t *testing.T) {
	tree, x, _ := setupRightCaseTree(10, 15, structures.Black, structures.Red)

	tree.FixDeleteRBTree(x)

	if tree.Root.Data != 5 || tree.Root.Color != structures.Black {
		t.Errorf("Нарушение Case 5: Ожидался корень 5(B)")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 5: %v", err)
	}
}

func TestFixDelete_Case6_Right(t *testing.T) {
	tree, x, w := setupRightCaseTree(10, 15, structures.Red, structures.Black)

	tree.FixDeleteRBTree(x)

	if w.Color != structures.Red {
		t.Errorf("Нарушение Case 6: Брат w (5) должен стать Красным")
	}
	if tree.Root.Color != structures.Black {
		t.Errorf("Нарушение Case 6: P (10) должен стать Черным")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 6: %v", err)
	}
}

func TestFixDelete_Case7_Right(t *testing.T) {
	tree, x, w := setupRightCaseTree(10, 15, structures.Black, structures.Black)
	tree.SetColor(w.Right, structures.Red)

	tree.FixDeleteRBTree(x)

	if tree.Root.Data != 8 || tree.Root.Color != structures.Black {
		t.Errorf("Нарушение Case 7/8. Ожидался корень 8(B)")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 7: %v", err)
	}
}

func TestFixDelete_Case8_Right(t *testing.T) {
	tree, x, w := setupRightCaseTree(10, 15, structures.Black, structures.Black)
	tree.SetColor(w.Left, structures.Red)

	tree.FixDeleteRBTree(x)

	if tree.Root.Data != 5 {
		t.Errorf("Нарушение Case 8. Ожидался корень 5")
	}
	if tree.Root.Left.Color != structures.Black {
		t.Errorf("Нарушение Case 8. w.L (1) должен быть Черным")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Case 8: %v", err)
	}
}

func TestFixDelete_Boundary_Cascade(t *testing.T) {
	tree := structures.NewRBTree()
	
	n20 := NewTestNode(20, structures.Black, nil, nil, nil)
    n45 := NewTestNode(45, structures.Black, nil, nil, nil)
    n35 := NewTestNode(35, structures.Black, nil, nil, nil)
    
    n10 := NewTestNode(10, structures.Black, nil, nil, n20)
    n40 := NewTestNode(40, structures.Black, nil, n35, n45)
    
    n30 := NewTestNode(30, structures.Black, nil, n10, n40)
    tree.Root = n30

    x := NewTestNode(5, structures.Black, n10, nil, nil)
    n10.Left = x 
    
	tree.FixDeleteRBTree(x)
    n10.Left = nil 
    
	if n40.Color != structures.Red {
		t.Errorf("Ожидалось, что w3 (40) станет Красным после каскада")
	}
	if err := validateNodeColors(tree, tree.Root); err != nil {
		t.Errorf("Валидация нарушена после Cascade: %v", err)
	}
}