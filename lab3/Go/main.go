
package main

import (
	"encoding/gob"
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"strconv"
	"strings"
)

func init() {
	gob.Register([]interface{}{})
	gob.Register(map[string]interface{}{})
	gob.Register(map[string][]interface{}{})
	gob.Register(map[string][]string{})
	gob.Register(map[string][]int{})
}

// AppState хранит все структуры данных
type AppState struct {
	Arrays       map[string][]interface{} `json:"arrays"`
	Sets         map[string][]string      `json:"sets"`
	DoubleLists  map[string][]string      `json:"doublelists"`
	ForwardLists map[string][]string      `json:"forwardlists"`
	OpenSets     map[string][]string      `json:"opensets"`
	Queues       map[string][]string      `json:"queues"`
	Stacks       map[string][]string      `json:"stacks"`
	Trees        map[string][]int         `json:"trees"`
}

// newState создает новое пустое состояние приложения
func newState() *AppState {
	return &AppState{
		Arrays:       make(map[string][]interface{}),
		Sets:         make(map[string][]string),
		DoubleLists:  make(map[string][]string),
		ForwardLists: make(map[string][]string),
		OpenSets:     make(map[string][]string),
		Queues:       make(map[string][]string),
		Stacks:       make(map[string][]string),
		Trees:        make(map[string][]int),
	}
}


// Command представляет команду из строки --query
type Command struct {
	Name string
	Args []string
}


func parseQuery(query string) *Command {
	parts := strings.Fields(query)
	if len(parts) == 0 {
		return nil
	}
	name := parts[0]
	args := parts[1:]
	return &Command{Name: strings.ToUpper(name), Args: args}
}

func loadState(filename string) (*AppState, error) {
	ext := filepath.Ext(filename)
	file, err := os.Open(filename)
	if err != nil {
		if os.IsNotExist(err) {
			return newState(), nil
		}
		return nil, err
	}
	defer file.Close()
	
	if ext == ".json" {
		var state AppState
		decoder := json.NewDecoder(file)
		err = decoder.Decode(&state)
		if err != nil {
			return nil, err
		}
		return &state, nil
	} else {
		decoder := gob.NewDecoder(file)
		var state AppState
		err = decoder.Decode(&state)
		if err != nil {
			// Если ошибка декодирования gob, создаем новое состояние
			fmt.Printf("Warning: Could not decode gob file, creating new state: %v\n", err)
			return newState(), nil
		}
		return &state, nil
	}
}

func saveState(filename string, state *AppState) error {
	ext := filepath.Ext(filename)
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	
	if ext == ".json" {
		encoder := json.NewEncoder(file)
		encoder.SetIndent("", "  ")
		return encoder.Encode(state)
		} else {
			encoder := gob.NewEncoder(file)
			return encoder.Encode(state)
		}
}

// --- ARRAY ---
func createArray(state *AppState, name string, size int) {
	if state.Arrays == nil {
		state.Arrays = make(map[string][]interface{})
	}
	state.Arrays[name] = make([]interface{}, size)
}

func addToArray(state *AppState, name, value string) error {
	if state.Arrays == nil {
		state.Arrays = make(map[string][]interface{})
	}
	arr, exists := state.Arrays[name]
	if !exists {
		arr = make([]interface{}, 0)
	}
	// Пытаемся привести к числу, если возможно
	if num, err := strconv.ParseFloat(value, 64); err == nil {
		arr = append(arr, num)
	} else {
		arr = append(arr, value)
	}
	state.Arrays[name] = arr
	return nil
}

func getFromArray(state *AppState, name string, index int) (interface{}, error) {
	arr, exists := state.Arrays[name]
	if !exists {
		return nil, fmt.Errorf("array %s not found", name)
	}
	if index < 0 || index >= len(arr) {
		return nil, fmt.Errorf("index %d out of range", index)
	}
	return arr[index], nil
}

func replaceInArray(state *AppState, name string, index int, value string) error {
	arr, exists := state.Arrays[name]
	if !exists {
		return fmt.Errorf("array %s not found", name)
	}
	if index < 0 || index >= len(arr) {
		return fmt.Errorf("index %d out of range", index)
	}
	if num, err := strconv.ParseFloat(value, 64); err == nil {
		arr[index] = num
	} else {
		arr[index] = value
	}
	state.Arrays[name] = arr
	return nil
}

