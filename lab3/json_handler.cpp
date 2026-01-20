#include "json_handler.h"
#include <fstream>

using namespace std;

// Чтение JSON данных из файла с обработкой ошибок
json readJSONData(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        return json::object(); // Возвращаем пустой объект если файл не открылся
    }
    json data;
    try {
        data = json::parse(file); // Парсинг JSON с обработкой исключений
    } catch (const exception& e) {
        // Если файл пустой или поврежден, возвращаем пустой объект
        file.close();
        return json::object();
    }
    file.close();
    return data;
}

// Запись JSON данных в файл с красивым форматированием
void writeJSONData(const string& filename, const json& data) {
    ofstream file(filename);
    file << data.dump(4); // Отступ 4 пробела для читаемости
    file.close();
}

// Чтение метаданных структур из JSON файла
Hash* readHash(const string& filename, Header& header) {
    json data = readJSONData(filename);

    // Извлечение количества структур из заголовка
    if (data.contains("header") && data["header"].contains("numOfHashes")) {
        header.numOfHashes = data["header"]["numOfHashes"];
    } else {
        header.numOfHashes = 0;
        return nullptr;
    }

    if (header.numOfHashes <= 0)
        return nullptr;

    // Выделение памяти под массив структур
    Hash* hashes = new Hash[header.numOfHashes];

    // Заполнение данных структур из JSON
    if (data.contains("hashes")) {
        int i = 0;
        for (auto& hashData : data["hashes"]) {
            // Копирование имени с ограничением длины
            strncpy(hashes[i].name, hashData["name"].get<string>().c_str(),
                    sizeof(hashes[i].name) - 1);
            hashes[i].type = hashData["type"];
            hashes[i].size = hashData.value("size", 0); // Значение по умолчанию
            hashes[i].offset = hashData.value("offset", 0);
            i++;
        }
    }

    return hashes;
}

// Запись метаданных структур в JSON файл
void writeHash(const string& filename, const Header& header, Hash* hashes) {
    json data = readJSONData(filename);

    // Обновление заголовка
    data["header"]["numOfHashes"] = header.numOfHashes;

    // Создание массива структур
    json hashesArray = json::array();
    for (int i = 0; i < header.numOfHashes; i++) {
        json hashData;
        hashData["name"] = string(hashes[i].name);
        hashData["type"] = hashes[i].type;
        hashData["size"] = hashes[i].size;
        hashData["offset"] = hashes[i].offset;
        hashesArray.push_back(hashData);
    }

    data["hashes"] = hashesArray;
    writeJSONData(filename, data);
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

    // Создание пустой структуры данных в JSON
    json data = readJSONData(filename);
    switch (type) {
    case ARRAY:
        data["arrays"][nameOfHash]["length"] = 0;
        data["arrays"][nameOfHash]["elements"] = json::array();
        break;
    case FLIST:
        data["forwardlists"][nameOfHash]["elements"] = json::array();
        break;
    case DLIST:
        data["doublelists"][nameOfHash]["elements"] = json::array();
        break;
    case STACK:
        data["stacks"][nameOfHash]["elements"] = json::array();
        break;
    case QUEUE:
        data["queues"][nameOfHash]["elements"] = json::array();
        break;
    case TREE:
        data["trees"][nameOfHash]["elements"] = json::array();
        break;
    case CHAINS:
        data["sets"][nameOfHash]["elements"] = json::array();
        break;
    case OPEN:
        data["opensets"][nameOfHash]["elements"] = json::array();
        break;
    }

    writeJSONData(filename, data);

    delete[] hashes;
    delete[] newHashes;
}

void DEL(const string& filename, const string& nameOfHash) {
    Header header;
    Hash* hashes = readHash(filename, header);
    if (header.numOfHashes <= 0 || !hashes) {
        delete[] hashes;
        return;
    }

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

    Hash* newHashes = new Hash[header.numOfHashes - 1];
    int newIndex = 0;
    for (int i = 0; i < header.numOfHashes; ++i) {
        if (i != deleteIndex)
            newHashes[newIndex++] = hashes[i];
    }
    header.numOfHashes--;

    writeHash(filename, header, newHashes);

    // Удаляем данные структуры
    json data = readJSONData(filename);

    // Определяем тип и удаляем соответствующий раздел
    int type = hashes[deleteIndex].type;
    switch (type) {
    case ARRAY:
        if (data.contains("arrays") && data["arrays"].contains(nameOfHash)) {
            data["arrays"].erase(nameOfHash);
        }
        break;
    case FLIST:
        if (data.contains("forwardlists") && data["forwardlists"].contains(nameOfHash)) {
            data["forwardlists"].erase(nameOfHash);
        }
        break;
    case DLIST:
        if (data.contains("doublelists") && data["doublelists"].contains(nameOfHash)) {
            data["doublelists"].erase(nameOfHash);
        }
        break;
    case STACK:
        if (data.contains("stacks") && data["stacks"].contains(nameOfHash)) {
            data["stacks"].erase(nameOfHash);
        }
        break;
    case QUEUE:
        if (data.contains("queues") && data["queues"].contains(nameOfHash)) {
            data["queues"].erase(nameOfHash);
        }
        break;
    case TREE:
        if (data.contains("trees") && data["trees"].contains(nameOfHash)) {
            data["trees"].erase(nameOfHash);
        }
        break;
    case CHAINS:
        if (data.contains("sets") && data["sets"].contains(nameOfHash)) {
            data["sets"].erase(nameOfHash);
        }
        break;
    case OPEN:
        if (data.contains("opensets") && data["opensets"].contains(nameOfHash)) {
            data["opensets"].erase(nameOfHash);
        }
        break;
    }

    writeJSONData(filename, data);

    delete[] hashes;
    delete[] newHashes;
}

