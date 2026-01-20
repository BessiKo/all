#include "queue.h"

QNode::QNode(const string& fil) : film(fil), next(nullptr) {}

Queue::Queue() : head(nullptr), tail(nullptr) {}

Queue::Queue(const string& name, const json& input) : head(nullptr), tail(nullptr) {
    if (input.contains("queues") && input["queues"].contains(name)) {
        auto& elements = input["queues"][name]["elements"];
        for (auto& element : elements) {
            push(element);
        }
    }
}

Queue::~Queue() { DeleteQueue(); }

QNode* Queue::CreateQNode(string key) { return new QNode(key); }

void Queue::push(string data) {
    QNode* newNode = CreateQNode(data);
    if (tail != nullptr) {
        tail->next = newNode;
    }
    tail = newNode;

    if (head == nullptr) {
        head = newNode;
    }
}

void Queue::pop() {
    if (head == nullptr) {
        cout << "Очередь пуста" << endl;
        return;
    }

    QNode* deleteNode = head;
    head = deleteNode->next;

    if (head == nullptr) {
        tail = nullptr;
    }

    delete deleteNode;
}

void Queue::print() {
    QNode* current = head;
    while (current != nullptr) {
        cout << current->film << endl;
        current = current->next;
    }
    cout << endl;
}

string Queue::front() {
    if (head == nullptr) {
        throw runtime_error("Очередь пуста");
    }
    return head->film;
}

void Queue::DeleteQueue() {
    QNode* current = head;
    while (current != nullptr) {
        QNode* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}

char* Queue::serializeQueue(int& outSize) {
    if (!head) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    QNode* current = head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->film.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = 0;
    QNode* tmp = head;
    while (tmp) {
        len++;
        tmp = tmp->next;
    }
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = head;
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

void Queue::deserializeQueue(const char* data, int size) {
    DeleteQueue();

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
        push(val);
    }
}

void Queue::queueToJSON(const string& name, json& output) {
    output["queues"][name]["elements"] = json::array();

    QNode* current = head;
    while (current != nullptr) {
        output["queues"][name]["elements"].push_back(current->film);
        current = current->next;
    }
}