func deleteFromArray(state *AppState, name string, index int) error {
	arr, exists := state.Arrays[name]
	if !exists {
		return fmt.Errorf("array %s not found", name)
	}
	if index < 0 || index >= len(arr) {
		return fmt.Errorf("index %d out of range", index)
	}
	arr = append(arr[:index], arr[index+1:]...)
	state.Arrays[name] = arr
	return nil
}

func printArray(state *AppState, name string) {
	arr, exists := state.Arrays[name]
	if !exists {
		fmt.Printf("Array %s not found\n", name)
		return
	}
	if len(arr) == 0 {
		fmt.Println("Array is empty")
		return
	}
	for i, v := range arr {
		fmt.Printf("%d) %v\n", i+1, v)
	}
	fmt.Println()
}

// --- SET (C) ---
func createSet(state *AppState, name string) {
	if state.Sets == nil {
		state.Sets = make(map[string][]string)
	}
	state.Sets[name] = make([]string, 0)
}

func putToSet(state *AppState, name, value string) {
	if state.Sets == nil {
		state.Sets = make(map[string][]string)
	}
	set := state.Sets[name]
	// Проверяем дубликаты
	for _, v := range set {
		if v == value {
			return
		}
	}
	state.Sets[name] = append(set, value)
}

func delFromSet(state *AppState, name, value string) bool {
	if state.Sets == nil {
		return false
	}
	set := state.Sets[name]
	for i, v := range set {
		if v == value {
			state.Sets[name] = append(set[:i], set[i+1:]...)
			return true
		}
	}
	return false
}

func findInSet(state *AppState, name, value string) bool {
	if state.Sets == nil {
		return false
	}
	set := state.Sets[name]
	for _, v := range set {
		if v == value {
			return true
		}
	}
	return false
}

func printSet(state *AppState, name string) {
	set, exists := state.Sets[name]
	if !exists {
		fmt.Printf("Set %s not found\n", name)
		return
	}
	fmt.Printf("Set %s: ", name)
	for i, v := range set {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Print(v)
	}
	fmt.Println()
}

// --- DOUBLELIST ---
func createDoubleList(state *AppState, name string) {
	if state.DoubleLists == nil {
		state.DoubleLists = make(map[string][]string)
	}
	state.DoubleLists[name] = make([]string, 0)
}

func addBeginDoubleList(state *AppState, name, value string) {
	if state.DoubleLists == nil {
		state.DoubleLists = make(map[string][]string)
	}
	list := state.DoubleLists[name]
	state.DoubleLists[name] = append([]string{value}, list...)
}

func addEndDoubleList(state *AppState, name, value string) {
	if state.DoubleLists == nil {
		state.DoubleLists = make(map[string][]string)
	}
	list := state.DoubleLists[name]
	state.DoubleLists[name] = append(list, value)
}

func deleteHeadDoubleList(state *AppState, name string) error {
	list, exists := state.DoubleLists[name]
	if !exists || len(list) == 0 {
		return fmt.Errorf("doublelist %s is empty or not found", name)
	}
	state.DoubleLists[name] = list[1:]
	return nil
}

func deleteTailDoubleList(state *AppState, name string) error {
	list, exists := state.DoubleLists[name]
	if !exists || len(list) == 0 {
		return fmt.Errorf("doublelist %s is empty or not found", name)
	}
	state.DoubleLists[name] = list[:len(list)-1]
	return nil
}

func deleteNodeDoubleList(state *AppState, name, value string) error {
	list, exists := state.DoubleLists[name]
	if !exists {
		return fmt.Errorf("doublelist %s not found", name)
	}
	for i, v := range list {
		if v == value {
			state.DoubleLists[name] = append(list[:i], list[i+1:]...)
			return nil
		}
	}
	return fmt.Errorf("element %s not found in doublelist %s", value, name)
}

func addAfterDoubleList(state *AppState, name, target, value string) error {
	list, exists := state.DoubleLists[name]
	if !exists {
		return fmt.Errorf("doublelist %s not found", name)
	}
	for i, v := range list {
		if v == target {
			newList := append(list[:i+1], append([]string{value}, list[i+1:]...)...)
			state.DoubleLists[name] = newList
			return nil
		}
	}
	return fmt.Errorf("target %s not found in doublelist %s", target, name)
}

