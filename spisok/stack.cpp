#include "stack.h"
#include <cstring>

// создать стэк
Stack* CreateStack() {
    Stack* newStack = new Stack;
    newStack->head = nullptr;
    return newStack;
}

// создать ноду
SNode* CreateSNode(string key) {
    SNode* newNode = new SNode;
    newNode->ingridient = key;
    newNode->next = nullptr;
    return newNode;
}

// добавить в начало
void push(Stack* st, string data) {
    SNode* newNode = CreateSNode(data);
    newNode->next = st->head;
    st->head = newNode;
}

// удалить начало
void pop(Stack* gamburger) {
    if (gamburger->head == nullptr) {
        cout << "Стек пуст" << endl;
        return;
    }
    SNode* deleteNode = gamburger->head;
    gamburger->head = deleteNode->next;
    delete deleteNode;
}

// напечатать
void print(Stack* gamburger) {
    cout << "Идеальный бургер" << endl;
    SNode* current = gamburger->head;
    while (current != nullptr) {
        cout << current->ingridient << endl;
        current = current->next;
    }
    cout << endl;
}

// Чтение верхнего элемента
string peek(const Stack* gamburger) {
    if (gamburger->head == nullptr) {
        throw runtime_error("Стек пуст");
    }
    return gamburger->head->ingridient;
}

// удалить стэк
void EatBurger(Stack*& gamburger) {
    while (gamburger->head != nullptr) {
        pop(gamburger);
    }
    delete gamburger;
    gamburger = nullptr;
}
char* serializeStack(const Stack* st, int& outSize) {
    if (!st) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    SNode* current = st->head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->ingridient.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = 0;
    SNode* tmp = st->head;
    while (tmp) {
        len++;
        tmp = tmp->next;
    }
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    // Сохраняем в прямом порядке (от верхнего к нижнему)
    current = st->head;
    while (current) {
        const string& s = current->ingridient;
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

Stack* deserializeStack(const char* data, int size) {
    if (!data || size == 0) {
        return CreateStack();
    }

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end) {
        return CreateStack();
    }

    int len;
    memcpy(&len, ptr, sizeof(int));
    ptr += sizeof(int);

    Stack* st = CreateStack();

    // Временный стек для инвертирования порядка
    Stack* tempStack = CreateStack();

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
        push(tempStack, val);
    }

    // Теперь перекладываем из временного стека в основной, чтобы восстановить порядок
    while (tempStack->head != nullptr) {
        string val = peek(tempStack);
        push(st, val);
        pop(tempStack);
    }

    EatBurger(tempStack);
    return st;
}
