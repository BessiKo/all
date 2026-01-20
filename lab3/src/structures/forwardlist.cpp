#include "forwardlist.h"

ForwardList::ForwardList() : head(nullptr) {}

ForwardList::ForwardList(const string& name, const json& input) : head(nullptr) {
    if (input.contains("forwardlists") && input["forwardlists"].contains(name)) {
        auto& elements = input["forwardlists"][name]["elements"];
        bool first = true;
        for (auto& element : elements) {
            if (first) {
                CreateFL(element);
                first = false;
            } else {
                AddEnd(element);
            }
        }
    }
}

ForwardList::~ForwardList() { Delete(); }

void ForwardList::CreateFL(string keyBegin) { head = new Node{keyBegin, nullptr}; }

void ForwardList::AddBegin(string key) {
    Node* newNode = new Node;
    newNode->person = key;
    newNode->next = head;
    head = newNode;
}

void ForwardList::AddEnd(string key) {
    Node* newNode = new Node;
    newNode->person = key;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

void ForwardList::print() {
    Node* current = head;
    while (current != nullptr) {
        cout << current->person << " ";
        current = current->next;
    }
    cout << endl << endl;
}

string ForwardList::GetHead() const {
    if (head == nullptr) {
        throw runtime_error("Список пуст");
    }
    return head->person;
}

string ForwardList::GetTail() const {
    if (head == nullptr) {
        throw runtime_error("Список пуст");
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    return current->person;
}

int ForwardList::GetLength() const {
    int count = 0;
    Node* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

bool ForwardList::SearchNode(const string& name) {
    Node* current = head;
    while (current != nullptr) {
        if (current->person == name) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void ForwardList::DeleteHead() {
    if (head == nullptr)
        return;

    Node* newHead = head->next;
    delete head;
    head = newHead;
}

void ForwardList::DeleteTail() {
    if (head == nullptr)
        return;

    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }

    Node* current = head;
    while (current->next->next != nullptr) {
        current = current->next;
    }
    delete current->next;
    current->next = nullptr;
}

void ForwardList::DeleteNode(const string& name) {
    if (head == nullptr)
        return;

    if (head->person == name) {
        DeleteHead();
        return;
    }

    Node* current = head;
    while (current->next != nullptr && current->next->person != name) {
        current = current->next;
    }

    if (current->next != nullptr && current->next->person == name) {
        Node* nodeToDelete = current->next;
        current->next = nodeToDelete->next;
        delete nodeToDelete;
    }
}

void ForwardList::Delete() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}

void ForwardList::AddToEnd(const string& value) {
    Node* newNode = new Node{value, nullptr};

    if (head == nullptr) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void ForwardList::DeleteFront() {
    if (head == nullptr) {
        cerr << "Ошибка: список пустой\n";
        return;
    }
    Node* temp = head;
    head = head->next;
    delete temp;
}

void ForwardList::DeleteEnd() {
    if (head == nullptr) {
        cerr << "Ошибка: список пустой\n";
        return;
    }

    if (head->next == nullptr) {
        delete head;
        head = nullptr;
        return;
    }

    Node* current = head;
    while (current->next->next != nullptr) {
        current = current->next;
    }

    delete current->next;
    current->next = nullptr;
}

void ForwardList::AddAfter(const string& targetValue, const string& newValue) {
    if (head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить после элемента\n";
        return;
    }

    Node* current = head;
    while (current != nullptr) {
        if (current->person == targetValue) {
            Node* newNode = new Node{newValue, current->next};
            current->next = newNode;
            return;
        }
        current = current->next;
    }

    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

void ForwardList::AddBefore(const string& targetValue, const string& newValue) {
    if (head == nullptr) {
        cerr << "Ошибка: список пустой, невозможно добавить до элемента\n";
        return;
    }

    if (head->person == targetValue) {
        Node* newNode = new Node{newValue, head};
        head = newNode;
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        if (current->next->person == targetValue) {
            Node* newNode = new Node{newValue, current->next};
            current->next = newNode;
            return;
        }
        current = current->next;
    }

    cerr << "Ошибка: элемент '" << targetValue << "' не найден в списке\n";
}

char* ForwardList::serializeForwardList(int& outSize) const {
    if (!head) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    Node* current = head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->person.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = GetLength();
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = head;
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

void ForwardList::deserializeForwardList(const char* data, int size) {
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

    if (len == 0)
        return;

    if (ptr + sizeof(int) > end) {
        return;
    }
    int strLen;
    memcpy(&strLen, ptr, sizeof(int));
    ptr += sizeof(int);
    if (ptr + strLen > end) {
        return;
    }
    string first(ptr, strLen);
    ptr += strLen;

    CreateFL(first);

    for (int i = 1; i < len; ++i) {
        if (ptr + sizeof(int) > end)
            break;
        memcpy(&strLen, ptr, sizeof(int));
        ptr += sizeof(int);
        if (ptr + strLen > end)
            break;
        string val(ptr, strLen);
        ptr += strLen;
        AddEnd(val);
    }
}

inline ostream& operator<<(ostream& os, const ForwardList& fl) {
    Node* current = fl.head;
    os << "[";
    bool first = true;
    while (current != nullptr) {
        if (!first)
            os << ", ";
        os << current->person;
        first = false;
        current = current->next;
    }
    os << "]";
    return os;
}

void ForwardList::forwardListToJSON(const string& name, json& output) {
    output["forwardlists"][name]["elements"] = json::array();

    Node* current = head;
    while (current != nullptr) {
        output["forwardlists"][name]["elements"].push_back(current->person);
        current = current->next;
    }
}