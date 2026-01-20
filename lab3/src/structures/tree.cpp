#include "tree.h"

RBTree::RBTree() : root(nullptr) {}

RBTree::RBTree(const string& name, const json& input) : root(nullptr) {
    if (input.contains("trees") && input["trees"].contains(name)) {
        auto& elements = input["trees"][name]["elements"];
        for (auto& element : elements) {
            InsertValue(element);
        }
    }
}

RBTree::~RBTree() { FreeTree(root); }

Color RBTree::GetColor(TNode* node) const {
    if (node == nullptr)
        return Color::Black;
    return node->color;
}

void RBTree::SetColor(TNode* node, Color color) {
    if (node != nullptr)
        node->color = color;
}

void RBTree::RotateLeft(TNode* node) {
    if (node == nullptr || node->Right == nullptr)
        return;
    TNode* rightChild = node->Right;
    node->Right = rightChild->Left;
    if (rightChild->Left != nullptr)
        rightChild->Left->Parent = node;
    rightChild->Parent = node->Parent;

    if (node->Parent == nullptr)
        root = rightChild;
    else if (node == node->Parent->Left)
        node->Parent->Left = rightChild;
    else
        node->Parent->Right = rightChild;

    rightChild->Left = node;
    node->Parent = rightChild;
}

void RBTree::RotateRight(TNode* node) {
    if (node == nullptr || node->Left == nullptr)
        return;
    TNode* leftChild = node->Left;
    node->Left = leftChild->Right;
    if (leftChild->Right != nullptr)
        leftChild->Right->Parent = node;
    leftChild->Parent = node->Parent;

    if (node->Parent == nullptr)
        root = leftChild;
    else if (node == node->Parent->Left)
        node->Parent->Left = leftChild;
    else
        node->Parent->Right = leftChild;

    leftChild->Right = node;
    node->Parent = leftChild;
}

void RBTree::FixInsertRBTree(TNode* node) {
    while (node != root && GetColor(node) == Color::Red && GetColor(node->Parent) == Color::Red) {
        TNode* parent = node->Parent;
        TNode* grandParent = parent->Parent;

        if (parent == grandParent->Left) {
            TNode* uncle = grandParent->Right;
            if (GetColor(uncle) == Color::Red) {
                SetColor(parent, Color::Black);
                SetColor(uncle, Color::Black);
                SetColor(grandParent, Color::Red);
                node = grandParent;
            } else {
                if (node == parent->Right) {
                    RotateLeft(parent);
                    node = parent;
                    parent = node->Parent;
                }
                RotateRight(grandParent);
                Color tmp = parent->color;
                parent->color = grandParent->color;
                grandParent->color = tmp;
                node = parent;
            }
        } else {
            TNode* uncle = grandParent->Left;
            if (GetColor(uncle) == Color::Red) {
                SetColor(parent, Color::Black);
                SetColor(uncle, Color::Black);
                SetColor(grandParent, Color::Red);
                node = grandParent;
            } else {
                if (node == parent->Left) {
                    RotateRight(parent);
                    node = parent;
                    parent = node->Parent;
                }
                RotateLeft(grandParent);
                Color tmp = parent->color;
                parent->color = grandParent->color;
                grandParent->color = tmp;
                node = parent;
            }
        }
    }
    SetColor(root, Color::Black);
}

void RBTree::Transplant(TNode* u, TNode* v) {
    if (u->Parent == nullptr) {
        root = v;
    } else if (u == u->Parent->Left) {
        u->Parent->Left = v;
    } else {
        u->Parent->Right = v;
    }
    if (v != nullptr) {
        v->Parent = u->Parent;
    }
}

TNode* RBTree::MinValueNode(TNode* node) const {
    while (node && node->Left != nullptr)
        node = node->Left;
    return node;
}

TNode* RBTree::FindNode(int data) const {
    TNode* current = root;
    while (current != nullptr) {
        if (data == current->Data)
            return current;
        current = (data < current->Data) ? current->Left : current->Right;
    }
    return nullptr;
}

