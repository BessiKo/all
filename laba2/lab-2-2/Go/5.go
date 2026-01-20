package main

import (
	"fmt"
	"io/ioutil"
	"os"
	"sort"
)

type Node struct {
	S      string
	Omega  int
	Left   *Node
	Right  *Node
}

type Pair struct {
	First  *Node
	Second *Node
}

func findMins(nodes []*Node) Pair {
	if len(nodes) < 2 {
		return Pair{nil, nil}
	}
	firstIdx, secondIdx := 0, 1
	if nodes[secondIdx].Omega < nodes[firstIdx].Omega {
		firstIdx, secondIdx = secondIdx, firstIdx
	}
	for i := 2; i < len(nodes); i++ {
		if nodes[i].Omega < nodes[firstIdx].Omega {
			secondIdx = firstIdx
			firstIdx = i
		} else if nodes[i].Omega < nodes[secondIdx].Omega {
			secondIdx = i
		}
	}
	return Pair{nodes[firstIdx], nodes[secondIdx]}
}

func huffmanCodes(root *Node, codes map[byte]string, currentCode string) {
	if root == nil {
		return
	}
	if len(root.S) == 1 {
		codes[root.S[0]] = currentCode
		return
	}
	if root.Left != nil {
		huffmanCodes(root.Left, codes, currentCode+"0")
	}
	if root.Right != nil {
		huffmanCodes(root.Right, codes, currentCode+"1")
	}
}

func encodeString(input string, codes map[byte]string) string {
	result := ""
	for i := 0; i < len(input); i++ {
		result += codes[input[i]]
	}
	return result
}

func decodeString(encoded string, tree *Node) string {
	result := ""
	current := tree
	for i := 0; i < len(encoded); i++ {
		if encoded[i] == '0' {
			current = current.Left
		} else {
			current = current.Right
		}
		if current.Left == nil && current.Right == nil {
			result += current.S
			current = tree
		}
	}
	return result
}

func updateMap(w map[byte]int, tmp string) {
	for i := 0; i < len(tmp); i++ {
		w[tmp[i]]++
	}
}

func createTree(w map[byte]int) *Node {
	var nodes []*Node
	for k, v := range w {
		nodes = append(nodes, &Node{string(k), v, nil, nil})
	}
	for len(nodes) > 1 {
		sort.Slice(nodes, func(i, j int) bool { return nodes[i].Omega < nodes[j].Omega })
		min1, min2 := nodes[0], nodes[1]
		newRoot := &Node{min1.S + min2.S, min1.Omega + min2.Omega, min1, min2}
		nodes = append(nodes[2:], newRoot)
	}
	if len(nodes) > 0 {
		return nodes[0]
	}
	return &Node{"", 0, nil, nil}
}

func main() {
	if len(os.Args) < 2 {
		fmt.Println("Usage: go run 5_huffman.go <filename>")
		return
	}
	data, err := ioutil.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("Cannot open file:", os.Args[1])
		return
	}
	original := string(data)
	fmt.Println("Текст:", original)
	w := make(map[byte]int)
	updateMap(w, original)
	fmt.Println("Частоты:")
	for k, v := range w {
		fmt.Printf("%c %d\n", k, v)
	}
	tree := createTree(w)
	codes := make(map[byte]string)
	huffmanCodes(tree, codes, "")
	fmt.Println("Коды:")
	for k, v := range codes {
		fmt.Printf("%c %s\n", k, v)
	}
	encoded := encodeString(original, codes)
	fmt.Println("Зашифрованная строка:", encoded)
	decoded := decodeString(encoded, tree)
	fmt.Println("Расшифровали:", decoded)
}