func addBeforeDoubleList(state *AppState, name, target, value string) error {
	list, exists := state.DoubleLists[name]
	if !exists {
		return fmt.Errorf("doublelist %s not found", name)
	}
	for i, v := range list {
		if v == target {
			newList := append(list[:i], append([]string{value}, list[i:]...)...)
			state.DoubleLists[name] = newList
			return nil
		}
	}
	return fmt.Errorf("target %s not found in doublelist %s", target, name)
}

func printDoubleList(state *AppState, name string) {
	list, exists := state.DoubleLists[name]
	if !exists {
		fmt.Printf("DoubleList %s not found\n", name)
		return
	}
	fmt.Println("Streets list:")
	for _, v := range list {
		fmt.Print(v, " ")
	}
	fmt.Println("\n")
}

// --- FORWARDLIST ---
func createForwardList(state *AppState, name string) {
	if state.ForwardLists == nil {
		state.ForwardLists = make(map[string][]string)
	}
	state.ForwardLists[name] = make([]string, 0)
}

func addBeginForwardList(state *AppState, name, value string) {
	if state.ForwardLists == nil {
		state.ForwardLists = make(map[string][]string)
	}
	list := state.ForwardLists[name]
	state.ForwardLists[name] = append([]string{value}, list...)
}

func addEndForwardList(state *AppState, name, value string) {
	if state.ForwardLists == nil {
		state.ForwardLists = make(map[string][]string)
	}
	list := state.ForwardLists[name]
	state.ForwardLists[name] = append(list, value)
}

func deleteHeadForwardList(state *AppState, name string) error {
	list, exists := state.ForwardLists[name]
	if !exists || len(list) == 0 {
		return fmt.Errorf("forwardlist %s is empty or not found", name)
	}
	state.ForwardLists[name] = list[1:]
	return nil
}

func deleteTailForwardList(state *AppState, name string) error {
	list, exists := state.ForwardLists[name]
	if !exists || len(list) == 0 {
		return fmt.Errorf("forwardlist %s is empty or not found", name)
	}
	state.ForwardLists[name] = list[:len(list)-1]
	return nil
}

func deleteNodeForwardList(state *AppState, name, value string) error {
	list, exists := state.ForwardLists[name]
	if !exists {
		return fmt.Errorf("forwardlist %s not found", name)
	}
	for i, v := range list {
		if v == value {
			state.ForwardLists[name] = append(list[:i], list[i+1:]...)
			return nil
		}
	}
	return fmt.Errorf("element %s not found in forwardlist %s", value, name)
}

func addAfterForwardList(state *AppState, name, target, value string) error {
	list, exists := state.ForwardLists[name]
	if !exists {
		return fmt.Errorf("forwardlist %s not found", name)
	}
	for i, v := range list {
		if v == target {
			newList := append(list[:i+1], append([]string{value}, list[i+1:]...)...)
			state.ForwardLists[name] = newList
			return nil
		}
	}
	return fmt.Errorf("target %s not found in forwardlist %s", target, name)
}

func addBeforeForwardList(state *AppState, name, target, value string) error {
	list, exists := state.ForwardLists[name]
	if !exists {
		return fmt.Errorf("forwardlist %s not found", name)
	}
	for i, v := range list {
		if v == target {
			newList := append(list[:i], append([]string{value}, list[i:]...)...)
			state.ForwardLists[name] = newList
			return nil
		}
	}
	return fmt.Errorf("target %s not found in forwardlist %s", target, name)
}

func printForwardList(state *AppState, name string) {
	list, exists := state.ForwardLists[name]
	if !exists {
		fmt.Printf("ForwardList %s not found\n", name)
		return
	}
	fmt.Println("Happy friend")
	for _, v := range list {
		fmt.Print(v, " ")
	}
	fmt.Println("\n")
}

// --- OPENSET ---
func createOpenSet(state *AppState, name string) {
	if state.OpenSets == nil {
		state.OpenSets = make(map[string][]string)
	}
	state.OpenSets[name] = make([]string, 0)
}

func putToOpenSet(state *AppState, name, value string) {
	if state.OpenSets == nil {
		state.OpenSets = make(map[string][]string)
	}
	set := state.OpenSets[name]
	for _, v := range set {
		if v == value {
			return
		}
	}
	state.OpenSets[name] = append(set, value)
}

func delFromOpenSet(state *AppState, name, value string) bool {
	if state.OpenSets == nil {
		return false
	}
	set := state.OpenSets[name]
	for i, v := range set {
		if v == value {
			state.OpenSets[name] = append(set[:i], set[i+1:]...)
			return true
		}
	}
	return false
}

