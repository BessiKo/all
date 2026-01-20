#include "doublelist.h"

DoubleList::DoubleList() : head(nullptr), tail(nullptr) {}

DoubleList::DoubleList(const string& name, const json& input) : head(nullptr), tail(nullptr) {
    if (input.contains("doublelists") && input["doublelists"].contains(name)) {
        auto& elements = input["doublelists"][name]["elements"];
        for (auto& element : elements) {
            if (head == nullptr) {
                CreateDL(element);
            } else {
                AddEnd(element);
            }
        }
    }
}

DoubleList::~DoubleList() { Delete(); }

void DoubleList::CreateDL(string keyBegin) {
    head = new DNode{keyBegin, nullptr, nullptr};
    tail = head;
}

void DoubleList::AddBegin(string key) {
    DNode* newNode = new DNode{key, nullptr, head};

    if (head != nullptr) {
        head->prev = newNode;
    }
    head = newNode;

    if (tail == nullptr) {
        tail = newNode;
    }
}

void DoubleList::AddEnd(string key) {
    DNode* newNode = new DNode{key, tail, nullptr};

    if (tail != nullptr) {
        tail->next = newNode;
    }
    tail = newNode;

    if (head == nullptr) {
        head = newNode;
    }
}

void DoubleList::print() {
    cout << "Streets list:" << endl;
    DNode* current = head;
    while (current != nullptr) {
        cout << current->street << " ";
        current = current->next;
    }
    cout << endl << endl;
}

string DoubleList::GetHead() const {
    if (head == nullptr) {
        throw runtime_error("Список пуст");
    }
    return head->street;
}

string DoubleList::GetTail() const {
    if (tail == nullptr) {
        throw runtime_error("Список пуст");
    }
    return tail->street;
}

int DoubleList::GetLength() const {
    int count = 0;
    DNode* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

bool DoubleList::SearchNode(const string& name) {
    DNode* current = head;
    while (current != nullptr) {
        if (current->street == name) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void DoubleList::DeleteHead() {
    if (head == nullptr)
        return;

    DNode* nodeToDelete = head;
    head = head->next;

    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr;
    }

    delete nodeToDelete;
}

void DoubleList::DeleteTail() {
    if (tail == nullptr)
        return;

    DNode* nodeToDelete = tail;
    tail = tail->prev;

    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }

    delete nodeToDelete;
}

void DoubleList::DeleteNode(const string& name) {
    if (head == nullptr)
        return;

    if (head->street == name) {
        DeleteHead();
        return;
    }

    if (tail->street == name) {
        DeleteTail();
        return;
    }

    DNode* current = head->next;
    while (current != nullptr && current != tail) {
        if (current->street == name) {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;
            return;
        }
        current = current->next;
    }
}

void DoubleList::Delete() {
    DNode* current = head;
    while (current != nullptr) {
        DNode* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}

void DoubleList::AddAfter(const string& targetValue, const string& newValue) {
    if (head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить после элемента\n";
        return;
    }

    DNode* current = head;
    while (current != nullptr) {
        if (current->street == targetValue) {
            DNode* newNode = new DNode{newValue, current, current->next};

            if (current->next != nullptr) {
                current->next->prev = newNode;
            } else {
                tail = newNode;
            }

            current->next = newNode;
            return;
        }
        current = current->next;
    }

    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

void DoubleList::AddBefore(const string& targetValue, const string& newValue) {
    if (head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить до элемента\n";
        return;
    }

    if (head->street == targetValue) {
        AddBegin(newValue);
        return;
    }

    DNode* current = head;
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

char* DoubleList::serializeDoubleList(int& outSize) const {
    if (!head) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    DNode* current = head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->street.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = GetLength();
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = head;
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

void DoubleList::deserializeDoubleList(const char* data, int size) {
    Delete();

    if (!data || size == 0) {
        return;
    }

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end) {
        return;
    }

    int len;
    memcpy(&len, ptr, sizeof(int));
    ptr += sizeof(int);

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
            CreateDL(val);
        } else {
            AddEnd(val);
        }
    }
}

void DoubleList::doubleListToJSON(const string& name, json& output) {
    output["doublelists"][name]["elements"] = json::array();

    DNode* current = head;
    while (current != nullptr) {
        output["doublelists"][name]["elements"].push_back(current->street);
        current = current->next;
    }
}