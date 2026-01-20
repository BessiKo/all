#include "array.h"
#include "dvusvspisok.h"
#include "odnosvspisok.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

enum Structs { ARRAY, FLIST, DLIST, STACK, QUEUE, TREE };

#pragma pack(push, 1)
struct Header {
    int numOfHashes;
};

struct Hash {
    char name[64];
    int type;
    int size;
    int offset;
};
// Формат файла:
// [Header]                — 4 байта: количество записей (numOfHashes)
// [Hash][Hash]...[Hash]   — numOfHashes записей по 76 байт каждая (name[64] + type + size + offset)
// [DataBlock1][DataBlock2]...[DataBlockN] — сериализованные данные каждой структуры подряд
//
// Header: numOfHashes = 2
// Hash[0]: name="myarr", type=ARRAY, size=42
// Hash[1]: name="mytree", type=TREE, size=128
// Data: [42 байта массива][128 байт дерева]
#pragma pack(pop)

Hash* readHash(const string& filename, Header& header) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        header.numOfHashes = 0;
        return nullptr;
    }
    file.read(reinterpret_cast<char*>(&header.numOfHashes), sizeof(int)); // первое число кол-во
    if (header.numOfHashes <= 0) {
        return nullptr;
    }
    Hash* hashes = new Hash[header.numOfHashes];
    file.read(reinterpret_cast<char*>(hashes), sizeof(Hash) * header.numOfHashes);
    return hashes;
}

void writeHash(const string& filename, const Header& header, Hash* hashes) {
    ofstream file(filename, ios::binary);
    file.write(reinterpret_cast<const char*>(&header.numOfHashes), sizeof(int));
    file.write(reinterpret_cast<const char*>(hashes), sizeof(Hash) * header.numOfHashes);
}

void CREATE(const string& filename, const string& nameOfHash, int type) {
    Header header;
    Hash* hashes = readHash(filename, header);
    Hash* newHashes = new Hash[header.numOfHashes + 1];
    for (int i = 0; i < header.numOfHashes; i++) {
        newHashes[i] = hashes[i];
    }
    Hash& lastHash = newHashes[header.numOfHashes];
    memset(&lastHash, 0, sizeof(Hash));
    lastHash.type = type;
    strncpy(lastHash.name, nameOfHash.c_str(), sizeof(lastHash.name) - 1);
    header.numOfHashes++;
    writeHash(filename, header, newHashes);
    delete[] hashes;
    delete[] newHashes;
}

// Эта функция удаляет метаданные (запись в хеш-таблице).
// Блок данных в файле остаётся "мёртвым", но при перезаписи файла
// (при модификации других структур) он автоматически исключается из нового файла.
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
        if (i != deleteIndex) {
            newHashes[newIndex++] = hashes[i];
        }
    }

    header.numOfHashes--;

    writeHash(filename, header, newHashes);

    delete[] hashes;
    delete[] newHashes;
}

char* readDataBlock(const string& filename, int offset, int size) {
    ifstream file(filename, ios::binary);
    file.seekg(offset);
    char* buffer = new char[size];
    file.read(buffer, size);
    return buffer;
}

void writeDataBlock(const string& filename, int offset, const char* data, int size) {
    fstream file(filename, ios::binary | ios::in | ios::out);
    file.seekp(offset);
    file.write(data, size);
}

// Парсинг аргументов командной строки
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

// Извлекает следующий токен из потока: если начинается с ", читает до закрывающей "
string readQuotedToken(istringstream& iss) {
    iss >> ws; // Пропустить пробелы
    if (iss.eof())
        return "";

    char first = iss.peek();
    if (first == '"') {
        iss.get(); // Пропустить открывающую кавычку
        string s;
        getline(iss, s, '"'); // Читать до закрывающей кавычки
        return s;
    } else {
        string s;
        iss >> s;
        return s;
    }
}

