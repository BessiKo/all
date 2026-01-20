package structures

import (
	"fmt"
	"hash/fnv"
	"math"
)

type OpenSet struct {
	Table *Array
	State *Array
	Size  int
	Count int
}

func NewOpenSet(sz int) *OpenSet {
    if sz <= 0 {
        sz = 10 
    }
    
    table := NewArray(sz)
    state := NewArray(sz)
    
    for i := 0; i < sz; i++ {
        state.ReplaceIndex(EMPTY, i)
    }
    
    return &OpenSet{
        Table: table,
        State: state,
        Size:  sz,
        Count: 0,
    }
}

func NewOpenSetFromJSON(name string, input map[string]interface{}) *OpenSet {
	Table := NewArray(10)
	State := NewArray(10)
	
	for i := 0; i < 10; i++ {
		State.ReplaceIndex(EMPTY, i)
	}
	
	s := &OpenSet{
		Table: Table,
		State: State,
		Size:  10,
		Count: 0,
	}

	if opensets, ok := input["opensets"].(map[string]interface{}); ok {
		if setData, ok := opensets[name].(map[string]interface{}); ok {
			if elements, ok := setData["elements"].([]interface{}); ok {
				for _, element := range elements {
					if str, ok := element.(string); ok {
						s.Put(str)
					}
				}
			}
		}
	}

	return s
}

func (os *OpenSet) findIndex(key string) int {
	h := os.hash(key)

	for i := 0; i < os.Size; i++ {
		index := (h + i) % os.Size
		
		State, err := os.State.GetIndex(index)
		if err != nil {
			continue
		}
		
		slotState, ok := State.(SlotState)
		if !ok {
			continue
		}
		
		if slotState == EMPTY {
			return -1
		}
		
		if slotState == OCCUPIED {
			TableVal, err := os.Table.GetIndex(index)
			if err != nil {
				continue
			}
			
			if TableValStr, ok := TableVal.(string); ok && TableValStr == key {
				return index
			}
		}
	}
	
	return -1
}

func (os *OpenSet) findSlot(key string) int {
	h := os.hash(key)
	firstDeleted := -1

	for i := 0; i < os.Size; i++ {
		index := (h + i) % os.Size
		
		State, err := os.State.GetIndex(index)
		if err != nil {
			continue
		}
		
		slotState, ok := State.(SlotState)
		if !ok {
			continue
		}
		
		if slotState == OCCUPIED {
			TableVal, err := os.Table.GetIndex(index)
			if err != nil {
				continue
			}
			
			if TableValStr, ok := TableVal.(string); ok && TableValStr == key {
				return -1
			}
		} else if slotState == EMPTY {
			if firstDeleted != -1 {
				return firstDeleted
			}
			return index
		} else if slotState == DELETED && firstDeleted == -1 {
			firstDeleted = index
		}
	}
	
	return -2
}

func (os *OpenSet) Put(key string) {
	if os.Count+1 > os.Size {
		newSize := int(math.Max(2, float64(os.Size*2)))
		os.Resize(newSize)
	}

	for {
		slot := os.findSlot(key)
		if slot >= 0 {
			os.Table.ReplaceIndex(key, slot)
			os.State.ReplaceIndex(OCCUPIED, slot)
			os.Count++

			if os.Count >= os.Size {
				newSize := int(math.Max(2, float64(os.Size*2)))
				os.Resize(newSize)
			}

			return
		} else if slot == -2 {
			newSize := int(math.Max(2, float64(os.Size*2)))
			os.Resize(newSize)
		} else {
			return 
		}
	}
}

func (os *OpenSet) Find(key string) bool {
	return os.findIndex(key) != -1
}

func (os *OpenSet) Del(key string) bool {
	index := os.findIndex(key)
	if index != -1 {
		os.State.ReplaceIndex(DELETED, index)
		os.Count--
		return true
	}
	return false
}

func (os *OpenSet) Resize(newSize int) {
	oldTable := os.Table
	oldState := os.State
	oldSize := os.Size

	os.Table = NewArray(newSize)
	os.State = NewArray(newSize)
	os.Size = newSize
	os.Count = 0

	for i := 0; i < newSize; i++ {
		os.State.ReplaceIndex(EMPTY, i)
	}

	for i := 0; i < oldSize; i++ {
		State, err := oldState.GetIndex(i)
		if err != nil {
			continue
		}
		
		slotState, ok := State.(SlotState)
		if !ok || slotState != OCCUPIED {
			continue
		}
		
		key, err := oldTable.GetIndex(i)
		if err != nil {
			continue
		}
		
		if keyStr, ok := key.(string); ok {
			os.Put(keyStr)
		}
	}
}

