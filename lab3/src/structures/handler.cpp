
#include "handler.h"

// Формат файла:
// [Header]                — 4 байта: количество записей (numOfHashes)
// [Hash][Hash]...[Hash]   — numOfHashes записей по 76 байт каждая (name[64] + type + size + offset)
// [DataBlock1][DataBlock2]...[DataBlockN] — сериализованные данные каждой структуры подряд
//
// Header: numOfHashes = 2
// Hash[0]: name="myarr", type=ARRAY, size=42
// Hash[1]: name="mytree", type=TREE, size=128
// Data: [42 байта массива][128 байт дерева]

// Чтение метаданных структур из бинарного файла
Hash* readHash(const string& filename, Header& header) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        header.numOfHashes = 0;
        return nullptr;
    }
    // Чтение заголовка (количество структур)
    file.read(reinterpret_cast<char*>(&header.numOfHashes), sizeof(int));
    if (header.numOfHashes <= 0)
        return nullptr;
    // Выделение памяти и чтение массива структур
    Hash* hashes = new Hash[header.numOfHashes];
    file.read(reinterpret_cast<char*>(hashes), sizeof(Hash) * header.numOfHashes);
    return hashes;
}

// Запись метаданных структур в бинарный файл
void writeHash(const string& filename, const Header& header, Hash* hashes) {
    ofstream file(filename, ios::binary);
    // Запись заголовка
    file.write(reinterpret_cast<const char*>(&header.numOfHashes), sizeof(int));
    // Запись массива структур
    file.write(reinterpret_cast<const char*>(hashes), sizeof(Hash) * header.numOfHashes);
}

// Создание новой структуры данных
void CREATE(const string& filename, const string& nameOfHash, int type) {
    Header header;
    Hash* hashes = readHash(filename, header);
    // Создание нового массива с увеличенным размером
    Hash* newHashes = new Hash[header.numOfHashes + 1];
    // Копирование существующих структур
    for (int i = 0; i < header.numOfHashes; i++)
        newHashes[i] = hashes[i];
    // Инициализация новой структуры
    Hash& lastHash = newHashes[header.numOfHashes];
    memset(&lastHash, 0, sizeof(Hash)); // Обнуление памяти
    lastHash.type = type;
    strncpy(lastHash.name, nameOfHash.c_str(), sizeof(lastHash.name) - 1);
    header.numOfHashes++;
    writeHash(filename, header, newHashes);
    delete[] hashes;
    delete[] newHashes;
}

// Удаление структуры данных
void DEL(const string& filename, const string& nameOfHash) {
    Header header;
    Hash* hashes = readHash(filename, header);
    if (header.numOfHashes <= 0 || !hashes) {
        delete[] hashes;
        return;
    }
    // Поиск индекса удаляемой структуры
    int deleteIndex = -1;
    for (int i = 0; i < header.numOfHashes; ++i) {
        if (strncmp(hashes[i].name, nameOfHash.c_str(), 63) == 0) {
            deleteIndex = i;
            break;
        }
    }
    if (deleteIndex == -1) {
        delete[] hashes;
        return;
    }
    // Создание нового массива без удаляемой структуры
    Hash* newHashes = new Hash[header.numOfHashes - 1];
    int newIndex = 0;
    for (int i = 0; i < header.numOfHashes; ++i) {
        if (i != deleteIndex)
            newHashes[newIndex++] = hashes[i];
    }
    header.numOfHashes--;
    writeHash(filename, header, newHashes);
    delete[] hashes;
    delete[] newHashes;
}

// Чтение строки в кавычках или без из потока
string readQuotedToken(istringstream& iss) {
    iss >> ws; // Пропуск пробелов
    if (iss.eof())
        return "";
    char first = iss.peek();
    if (first == '"') {
        iss.get(); // Пропуск открывающей кавычки
        string s;
        getline(iss, s, '"'); // Чтение до закрывающей кавычки
        return s;
    } else {
        string s;
        iss >> s;
        return s;
    }
}

string findFileName(int argc, char* argv[]) {
    for (int i = 0; i < argc - 1; i++) {
        if (string(argv[i]) == "--file")
            return argv[i + 1];
    }
    return "";
}