func findInOpenSet(state *AppState, name, value string) bool {
	if state.OpenSets == nil {
		return false
	}
	set := state.OpenSets[name]
	for _, v := range set {
		if v == value {
			return true
		}
	}
	return false
}

func printOpenSet(state *AppState, name string) {
	set, exists := state.OpenSets[name]
	if !exists {
		fmt.Printf("OpenSet %s not found\n", name)
		return
	}
	fmt.Printf("OpenSet %s: ", name)
	for i, v := range set {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Print(v)
	}
	fmt.Println()
}

// --- QUEUE ---
func createQueue(state *AppState, name string) {
	if state.Queues == nil {
		state.Queues = make(map[string][]string)
	}
	state.Queues[name] = make([]string, 0)
}

func pushQueue(state *AppState, name, value string) {
	if state.Queues == nil {
		state.Queues = make(map[string][]string)
	}
	queue := state.Queues[name]
	state.Queues[name] = append(queue, value)
}

func popQueue(state *AppState, name string) (string, error) {
	queue, exists := state.Queues[name]
	if !exists || len(queue) == 0 {
		return "", fmt.Errorf("queue %s is empty or not found", name)
	}
	value := queue[0]
	state.Queues[name] = queue[1:]
	return value, nil
}

func printQueue(state *AppState, name string) {
	queue, exists := state.Queues[name]
	if !exists {
		fmt.Printf("Queue %s not found\n", name)
		return
	}
	fmt.Println("Расписание кино")
	for _, v := range queue {
		fmt.Println(v)
	}
	fmt.Println()
}

// --- STACK ---
func createStack(state *AppState, name string) {
	if state.Stacks == nil {
		state.Stacks = make(map[string][]string)
	}
	state.Stacks[name] = make([]string, 0)
}

func pushStack(state *AppState, name, value string) {
	if state.Stacks == nil {
		state.Stacks = make(map[string][]string)
	}
	stack := state.Stacks[name]
	state.Stacks[name] = append(stack, value)
}

func popStack(state *AppState, name string) (string, error) {
	stack, exists := state.Stacks[name]
	if !exists || len(stack) == 0 {
		return "", fmt.Errorf("stack %s is empty or not found", name)
	}
	value := stack[len(stack)-1]
	state.Stacks[name] = stack[:len(stack)-1]
	return value, nil
}

func peekStack(state *AppState, name string) (string, error) {
	stack, exists := state.Stacks[name]
	if !exists || len(stack) == 0 {
		return "", fmt.Errorf("stack %s is empty or not found", name)
	}
	return stack[len(stack)-1], nil
}

func printStack(state *AppState, name string) {
	stack, exists := state.Stacks[name]
	if !exists {
		fmt.Printf("Stack %s not found\n", name)
		return
	}
	fmt.Println("Идеальный бургер")
	for i := len(stack) - 1; i >= 0; i-- {
		fmt.Println(stack[i])
	}
	fmt.Println()
}

// --- RB_TREE ---
func createRBTree(state *AppState, name string) {
	if state.Trees == nil {
		state.Trees = make(map[string][]int)
	}
	state.Trees[name] = make([]int, 0)
}

func insertRBTree(state *AppState, name, value string) {
	if state.Trees == nil {
		state.Trees = make(map[string][]int)
	}
	num, err := strconv.Atoi(value)
	if err != nil {
		fmt.Printf("Invalid number: %s\n", value)
		return
	}
	tree := state.Trees[name]
	// Проверяем дубликаты
	found := false
	for _, v := range tree {
		if v == num {
			found = true
			break
		}
	}
	if !found {
		state.Trees[name] = append(tree, num)
	}
}

func deleteRBTree(state *AppState, name, value string) bool {
	if state.Trees == nil {
		return false
	}
	num, err := strconv.Atoi(value)
	if err != nil {
		fmt.Printf("Invalid number: %s\n", value)
		return false
	}
	tree := state.Trees[name]
	for i, v := range tree {
		if v == num {
			state.Trees[name] = append(tree[:i], tree[i+1:]...)
			return true
		}
	}
	return false
}

func findRBTree(state *AppState, name, value string) bool {
	if state.Trees == nil {
		return false
	}
	num, err := strconv.Atoi(value)
	if err != nil {
		return false
	}
	tree := state.Trees[name]
	for _, v := range tree {
		if v == num {
			return true
		}
	}
	return false
}

