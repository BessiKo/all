package main

import (
	"fmt"
	"math"
)

type ANode struct {
	SongName string
}

type Array struct {
	Head []ANode
	Len  int
}

func createEmptyArray() *Array {
	return &Array{Head: nil, Len: 0}
}

func addToEnd(arr *Array, name string) {
	node := ANode{SongName: name}
	arr.Head = append(arr.Head, node)
	arr.Len++
}

type ArrayOfArrays struct {
	Arrays []*Array
	Count  int
}

func createArrayOfArrays() *ArrayOfArrays {
	return &ArrayOfArrays{Arrays: nil, Count: 0}
}

func addArrayToAll(all *ArrayOfArrays, arr *Array) {
	all.Arrays = append(all.Arrays, arr)
	all.Count++
}

func getAllArrays(arr *Array) *ArrayOfArrays {
	result := createArrayOfArrays()
	if arr == nil || arr.Len == 0 {
		addArrayToAll(result, createEmptyArray())
		return result
	}
	n := arr.Len
	for mask := 0; mask < int(math.Pow(2, float64(n))); mask++ {
		subarray := createEmptyArray()
		for i := 0; i < n; i++ {
			if mask&(1<<i) != 0 {
				addToEnd(subarray, arr.Head[i].SongName)
			}
		}
		addArrayToAll(result, subarray)
	}
	return result
}

func printAll(arr *Array) {
	if arr == nil {
		fmt.Println("Массив не существует")
		return
	}
	allSubarrays := getAllArrays(arr)
	fmt.Printf("Всего подмассивов: %d\n\n", allSubarrays.Count)
	for i, sub := range allSubarrays.Arrays {
		fmt.Printf("%d: {", i+1)
		for j, node := range sub.Head {
			fmt.Print(node.SongName)
			if j < len(sub.Head)-1 {
				fmt.Print(", ")
			}
		}
		fmt.Println("}")
	}
}

func main() {
	arr := createEmptyArray()
	addToEnd(arr, "x")
	addToEnd(arr, "y")
	addToEnd(arr, "y")
	for i, node := range arr.Head {
		fmt.Printf("%d) %s\n", i+1, node.SongName)
	}
	printAll(arr)
}
