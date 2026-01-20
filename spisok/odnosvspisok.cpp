#include "odnosvspisok.h"
#include <cstring>

// создание
void CreateFL(ForwardList& fList, string keyBegin) { fList.head = new Node{keyBegin, nullptr}; }

// до головы
void AddBegin(ForwardList& fList, string key) {
    Node* newNode = new Node;
    newNode->person = key;
    newNode->next = fList.head;
    fList.head = newNode;
}

// после хвоста
void AddEnd(ForwardList& fList, string key) {
    Node* newNode = new Node;
    newNode->person = key;
    newNode->next = nullptr;

    if (fList.head == nullptr) {
        fList.head = newNode;
        return;
    }

    Node* current = fList.head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

// вывод
void print(ForwardList& fList) {
    cout << "Happy friend" << endl;
    Node* current = fList.head;
    while (current != nullptr) {
        cout << current->person << " ";
        current = current->next;
    }
    cout << endl << endl;
}

// Чтение головы списка
string GetHead(const ForwardList& flist) {
    if (flist.head == nullptr) {
        throw runtime_error("Список пуст");
    }
    return flist.head->person;
}

// Чтение хвоста списка
string GetTail(const ForwardList& flist) {
    if (flist.head == nullptr) {
        throw runtime_error("Список пуст");
    }

    Node* current = flist.head;
    while (current->next != nullptr) {
        current = current->next;
    }
    return current->person;
}

// Получение длины списка
int GetLength(const ForwardList& flist) {
    int count = 0;
    Node* current = flist.head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

bool SearchNode(ForwardList& flist, const string& name) {
    Node* current = flist.head;
    while (current != nullptr) {
        if (current->person == name) {
            return true;
        }
        current = current->next;
    }
    return false;
}

// удаление головы
void DeleteHead(ForwardList& flist) {
    if (flist.head == nullptr)
        return;

    Node* newHead = flist.head->next;
    delete flist.head;
    flist.head = newHead;
}

// удаление хвоста
void DeleteTail(ForwardList& flist) {
    if (flist.head == nullptr)
        return;

    if (flist.head->next == nullptr) {
        delete flist.head;
        flist.head = nullptr;
        return;
    }

    Node* current = flist.head;
    while (current->next->next != nullptr) {
        current = current->next;
    }
    delete current->next;
    current->next = nullptr;
}

// удалить ноду по значению
void DeleteNode(ForwardList& flist, const string& name) {
    if (flist.head == nullptr)
        return;

    if (flist.head->person == name) {
        DeleteHead(flist);
        return;
    }

    Node* current = flist.head;
    while (current->next != nullptr && current->next->person != name) {
        current = current->next;
    }

    if (current->next != nullptr && current->next->person == name) {
        Node* nodeToDelete = current->next;
        current->next = nodeToDelete->next;
        delete nodeToDelete;
    }
}

// удаление списка
void Delete(ForwardList& flist) {
    Node* current = flist.head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
}
void AddToEnd(ForwardList& list, const string& value) {
    Node* newNode = new Node{value, nullptr};

    if (list.head == nullptr) {
        list.head = newNode;
    } else {
        Node* current = list.head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
}
// Удаление с начала
void DeleteFront(ForwardList& list) {
    if (list.head == nullptr) {
        cerr << "Ошибка: список пустой\n";
        return;
    }
    Node* temp = list.head;
    list.head = list.head->next;
    delete temp;
}

// Удаление с конца
void DeleteEnd(ForwardList& list) {
    if (list.head == nullptr) {
        cerr << "Ошибка: список пустой\n";
        return;
    }

    // Если в списке только один элемент
    if (list.head->next == nullptr) {
        delete list.head;
        list.head = nullptr;
        return;
    }

    // Ищем предпоследний элемент
    Node* current = list.head;
    while (current->next->next != nullptr) {
        current = current->next;
    }

    // Удаляем последний элемент
    delete current->next;
    current->next = nullptr;
}

void AddAfter(ForwardList& list, const string& targetValue, const string& newValue) {
    if (list.head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить после элемента\n";
        return;
    }

    // Ищем узел с целевым значением
    Node* current = list.head;
    while (current != nullptr) {
        if (current->person == targetValue) {
            // Нашли целевой узел, создаем новый узел
            Node* newNode = new Node{newValue, current->next};
            // Вставляем новый узел после текущего
            current->next = newNode;
            return;
        }
        current = current->next;
    }

    // Если дошли сюда, значит целевой элемент не найден
    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

void AddBefore(ForwardList& list, const string& targetValue, const string& newValue) {
    if (list.head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить до элемента\n";
        return;
    }

    // Особый случай: если целевой элемент - голова списка
    if (list.head->person == targetValue) {
        // Создаем новый узел, который становится новой головой
        Node* newNode = new Node{newValue, list.head};
        list.head = newNode;
        return;
    }

    // Ищем узел, который предшествует целевому узлу
    Node* current = list.head;
    while (current->next != nullptr) {
        if (current->next->person == targetValue) {
            // Нашли узел, следующий за которым - целевой
            // Создаем новый узел
            Node* newNode = new Node{newValue, current->next};
            // Вставляем новый узел между current и current->next
            current->next = newNode;
            return;
        }
        current = current->next;
    }

    // Если дошли сюда, значит целевой элемент не найден
    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

char* serializeForwardList(const ForwardList* flist, int& outSize) {
    if (!flist) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    Node* current = flist->head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->person.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = GetLength(*flist);
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = flist->head;
    while (current) {
        const string& s = current->person;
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

ForwardList* deserializeForwardList(const char* data, int size) {
    if (!data || size == 0) {
        ForwardList* flist = new ForwardList{nullptr};
        return flist;
    }

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end) {
        ForwardList* flist = new ForwardList{nullptr};
        return flist;
    }

    int len;
    memcpy(&len, ptr, sizeof(int));
    ptr += sizeof(int);

    ForwardList* flist = new ForwardList{nullptr};

    if (len == 0)
        return flist;

    if (ptr + sizeof(int) > end) {
        delete flist;
        return new ForwardList{nullptr};
    }
    int strLen;
    memcpy(&strLen, ptr, sizeof(int));
    ptr += sizeof(int);
    if (ptr + strLen > end) {
        delete flist;
        return new ForwardList{nullptr};
    }
    string first(ptr, strLen);
    ptr += strLen;

    CreateFL(*flist, first);

    for (int i = 1; i < len; ++i) {
        if (ptr + sizeof(int) > end)
            break;
        memcpy(&strLen, ptr, sizeof(int));
        ptr += sizeof(int);
        if (ptr + strLen > end)
            break;
        string val(ptr, strLen);
        ptr += strLen;
        AddEnd(*flist, val);
    }

    return flist;
}
