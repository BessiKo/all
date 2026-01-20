package structures

import (
	"errors"
	"fmt"
)

type Color int

const (
	Black Color = iota
	Red
)

type TNode struct {
	Data   int
	Color  Color
	Parent *TNode
	Left   *TNode
	Right  *TNode
}

type RBTree struct {
	Root *TNode
}

func NewRBTree() *RBTree {
	return &RBTree{
		Root: nil,
	}
}

func NewRBTreeFromJSON(name string, input map[string]interface{}) *RBTree {
	tree := &RBTree{
		Root: nil,
	}

	if trees, ok := input["trees"].(map[string]interface{}); ok {
		if treeData, ok := trees[name].(map[string]interface{}); ok {
			if elements, ok := treeData["elements"].([]interface{}); ok {
				for _, element := range elements {
					if num, ok := element.(float64); ok {
						tree.InsertValue(int(num))
					}
				}
			}
		}
	}

	return tree
}

func (tree *RBTree) GetColor(node *TNode) Color {
	if node == nil {
		return Black
	}
	return node.Color
}

func (tree *RBTree) SetColor(node *TNode, Color Color) {
	if node != nil {
		node.Color = Color
	}
}

func (tree *RBTree) RotateLeft(node *TNode) {
	if node == nil || node.Right == nil {
		return
	}
	rightChild := node.Right
	node.Right = rightChild.Left
	if rightChild.Left != nil {
		rightChild.Left.Parent = node
	}
	rightChild.Parent = node.Parent

	if node.Parent == nil {
		tree.Root = rightChild
	} else if node == node.Parent.Left {
		node.Parent.Left = rightChild
	} else {
		node.Parent.Right = rightChild
	}

	rightChild.Left = node
	node.Parent = rightChild
}

func (tree *RBTree) RotateRight(node *TNode) {
	if node == nil || node.Left == nil {
		return
	}
	leftChild := node.Left
	node.Left = leftChild.Right
	if leftChild.Right != nil {
		leftChild.Right.Parent = node
	}
	leftChild.Parent = node.Parent

	if node.Parent == nil {
		tree.Root = leftChild
	} else if node == node.Parent.Left {
		node.Parent.Left = leftChild
	} else {
		node.Parent.Right = leftChild
	}

	leftChild.Right = node
	node.Parent = leftChild
}

func (tree *RBTree) FixInsertRBTree(node *TNode) {
	for node != tree.Root && tree.GetColor(node) == Red && tree.GetColor(node.Parent) == Red {
		parent := node.Parent
		grandParent := parent.Parent

		if parent == grandParent.Left {
			uncle := grandParent.Right
			if tree.GetColor(uncle) == Red {
				tree.SetColor(parent, Black)
				tree.SetColor(uncle, Black)
				tree.SetColor(grandParent, Red)
				node = grandParent
			} else {
				if node == parent.Right {
					tree.RotateLeft(parent)
					node = parent
					parent = node.Parent
				}
				tree.RotateRight(grandParent)
				tmp := parent.Color
				parent.Color = grandParent.Color
				grandParent.Color = tmp
				node = parent
			}
		} else {
			uncle := grandParent.Left
			if tree.GetColor(uncle) == Red {
				tree.SetColor(parent, Black)
				tree.SetColor(uncle, Black)
				tree.SetColor(grandParent, Red)
				node = grandParent
			} else {
				if node == parent.Left {
					tree.RotateRight(parent)
					node = parent
					parent = node.Parent
				}
				tree.RotateLeft(grandParent)
				tmp := parent.Color
				parent.Color = grandParent.Color
				grandParent.Color = tmp
				node = parent
			}
		}
	}
	tree.SetColor(tree.Root, Black)
}

func (tree *RBTree) Transplant(u, v *TNode) {
	if u.Parent == nil {
		tree.Root = v
	} else if u == u.Parent.Left {
		u.Parent.Left = v
	} else {
		u.Parent.Right = v
	}
	if v != nil {
		v.Parent = u.Parent
	}
}

func (tree *RBTree) MinValueNode(node *TNode) *TNode {
	for node != nil && node.Left != nil {
		node = node.Left
	}
	return node
}

func (tree *RBTree) FindNode(data int) *TNode {
	current := tree.Root
	for current != nil {
		if data == current.Data {
			return current
		}
		if data < current.Data {
			current = current.Left
		} else {
			current = current.Right
		}
	}
	return nil
}