string readQuotedToken(istringstream& iss) {
    iss >> ws;
    if (iss.eof())
        return "";
    char first = iss.peek();
    if (first == '"') {
        iss.get();
        string s;
        getline(iss, s, '"');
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
                 Hash* hashes, json& data, int idx, Header& header) {

    Array<string> arr(target.name, data);

    if (cmd == "MDEL") {
        DEL(filename, target.name);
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
            exit(1);
        }
        arr.addToEnd(val);

        // Обновляем данные в JSON
        json newData = readJSONData(filename);
        arr.arrayToJSON(target.name, newData);
        writeJSONData(filename, newData);
        exit(0);
    } else if (cmd == "MGET") {
        string sidx = readQuotedToken(iss);
        if (sidx.empty()) {
            cerr << "MGET requires index\n";
            exit(1);
        }
        try {
            int i = stoi(sidx);
            cout << arr.getIndex(i) << "\n";
        } catch (...) {
            cerr << "Invalid index\n";
            exit(1);
        }
    } else if (cmd == "MDELINDEX") {
        string indexStr = readQuotedToken(iss);
        if (indexStr.empty()) {
            cerr << "MDELINDEX requires index\n";
            exit(1);
        }
        try {
            int delIdx = stoi(indexStr); // Изменил имя переменной, чтобы не конфликтовало
            arr.deleteIndex(delIdx);

            // Обновляем данные в JSON
            json newData = readJSONData(filename);
            arr.arrayToJSON(target.name, newData);
            writeJSONData(filename, newData);
            exit(0);
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
            exit(1);
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleForwardList(const string& filename, const Hash& target, const string& cmd,
                       istringstream& iss, Hash* hashes, json& data, int idx, Header& header) {

    ForwardList flist(target.name, data);

    if (cmd == "FDEL") {
        DEL(filename, target.name);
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
            exit(1);
        }
        flist.AddBegin(value);
        flist.forwardListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "FGET") {
        try {
            cout << flist.GetHead() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "FGETTAIL") {
        try {
            cout << flist.GetTail() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "FSEARCH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "FSEARCH requires value\n";
            exit(1);
        }
        cout << (flist.SearchNode(value) ? "true" : "false") << "\n";
    } else if (cmd == "FDELHEAD") {
        flist.DeleteHead();
        flist.forwardListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "FDELTAIL") {
        flist.DeleteTail();
        flist.forwardListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "FDELNODE") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "FDELNODE requires value\n";
            exit(1);
        }
        flist.DeleteNode(value);
        flist.forwardListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleDoubleList(const string& filename, const Hash& target, const string& cmd,
                      istringstream& iss, Hash* hashes, json& data, int idx, Header& header) {

    DoubleList dlist(target.name, data);

    if (cmd == "DDEL") {
        DEL(filename, target.name);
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
            exit(1);
        }
        dlist.AddBegin(value);
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "DPUSHEND") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "DPUSHEND requires value\n";
            exit(1);
        }
        dlist.AddEnd(value);
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "DGETHEAD") {
        try {
            cout << dlist.GetHead() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "DGETTAIL") {
        try {
            cout << dlist.GetTail() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else if (cmd == "DSEARCH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "DSEARCH requires value\n";
            exit(1);
        }
        cout << (dlist.SearchNode(value) ? "true" : "false") << "\n";
    } else if (cmd == "DDELHEAD") {
        dlist.DeleteHead();
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "DDELTAIL") {
        dlist.DeleteTail();
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "DDELNODE") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "DDELNODE requires value\n";
            exit(1);
        }
        dlist.DeleteNode(value);
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "DADDAFTER") {
        string targetVal = readQuotedToken(iss);
        string newVal = readQuotedToken(iss);
        if (targetVal.empty() || newVal.empty()) {
            cerr << "DADDAFTER requires target and new value\n";
            exit(1);
        }
        dlist.AddAfter(targetVal, newVal);
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "DADDBEFORE") {
        string targetVal = readQuotedToken(iss);
        string newVal = readQuotedToken(iss);
        if (targetVal.empty() || newVal.empty()) {
            cerr << "DADDBEFORE requires target and new value\n";
            exit(1);
        }
        dlist.AddBefore(targetVal, newVal);
        dlist.doubleListToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleStack(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, json& data, int idx, Header& header) {

    Stack st(target.name, data);

    if (cmd == "SDEL") {
        DEL(filename, target.name);
        cout << "Stack '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "SPRINT") {
        st.print();
    } else if (cmd == "SPUSH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "SPUSH requires value\n";
            exit(1);
        }
        st.push(value);
        st.stackToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "SPOP") {
        st.pop();
        st.stackToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "SPEEK") {
        try {
            cout << st.peek() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleQueue(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                 Hash* hashes, json& data, int idx, Header& header) {

    Queue q(target.name, data);

    if (cmd == "QDEL") {
        DEL(filename, target.name);
        cout << "Queue '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "QPRINT") {
        q.print();
    } else if (cmd == "QPUSH") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "QPUSH requires value\n";
            exit(1);
        }
        q.push(value);
        q.queueToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "QPOP") {
        q.pop();
        q.queueToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "QFRONT") {
        try {
            cout << q.front() << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleTree(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, json& data, int idx, Header& header) {

    RBTree tree(target.name, data);

    if (cmd == "TDEL") {
        DEL(filename, target.name);
        cout << "Tree '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "TPRINT") {
        tree.InorderPrint();
    } else if (cmd == "TPRINTPRETTY") {
        tree.PrintTreePretty();
    } else if (cmd == "TPRINTWIDTH") {
        tree.PrintWidth();
    } else if (cmd == "TPRINTPRE") {
        tree.PreoderPrint();
    } else if (cmd == "TPRINTPOST") {
        tree.PostorderPrint();
    } else if (cmd == "TSIZE") {
        cout << tree.GetTreeSize() << "\n";
    } else if (cmd == "TINSERT") {
        int value;
        if (!(iss >> value)) {
            cerr << "TINSERT requires integer\n";
            exit(1);
        }
        tree.InsertValue(value);
        tree.treeToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "TDELCOUNT") {
        int value;
        if (!(iss >> value)) {
            cerr << "TDELCOUNT requires integer\n";
            exit(1);
        }
        if (!tree.IsFind(value)) {
            cerr << "Value " << value << " not found\n";
            exit(1);
        }
        tree.DeleteValue(value);
        tree.treeToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "TGET") {
        int value;
        if (!(iss >> value)) {
            cerr << "TGET requires integer\n";
            exit(1);
        }
        cout << (tree.IsFind(value) ? "true" : "false") << "\n";
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleChains(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                  Hash* hashes, json& data, int idx, Header& header) {

    Set<string> set(target.name, data);

    if (cmd == "HDEL") {
        DEL(filename, target.name);
        cout << "Hash table '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "HPRINT") {
        set.print();
    } else if (cmd == "HPUT") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HPUT requires value\n";
            exit(1);
        }
        set.put(value);
        set.setToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "HCONTAINS") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HCONTAINS requires value\n";
            exit(1);
        }
        cout << (set.contains(value) ? "true" : "false") << "\n";
    } else if (cmd == "HREMOVE") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HREMOVE requires value\n";
            exit(1);
        }
        if (set.del(value)) {
            set.setToJSON(target.name, data);
            writeJSONData(filename, data);
            exit(0);
        } else {
            cout << "Value not found\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void handleOpen(const string& filename, const Hash& target, const string& cmd, istringstream& iss,
                Hash* hashes, json& data, int idx, Header& header) {

    OpenSet<string> set(target.name, data);

    if (cmd == "HDEL") {
        DEL(filename, target.name);
        cout << "Hash table '" << target.name << "' deleted\n";
        exit(0);
    } else if (cmd == "HPRINT") {
        set.print();
    } else if (cmd == "HPUT") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HPUT requires value\n";
            exit(1);
        }
        set.put(value);
        set.openSetToJSON(target.name, data);
        writeJSONData(filename, data);
        exit(0);
    } else if (cmd == "HCONTAINS") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HCONTAINS requires value\n";
            exit(1);
        }
        cout << (set.find(value) ? "true" : "false") << "\n";
    } else if (cmd == "HREMOVE") {
        string value = readQuotedToken(iss);
        if (value.empty()) {
            cerr << "HREMOVE requires value\n";
            exit(1);
        }
        if (set.del(value)) {
            set.openSetToJSON(target.name, data);
            writeJSONData(filename, data);
            exit(0);
        } else {
            cout << "Value not found\n";
        }
    } else {
        cerr << "Unknown command: " << cmd << "\n";
        exit(1);
    }
}

void finalizeWriteJSON(const string& filename, json& data, Hash* hashes, int idx, Header& header) {
    writeJSONData(filename, data);
}