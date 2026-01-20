package main

import (
	"flag"
	"encoding/binary"
	"fmt"
	"io"
	"os"
	"strings"
)

const (
	ARRAY = iota
	FLIST
	DLIST
	STACK
	QUEUE
	// TREE is omitted
)

type Header struct {
	NumOfHashes int32
}

type Hash struct {
	Name   [64]byte
	Type   int32
	Size   int32
	Offset int32
}

func readHash(filename string) ([]Hash, Header, error) {
	file, err := os.Open(filename)
	if err != nil {
		return nil, Header{}, err
	}
	defer file.Close()
	var header Header
	if err := binary.Read(file, binary.LittleEndian, &header.NumOfHashes); err != nil {
		return nil, header, err
	}
	hashes := make([]Hash, header.NumOfHashes)
	if err := binary.Read(file, binary.LittleEndian, &hashes); err != nil {
		return nil, header, err
	}
	return hashes, header, nil
}

func writeHash(filename string, header Header, hashes []Hash) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	if err := binary.Write(file, binary.LittleEndian, header.NumOfHashes); err != nil {
		return err
	}
	return binary.Write(file, binary.LittleEndian, hashes)
}

func main() {
	fileFlag := flag.String("file", "", "data file")
	queryFlag := flag.String("query", "", "command")
	flag.Parse()
	filename := *fileFlag
	queryStr := *queryFlag
	if filename == "" || queryStr == "" {
		fmt.Println("Usage: --file <file> --query <command>")
		return
	}
	parts := strings.Fields(queryStr)
	if len(parts) < 2 {
		fmt.Println("Invalid command")
		return
	}
	cmd, name := parts[0], parts[1]
	typeStr := ""
	if cmd == "CREATE" && len(parts) > 2 {
		typeStr = parts[2]
	}
	hashes, header, _ := readHash(filename)
	var idx = -1
	for i, h := range hashes {
		if strings.TrimRight(string(h.Name[:]), "\x00") == name {
			idx = i
			break
		}
	}
	if cmd == "CREATE" {
		if idx != -1 {
			fmt.Println("Ошибка: структура уже существует")
			return
		}
		var typ int32
		switch typeStr {
		case "ARRAY":
			typ = ARRAY
		case "QUEUE":
			typ = QUEUE
		case "STACK":
			typ = STACK
		case "FLIST":
			typ = FLIST
		case "DLIST":
			typ = DLIST
		default:
			fmt.Println("Неизвестный тип:", typeStr)
			return
		}
		var h Hash
		copy(h.Name[:], name)
		h.Type = typ
		h.Size = 0
		h.Offset = 0
		hashes = append(hashes, h)
		header.NumOfHashes++
		writeHash(filename, header, hashes)
		fmt.Println("Структура", name, "создана.")
		return
	}
	if idx == -1 {
		fmt.Println("Ошибка: структура не существует")
		return
	}
	target := hashes[idx]
	// Read all data blocks
	file, err := os.Open(filename)
	if err != nil {
		fmt.Println("Ошибка чтения файла")
		return
	}
	defer file.Close()
	file.Seek(int64(binary.Size(Header{})+binary.Size(Hash{})*int(header.NumOfHashes)), io.SeekStart)
	totalDataSize := 0
	for _, h := range hashes {
		totalDataSize += int(h.Size)
	}
	allData := make([]byte, totalDataSize)
	file.Read(allData)
	dataOffset := 0
	for i := 0; i < idx; i++ {
		dataOffset += int(hashes[i].Size)
	}
	dataBlock := allData[dataOffset : dataOffset+int(target.Size)]
	modified := false
	switch target.Type {
	case ARRAY:
		arr := DeserializeArray(dataBlock)
		switch cmd {
		case "MPRINT":
			PrintArray(arr)
		case "MLEN":
			fmt.Println(GetArrayLength(arr))
		case "MPUSH":
			if len(parts) < 3 {
				fmt.Println("MPUSH: требуется значение")
				return
			}
			AddToArrayEnd(arr, parts[2])
			modified = true
		case "MGET":
			if len(parts) < 3 {
				fmt.Println("MGET: требуется индекс")
				return
			}
			idx, _ := parseInt(parts[2])
			val, err := GetIndex(arr, idx)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			fmt.Println(val)
		case "MREPLACE":
			if len(parts) < 4 {
				fmt.Println("MREPLACE: требуется индекс и значение")
				return
			}
			idx, _ := parseInt(parts[2])
			err := ReplaceIndex(arr, parts[3], idx)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			modified = true
		case "MINDEX":
			if len(parts) < 4 {
				fmt.Println("MINDEX: требуется индекс и значение")
				return
			}
			idx, _ := parseInt(parts[2])
			err := AddIndex(arr, parts[3], idx)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			modified = true
		case "MDELINDEX":
			if len(parts) < 3 {
				fmt.Println("MDELINDEX: требуется индекс")
				return
			}
			idx, _ := parseInt(parts[2])
			err := DeleteIndex(arr, idx)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			modified = true
		case "MDEL":
			// Remove from hashes
			hashes = append(hashes[:idx], hashes[idx+1:]...)
			header.NumOfHashes--
			writeHash(filename, header, hashes)
			fmt.Println("Массив удалён")
			return
		default:
			fmt.Println("Неизвестная команда для ARRAY")
			return
		}
		if modified {
			newData := SerializeArray(arr)
			hashes[idx].Size = int32(len(newData))
			// Write back all data
			writeAllData(filename, header, hashes, allData, idx, newData)
		}
	case FLIST:
		flist := DeserializeForwardList(dataBlock)
		switch cmd {
		case "FPRINT":
			PrintForwardList(flist)
		case "FLEN":
			fmt.Println(GetForwardListLength(flist))
		case "FPUSH":
			if len(parts) < 3 {
				fmt.Println("FPUSH: требуется значение")
				return
			}
			AddBegin(flist, parts[2])
			modified = true
		case "FTOEND":
			if len(parts) < 3 {
				fmt.Println("FTOEND: требуется значение")
				return
			}
			AddToForwardListEnd(flist, parts[2])
			modified = true
		case "FGET":
			val, err := GetHead(flist)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			fmt.Println(val)
		case "FDEL":
			hashes = append(hashes[:idx], hashes[idx+1:]...)
			header.NumOfHashes--
			writeHash(filename, header, hashes)
			fmt.Println("Список удалён")
			return
		default:
			fmt.Println("Неизвестная команда для FLIST")
			return
		}
		if modified {
			newData := SerializeForwardList(flist)
			hashes[idx].Size = int32(len(newData))
			writeAllData(filename, header, hashes, allData, idx, newData)
		}
	case DLIST:
		dlist := DeserializeDoubleList(dataBlock)
		switch cmd {
		case "DPRINT":
			PrintDoubleList(dlist)
		case "DLEN":
			fmt.Println(GetLengthDL(dlist))
		case "DPUSH":
			if len(parts) < 3 {
				fmt.Println("DPUSH: требуется значение")
				return
			}
			AddToDoubleListBegin(dlist, parts[2])
			modified = true
		case "DTOEND":
			if len(parts) < 3 {
				fmt.Println("DTOEND: требуется значение")
				return
			}
			AddToDoubleListEnd(dlist, parts[2])
			modified = true
		case "DGETHEAD":
			val, err := GetHeadDL(dlist)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			fmt.Println(val)
		case "DGETTAIL":
			val, err := GetTailDL(dlist)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			fmt.Println(val)
		case "DDEL":
			hashes = append(hashes[:idx], hashes[idx+1:]...)
			header.NumOfHashes--
			writeHash(filename, header, hashes)
			fmt.Println("Двусвязный список удалён")
			return
		default:
			fmt.Println("Неизвестная команда для DLIST")
			return
		}
		if modified {
			newData := SerializeDoubleList(dlist)
			hashes[idx].Size = int32(len(newData))
			writeAllData(filename, header, hashes, allData, idx, newData)
		}
	case STACK:
		st := DeserializeStack(dataBlock)
		switch cmd {
		case "SPRINT":
			PrintStack(st)
		case "SPUSH":
			if len(parts) < 3 {
				fmt.Println("SPUSH: требуется значение")
				return
			}
			Push(st, parts[2])
			modified = true
		case "SPOP":
			Pop(st)
			modified = true
		case "SPEEK":
			val, err := Peek(st)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			fmt.Println(val)
		case "SDEL":
			hashes = append(hashes[:idx], hashes[idx+1:]...)
			header.NumOfHashes--
			writeHash(filename, header, hashes)
			fmt.Println("Стек удалён")
			return
		default:
			fmt.Println("Неизвестная команда для STACK")
			return
		}
		if modified {
			newData := SerializeStack(st)
			hashes[idx].Size = int32(len(newData))
			writeAllData(filename, header, hashes, allData, idx, newData)
		}
	case QUEUE:
		q := DeserializeQueue(dataBlock)
		switch cmd {
		case "QPRINT":
			PrintQueue(q)
		case "QPUSH":
			if len(parts) < 3 {
				fmt.Println("QPUSH: требуется значение")
				return
			}
			PushQ(q, parts[2])
			modified = true
		case "QPOP":
			PopQ(q)
			modified = true
		case "QFRONT":
			val, err := Front(q)
			if err != nil {
				fmt.Println("Ошибка:", err)
				return
			}
			fmt.Println(val)
		case "QDEL":
			hashes = append(hashes[:idx], hashes[idx+1:]...)
			header.NumOfHashes--
			writeHash(filename, header, hashes)
			fmt.Println("Очередь удалена")
			return
		default:
			fmt.Println("Неизвестная команда для QUEUE")
			return
		}
		if modified {
			newData := SerializeQueue(q)
			hashes[idx].Size = int32(len(newData))
			writeAllData(filename, header, hashes, allData, idx, newData)
		}
	default:
		fmt.Println("Не поддерживается для этого типа")
	}
}

func parseInt(s string) (int, error) {
	var i int
	_, err := fmt.Sscanf(s, "%d", &i)
	return i, err
}

func writeAllData(filename string, header Header, hashes []Hash, allData []byte, idx int, newData []byte) {
	tmpFile := filename + ".tmp"
	f, _ := os.Create(tmpFile)
	defer f.Close()
	binary.Write(f, binary.LittleEndian, header.NumOfHashes)
	binary.Write(f, binary.LittleEndian, hashes)
	offset := 0
	for i := 0; i < len(hashes); i++ {
		if i == idx {
			f.Write(newData)
			offset += len(newData)
		} else {
			f.Write(allData[offset : offset+int(hashes[i].Size)])
			offset += int(hashes[i].Size)
		}
	}
	f.Close()
	os.Remove(filename)
	os.Rename(tmpFile, filename)
}