func (tree *RBTree) FixDeleteRBTree(x *TNode) {
	for x != tree.Root && x != nil && x.Parent != nil && tree.GetColor(x) == Black {
		if x == x.Parent.Left {
			w := x.Parent.Right
			if w == nil {
				x = x.Parent
				continue
			}
			if tree.GetColor(w) == Red {
				tree.SetColor(w, Black)
				tree.SetColor(x.Parent, Red)
				tree.RotateLeft(x.Parent)
				w = x.Parent.Right
				if w == nil {
					x = x.Parent
					continue
				}
			}
			if tree.GetColor(w.Left) == Black && tree.GetColor(w.Right) == Black {
				tree.SetColor(w, Red)
				x = x.Parent
			} else {
				if tree.GetColor(w.Right) == Black {
					tree.SetColor(w.Left, Black)
					tree.SetColor(w, Red)
					tree.RotateRight(w)
					w = x.Parent.Right
					if w == nil {
						x = x.Parent
						continue
					}
				}
				tree.SetColor(w, x.Parent.Color)
				tree.SetColor(x.Parent, Black)
				tree.SetColor(w.Right, Black)
				tree.RotateLeft(x.Parent)
				x = tree.Root
			}
		} else {
			w := x.Parent.Left
			if w == nil {
				x = x.Parent
				continue
			}
			if tree.GetColor(w) == Red {
				tree.SetColor(w, Black)
				tree.SetColor(x.Parent, Red)
				tree.RotateRight(x.Parent)
				w = x.Parent.Left
				if w == nil {
					x = x.Parent
					continue
				}
			}
			if tree.GetColor(w.Right) == Black && tree.GetColor(w.Left) == Black {
				tree.SetColor(w, Red)
				x = x.Parent
			} else {
				if tree.GetColor(w.Left) == Black {
					tree.SetColor(w.Right, Black)
					tree.SetColor(w, Red)
					tree.RotateLeft(w)
					w = x.Parent.Left
					if w == nil {
						x = x.Parent
						continue
					}
				}
				tree.SetColor(w, x.Parent.Color)
				tree.SetColor(x.Parent, Black)
				tree.SetColor(w.Left, Black)
				tree.RotateRight(x.Parent)
				x = tree.Root
			}
		}
	}
	if x != nil {
		tree.SetColor(x, Black)
	}
}

func (tree *RBTree) Find(node *TNode, data int) *TNode {
	if node == nil {
		panic(errors.New("Does not exist"))
	}
	if data == node.Data {
		return node
	}
	if data < node.Data {
		return tree.Find(node.Left, data)
	}
	return tree.Find(node.Right, data)
}

func (tree *RBTree) MergeHelper(sourceNode *TNode) {
	if sourceNode == nil {
		return
	}
	tree.InsertValue(sourceNode.Data)
	tree.MergeHelper(sourceNode.Left)
	tree.MergeHelper(sourceNode.Right)
}

func (tree *RBTree) PreoderPrint(node *TNode) {
	if node == nil {
		return
	}
	fmt.Print(node.Data, " ")
	tree.PreoderPrint(node.Left)
	tree.PreoderPrint(node.Right)
}

func (tree *RBTree) InorderPrint(node *TNode) {
	if node == nil {
		return
	}
	tree.InorderPrint(node.Left)
	fmt.Print(node.Data, " ")
	tree.InorderPrint(node.Right)
}

func (tree *RBTree) PostorderPrint(node *TNode) {
	if node == nil {
		return
	}
	tree.PostorderPrint(node.Left)
	tree.PostorderPrint(node.Right)
	fmt.Print(node.Data, " ")
}

func (tree *RBTree) FreeTree(node *TNode) {
	if node == nil {
		return
	}
	tree.FreeTree(node.Left)
	tree.FreeTree(node.Right)
	node = nil
}

func (tree *RBTree) InsertValue(value int) {
	node := &TNode{
		Data:   value,
		Color:  Red,
		Parent: nil,
		Left:   nil,
		Right:  nil,
	}
	
	if tree.Root == nil {
		tree.Root = node
		tree.SetColor(tree.Root, Black)
		return
	}

	current := tree.Root
	var parent *TNode
	for current != nil {
		parent = current
		if value < current.Data {
			current = current.Left
		} else {
			current = current.Right
		}
	}

	node.Parent = parent
	if parent == nil {
		tree.Root = node
	} else if value < parent.Data {
		parent.Left = node
	} else {
		parent.Right = node
	}

	tree.FixInsertRBTree(node)
}

