#include "queue.h"

Queue::Queue() : head(nullptr), tail(nullptr) {}

Queue::~Queue() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

void Queue::push(const Point& pt) {
    Node* newNode = new Node(pt);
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
        return;
    }
    Node* temp = head;
    head = head->next;
    if (head == nullptr) {
        tail = nullptr;
    }
    delete temp;
}

Point Queue::front() const {
    if (head == nullptr) {
        throw runtime_error("Очередь пуста");
    }
    return head->data;
}

bool Queue::empty() const { return head == nullptr; }

void Queue::print() const {
    Node* cur = head;
    while (cur != nullptr) {
        cout << "(" << cur->data.x << "," << cur->data.y << ") ";
        cur = cur->next;
    }
    cout << endl;
}