void RBTree::FixDeleteRBTree(TNode* x) {
    while (x != root && x != nullptr && x->Parent != nullptr && GetColor(x) == Color::Black) {
        if (x == x->Parent->Left) {
            TNode* w = x->Parent->Right;
            if (w == nullptr) {
                x = x->Parent;
                continue;
            }
            if (GetColor(w) == Color::Red) {
                SetColor(w, Color::Black);
                SetColor(x->Parent, Color::Red);
                RotateLeft(x->Parent);
                w = x->Parent->Right;
                if (w == nullptr) {
                    x = x->Parent;
                    continue;
                }
            }
            if (GetColor(w->Left) == Color::Black && GetColor(w->Right) == Color::Black) {
                SetColor(w, Color::Red);
                x = x->Parent;
            } else {
                if (GetColor(w->Right) == Color::Black) {
                    SetColor(w->Left, Color::Black);
                    SetColor(w, Color::Red);
                    RotateRight(w);
                    w = x->Parent->Right;
                    if (w == nullptr) {
                        x = x->Parent;
                        continue;
                    }
                }
                SetColor(w, x->Parent->color);
                SetColor(x->Parent, Color::Black);
                SetColor(w->Right, Color::Black);
                RotateLeft(x->Parent);
                x = root;
            }
        } else {
            TNode* w = x->Parent->Left;
            if (w == nullptr) {
                x = x->Parent;
                continue;
            }
            if (GetColor(w) == Color::Red) {
                SetColor(w, Color::Black);
                SetColor(x->Parent, Color::Red);
                RotateRight(x->Parent);
                w = x->Parent->Left;
                if (w == nullptr) {
                    x = x->Parent;
                    continue;
                }
            }
            if (GetColor(w->Right) == Color::Black && GetColor(w->Left) == Color::Black) {
                SetColor(w, Color::Red);
                x = x->Parent;
            } else {
                if (GetColor(w->Left) == Color::Black) {
                    SetColor(w->Right, Color::Black);
                    SetColor(w, Color::Red);
                    RotateLeft(w);
                    w = x->Parent->Left;
                    if (w == nullptr) {
                        x = x->Parent;
                        continue;
                    }
                }
                SetColor(w, x->Parent->color);
                SetColor(x->Parent, Color::Black);
                SetColor(w->Left, Color::Black);
                RotateRight(x->Parent);
                x = root;
            }
        }
    }
    if (x)
        SetColor(x, Color::Black);
}

TNode* RBTree::Find(TNode* node, int data) const {
    if (node == nullptr)
        throw logic_error("Does not exist\n");
    if (data == node->Data)
        return node;
    if (data < node->Data)
        return Find(node->Left, data);
    return Find(node->Right, data);
}

void RBTree::MergeHelper(TNode* sourceNode) {
    if (sourceNode == nullptr)
        return;
    InsertValue(sourceNode->Data);
    MergeHelper(sourceNode->Left);
    MergeHelper(sourceNode->Right);
}

void RBTree::PreoderPrint(TNode* node) const {
    if (!node)
        return;
    cout << node->Data << " ";
    PreoderPrint(node->Left);
    PreoderPrint(node->Right);
}

void RBTree::InorderPrint(TNode* node) const {
    if (!node)
        return;
    InorderPrint(node->Left);
    cout << node->Data << " ";
    InorderPrint(node->Right);
}

void RBTree::PostorderPrint(TNode* node) const {
    if (!node)
        return;
    PostorderPrint(node->Left);
    PostorderPrint(node->Right);
    cout << node->Data << " ";
}

void RBTree::FreeTree(TNode* node) {
    if (!node)
        return;
    FreeTree(node->Left);
    FreeTree(node->Right);
    delete node;
}

int RBTree::calculateSerializedSize(TNode* node) const {
    if (!node) {
        return sizeof(bool);
    }
    return sizeof(bool) + sizeof(int) + sizeof(Color) + calculateSerializedSize(node->Left) +
           calculateSerializedSize(node->Right);
}

void RBTree::serializeTreeRec(TNode* node, char*& ptr) const {
    if (!node) {
        bool isNull = false;
        memcpy(ptr, &isNull, sizeof(bool));
        ptr += sizeof(bool);
        return;
    }

    bool isNull = true;
    memcpy(ptr, &isNull, sizeof(bool));
    ptr += sizeof(bool);

    memcpy(ptr, &node->Data, sizeof(int));
    ptr += sizeof(int);

    memcpy(ptr, &node->color, sizeof(Color));
    ptr += sizeof(Color);

    serializeTreeRec(node->Left, ptr);
    serializeTreeRec(node->Right, ptr);
}

TNode* RBTree::deserializeTree(const char* data, int size, const char*& ptr) {
    if (!data || size <= 0 || ptr >= data + size) {
        return nullptr;
    }

    bool isNull;
    memcpy(&isNull, ptr, sizeof(bool));
    ptr += sizeof(bool);

    if (!isNull) {
        return nullptr;
    }

    if (ptr + sizeof(int) > data + size)
        return nullptr;
    int value;
    memcpy(&value, ptr, sizeof(int));
    ptr += sizeof(int);

    if (ptr + sizeof(Color) > data + size)
        return nullptr;
    Color color;
    memcpy(&color, ptr, sizeof(Color));
    ptr += sizeof(Color);

    TNode* node = new TNode{value, color, nullptr, nullptr, nullptr};

    node->Left = deserializeTree(data, size, ptr);
    node->Right = deserializeTree(data, size, ptr);

    if (node->Left)
        node->Left->Parent = node;
    if (node->Right)
        node->Right->Parent = node;

    return node;
}

int RBTree::GetTreeSize(TNode* node) const {
    if (!node)
        return 0;
    return 1 + GetTreeSize(node->Left) + GetTreeSize(node->Right);
}