int main(int argc, char* argv[]) {
    string filename = findFileName(argc, argv);
    string queryStr = findQuery(argc, argv);

    istringstream iss(queryStr);
    string cmd, name, typeStr;
    iss >> cmd >> name;
    if (cmd == "CREATE") {
        iss >> typeStr;
    }

    // if (cmd != "CREATE" && cmd != "MPUSH" && cmd != "MGET" && cmd != "MLEN" && cmd != "MINDEX" &&
    //     cmd != "MDELINDEX" && cmd != "MREPLACE" && cmd != "MPRINT" && cmd != "MDEL" &&
    //     cmd != "FPUSH" && cmd != "FGET" && cmd != "FLEN" && cmd != "FPRINT" && cmd != "FDEL" &&
    //     cmd != "LPUSH" && cmd != "LGET" && cmd != "LLEN" && cmd != "LPRINT" && cmd != "LDEL" &&
    //     cmd != "SPUSH" && cmd != "SPOP" && cmd != "SPEEK" && cmd != "SLEN" && cmd != "SPRINT" &&
    //     cmd != "SDEL" && cmd != "QPUSH" && cmd != "QPOP" && cmd != "QFRONT" && cmd != "QLEN" &&
    //     cmd != "QPRINT" && cmd != "QDEL" && cmd != "TINSERT" && cmd != "TDEL" && cmd != "TGET" &&
    //     cmd != "TPRINT" && cmd != "TPRINTW" && cmd != "TSIZE" && cmd != "PRINT" &&
    //     cmd != "TDELCOUNT" && cmd != "LDELVALUE" && cmd != "FDELVALUE" && cmd != "FTOEND") {
    //     cerr << "Неизвестная команда: " << cmd << "\n";
    //     return 1;
    // }

    // Чтение метаданных из файла
    Header header;
    Hash* hashes = readHash(filename, header);

    // Поиск структуры по имени
    Hash* target = nullptr;
    int idx = -1;
    if (hashes) {
        for (int i = 0; i < header.numOfHashes; ++i) {
            if (strncmp(hashes[i].name, name.c_str(), 63) == 0) {
                target = &hashes[i];
                idx = i;
                break;
            }
        }
    }

    if (cmd == "CREATE") {
        if (target) {
            cerr << "Ошибка: структура '" << name << "' уже существует\n";
            delete[] hashes;
            return 1;
        }
        int type;
        if (typeStr == "ARRAY") {
            type = ARRAY;
        } else if (typeStr == "QUEUE") {
            type = QUEUE;
        } else if (typeStr == "STACK") {
            type = STACK;
        } else if (typeStr == "FLIST") {
            type = FLIST;
        } else if (typeStr == "DLIST") {
            type = DLIST;
        } else if (typeStr == "TREE") {
            type = TREE;
        } else {
            cerr << "Неизвестный тип: " << typeStr
                 << " (допустимы: ARRAY, QUEUE, STACK, FLIST, DLIST, TREE)\n";
            delete[] hashes;
            return 1;
        }
        CREATE(filename, name, type);
        delete[] hashes;
        cout << "Структура '" << name << "' типа " << typeStr << " создана.\n";
        return 0;
    }

    if (!target) {
        cerr << "Ошибка: структура '" << name << "' не существует. Создайте её командой:\n"
             << "  ./ --file " << filename << " --query 'CREATE " << name << " <тип>'\n";
        delete[] hashes;
        return 1;
    }
    // Общий алгоритм обработки команды для любой структуры:
    // 1. Найти структуру по имени в хеш-таблице (target, idx)
    // 2. Загрузить ВСЕ блоки данных из файла в буфер allData
    // 3. Выделить подмассив allData[dataOffset : dataOffset + target->size]
    // 4. Десериализовать структуру из этого подмассива
    // 5. Выполнить команду (чтение/модификация)
    // 6. Если была модификация — сериализовать ОБНОВЛЁННУЮ структуру
    // 7. Перезаписать файл: обновить хеш-таблицу и заменить только свой блок данных
    // 8. Освободить всю память
    if (target->type == ARRAY) {

        // hashes[i].size — это размер сериализованного представления i-й структуры.
        // Мы суммируем все size, чтобы узнать, сколько байт нужно прочитать из файла, чтобы
        // получить все блоки данных сразу.
        int totalDataSize = 0;
        if (hashes) {
            for (int i = 0; i < header.numOfHashes; ++i) {
                totalDataSize += hashes[i].size;
            }
        }
        // Читаем всё содержимое блоков подряд в allData.

        char* allData = nullptr;
        if (totalDataSize > 0) {
            allData = new char[totalDataSize];
            ifstream file(filename, ios::binary);
            file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
            file.read(allData, totalDataSize);
        }
        // idx — индекс нашей структуры в хеш-таблице (мы его нашли ранее по имени).
        // Чтобы найти начало блока данных именно нашего массива, нужно просуммировать размеры всех
        // предыдущих блоков. Результат — dataOffset — это смещение в байтах от начала блока данных
        // до начала нашего массива.

        int dataOffset = 0;
        if (hashes) {
            for (int i = 0; i < idx; ++i) {
                dataOffset += hashes[i].size;
            }
        }
        // Функция deserializeArray читает этот буфер и воссоздаёт в памяти объект Array со всеми
        // строками.

        Array* arr = deserializeArray(allData + dataOffset, target->size);

        bool modified = false; // флаг будет установлен в true, если команда изменяет структуру
        // Если modified == true в конце обработки — нужно перезаписать файл, обновив блок данных
        // этой структуры.

        if (cmd == "MDEL") {
            DEL(filename, name);
            deleteArray(arr);
            delete[] hashes;
            delete[] allData;
            cout << "Массив '" << name << "' удалён.\n";
            return 0;
        }

        if (cmd == "MPRINT") {
            print(arr);
            deleteArray(arr);
            delete[] hashes;
            delete[] allData;
            return 0;
        }

        if (cmd == "MLEN") {
            cout << getLength(arr) << "\n";
            deleteArray(arr);
            delete[] hashes;
            delete[] allData;
            return 0;
        }

        if (cmd == "MINDEX") {
            string indexStr = readQuotedToken(iss);
            string value = readQuotedToken(iss);
            if (indexStr.empty() || value.empty()) {
                cerr << "MINDEX: требуется индекс и значение\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            try {
                int idx = stoi(indexStr);
                addIndex(arr, value, idx);
                modified = true;
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
        }

        if (cmd == "MDELINDEX") {
            string indexStr = readQuotedToken(iss);
            if (indexStr.empty()) {
                cerr << "MDELINDEX: требуется индекс\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            try {
                int idx = stoi(indexStr);
                deleteIndex(arr, idx);
                modified = true;
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
        }

        if (cmd == "MREPLACE") {
            string indexStr = readQuotedToken(iss);
            string value = readQuotedToken(iss);
            if (indexStr.empty() || value.empty()) {
                cerr << "MREPLACE: требуется индекс и новое значение\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            try {
                int idx = stoi(indexStr);
                replaceIndex(arr, value, idx);
                modified = true;
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
        }

        if (cmd == "MPUSH") {
            string val = readQuotedToken(iss);
            if (val.empty()) {
                cerr << "MPUSH: требуется значение\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            addToEnd(arr, val);
            modified = true;
        } else if (cmd == "MGET") {
            string sidx = readQuotedToken(iss);
            if (sidx.empty()) {
                cerr << "MGET: требуется индекс\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            try {
                int i = stoi(sidx);
                cout << getIndex(arr, i) << "\n";
            } catch (...) {
                cerr << "Ошибка индекса\n";
                deleteArray(arr);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
        }
        if (modified) {
            int newSize;
            char* newData = serializeArray(arr, newSize);

            // Вместо прямой перезаписи оригинального файла создаётся временный файл с
            // расширением.tmp.

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);
            // Копируем старую хеш-таблицу (hashes) в новую (newHashes).
            // Обновляем только размер блока данных для нашей структуры: newHashes[idx].size =
            // newSize.

            Header newHeader = header;
            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
            }
            newHashes[idx].size = newSize;

            out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes),
                      sizeof(Hash) * newHeader.numOfHashes);

            int currentOffset = 0;
            for (int i = 0; i < newHeader.numOfHashes; ++i) {
                if (i == idx) {
                    // Записываем ОБНОВЛЁННЫЙ блок нашей структуры
                    out.write(newData, newSize);
                    currentOffset += newSize;
                } else {
                    // Копируем СТАРЫЙ блок другой структуры из allData
                    int size = newHashes[i].size;
                    out.write(allData + currentOffset, size);
                    currentOffset += size;
                }
            }

            out.close();
            delete[] newHashes;
            delete[] newData;

            // Удаляем старый файл (remove).
            remove(filename.c_str());
            // Переименовываем временный в имя оригинального (rename).
            rename(tmpFile.c_str(), filename.c_str());
        }

        deleteArray(arr);
        delete[] hashes;
        delete[] allData;
        return 0;
    } else if (target->type == FLIST) {
        int totalDataSize = 0;
        if (hashes) {
            for (int i = 0; i < header.numOfHashes; ++i) {
                totalDataSize += hashes[i].size;
            }
        }

        char* allData = nullptr;
        if (totalDataSize > 0) {
            allData = new char[totalDataSize];
            ifstream file(filename, ios::binary);
            file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
            file.read(allData, totalDataSize);
        }

        int dataOffset = 0;
        if (hashes) {
            for (int i = 0; i < idx; ++i) {
                dataOffset += hashes[i].size;
            }
        }

        ForwardList* flist = deserializeForwardList(allData + dataOffset, target->size);
        bool modified = false;

        if (cmd == "FDEL") {
            DEL(filename, name);
            Delete(*flist);
            delete flist;
            delete[] hashes;
            delete[] allData;
            cout << "Список '" << name << "' удалён.\n";
            return 0;
        } else if (cmd == "FPUSH") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "FPUSH: требуется значение\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            AddBegin(*flist, value);
            modified = true;
        } else if (cmd == "FTOEND") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "FTOEND: требуется значение\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }

            // Если список пустой, добавляем в начало
            if (flist->head == nullptr) {
                AddBegin(*flist, value);
            } else {
                // Ищем последний элемент
                Node* current = flist->head;
                while (current->next != nullptr) {
                    current = current->next;
                }
                // Создаем новый узел и добавляем после последнего
                Node* newNode = new Node{value, nullptr};
                current->next = newNode;
            }
            modified = true;
        } else if (cmd == "FGET") {
            try {
                cout << GetHead(*flist) << "\n";
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
            }
            Delete(*flist);
            delete flist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "FLEN") {
            cout << GetLength(*flist) << "\n";
            Delete(*flist);
            delete flist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "FPRINT") {
            print(*flist);
            Delete(*flist);
            delete flist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "FDELFRONT") {
            if (flist->head == nullptr) {
                cerr << "FDELFRONT: список пустой\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteFront(*flist);
            modified = true;
        } else if (cmd == "FDELEND") {
            if (flist->head == nullptr) {
                cerr << "FDELEND: список пустой\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteEnd(*flist);
            modified = true;
        } else if (cmd == "FDELVALUE") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "FDELVALUE: требуется значение для удаления\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteNode(*flist, value);
            modified = true;
        } else if (cmd == "FADDAFTER") {
            string targetValue = readQuotedToken(iss);
            string newValue = readQuotedToken(iss);

            if (targetValue.empty() || newValue.empty()) {
                cerr << "FADDAFTER: требуется целевое значение и новое значение\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }

            AddAfter(*flist, targetValue, newValue);
            modified = true;

        } else if (cmd == "FSEARCH") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "FSEARCH: требуется значение для поиска\n";
                Delete(*flist);
                delete flist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }

            bool found = SearchNode(*flist, value);
            cout << (found ? "true" : "false") << "\n";

            Delete(*flist);
            delete flist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else {
            cerr << "Команда " << cmd << " не поддерживается для FLIST\n";
            Delete(*flist);
            delete flist;
            delete[] hashes;
            delete[] allData;
            return 1;
        }

        if (modified) {
            int newSize;
            char* newData = serializeForwardList(flist, newSize);

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);

            Header newHeader = header;
            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
            }
            newHashes[idx].size = newSize;

            out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes),
                      sizeof(Hash) * newHeader.numOfHashes);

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

        Delete(*flist);
        delete flist;
        delete[] hashes;
        delete[] allData;
        return 0;
    } else if (target->type == DLIST) {
        int totalDataSize = 0;
        if (hashes) {
            for (int i = 0; i < header.numOfHashes; ++i) {
                totalDataSize += hashes[i].size;
            }
        }

        char* allData = nullptr;
        if (totalDataSize > 0) {
            allData = new char[totalDataSize];
            ifstream file(filename, ios::binary);
            file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
            file.read(allData, totalDataSize);
        }

        int dataOffset = 0;
        if (hashes) {
            for (int i = 0; i < idx; ++i) {
                dataOffset += hashes[i].size;
            }
        }

        DoubleList* dlist = deserializeDoubleList(allData + dataOffset, target->size);
        bool modified = false;

        if (cmd == "DDEL") {
            DEL(filename, name);
            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            cout << "Двусвязный список '" << name << "' удалён.\n";
            return 0;
        } else if (cmd == "DPUSH") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "DPUSH: требуется значение\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            AddBegin(*dlist, value);
            modified = true;
        } else if (cmd == "DTOEND") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "DTOEND: требуется значение\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            AddEnd(*dlist, value);
            modified = true;
        } else if (cmd == "DGETHEAD") {
            try {
                cout << GetHead(*dlist) << "\n";
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
            }
            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "DGETTAIL") {
            try {
                cout << GetTail(*dlist) << "\n";
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
            }
            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "DLEN") {
            cout << GetLength(*dlist) << "\n";
            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "DPRINT") {
            print(*dlist);
            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "DDELFRONT") {
            if (dlist->head == nullptr) {
                cerr << "DDELFRONT: список пустой\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteHead(*dlist);
            modified = true;
        } else if (cmd == "DDELEND") {
            if (dlist->tail == nullptr) {
                cerr << "DDELEND: список пустой\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteTail(*dlist);
            modified = true;
        } else if (cmd == "DDELVALUE") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "DDELVALUE: требуется значение для удаления\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteNode(*dlist, value);
            modified = true;
        } else if (cmd == "DADDAFTER") {
            string targetValue = readQuotedToken(iss);
            string newValue = readQuotedToken(iss);

            if (targetValue.empty() || newValue.empty()) {
                cerr << "DADDAFTER: требуется целевое значение и новое значение\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }

            AddAfter(*dlist, targetValue, newValue);
            modified = true;
        } else if (cmd == "DADDBEFORE") {
            string targetValue = readQuotedToken(iss);
            string newValue = readQuotedToken(iss);

            if (targetValue.empty() || newValue.empty()) {
                cerr << "DADDBEFORE: требуется целевое значение и новое значение\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }

            AddBefore(*dlist, targetValue, newValue);
            modified = true;
        } else if (cmd == "DSEARCH") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "DSEARCH: требуется значение для поиска\n";
                Delete(*dlist);
                delete dlist;
                delete[] hashes;
                delete[] allData;
                return 1;
            }

            bool found = SearchNode(*dlist, value);
            cout << (found ? "true" : "false") << "\n";

            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            return 0;
        } else {
            cerr << "Команда " << cmd << " не поддерживается для DLIST\n";
            Delete(*dlist);
            delete dlist;
            delete[] hashes;
            delete[] allData;
            return 1;
        }

        if (modified) {
            int newSize;
            char* newData = serializeDoubleList(dlist, newSize);

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);

            Header newHeader = header;
            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
            }
            newHashes[idx].size = newSize;

            out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes),
                      sizeof(Hash) * newHeader.numOfHashes);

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

        Delete(*dlist);
        delete dlist;
        delete[] hashes;
        delete[] allData;
        return 0;
    } else if (target->type == STACK) {
        int totalDataSize = 0;
        if (hashes) {
            for (int i = 0; i < header.numOfHashes; ++i) {
                totalDataSize += hashes[i].size;
            }
        }

        char* allData = nullptr;
        if (totalDataSize > 0) {
            allData = new char[totalDataSize];
            ifstream file(filename, ios::binary);
            file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
            file.read(allData, totalDataSize);
        }

        int dataOffset = 0;
        if (hashes) {
            for (int i = 0; i < idx; ++i) {
                dataOffset += hashes[i].size;
            }
        }

        Stack* st = deserializeStack(allData + dataOffset, target->size);
        bool modified = false;

        if (cmd == "SDEL") {
            DEL(filename, name);
            EatBurger(st); // освобождает память
            delete[] hashes;
            delete[] allData;
            cout << "Стек '" << name << "' удалён.\n";
            return 0;
        }

        if (cmd == "SPUSH") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "SPUSH: требуется значение\n";
                EatBurger(st);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            push(st, value);
            modified = true;
        } else if (cmd == "SPOP") {
            pop(st);
            modified = true;
        } else if (cmd == "SPEEK") {
            try {
                cout << peek(st) << "\n";
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
            }
            EatBurger(st);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "SLEN") {
            int len = 0;
            SNode* cur = st->head;
            while (cur) {
                len++;
                cur = cur->next;
            }
            cout << len << "\n";
            EatBurger(st);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "SPRINT") {
            print(st);
            EatBurger(st);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else {
            cerr << "Команда " << cmd << " не поддерживается для STACK\n";
            EatBurger(st);
            delete[] hashes;
            delete[] allData;
            return 1;
        }

        if (modified) {
            int newSize;
            char* newData = serializeStack(st, newSize);

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);

            Header newHeader = header;
            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
            }
            newHashes[idx].size = newSize;

            out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes),
                      sizeof(Hash) * newHeader.numOfHashes);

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

        EatBurger(st);
        delete[] hashes;
        delete[] allData;
        return 0;
    } else if (target->type == QUEUE) {
        int totalDataSize = 0;
        if (hashes) {
            for (int i = 0; i < header.numOfHashes; ++i) {
                totalDataSize += hashes[i].size;
            }
        }

        char* allData = nullptr;
        if (totalDataSize > 0) {
            allData = new char[totalDataSize];
            ifstream file(filename, ios::binary);
            file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
            file.read(allData, totalDataSize);
        }

        int dataOffset = 0;
        if (hashes) {
            for (int i = 0; i < idx; ++i) {
                dataOffset += hashes[i].size;
            }
        }

        Queue* q = deserializeQueue(allData + dataOffset, target->size);
        bool modified = false;

        if (cmd == "QDEL") {
            DEL(filename, name);
            DeleteQueue(q);
            delete[] hashes;
            delete[] allData;
            cout << "Очередь '" << name << "' удалена.\n";
            return 0;
        }

        if (cmd == "QPUSH") {
            string value = readQuotedToken(iss);
            if (value.empty()) {
                cerr << "QPUSH: требуется значение\n";
                DeleteQueue(q);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            push(q, value);
            modified = true;
        } else if (cmd == "QPOP") {
            pop(q);
            modified = true;
        } else if (cmd == "QFRONT") {
            try {
                cout << front(q) << "\n";
            } catch (const exception& e) {
                cerr << "Ошибка: " << e.what() << "\n";
            }
            DeleteQueue(q);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "QLEN") {
            int len = 0;
            QNode* cur = q->head;
            while (cur) {
                len++;
                cur = cur->next;
            }
            cout << len << "\n";
            DeleteQueue(q);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "QPRINT") {
            print(q);
            DeleteQueue(q);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else {
            cerr << "Команда " << cmd << " не поддерживается для QUEUE\n";
            DeleteQueue(q);
            delete[] hashes;
            delete[] allData;
            return 1;
        }

        if (modified) {
            int newSize;
            char* newData = serializeQueue(q, newSize);

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);

            Header newHeader = header;
            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
            }
            newHashes[idx].size = newSize;

            out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes),
                      sizeof(Hash) * newHeader.numOfHashes);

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

        DeleteQueue(q);
        delete[] hashes;
        delete[] allData;
        return 0;
    } else if (target->type == TREE) {
        int totalDataSize = 0;
        if (hashes) {
            for (int i = 0; i < header.numOfHashes; ++i) {
                totalDataSize += hashes[i].size;
            }
        }

        char* allData = nullptr;
        if (totalDataSize > 0) {
            allData = new char[totalDataSize];
            ifstream file(filename, ios::binary);
            file.seekg(sizeof(Header) + sizeof(Hash) * header.numOfHashes);
            file.read(allData, totalDataSize);
        }

        int dataOffset = 0;
        if (hashes) {
            for (int i = 0; i < idx; ++i) {
                dataOffset += hashes[i].size;
            }
        }

        TNode* tree = deserializeTree(allData + dataOffset, target->size);
        bool modified = false;

        if (cmd == "TDEL") {
            DEL(filename, name);
            FreeTree(tree);
            delete[] hashes;
            delete[] allData;
            cout << "Дерево '" << name << "' удалено.\n";
            return 0;
        }

        if (cmd == "TINSERT") {
            int value;
            if (!(iss >> value)) {
                cerr << "TINSERT: требуется целое число\n";
                FreeTree(tree);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            InsertValue(tree, value);
            modified = true;
        } else if (cmd == "TDELCOUNT") {
            int value;
            if (!(iss >> value)) {
                cerr << "TDELCOUNT: требуется целое число\n";
                FreeTree(tree);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            if (!IsFind(tree, value)) {
                cerr << "TDELCOUNT: значение " << value << " не найдено в дереве\n";
                FreeTree(tree);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            DeleteValue(tree, value);
            modified = true;
        } else if (cmd == "TGET") {
            int value;
            if (!(iss >> value)) {
                cerr << "TGET: требуется целое число\n";
                FreeTree(tree);
                delete[] hashes;
                delete[] allData;
                return 1;
            }
            cout << (IsFind(tree, value) ? "true" : "false") << "\n";
            FreeTree(tree);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "TPRINT") {
            // Вывод в порядке возрастания (inorder)
            InorderPrint(tree);
            cout << "\n";
            FreeTree(tree);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "TPRINTW") {
            // PrintWidth(tree);
            PrintTreePretty(tree, "", false);
            FreeTree(tree);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else if (cmd == "TSIZE") {
            cout << GetTreeSize(tree) << "\n";
            FreeTree(tree);
            delete[] hashes;
            delete[] allData;
            return 0;
        } else {
            cerr << "Команда " << cmd << " не поддерживается для TREE\n";
            FreeTree(tree);
            delete[] hashes;
            delete[] allData;
            return 1;
        }

        if (modified) {
            int newSize;
            char* newData = serializeTree(tree, newSize);

            string tmpFile = filename + ".tmp";
            ofstream out(tmpFile, ios::binary);

            Header newHeader = header;
            Hash* newHashes = new Hash[header.numOfHashes];
            for (int i = 0; i < header.numOfHashes; ++i) {
                newHashes[i] = hashes[i];
            }
            newHashes[idx].size = newSize;

            out.write(reinterpret_cast<const char*>(&newHeader.numOfHashes), sizeof(int));
            out.write(reinterpret_cast<const char*>(newHashes),
                      sizeof(Hash) * newHeader.numOfHashes);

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

        FreeTree(tree);
        delete[] hashes;
        delete[] allData;
        return 0;
    } else {
        cerr << "Ошибка: команда " << cmd << " не поддерживается для этого типа структуры\n";
        delete[] hashes;
        return 1;
    }
}