func printRBTree(state *AppState, name string) {
	tree, exists := state.Trees[name]
	if !exists {
		fmt.Printf("RBTree %s not found\n", name)
		return
	}
	fmt.Printf("RBTree %s: ", name)
	for i, v := range tree {
		if i > 0 {
			fmt.Print(", ")
		}
		fmt.Print(v)
	}
	fmt.Println()
}

func main() {
	if len(os.Args) < 3 {
		fmt.Println("Usage: ./a.out --file <filename> --query \"COMMAND args\"")
		os.Exit(1)
	}

	filename := ""
	query := ""

	for i := 1; i < len(os.Args); i++ {
		if os.Args[i] == "--file" && i+1 < len(os.Args) {
			filename = os.Args[i+1]
			i++
		} else if os.Args[i] == "--query" && i+1 < len(os.Args) {
			query = os.Args[i+1]
			i++
		}
	}

	if filename == "" || query == "" {
		fmt.Println("Both --file and --query are required")
		os.Exit(1)
	}

	state, err := loadState(filename)
	if err != nil {
		fmt.Printf("Error loading file: %v\n", err)
		os.Exit(1)
	}

	cmd := parseQuery(query)
	if cmd == nil {
		fmt.Println("Invalid query format")
		os.Exit(1)
	}

	switch cmd.Name {
	case "CREATE":
		if len(cmd.Args) < 2 {
			fmt.Println("CREATE requires type and name")
			os.Exit(1)
		}
		typ := strings.ToUpper(cmd.Args[0])
		name := cmd.Args[1]

		switch typ {
		case "ARRAY":
			size := 0
			if len(cmd.Args) > 2 {
				if s, err := strconv.Atoi(cmd.Args[2]); err == nil {
					size = s
				}
			}
			createArray(state, name, size)
			fmt.Printf("Created array %s with size %d\n", name, size)
		case "SET":
			createSet(state, name)
			fmt.Printf("Created set %s\n", name)
		case "DOUBLELIST":
			createDoubleList(state, name)
			fmt.Printf("Created doublelist %s\n", name)
		case "FORWARDLIST":
			createForwardList(state, name)
			fmt.Printf("Created forwardlist %s\n", name)
		case "OPENSET":
			createOpenSet(state, name)
			fmt.Printf("Created open set %s\n", name)
		case "QUEUE":
			createQueue(state, name)
			fmt.Printf("Created queue %s\n", name)
		case "STACK":
			createStack(state, name)
			fmt.Printf("Created stack %s\n", name)
		case "RB_TREE", "RBTREE":
			createRBTree(state, name)
			fmt.Printf("Created RBTree %s\n", name)
		default:
			fmt.Printf("Unknown type: %s\n", typ)
			os.Exit(1)
		}

	// --- M (ARRAY) ---
	case "MPUSH", "MADD":
		if len(cmd.Args) < 2 {
			fmt.Println("MPUSH/MADD requires array name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]

		err := addToArray(state, name, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Added %s to array %s\n", value, name)

	case "MGET":
		if len(cmd.Args) < 2 {
			fmt.Println("MGET requires array name and index")
			os.Exit(1)
		}
		name := cmd.Args[0]
		index, err := strconv.Atoi(cmd.Args[1])
		if err != nil {
			fmt.Println("Invalid index")
			os.Exit(1)
		}

		val, err := getFromArray(state, name, index)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Value at index %d: %v\n", index, val)

	case "MREPLACE":
		if len(cmd.Args) < 3 {
			fmt.Println("MREPLACE requires array name, index, and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		index, err := strconv.Atoi(cmd.Args[1])
		if err != nil {
			fmt.Println("Invalid index")
			os.Exit(1)
		}
		value := cmd.Args[2]

		err = replaceInArray(state, name, index, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Replaced index %d in array %s with %s\n", index, name, value)

	case "MDELETE":
		if len(cmd.Args) < 2 {
			fmt.Println("MDELETE requires array name and index")
			os.Exit(1)
		}
		name := cmd.Args[0]
		index, err := strconv.Atoi(cmd.Args[1])
		if err != nil {
			fmt.Println("Invalid index")
			os.Exit(1)
		}

		err = deleteFromArray(state, name, index)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted index %d from array %s\n", index, name)

	case "MPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("MPRINT requires array name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printArray(state, name)

	// --- C (SET) ---
	case "CPUT":
		if len(cmd.Args) < 2 {
			fmt.Println("CPUT requires set name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		putToSet(state, name, value)
		fmt.Printf("Added %s to set %s\n", value, name)

	case "CDEL":
		if len(cmd.Args) < 2 {
			fmt.Println("CDEL requires set name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		if delFromSet(state, name, value) {
			fmt.Printf("Deleted %s from set %s\n", value, name)
		} else {
			fmt.Printf("%s not found in set %s\n", value, name)
		}

	case "CSEARCH":
		if len(cmd.Args) < 2 {
			fmt.Println("CSEARCH requires set name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		if findInSet(state, name, value) {
			fmt.Printf("Found %s in set %s\n", value, name)
		} else {
			fmt.Printf("Not found %s in set %s\n", value, name)
		}

	case "CPrint":
		if len(cmd.Args) < 1 {
			fmt.Println("CPrint requires set name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printSet(state, name)

	// --- D (DOUBLELIST) ---
	case "DADDBEGIN":
		if len(cmd.Args) < 2 {
			fmt.Println("DADDBEGIN requires doublelist name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		addBeginDoubleList(state, name, value)
		fmt.Printf("Added %s to beginning of doublelist %s\n", value, name)

	case "DADDEND":
		if len(cmd.Args) < 2 {
			fmt.Println("DADDEND requires doublelist name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		addEndDoubleList(state, name, value)
		fmt.Printf("Added %s to end of doublelist %s\n", value, name)

	case "DDELETEHEAD":
		if len(cmd.Args) < 1 {
			fmt.Println("DDELETEHEAD requires doublelist name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		err := deleteHeadDoubleList(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted head from doublelist %s\n", name)

	case "DDELETETAILED":
		if len(cmd.Args) < 1 {
			fmt.Println("DDELETETAILED requires doublelist name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		err := deleteTailDoubleList(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted tail from doublelist %s\n", name)

	case "DDELETE":
		if len(cmd.Args) < 2 {
			fmt.Println("DDELETE requires doublelist name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		err := deleteNodeDoubleList(state, name, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted %s from doublelist %s\n", value, name)

	case "DADDAFTER":
		if len(cmd.Args) < 3 {
			fmt.Println("DADDAFTER requires doublelist name, target value, and new value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		target := cmd.Args[1]
		value := cmd.Args[2]
		err := addAfterDoubleList(state, name, target, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Added %s after %s in doublelist %s\n", value, target, name)

	case "DADDBEFORE":
		if len(cmd.Args) < 3 {
			fmt.Println("DADDBEFORE requires doublelist name, target value, and new value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		target := cmd.Args[1]
		value := cmd.Args[2]
		err := addBeforeDoubleList(state, name, target, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Added %s before %s in doublelist %s\n", value, target, name)

	case "DPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("DPRINT requires doublelist name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printDoubleList(state, name)

	// --- F (FORWARDLIST) ---
	case "FADDBEGIN":
		if len(cmd.Args) < 2 {
			fmt.Println("FADDBEGIN requires forwardlist name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		addBeginForwardList(state, name, value)
		fmt.Printf("Added %s to beginning of forwardlist %s\n", value, name)

	case "FADDEND":
		if len(cmd.Args) < 2 {
			fmt.Println("FADDEND requires forwardlist name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		addEndForwardList(state, name, value)
		fmt.Printf("Added %s to end of forwardlist %s\n", value, name)

	case "FDELETEHEAD":
		if len(cmd.Args) < 1 {
			fmt.Println("FDELETEHEAD requires forwardlist name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		err := deleteHeadForwardList(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted head from forwardlist %s\n", name)

	case "FDELETETAILED":
		if len(cmd.Args) < 1 {
			fmt.Println("FDELETETAILED requires forwardlist name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		err := deleteTailForwardList(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted tail from forwardlist %s\n", name)

	case "FDELETE":
		if len(cmd.Args) < 2 {
			fmt.Println("FDELETE requires forwardlist name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		err := deleteNodeForwardList(state, name, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Deleted %s from forwardlist %s\n", value, name)

	case "FADDAFTER":
		if len(cmd.Args) < 3 {
			fmt.Println("FADDAFTER requires forwardlist name, target value, and new value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		target := cmd.Args[1]
		value := cmd.Args[2]
		err := addAfterForwardList(state, name, target, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Added %s after %s in forwardlist %s\n", value, target, name)

	case "FADDBEFORE":
		if len(cmd.Args) < 3 {
			fmt.Println("FADDBEFORE requires forwardlist name, target value, and new value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		target := cmd.Args[1]
		value := cmd.Args[2]
		err := addBeforeForwardList(state, name, target, value)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Added %s before %s in forwardlist %s\n", value, target, name)

	case "FPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("FPRINT requires forwardlist name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printForwardList(state, name)

	// --- O (OPENSET) ---
	case "OPUT":
		if len(cmd.Args) < 2 {
			fmt.Println("OPUT requires open set name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		putToOpenSet(state, name, value)
		fmt.Printf("Added %s to open set %s\n", value, name)

	case "ODEL":
		if len(cmd.Args) < 2 {
			fmt.Println("ODEL requires open set name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		if delFromOpenSet(state, name, value) {
			fmt.Printf("Deleted %s from open set %s\n", value, name)
		} else {
			fmt.Printf("%s not found in open set %s\n", value, name)
		}

	case "OSEARCH":
		if len(cmd.Args) < 2 {
			fmt.Println("OSEARCH requires open set name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		if findInOpenSet(state, name, value) {
			fmt.Printf("Found %s in open set %s\n", value, name)
		} else {
			fmt.Printf("Not found %s in open set %s\n", value, name)
		}

	case "OPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("OPRINT requires open set name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printOpenSet(state, name)

	// --- Q (QUEUE) ---
	case "QPUSH":
		if len(cmd.Args) < 2 {
			fmt.Println("QPUSH requires queue name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		pushQueue(state, name, value)
		fmt.Printf("Pushed %s to queue %s\n", value, name)

	case "QPOP":
		if len(cmd.Args) < 1 {
			fmt.Println("QPOP requires queue name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		val, err := popQueue(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Popped %s from queue %s\n", val, name)

	case "QPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("QPRINT requires queue name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printQueue(state, name)

	// --- S (STACK) ---
	case "SPUSH":
		if len(cmd.Args) < 2 {
			fmt.Println("SPUSH requires stack name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		pushStack(state, name, value)
		fmt.Printf("Pushed %s to stack %s\n", value, name)

	case "SPOP":
		if len(cmd.Args) < 1 {
			fmt.Println("SPOP requires stack name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		val, err := popStack(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Popped %s from stack %s\n", val, name)

	case "SPEEK":
		if len(cmd.Args) < 1 {
			fmt.Println("SPEEK requires stack name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		val, err := peekStack(state, name)
		if err != nil {
			fmt.Printf("Error: %v\n", err)
			os.Exit(1)
		}
		fmt.Printf("Peeked %s from stack %s\n", val, name)

	case "SPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("SPRINT requires stack name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printStack(state, name)

	// --- T (RB_TREE) ---
	case "TINSERT":
		if len(cmd.Args) < 2 {
			fmt.Println("TINSERT requires tree name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		insertRBTree(state, name, value)
		fmt.Printf("Inserted %s into RBTree %s\n", value, name)

	case "TDEL":
		if len(cmd.Args) < 2 {
			fmt.Println("TDEL requires tree name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		if deleteRBTree(state, name, value) {
			fmt.Printf("Deleted %s from RBTree %s\n", value, name)
		} else {
			fmt.Printf("%s not found in RBTree %s\n", value, name)
		}

	case "TFIND":
		if len(cmd.Args) < 2 {
			fmt.Println("TFIND requires tree name and value")
			os.Exit(1)
		}
		name := cmd.Args[0]
		value := cmd.Args[1]
		if findRBTree(state, name, value) {
			fmt.Printf("Found %s in RBTree %s\n", value, name)
		} else {
			fmt.Printf("Not found %s in RBTree %s\n", value, name)
		}

	case "TPRINT":
		if len(cmd.Args) < 1 {
			fmt.Println("TPRINT requires tree name")
			os.Exit(1)
		}
		name := cmd.Args[0]
		printRBTree(state, name)

	default:
		fmt.Printf("Unknown command: %s\n", cmd.Name)
		os.Exit(1)
	}

	if err := saveState(filename, state); err != nil {
		fmt.Printf("Error saving state: %v\n", err)
		os.Exit(1)
	}
}