func (tree *RBTree) DeleteValue(data int) {
	nodeToDelete := tree.FindNode(data)
	if nodeToDelete == nil {
		return
	}

	x := (*TNode)(nil)
	y := nodeToDelete
	yOriginalColor := y.Color

	if nodeToDelete.Left == nil {
		x = nodeToDelete.Right
		tree.Transplant(nodeToDelete, nodeToDelete.Right)
	} else if nodeToDelete.Right == nil {
		x = nodeToDelete.Left
		tree.Transplant(nodeToDelete, nodeToDelete.Left)
	} else {
		y = tree.MinValueNode(nodeToDelete.Right)
		yOriginalColor = y.Color
		x = y.Right

		if y.Parent == nodeToDelete {
			if x != nil {
				x.Parent = y
			}
		} else {
			tree.Transplant(y, y.Right)
			y.Right = nodeToDelete.Right
			y.Right.Parent = y
		}
		tree.Transplant(nodeToDelete, y)
		y.Left = nodeToDelete.Left
		y.Left.Parent = y
		y.Color = nodeToDelete.Color
	}

	nodeToDelete = nil

	if yOriginalColor == Black {
		tree.FixDeleteRBTree(x)
	}
}

func (tree *RBTree) IsFind(data int) bool {
	return tree.FindNode(data) != nil
}

func (tree *RBTree) MergeTrees(sourceTree *RBTree) {
	tree.MergeHelper(sourceTree.Root)
}

func (tree *RBTree) PreoderPrintPublic() {
	tree.PreoderPrint(tree.Root)
	fmt.Println()
}

func (tree *RBTree) InorderPrintPublic() {
	tree.InorderPrint(tree.Root)
	fmt.Println()
}

func (tree *RBTree) PostorderPrintPublic() {
	tree.PostorderPrint(tree.Root)
	fmt.Println()
}

func (tree *RBTree) PrintWidth() {
	if tree.Root == nil {
		fmt.Println("Дерево пустое")
		return
	}
	
	queue := make([]*TNode, 0)
	queue = append(queue, tree.Root)

	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]
		colorMark := "(ч) "
		if tree.GetColor(cur) == Red {
			colorMark = "(к) "
		}
		fmt.Print(cur.Data, colorMark)
		if cur.Left != nil {
			queue = append(queue, cur.Left)
		}
		if cur.Right != nil {
			queue = append(queue, cur.Right)
		}
	}
	fmt.Println()
}

func (tree *RBTree) PrintTreePretty() {
	tree.printTreePretty(tree.Root, "", false)
}

func (tree *RBTree) printTreePretty(node *TNode, prefix string, isLeft bool) {
	if node == nil {
		return
	}
	colorMark := "🔴"
	if tree.GetColor(node) == Black {
		colorMark = "⚫"
	}

	if node.Right != nil {
		tree.printTreePretty(node.Right, prefix+(map[bool]string{true: "│   ", false: "    "}[isLeft]), false)
	}

	fmt.Print(prefix)
	fmt.Print(map[bool]string{true: "└── ", false: "┌── "}[isLeft])
	fmt.Println(node.Data, colorMark)

	if node.Left != nil {
		tree.printTreePretty(node.Left, prefix+(map[bool]string{true: "    ", false: "│   "}[isLeft]), true)
	}
}

func (tree *RBTree) GetTreeSize() int {
	return tree.getTreeSize(tree.Root)
}

func (tree *RBTree) getTreeSize(node *TNode) int {
	if node == nil {
		return 0
	}
	return 1 + tree.getTreeSize(node.Left) + tree.getTreeSize(node.Right)
}

func (tree *RBTree) GetNodePtr(value int) *TNode {
	current := tree.Root
	for current != nil {
		if value == current.Data {
			return current
		}
		if value < current.Data {
			current = current.Left
		} else {
			current = current.Right
		}
	}
	return nil
}

func (tree *RBTree) TreeToJSON(name string, output map[string]interface{}) {
    if output["trees"] == nil {
        output["trees"] = make(map[string]interface{})
    }

    trees := output["trees"].(map[string]interface{})
    treeData := make(map[string]interface{})
    treeData["elements"] = make([]interface{}, 0)

    if tree.Root == nil {
        trees[name] = treeData
        return
    }

    queue := make([]*TNode, 0)
    queue = append(queue, tree.Root)

    for len(queue) > 0 {
        current := queue[0]
        queue = queue[1:]
        treeData["elements"] = append(treeData["elements"].([]interface{}), current.Data)

        if current.Left != nil {
            queue = append(queue, current.Left)
        }
        if current.Right != nil {
            queue = append(queue, current.Right)
        }
    }

    trees[name] = treeData
}