func (os *OpenSet) Print() {
	for i := 0; i < os.Size; i++ {
		fmt.Print(i, ": ")
		
		State, err := os.State.GetIndex(i)
		if err != nil {
			continue
		}
		
		slotState, ok := State.(SlotState)
		if !ok {
			continue
		}
		
		if slotState == OCCUPIED {
			TableVal, err := os.Table.GetIndex(i)
			if err != nil {
				fmt.Println("[ERROR]")
				continue
			}
			fmt.Printf("[%v]", TableVal)
		} else if slotState == DELETED {
			fmt.Print("[DELETED]")
		} else {
			fmt.Print("[EMPTY]")
		}
		fmt.Println()
	}
}

func (s *OpenSet) hash(key string) int {
    if s.Size <= 0 {
        return 0
    }
    h := fnv.New32a()
    h.Write([]byte(key))
    hashValue := int(h.Sum32())
    result := hashValue % s.Size
    if result < 0 {
        result = (result + s.Size) % s.Size
    }
    return result
}

func (os *OpenSet) SerializeOpenSet() []byte {
	if os.Count == 0 {
		return nil
	}

	var items []string

	for i := 0; i < os.Size; i++ {
		State, err := os.State.GetIndex(i)
		if err != nil {
			continue
		}
		
		slotState, ok := State.(SlotState)
		if !ok || slotState != OCCUPIED {
			continue
		}
		
		TableVal, err := os.Table.GetIndex(i)
		if err != nil {
			continue
		}
		
		if str, ok := TableVal.(string); ok {
			items = append(items, str)
		}
	}

	if len(items) == 0 {
		return nil
	}

	totalSize := 4 
	for _, item := range items {
		totalSize += 4
		totalSize += len(item)
	}

	buffer := make([]byte, totalSize)
	ptr := 0

	cnt := len(items)
	for i := 0; i < 4; i++ {
		buffer[ptr+i] = byte(cnt >> (i * 8))
	}
	ptr += 4

	for _, item := range items {
		sl := len(item)
		for i := 0; i < 4; i++ {
			buffer[ptr+i] = byte(sl >> (i * 8))
		}
		ptr += 4

		copy(buffer[ptr:], item)
		ptr += sl
	}

	return buffer
}

func (os *OpenSet) DeserializeOpenSet(data []byte) {
	if os.Table != nil {
		os.Table = nil
	}
	if os.State != nil {
		os.State = nil
	}
	os.Count = 0
	os.Size = 0

	if len(data) == 0 {
		return
	}

	ptr := 0
	end := len(data)

	if ptr+4 > end {
		return
	}

	cnt := 0
	for i := 0; i < 4; i++ {
		cnt |= int(data[ptr+i]) << (i * 8)
	}
	ptr += 4

	if cnt <= 0 {
		return
	}

	newSize := int(math.Max(1, float64(cnt)))
	os.Table = NewArray(newSize)
	os.State = NewArray(newSize)
	os.Size = newSize
	os.Count = 0

	for i := 0; i < newSize; i++ {
		os.State.ReplaceIndex(EMPTY, i)
	}

	for i := 0; i < cnt; i++ {
		sl := 0
		for j := 0; j < 4; j++ {
			sl |= int(data[ptr+j]) << (j * 8)
		}
		ptr += 4

		val := string(data[ptr : ptr+sl])
		ptr += sl
		os.Put(val)
	}
}

func (os *OpenSet) OpenSetToJSON(name string, output map[string]interface{}) {
	if output["opensets"] == nil {
		output["opensets"] = make(map[string]interface{})
	}

	opensets := output["opensets"].(map[string]interface{})
	setData := make(map[string]interface{})
	setData["elements"] = make([]interface{}, 0)

	for i := 0; i < os.Size; i++ {
		State, err := os.State.GetIndex(i)
		if err != nil {
			continue
		}
		
		slotState, ok := State.(SlotState)
		if !ok || slotState != OCCUPIED {
			continue
		}
		
		TableVal, err := os.Table.GetIndex(i)
		if err != nil {
			continue
		}
		
		setData["elements"] = append(setData["elements"].([]interface{}), TableVal)
	}

	opensets[name] = setData
}