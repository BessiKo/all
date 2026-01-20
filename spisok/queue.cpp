#include "queue.h"
#include <cstring>

QNode* CreateQNode(string key) {
    QNode* newNode = new QNode;
    newNode->film = key;
    newNode->next = nullptr;
    return newNode;
}

Queue* CreateQueue() {
    Queue* q = new Queue;
    q->head = nullptr;
    q->tail = nullptr;
    return q;
}

void push(Queue* cinema, string data) {
    QNode* newNode = CreateQNode(data);
    if (cinema->tail != nullptr) {
        cinema->tail->next = newNode;
    }
    cinema->tail = newNode;

    // Если очередь была пуста, обновляем head
    if (cinema->head == nullptr) {
        cinema->head = newNode;
    }
}

void pop(Queue* cinema) {
    if (cinema->head == nullptr) {
        cout << "Очередь пуста" << endl;
        return;
    }

    QNode* deleteNode = cinema->head;
    cinema->head = deleteNode->next;

    // Если удалили последний элемент, обнуляем tail
    if (cinema->head == nullptr) {
        cinema->tail = nullptr;
    }

    delete deleteNode;
}

void print(Queue* cinema) {
    cout << "Расписание кино" << endl;
    QNode* current = cinema->head;
    while (current != nullptr) {
        cout << current->film << endl;
        current = current->next;
    }
    cout << endl;
}

// Чтение первого элемента
string front(const Queue* cinema) {
    if (cinema->head == nullptr) {
        throw runtime_error("Очередь пуста");
    }
    return cinema->head->film;
}

void DeleteQueue(Queue*& cinema) {
    QNode* current = cinema->head;
    while (current != nullptr) {
        QNode* next = current->next;
        delete current;
        current = next;
    }
    delete cinema;
    cinema = nullptr;
}

char* serializeQueue(const Queue* q, int& outSize) {
    if (!q) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    QNode* current = q->head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->film.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = 0;
    QNode* tmp = q->head;
    while (tmp) {
        len++;
        tmp = tmp->next;
    }
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = q->head;
    while (current) {
        const string& s = current->film;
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

Queue* deserializeQueue(const char* data, int size) {
    if (!data || size == 0) {
        return CreateQueue();
    }

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end) {
        return CreateQueue();
    }

    int len;
    memcpy(&len, ptr, sizeof(int));
    ptr += sizeof(int);

    Queue* q = CreateQueue();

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
        push(q, val);
    }

    return q;
}