void RBTree::PrintTreePretty(TNode* node, string prefix, bool isLeft) const {
    if (node == nullptr)
        return;
    string colorMark = (GetColor(node) == Color::Red) ? "🔴" : "⚫";

    if (node->Right != nullptr) {
        PrintTreePretty(node->Right, prefix + (isLeft ? "│   " : "    "), false);
    }

    cout << prefix;
    cout << (isLeft ? "└── " : "┌── ");
    cout << node->Data << " " << colorMark << endl;

    if (node->Left != nullptr) {
        PrintTreePretty(node->Left, prefix + (isLeft ? "    " : "│   "), true);
    }
}

// Публичные методы
void RBTree::InsertValue(int value) {
    TNode* node = new TNode{value, Color::Red, nullptr, nullptr, nullptr};
    if (root == nullptr) {
        root = node;
        SetColor(root, Color::Black);
        return;
    }

    TNode* current = root;
    TNode* parent = nullptr;
    while (current != nullptr) {
        parent = current;
        if (value < current->Data)
            current = current->Left;
        else
            current = current->Right;
    }

    node->Parent = parent;
    if (parent == nullptr) {
        root = node;
    } else if (value < parent->Data) {
        parent->Left = node;
    } else {
        parent->Right = node;
    }

    FixInsertRBTree(node);
}

void RBTree::DeleteValue(int data) {
    TNode* nodeToDelete = FindNode(data);
    if (!nodeToDelete)
        return;

    TNode* x = nullptr;
    TNode* y = nodeToDelete;
    Color yOriginalColor = y->color;

    if (nodeToDelete->Left == nullptr) {
        x = nodeToDelete->Right;
        Transplant(nodeToDelete, nodeToDelete->Right);
    } else if (nodeToDelete->Right == nullptr) {
        x = nodeToDelete->Left;
        Transplant(nodeToDelete, nodeToDelete->Left);
    } else {
        y = MinValueNode(nodeToDelete->Right);
        yOriginalColor = y->color;
        x = y->Right;

        if (y->Parent == nodeToDelete) {
            if (x)
                x->Parent = y;
        } else {
            Transplant(y, y->Right);
            y->Right = nodeToDelete->Right;
            y->Right->Parent = y;
        }
        Transplant(nodeToDelete, y);
        y->Left = nodeToDelete->Left;
        y->Left->Parent = y;
        y->color = nodeToDelete->color;
    }

    delete nodeToDelete;

    if (yOriginalColor == Color::Black) {
        FixDeleteRBTree(x);
    }
}

bool RBTree::IsFind(int data) const { return FindNode(data) != nullptr; }

void RBTree::MergeTrees(const RBTree& sourceTree) { MergeHelper(sourceTree.root); }

void RBTree::PreoderPrint() const {
    PreoderPrint(root);
    cout << endl;
}

void RBTree::InorderPrint() const {
    InorderPrint(root);
    cout << endl;
}

void RBTree::PostorderPrint() const {
    PostorderPrint(root);
    cout << endl;
}

void RBTree::PrintWidth() const {
    if (!root) {
        cout << "Дерево пустое" << endl;
        return;
    }
    const int MAX_NODES = 1000;
    TNode** queue = new TNode*[MAX_NODES];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        TNode* cur = queue[front++];
        cout << cur->Data << (GetColor(cur) == Color::Red ? "(к) " : "(ч) ");
        if (cur->Left)
            queue[rear++] = cur->Left;
        if (cur->Right)
            queue[rear++] = cur->Right;
    }
    cout << endl;
    delete[] queue;
}

void RBTree::PrintTreePretty() const { PrintTreePretty(root, "", false); }

char* RBTree::serializeTree(int& outSize) const {
    outSize = calculateSerializedSize(root);
    char* buffer = new char[outSize];
    char* ptr = buffer;
    serializeTreeRec(root, ptr);
    return buffer;
}

void RBTree::deserializeTree(const char* data, int size) {
    FreeTree(root);
    root = nullptr;

    if (!data || size <= 0)
        return;

    const char* ptr = data;
    root = deserializeTree(data, size, ptr);
}

int RBTree::GetTreeSize() const { return GetTreeSize(root); }

TNode* RBTree::GetNodePtr(int value) const {
    TNode* cur = root;
    while (cur != nullptr) {
        if (value == cur->Data)
            return cur;
        cur = (value < cur->Data) ? cur->Left : cur->Right;
    }
    return nullptr;
}

void RBTree::TestFixDelete(TNode* x) { FixDeleteRBTree(x); }

void RBTree::TestSetColor(int value, Color color) {
    TNode* n = GetNodePtr(value);
    if (n)
        SetColor(n, color);
}

void RBTree::treeToJSON(const string& name, json& output) {
    output["trees"][name]["elements"] = json::array();

    if (!root)
        return;

    const int MAX_NODES = 1000;
    TNode** queue = new TNode*[MAX_NODES];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        TNode* cur = queue[front++];
        output["trees"][name]["elements"].push_back(cur->Data);

        if (cur->Left)
            queue[rear++] = cur->Left;
        if (cur->Right)
            queue[rear++] = cur->Right;
    }
    delete[] queue;
}