string findQuery(int argc, char* argv[]) {
    for (int i = 0; i < argc - 1; i++) {
        if (string(argv[i]) == "--query")
            return argv[i + 1];
    }
    return "";
}

void handleArray(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, char* allData, int dataOffset, int idx, Header& header) {
    Array<string> arr;
    arr.deserializeArray(allData + dataOffset, target.size);

    if (cmd == "MDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "Array '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "MPRINT") {
        arr.print();
    } else if (cmd == "MLEN") {
        cout << arr.getLength() << "\n";
    } else if (cmd == "MPUSH") {
        string val = readQuotedToken(iss);
        if (val.empty()) {
            cerr << "MPUSH requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        arr.addToEnd(val);
        bool modified = true;
        int newSize = 0;
        char* newData = arr.serializeArray(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "MGET") {
        string sidx = readQuotedToken(iss);
        if (sidx.empty()) {
            cerr << "MGET requires index\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        try {
            int i = stoi(sidx);
            cout << arr.getIndex(i) << "\n";
        } catch (...) {
            cerr << "Invalid index\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
    } else if (cmd == "MDELINDEX") {
        string indexStr = readQuotedToken(iss);
        if (indexStr.empty()) {
            cerr << "MDELINDEX requires index\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        try {
            int idx = stoi(indexStr);
            arr.deleteIndex(idx);
            bool modified = true;
            int newSize = 0;
            char* newData = arr.serializeArray(newSize);
            finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
            exit(0);
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleForwardList(const string& filename, const Hash& target, const string& cmd,
                       istringstream& iss, Hash* hashes, char* allData, int dataOffset, int idx,
                       Header& header) {
    ForwardList flist;
    flist.deserializeForwardList(allData + dataOffset, target.size);

    if (cmd == "FDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "List '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "FPRINT") {
        flist.print();
    } else if (cmd == "FLEN") {
        cout << flist.GetLength() << "\n";
    } else if (cmd == "FPUSH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "FPUSH requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        flist.AddBegin(value);
        bool modified = true;
        int newSize = 0;
        char* newData = flist.serializeForwardList(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "FGET") {
        try {
            cout << flist.GetHead() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleDoubleList(const string& filename, const Hash& target, const string& cmd,
                      istringstream& iss, Hash* hashes, char* allData, int dataOffset, int idx,
                      Header& header) {
    DoubleList dlist;
    dlist.deserializeDoubleList(allData + dataOffset, target.size);

    if (cmd == "DDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "List '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "DPRINT") {
        dlist.print();
    } else if (cmd == "DLEN") {
        cout << dlist.GetLength() << "\n";
    } else if (cmd == "DPUSH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "DPUSH requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        dlist.AddBegin(value);
        bool modified = true;
        int newSize = 0;
        char* newData = dlist.serializeDoubleList(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "DGETHEAD") {
        try {
            cout << dlist.GetHead() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleStack(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, char* allData, int dataOffset, int idx, Header& header) {
    Stack st;
    st.deserializeStack(allData + dataOffset, target.size);

    if (cmd == "SDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "Stack '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "SPRINT") {
        st.print();
    } else if (cmd == "SPUSH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "SPUSH requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        st.push(value);
        bool modified = true;
        int newSize = 0;
        char* newData = st.serializeStack(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "SPOP") {
        st.pop();
        bool modified = true;
        int newSize = 0;
        char* newData = st.serializeStack(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "SPEEK") {
        try {
            cout << st.peek() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleQueue(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, char* allData, int dataOffset, int idx, Header& header) {
    Queue q;
    q.deserializeQueue(allData + dataOffset, target.size);

    if (cmd == "QDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "Queue '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "QPRINT") {
        q.print();
    } else if (cmd == "QPUSH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "QPUSH requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        q.push(value);
        bool modified = true;
        int newSize = 0;
        char* newData = q.serializeQueue(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "QPOP") {
        q.pop();
        bool modified = true;
        int newSize = 0;
        char* newData = q.serializeQueue(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "QFRONT") {
        try {
            cout << q.front() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleTree(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, char* allData, int dataOffset, int idx, Header& header) {
    RBTree tree;
    tree.deserializeTree(allData + dataOffset, target.size);

    if (cmd == "TDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "Tree '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "TPRINT") {
        tree.InorderPrint();
    } else if (cmd == "TSIZE") {
        cout << tree.GetTreeSize() << "\n";
    } else if (cmd == "TINSERT") {
        int value;
        if (!(iss >> value)) {
            cerr << "TINSERT requires integer\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        tree.InsertValue(value);
        bool modified = true;
        int newSize = 0;
        char* newData = tree.serializeTree(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "TDELCOUNT") {
        int value;
        if (!(iss >> value)) {
            cerr << "TDELCOUNT requires integer\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        if (!tree.IsFind(value)) {
            cerr << "Value " << value << " not found\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        tree.DeleteValue(value);
        bool modified = true;
        int newSize = 0;
        char* newData = tree.serializeTree(newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "TGET") {
        int value;
        if (!(iss >> value)) {
            cerr << "TGET requires integer\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        cout << (tree.IsFind(value) ? "true" : "false") << "\n";
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleChains(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                  Hash* hashes, char* allData, int dataOffset, int idx, Header& header) {
    Set<string> set(10);
    if (target.size > 0 && allData != nullptr) {
        deserializeSet(set, allData + dataOffset, target.size);
    }

    if (cmd == "HDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "Hash table '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "HPRINT") {
        set.print();
    } else if (cmd == "HPUT") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HPUT requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        set.put(value);
        bool modified = true;
        int newSize = 0;
        char* newData = serializeSet(set, newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "HCONTAINS") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HCONTAINS requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        cout << (set.contains(value) ? "true" : "false") << "\n";
    } else if (cmd == "HREMOVE") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HREMOVE requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        if (set.del(value)) {
            bool modified = true;
            int newSize = 0;
            char* newData = serializeSet(set, newSize);
            finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
            exit(0);
        } else {
            cout << "Value not found\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void handleOpen(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, char* allData, int dataOffset, int idx, Header& header) {
    OpenSet<string> set(10);
    if (target.size > 0 && allData != nullptr) {
        deserializeOpenSet(set, allData + dataOffset, target.size);
    }

    if (cmd == "HDEL") {
        DEL(filename, target.name);
        delete[] hashes;
        delete[] allData;
        cout << "Hash table '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "HPRINT") {
        set.print();
    } else if (cmd == "HPUT") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HPUT requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        set.put(value);
        bool modified = true;
        int newSize = 0;
        char* newData = serializeOpenSet(set, newSize);
        finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
        exit(0);
    } else if (cmd == "HCONTAINS") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HCONTAINS requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        cout << (set.find(value) ? "true" : "false") << "\n";
    } else if (cmd == "HREMOVE") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HREMOVE requires value\n";
            delete[] hashes;
            delete[] allData;
            exit(1);
        }
        if (set.del(value)) {
            bool modified = true;
            int newSize = 0;
            char* newData = serializeOpenSet(set, newSize);
            finalizeWrite(filename, newData, newSize, hashes, allData, idx, header);
            exit(0);
        } else {
            cout << "Value not found\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        delete[] hashes;
        delete[] allData;
        exit(1);
    }

    delete[] hashes;
    delete[] allData;
    exit(0);
}

void finalizeWrite(const string& filename, char* newData, int newSize, Hash* hashes, char* allData,
                   int idx, Header& header) {
    if (!newData)
        return;

    string tmpFile = filename + ".tmp";
    ofstream out(tmpFile, ios::binary);

    Header newHeader = header;
    Hash* newHashes = new Hash[header.numOfHashes];
    for (int i = 0; i < header.numOfHashes; ++i)
        newHashes[i] = hashes[i];
    newHashes[idx].size = newSize;

    out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
    out.write(reinterpret_cast<const char*>(newHashes), sizeof(Hash) * newHeader.numOfHashes);

    int currentOffset = 0;
    for (int i = 0; i < newHeader.numOfHashes; ++i) {
        if (i == idx) {
            out.write(newData, newSize);
            currentOffset += newSize;
        } else {
            out.write(allData + currentOffset, newHashes[i].size);
            currentOffset += newHashes[i].size;
        }
    }

    out.close();
    delete[] newHashes;
    delete[] newData;
    remove(filename.c_str());
    rename(tmpFile.c_str(), filename.c_str());
}
