package structures

import (
	"errors"
	"fmt"
)

// Array - динамический массив с возможностью сериализации
type Array struct {
	head []interface{} // Базовый срез для хранения элементов
	len  int           // Текущая длина массива
}

func NewArray(size int) *Array {
	if size > 0 {
		return &Array{
			head: make([]interface{}, size), // Выделение памяти заранее
			len:  size,
		}
	}
	return &Array{
		head: nil,
		len:  0,
	}
}

// NewArrayFromJSON создает массив из JSON данных
func NewArrayFromJSON(name string, input map[string]interface{}) *Array {
    if arrays, ok := input["arrays"].(map[string]interface{}); ok {
        if arrData, ok := arrays[name].(map[string]interface{}); ok {
            var length int
            switch v := arrData["length"].(type) {
            case float64:
                length = int(v)
            case int:
                length = v
            case int64:
                length = int(v)
            default:
                length = 0
            }
            
            if length > 0 {
                head := make([]interface{}, length)
                
                // Копирование элементов с проверкой границ
                if elements, ok := arrData["elements"].([]interface{}); ok {
                    for i, entry := range elements {
                        if i < length {
                            head[i] = entry
                        }
                    }
                }
                
                return &Array{
                    head: head,
                    len:  length,
                }
            }
        }
    }
    
    return &Array{
        head: nil,
        len:  0,
    }
}

func (a *Array) GetLength() int {
	return a.len
}

func (a *Array) IsHeadNull() bool {
	return a.head == nil
}

// AddToEnd добавляет элемент в конец с переаллокацией всего массива - O(n)
func (a *Array) AddToEnd(element interface{}) {
	newNode := make([]interface{}, a.len+1) // Создание нового массива
	
	for i := 0; i < a.len; i++ {
		newNode[i] = a.head[i] // Копирование всех элементов
	}
	
	newNode[a.len] = element
	
	a.head = newNode
	a.len++
}

func (a *Array) GetIndex(index int) (interface{}, error) {
	if index < 0 || index >= a.len {
		return nil, errors.New("invalid index")
	}
	return a.head[index], nil
}

func (a *Array) ReplaceIndex(element interface{}, index int) error {
	if index < 0 || index >= a.len {
		return errors.New("invalid index")
	}
	a.head[index] = element
	return nil
}

// AddIndex вставляет элемент по индексу со сдвигом элементов - O(n)
func (a *Array) AddIndex(element interface{}, index int) error {
	if index < 0 || index > a.len {
		return errors.New("invalid index")
	}
	
	newArray := make([]interface{}, a.len+1)
	
	i := 0
	for ; i < index; i++ {
		newArray[i] = a.head[i] // Копирование до индекса
	}
	
	newArray[index] = element
	
	for ; i < a.len; i++ {
		newArray[i+1] = a.head[i] // Копирование после индекса со сдвигом
	}
	
	a.head = newArray
	a.len++
	
	return nil
}

// DeleteIndex удаляет элемент по индексу со сдвигом - O(n)
func (a *Array) DeleteIndex(index int) error {
	if index < 0 || index >= a.len {
		return errors.New("invalid index")
	}
	if a.len == 0 {
		return errors.New("cannot delete from empty array")
	}
	
	if a.len == 1 {
		a.head = nil
		a.len = 0
		return nil
	}
	
	newArray := make([]interface{}, a.len-1)
	
	// Копирование элементов до удаляемого индекса
	for i := 0; i < index; i++ {
		newArray[i] = a.head[i]
	}
	
	// Копирование элементов после удаляемого индекса
	for i := index; i < a.len-1; i++ {
		newArray[i] = a.head[i+1]
	}
	
	a.head = newArray
	a.len--
	
	return nil
}

func (a *Array) Print() {
	if a.len == 0 {
		fmt.Println("Array is empty")
		return
	}
	
	for i := 0; i < a.len; i++ {
		fmt.Printf("%d) %v\n", i+1, a.head[i])
	}
	fmt.Println()
}

// ArrayToJSON сохраняет массив в структуру JSON для сериализации
func (a *Array) ArrayToJSON(name string, output map[string]interface{}) {
	if output["arrays"] == nil {
		output["arrays"] = make(map[string]interface{})
	}
	
	arrays := output["arrays"].(map[string]interface{})
	arrData := make(map[string]interface{})
	
	arrData["length"] = a.len
	elements := make([]interface{}, 0)
	
	for i := 0; i < a.len; i++ {
		elements = append(elements, a.head[i])
	}
	
	arrData["elements"] = elements
	arrays[name] = arrData
}

// SerializeArray сериализует массив в бинарный формат
func (a *Array) SerializeArray() []byte {
	if a.head == nil {
		return nil
	}
	
	// Расчет общего размера: 8 байт на длину массива + (8 байт + данные) на каждый элемент
	totalSize := 8 
	
	for i := 0; i < a.len; i++ {
		str, ok := a.head[i].(string)
		if ok {
			totalSize += 8 // Длина строки
			totalSize += len(str) // Данные строки
		} else {
			// Конвертация нестроковых значений в строку
			str = fmt.Sprintf("%v", a.head[i])
			totalSize += 8 
			totalSize += len(str)
		}
	}
	
	buffer := make([]byte, totalSize)
	ptr := 0
	
	// Запись длины массива
	arrayLen := int64(a.len)
	for i := 0; i < 8; i++ {
		buffer[ptr+i] = byte(arrayLen >> (i * 8))
	}
	ptr += 8
	
	
	// Запись каждого элемента: длина строки (8 байт) + данные
	for i := 0; i < a.len; i++ {
		var str string
		if s, ok := a.head[i].(string); ok {
			str = s
		} else {
			str = fmt.Sprintf("%v", a.head[i]) // Универсальная конвертация
		}
		
		strLen := int64(len(str))
		for j := 0; j < 8; j++ {
			buffer[ptr+j] = byte(strLen >> (j * 8))
		}
		ptr += 8
		
		copy(buffer[ptr:], str)
		ptr += len(str)
	}
	
	return buffer
}

// DeserializeArray десериализует массив из бинарных данных с проверкой границ
func (a *Array) DeserializeArray(data []byte) {
	if a.head != nil {
		a.head = nil
		a.len = 0
	}
	
	if len(data) == 0 {
		return
	}
	
	ptr := 0
	end := len(data)
	
	// Чтение длины массива
	if ptr+8 > end {
		return
	}
	
	arrayLen := int64(0)
	for i := 0; i < 8; i++ {
		arrayLen |= int64(data[ptr+i]) << (i * 8) // Little-endian
	}
	ptr += 8
	
	if arrayLen == 0 {
		return
	}
	
	head := make([]interface{}, arrayLen)
	
	// Чтение каждого элемента с проверкой границ буфера
	for i := int64(0); i < arrayLen; i++ {
		if ptr+8 > end {
			return // Недостаточно данных для длины строки
		}
		
		// Чтение длины строки
		strLen := int64(0)
		for j := 0; j < 8; j++ {
			strLen |= int64(data[ptr+j]) << (j * 8)
		}
		ptr += 8
		
		if ptr+int(strLen) > end {
			return // Недостаточно данных для строки
		}
		
		str := string(data[ptr : ptr+int(strLen)])
		head[i] = str // Все элементы сохраняются как строки
		ptr += int(strLen)
	}
	
	a.head = head
	a.len = int(arrayLen)
}