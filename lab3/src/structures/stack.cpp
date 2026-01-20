#include "stack.h"

SNode::SNode(const string& ing) : ingredient(ing), next(nullptr) {}

Stack::Stack() { head = nullptr; }

Stack::Stack(const string& name, const json& input) : head(nullptr) {
    if (input.contains("stacks") && input["stacks"].contains(name)) {
        auto& elements = input["stacks"][name]["elements"];
        for (auto& element : elements) {
            push(element);
        }
    }
}

Stack::~Stack() { EatBurger(); }

SNode* Stack::CreateSNode(string key) { return new SNode(key); }

void Stack::push(string data) {
    SNode* newNode = new SNode(data);
    newNode->next = head;
    head = newNode;
}

void Stack::pop() {
    if (head == nullptr) {
        cout << "Стек пуст" << endl;
        return;
    }
    SNode* deleteNode = head;
    head = deleteNode->next;
    delete deleteNode;
}

void Stack::print() const {
    SNode* current = head;
    while (current != nullptr) {
        cout << current->ingredient << endl;
        current = current->next;
    }
    cout << endl;
}

string Stack::peek() const {
    if (head == nullptr) {
        throw runtime_error("Стек пуст");
    }
    return head->ingredient;
}

void Stack::EatBurger() {
    while (head != nullptr) {
        pop();
    }
}

char* Stack::serializeStack(int& outSize) {
    if (!head) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    SNode* current = head;
    while (current) {
        totalSize += sizeof(int) + static_cast<int>(current->ingredient.size());
        current = current->next;
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int len = 0;
    SNode* tmp = head;
    while (tmp) {
        len++;
        tmp = tmp->next;
    }
    memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int);

    current = head;
    while (current) {
        const string& s = current->ingredient;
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

void Stack::deserializeStack(const char* data, int size) {
    EatBurger();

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

    Stack* tempStack = new Stack();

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
        tempStack->push(val);
    }

    while (tempStack->head != nullptr) {
        string val = tempStack->peek();
        push(val);
        tempStack->pop();
    }

    tempStack->EatBurger();
    delete tempStack;
}

void Stack::stackToJSON(const string& name, json& output) {
    output["stacks"][name]["elements"] = json::array();

    vector<string> temp;
    SNode* current = head;
    while (current != nullptr) {
        temp.push_back(current->ingredient);
        current = current->next;
    }

    for (auto it = temp.rbegin(); it != temp.rend(); ++it) {
        output["stacks"][name]["elements"].push_back(*it);
    }
}