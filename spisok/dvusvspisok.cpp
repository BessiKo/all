#include "dvusvspisok.h"
#include <cstring>

void CreateDL(DoubleList& dList, string keyBegin) {
    dList.head = new DNode{keyBegin, nullptr, nullptr};
    dList.tail = dList.head;
}

void AddBegin(DoubleList& dList, string key) {
    DNode* newNode = new DNode{key, nullptr, dList.head};

    if (dList.head != nullptr) {
        dList.head->prev = newNode;
    }
    dList.head = newNode;

    if (dList.tail == nullptr) {
        dList.tail = newNode;
    }
}

void AddEnd(DoubleList& dList, string key) {
    DNode* newNode = new DNode{key, dList.tail, nullptr};

    if (dList.tail != nullptr) {
        dList.tail->next = newNode;
    }
    dList.tail = newNode;

    if (dList.head == nullptr) {
        dList.head = newNode;
    }
}

void print(DoubleList& dList) {
    cout << "Streets list:" << endl;
    DNode* current = dList.head;
    while (current != nullptr) {
        cout << current->street << " ";
        current = current->next;
    }
    cout << endl << endl;
}

string GetHead(const DoubleList& dList) {
    if (dList.head == nullptr) {
        throw runtime_error("Список пуст");
    }
    return dList.head->street;
}

string GetTail(const DoubleList& dList) {
    if (dList.tail == nullptr) {
        throw runtime_error("Список пуст");
    }
    return dList.tail->street;
}

int GetLength(const DoubleList& dList) {
    int count = 0;
    DNode* current = dList.head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

bool SearchNode(DoubleList& dList, const string& name) {
    DNode* current = dList.head;
    while (current != nullptr) {
        if (current->street == name) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void DeleteHead(DoubleList& dList) {
    if (dList.head == nullptr)
        return;

    DNode* nodeToDelete = dList.head;
    dList.head = dList.head->next;

    if (dList.head != nullptr) {
        dList.head->prev = nullptr;
    } else {
        dList.tail = nullptr;
    }

    delete nodeToDelete;
}

// Удаление хвоста
void DeleteTail(DoubleList& dList) {
    if (dList.tail == nullptr)
        return;

    DNode* nodeToDelete = dList.tail;
    dList.tail = dList.tail->prev;

    if (dList.tail != nullptr) {
        dList.tail->next = nullptr;
    } else {
        dList.head = nullptr;
    }

    delete nodeToDelete;
}

void DeleteNode(DoubleList& dList, const string& name) {
    if (dList.head == nullptr)
        return;

    if (dList.head->street == name) {
        DeleteHead(dList);
        return;
    }

    if (dList.tail->street == name) {
        DeleteTail(dList);
        return;
    }

    DNode* current = dList.head->next;
    while (current != nullptr && current != dList.tail) {
        if (current->street == name) {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;
            return;
        }
        current = current->next;
    }
}

void Delete(DoubleList& dList) {
    DNode* current = dList.head;
    while (current != nullptr) {
        DNode* next = current->next;
        delete current;
        current = next;
    }
    dList.head = nullptr;
    dList.tail = nullptr;
}

void AddAfter(DoubleList& list, const string& targetValue, const string& newValue) {
    if (list.head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить после элемента\n";
        return;
    }

    DNode* current = list.head;
    while (current != nullptr) {
        if (current->street == targetValue) {
            DNode* newNode = new DNode{newValue, current, current->next};

            if (current->next != nullptr) {
                current->next->prev = newNode;
            } else {
                list.tail = newNode;
            }

            current->next = newNode;
            return;
        }
        current = current->next;
    }

    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

void AddBefore(DoubleList& list, const string& targetValue, const string& newValue) {
    if (list.head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить до элемента\n";
        return;
    }

    if (list.head->street == targetValue) {
        AddBegin(list, newValue);
        return;
    }

    DNode* current = list.head;
    while (current != nullptr) {
        if (current->street == targetValue) {
            DNode* newNode = new DNode{newValue, current->prev, current};

            current->prev->next = newNode;
            current->prev = newNode;
            return;
        }
        current = current->next;
    }

    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

char* serializeDoubleList(const DoubleList* dList, int& outSize) {
    if (!dList) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    DNode* current = dList->head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->street.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = GetLength(*dList);
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = dList->head;
    while (current) {
        const string& s = current->street;
        int strLen = static_cast<int>(s.size());
        memcpy(ptr, &strLen, sizeof(int));
        ptr += sizeof(int);
        memcpy(ptr, s.data(), strLen);
        ptr += strLen;
        current = current->next;
    }

    outSize = totalSize;
    return buffer;
}

DoubleList* deserializeDoubleList(const char* data, int size) {
    if (!data || size == 0) {
        DoubleList* dList = new DoubleList{nullptr, nullptr};
        return dList;
    }

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end) {
        DoubleList* dList = new DoubleList{nullptr, nullptr};
        return dList;
    }

    int len;
    memcpy(&len, ptr, sizeof(int));
    ptr += sizeof(int);

    DoubleList* dList = new DoubleList{nullptr, nullptr};

    for (int i = 0; i < len; ++i) {
        if (ptr + sizeof(int) > end)
            break;
        int strLen;
        memcpy(&strLen, ptr, sizeof(int));
        ptr += sizeof(int);
        if (ptr + strLen > end)
            break;
        string val(ptr, strLen);
        ptr += strLen;

        if (i == 0) {
            CreateDL(*dList, val);
        } else {
            AddEnd(*dList, val);
        }
    }

    return dList;
}