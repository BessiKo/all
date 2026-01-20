package structures

import (
	"fmt"
	"hash/fnv"
	"math"
)

type SlotState int

const (
	EMPTY SlotState = iota
	OCCUPIED
	DELETED
)

type Set struct {
	Buckets *Array
	Size    int
	Count   int
}

func NewSet(sz int) *Set {
    if sz <= 0 {
        sz = 10 
    }
    
    buckets := NewArray(sz)
    for i := 0; i < sz; i++ {
        buckets.ReplaceIndex(NewForwardList(), i)
    }
    
    return &Set{
        Buckets: buckets,
        Size:    sz,
        Count:   0,
    }
}

func NewSetFromJSON(name string, input map[string]interface{}) *Set {
	s := &Set{
		Buckets: NewArray(10),
		Size:    10,
		Count:   0,
	}

	if sets, ok := input["sets"].(map[string]interface{}); ok {
		if setData, ok := sets[name].(map[string]interface{}); ok {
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

func (s *Set) Contains(key string) bool {
	idx := s.hash(key)
	bucket, err := s.Buckets.GetIndex(idx)
	if err != nil {
		return false
	}
	
	forwardList, ok := bucket.(*ForwardList)
	if !ok {
		return false
	}
	
	return forwardList.SearchNode(key)
}

func (s *Set) Put(key string) {
	if s.Contains(key) {
		return
	}

	if s.Count+1 > s.Size {
		newSize := int(math.Max(2, float64(s.Size*2)))
		s.Resize(newSize)
	}

	idx := s.hash(key)
	bucket, err := s.Buckets.GetIndex(idx)
	if err != nil {
		return
	}
	
	forwardList, ok := bucket.(*ForwardList)
	if !ok {
		return
	}
	
	forwardList.AddToEnd(key)
	s.Count++

	if s.Count >= s.Size {
		newSize := int(math.Max(2, float64(s.Size*2)))
		s.Resize(newSize)
	}
}

func (s *Set) Del(key string) bool {
	if !s.Contains(key) {
		return false
	}
	
	idx := s.hash(key)
	bucket, err := s.Buckets.GetIndex(idx)
	if err != nil {
		return false
	}
	
	forwardList, ok := bucket.(*ForwardList)
	if !ok {
		return false
	}
	
	forwardList.DeleteNode(key)
	s.Count--
	return true
}

func (s *Set) Resize(newSize int) {
	old := s.Buckets
	oldSize := s.Size
	s.Buckets = NewArray(newSize)
	s.Size = newSize
	s.Count = 0

	for i := 0; i < newSize; i++ {
		s.Buckets.ReplaceIndex(NewForwardList(), i)
	}

	for i := 0; i < oldSize; i++ {
		bucket, err := old.GetIndex(i)
		if err != nil {
			continue
		}
		
		forwardList, ok := bucket.(*ForwardList)
		if !ok {
			continue
		}
		
		
		data := forwardList.SerializeForwardList()
		if len(data) > 0 {
			tmp := NewForwardList()
			tmp.DeserializeForwardList(data)
			
			current := tmp.head
			for current != nil {
				if current.person != "" {
					s.Put(current.person)
				}
				current = current.next
			}
		}
	}
}

func (s *Set) Print() {
	for i := 0; i < s.Size; i++ {
		bucket, err := s.Buckets.GetIndex(i)
		if err != nil {
			continue
		}
		
		forwardList, ok := bucket.(*ForwardList)
		if !ok {
			continue
		}
		
		fmt.Printf("[%d]: ", i)
		forwardList.Print()
	}
	fmt.Printf("Total elements: %d\n", s.Count)
}

func (s *Set) hash(key string) int {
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

func (s *Set) SerializeSet() []byte {
	if s.Count == 0 {
		return nil
	}

	var items []string

	for i := 0; i < s.Size; i++ {
		bucket, err := s.Buckets.GetIndex(i)
		if err != nil {
			continue
		}
		
		forwardList, ok := bucket.(*ForwardList)
		if !ok {
			continue
		}
		
		data := forwardList.SerializeForwardList()
		if len(data) == 0 {
			continue
		}

		ptr := 0
		end := len(data)

		if ptr+4 > end {
			continue
		}

		n := 0
		for j := 0; j < 4; j++ {
			n |= int(data[ptr+j]) << (j * 8)
		}
		ptr += 4

		for j := 0; j < n; j++ {
			if ptr+4 > end {
				break
			}

			sl := 0
			for k := 0; k < 4; k++ {
				sl |= int(data[ptr+k]) << (k * 8)
			}
			ptr += 4

			if ptr+sl > end {
				break
			}

			str := string(data[ptr : ptr+sl])
			items = append(items, str)
			ptr += sl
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

func (s *Set) DeserializeSet(data []byte) {
	if s.Buckets != nil {
		s.Buckets = nil
	}
	s.Count = 0
	s.Size = 0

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
	s.Buckets = NewArray(newSize)
	s.Size = newSize
	s.Count = 0

	for i := 0; i < newSize; i++ {
		s.Buckets.ReplaceIndex(NewForwardList(), i)
	}

	for i := 0; i < cnt; i++ {
		sl := 0
		for j := 0; j < 4; j++ {
			sl |= int(data[ptr+j]) << (j * 8)
		}
		ptr += 4

		val := string(data[ptr : ptr+sl])
		ptr += sl
		s.Put(val)
	}
}

func (s *Set) SetToJSON(name string, output map[string]interface{}) {
    if output["sets"] == nil {
        output["sets"] = make(map[string]interface{})
    }

    sets := output["sets"].(map[string]interface{})
    setData := make(map[string]interface{})
    setData["elements"] = make([]interface{}, 0)

    for i := 0; i < s.Size; i++ {
        bucket, err := s.Buckets.GetIndex(i)
        if err != nil {
            continue
        }
        
        forwardList, ok := bucket.(*ForwardList)
        if !ok {
            continue
        }

        elements := forwardList.GetAllElements()
        for _, element := range elements {
            exists := false
            for _, existing := range setData["elements"].([]interface{}) {
                if existing == element {
                    exists = true
                    break
                }
            }
            if !exists {
                setData["elements"] = append(setData["elements"].([]interface{}), element)
            }
        }
    }

    sets[name] = setData
}