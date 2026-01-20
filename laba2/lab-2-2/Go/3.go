package main

import (
	"fmt"
	"sort"
)

type SlotState int

const (
	EMPTY SlotState = iota
	OCCUPIED
	DELETED
)

type ArrayInt struct {
	Head []int
	Len  int
}

func NewArrayInt(size int) *ArrayInt {
	return &ArrayInt{Head: make([]int, size), Len: size}
}

type SetInt struct {
	Table *ArrayInt
	State *ArrayInt
	Size  int
	Count int
}

func NewSetInt(size int) *SetInt {
	return &SetInt{
		Table: NewArrayInt(size),
		State: NewArrayInt(size),
		Size:  size,
		Count: 0,
	}
}

func (s *SetInt) Put(key int) {
	for i := 0; i < s.Size; i++ {
		if s.State.Head[i] == int(EMPTY) {
			s.Table.Head[i] = key
			s.State.Head[i] = int(OCCUPIED)
			s.Count++
			return
		}
	}
}

func (s *SetInt) Print() {
	for i := 0; i < s.Size; i++ {
		if s.State.Head[i] == int(OCCUPIED) {
			fmt.Printf("%d ", s.Table.Head[i])
		}
	}
	fmt.Println()
}

func sumOfSet(s *SetInt) int {
	sum := 0
	for i := 0; i < s.Size; i++ {
		if s.State.Head[i] == int(OCCUPIED) {
			sum += s.Table.Head[i]
		}
	}
	return sum
}

func getElements(s *SetInt) []int {
	var elems []int
	for i := 0; i < s.Size; i++ {
		if s.State.Head[i] == int(OCCUPIED) {
			elems = append(elems, s.Table.Head[i])
		}
	}
	return elems
}

func findPartition(elements []int, n int, subsetAssignment []int, currentSubsetSum []int, k, targetSum, index int) bool {
	if index == n {
		for i := 0; i < k; i++ {
			if currentSubsetSum[i] != targetSum {
				return false
			}
		}
		return true
	}
	current := elements[index]
	for i := 0; i < k; i++ {
		if currentSubsetSum[i]+current > targetSum {
			continue
		}
		currentSubsetSum[i] += current
		subsetAssignment[index] = i
		if findPartition(elements, n, subsetAssignment, currentSubsetSum, k, targetSum, index+1) {
			return true
		}
		currentSubsetSum[i] -= current
		subsetAssignment[index] = -1
		if currentSubsetSum[i] == 0 {
			break
		}
	}
	return false
}

func partitionSet(origin *SetInt, targetSum int) {
	totalSum := sumOfSet(origin)
	if totalSum%targetSum != 0 || targetSum <= 0 {
		fmt.Printf("невозможно разбить множество на подмножества с суммой %d\n", targetSum)
		return
	}
	k := totalSum / targetSum
	elements := getElements(origin)
	n := len(elements)
	fmt.Printf("Нужно найти %d подмножеств с суммой %d\n", k, targetSum)
	subsetAssignment := make([]int, n)
	currentSubsetSum := make([]int, k)
	for i := range subsetAssignment {
		subsetAssignment[i] = -1
	}
	for i := range currentSubsetSum {
		currentSubsetSum[i] = 0
	}
	sort.Sort(sort.Reverse(sort.IntSlice(elements)))
	found := findPartition(elements, n, subsetAssignment, currentSubsetSum, k, targetSum, 0)
	if found {
		fmt.Println("Разбиение возможно:")
		subsets := make([][]int, k)
		for i := 0; i < k; i++ {
			subsets[i] = []int{}
		}
		for i, subsetIdx := range subsetAssignment {
			if subsetIdx >= 0 {
				subsets[subsetIdx] = append(subsets[subsetIdx], elements[i])
			}
		}
		for i, subset := range subsets {
			fmt.Print("{")
			for j, v := range subset {
				if j > 0 {
					fmt.Print(", ")
				}
				fmt.Print(v)
			}
			fmt.Print("}")
			if i < k-1 {
				fmt.Print(" ")
			}
		}
		fmt.Println()
	} else {
		fmt.Printf("невозможно разбить множество на подмножества с суммой %d\n", targetSum)
	}
}

func main() {
	var num, targetSum int
	fmt.Print("Введите количество элементов: ")
	fmt.Scan(&num)
	set := NewSetInt(num)
	fmt.Print("Введите элементы: ")
	for i := 0; i < num; i++ {
		var key int
		fmt.Scan(&key)
		set.Put(key)
	}
	fmt.Print("Введите целевую сумму подмножества: ")
	fmt.Scan(&targetSum)
	fmt.Print("Исходное множество: ")
	set.Print()
	fmt.Printf("Общая сумма: %d\n\n", sumOfSet(set))
	partitionSet(set, targetSum)
}
