package main

import (
	"bytes"
	"encoding/binary"
	"errors"
)

type ANode struct {
	SongName string
}

type Array struct {
	Head []ANode
}

func CreateEmptyArray() *Array {
	return &Array{Head: []ANode{}}
}

func DeleteArray(arr *Array) {
	// GC handles memory in Go
}

func GetArrayLength(arr *Array) int {
	if arr == nil {
		return 0
	}
	return len(arr.Head)
}

func AddToArrayEnd(arr *Array, name string) {
	arr.Head = append(arr.Head, ANode{SongName: name})
}

func GetIndex(arr *Array, idx int) (string, error) {
	if arr == nil || idx < 0 || idx >= len(arr.Head) {
		return "", errors.New("invalid index")
	}
	return arr.Head[idx].SongName, nil
}

func ReplaceIndex(arr *Array, name string, idx int) error {
	if arr == nil || idx < 0 || idx >= len(arr.Head) {
		return errors.New("invalid index")
	}
	arr.Head[idx].SongName = name
	return nil
}

func AddIndex(arr *Array, name string, idx int) error {
	if arr == nil || idx < 0 || idx > len(arr.Head) {
		return errors.New("invalid index")
	}
	arr.Head = append(arr.Head[:idx], append([]ANode{{SongName: name}}, arr.Head[idx:]...)...)
	return nil
}

func DeleteIndex(arr *Array, idx int) error {
	if arr == nil || idx < 0 || idx >= len(arr.Head) {
		return errors.New("invalid index")
	}
	arr.Head = append(arr.Head[:idx], arr.Head[idx+1:]...)
	return nil
}

func PrintArray(arr *Array) {
	if arr == nil {
		println("Плейлист не существует (nil)")
		return
	}
	if len(arr.Head) == 0 {
		println("Плейлист пуст")
		return
	}
	for i, node := range arr.Head {
		println(i+1, ")", node.SongName)
	}
}

func SerializeArray(arr *Array) []byte {
	buf := new(bytes.Buffer)
	binary.Write(buf, binary.LittleEndian, int32(len(arr.Head)))
	for _, node := range arr.Head {
		b := []byte(node.SongName)
		binary.Write(buf, binary.LittleEndian, int32(len(b)))
		buf.Write(b)
	}
	return buf.Bytes()
}

func DeserializeArray(data []byte) *Array {
	arr := CreateEmptyArray()
	if len(data) == 0 {
		return arr
	}
	buf := bytes.NewReader(data)
	var n int32
	if err := binary.Read(buf, binary.LittleEndian, &n); err != nil {
		return arr
	}
	for i := int32(0); i < n; i++ {
		var strlen int32
		if err := binary.Read(buf, binary.LittleEndian, &strlen); err != nil {
			break
		}
		b := make([]byte, strlen)
		if _, err := buf.Read(b); err != nil {
			break
		}
		arr.Head = append(arr.Head, ANode{SongName: string(b)})
	}
	return arr
}
