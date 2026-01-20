#include "tree.h"
#include <cstring>

// получить цвет
Color GetColor(TNode* node) {
    if (node == nullptr)
        return Color::Black;
    return node->color;
}

// поменять цвет
void SetColor(TNode* node, Color color) {
    if (node != nullptr)
        node->color = color;
}

// вставить значение
void InsertValue(TNode*& root, int value) {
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
        if (value < current->Data) // меньше в лево
            current = current->Left;
        else
            current = current->Right;
    }

    node->Parent = parent;
    if (value < parent->Data)
        parent->Left = node;
    else
        parent->Right = node;

    FixInsertRBTree(root, node);
}

// Балансировка после вставки нового КРАСНОГО узла.
// Нарушение: два красных подряд (node и node->Parent).
void FixInsertRBTree(TNode*& root, TNode* node) {
    while (node != root && GetColor(node) == Color::Red && GetColor(node->Parent) == Color::Red) {
        TNode* parent = node->Parent;
        TNode* grandParent = parent->Parent;

        if (parent == grandParent->Left) {
            TNode* uncle = grandParent->Right;
            if (GetColor(uncle) == Color::Red) {
                SetColor(parent, Color::Black);
                SetColor(uncle, Color::Black);
                SetColor(grandParent, Color::Red);
                //
                //    ч             дед            к
                //  к   к       отец и дядя    ч       ч
                // к к                        к  к
                node = grandParent;
            } else {
                if (node == parent->Right) {
                    //         ч1
                    // к1               ч2
                    //     к2
                    RotateLeft(root, parent);
                    node = parent;
                    parent = node->Parent;
                }
                //            ч1
                //     к2               ч2
                // к1
                RotateRight(root, grandParent);
                //         к2(ч)
                // к1              ч1(к)
                //                      ч2
                Color tmp = parent->color;
                parent->color = grandParent->color;
                grandParent->color = tmp;
                node = parent;
            }
        } else {
            TNode* uncle = grandParent->Left;
            if (GetColor(uncle) == Color::Red) {
                //
                //    ч             дед            к
                //  к   к       отец и дядя    ч       ч
                //     к  к                          к   к
                SetColor(parent, Color::Black);
                SetColor(uncle, Color::Black);
                SetColor(grandParent, Color::Red);
                node = grandParent;
            } else {
                if (node == parent->Left) {
                    RotateRight(root, parent);
                    node = parent;
                    parent = node->Parent;
                }
                RotateLeft(root, grandParent);
                Color tmp = parent->color;
                parent->color = grandParent->color;
                grandParent->color = tmp;
                node = parent;
            }
        }
    }
    SetColor(root, Color::Black);
}

void RotateLeft(TNode*& root, TNode* node) {
    // вращаем вокруг node,
    // правый сын node встает на место node,
    // node становится левым сыном правого сына,
    // левый сын правого сына становится правым сыном node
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

void RotateRight(TNode*& root, TNode* node) {
    // вращаем вокруг node,
    // левый сын node встает на место node,
    // node становится правым сыном левого сына,
    // правый сын левого сына становится левым сыном node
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

// 1. Найти узел.
// 2. Определить, какой узел физически удаляется (y).
// 3. Сохранить его цвет.
// 4. Выполнить Transplant.
// 5. Если y был чёрным — балансировка.
void DeleteValue(TNode*& root, int data) {
    TNode* nodeToDelete = FindNode(root, data);
    if (!nodeToDelete)
        return;

    TNode* x = nullptr;              // ребёнок удаляемого узла (или nullptr)
    TNode* y = nodeToDelete;         // узел, который физически удаляется
    Color yOriginalColor = y->color; // исходный цвет

    if (nodeToDelete->Left == nullptr) { // У удаляемого узла нет левого ребёнка
        x = nodeToDelete->Right;
        Transplant(root, nodeToDelete, nodeToDelete->Right);
    } else if (nodeToDelete->Right == nullptr) { // У удаляемого узла нет правого ребёнка
        x = nodeToDelete->Left;
        Transplant(root, nodeToDelete, nodeToDelete->Left);
    } else {
        // У удаляемого узла два ребёнка
        y = MinValueNode(nodeToDelete->Right);
        yOriginalColor = y->color;
        x = y->Right; //  единственный возможный ребёнок y (правый или nullptr)

        if (y->Parent == nodeToDelete) { // Если y — непосредственный правый ребёнок nodeToDelete:
            if (x)
                x->Parent = y;
        } else {
            Transplant(root, y, y->Right);
            y->Right = nodeToDelete->Right;
            y->Right->Parent = y;
        }
        Transplant(root, nodeToDelete, y);
        y->Left = nodeToDelete->Left;
        y->Left->Parent = y;
        y->color = nodeToDelete->color;
    }

    delete nodeToDelete;
    // Если удалённый узел был чёрным — нужно балансировать

    if (yOriginalColor == Color::Black) {
        FixDeleteRBTree(root, x);
    }
}

// Заменяет поддерево с корнем u на поддерево с корнем v.
// Не трогает детей v — только меняет связи с родителем u.
void Transplant(TNode*& root, TNode* u, TNode* v) {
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

TNode* MinValueNode(TNode* node) {
    while (node && node->Left != nullptr)
        node = node->Left;
    return node;
}

TNode* FindNode(TNode* root, int data) {
    while (root != nullptr) {
        if (data == root->Data)
            return root;
        root = (data < root->Data) ? root->Left : root->Right;
    }
    return nullptr;
}

// Балансировка после удаления ЧЁРНОГО узла.
// Параметр x — узел, который занял место удалённого (может быть nullptr).
// "Двойной чёрный" обрабатывается логически (через цикл), а не как цвет узла.
void FixDeleteRBTree(TNode*& root, TNode* x) {
    while (x != root && GetColor(x) == Color::Black) {
        if (x == x->Parent->Left) {      //  x — левый ребёнок своего родителя
            TNode* w = x->Parent->Right; // w — "брат" (sibling) узла x (правый ребёнок родителя)
            if (GetColor(w) == Color::Red) {
                SetColor(w, Color::Black);       // брат становится чёрным
                SetColor(x->Parent, Color::Red); // родитель — красным
                RotateLeft(root, x->Parent);
                w = x->Parent->Right;
            }
            if (GetColor(w->Left) == Color::Black &&
                GetColor(w->Right) == Color::Black) { // Оба ребёнка брата — чёрные
                SetColor(w, Color::Red);
                x = x->Parent;
            } else { // Хотя бы один ребёнок брата — красный
                if (GetColor(w->Right) == Color::Black) {
                    SetColor(w->Left, Color::Black);
                    SetColor(w, Color::Red);
                    RotateRight(root, w); // Теперь старый левый ребёнок стал новым братом w.

                    w = x->Parent->Right;
                }
                SetColor(w, x->Parent->color);
                SetColor(x->Parent, Color::Black);
                SetColor(w->Right, Color::Black);
                RotateLeft(root, x->Parent);
                x = root;
            }
        } else { // x — правый ребёнок (симметричный)
            TNode* w = x->Parent->Left;
            if (GetColor(w) == Color::Red) { // брат красный
                SetColor(w, Color::Black);
                SetColor(x->Parent, Color::Red);
                RotateRight(root, x->Parent);
                w = x->Parent->Left;
            }
            if (GetColor(w->Right) == Color::Black &&
                GetColor(w->Left) == Color::Black) { // оба ребёнка брата чёрные
                SetColor(w, Color::Red);
                x = x->Parent;
            } else { // хотя бы один красный
                if (GetColor(w->Left) == Color::Black) {
                    SetColor(w->Right, Color::Black);
                    SetColor(w, Color::Red);
                    RotateLeft(root, w);
                    w = x->Parent->Left;
                }
                SetColor(w, x->Parent->color);
                SetColor(x->Parent, Color::Black);
                SetColor(w->Left, Color::Black);
                RotateRight(root, x->Parent);
                x = root;
            }
        }
    }
    if (x)
        SetColor(x, Color::Black); // x стал корнем или он становится красным
}

TNode* Find(TNode* node, int data) {
    if (node == nullptr)
        throw logic_error("Does not exist\n");
    if (data == node->Data)
        return node;
    if (data < node->Data)
        return Find(node->Left, data);
    return Find(node->Right, data);
}

bool IsFind(TNode* root, int data) { return FindNode(root, data) != nullptr; }

void MergeHelper(TNode*& targetRoot, TNode* sourceNode) {
    if (sourceNode == nullptr)
        return;

    InsertValue(targetRoot, sourceNode->Data);
    MergeHelper(targetRoot, sourceNode->Left);
    MergeHelper(targetRoot, sourceNode->Right);
}

// добавляет всё из sourceRoot в targetRoot
void MergeTrees(TNode*& targetRoot, TNode* sourceRoot) {
    if (sourceRoot == nullptr)
        return;
    MergeHelper(targetRoot, sourceRoot);
}

// корень лево право 7 4 17 узел дети с лево направо
void PreoderPrint(TNode* root) {
    if (!root)
        return;
    cout << root->Data << " ";
    PreoderPrint(root->Left);
    PreoderPrint(root->Right);
}

// лево корень право 4 7 17   отсортированно
void InorderPrint(TNode* root) {
    if (!root)
        return;
    InorderPrint(root->Left);
    cout << root->Data << " ";
    InorderPrint(root->Right);
}

// сначало дети потом корень лево право корень   4 17 7
void PostorderPrint(TNode* root) {
    if (!root)
        return;
    PostorderPrint(root->Left);
    PostorderPrint(root->Right);
    cout << root->Data << " ";
}

// корень дети правнуки
void PrintWidth(TNode* root) {
    if (!root) {
        cout << "Дерево пустое" << endl;
        return;
    }
    const int MAX_NODES = 1000;
    TNode** queue = new TNode*[MAX_NODES];
    int front = 0, rear = 0; // первый в очереди и свободный элемент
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

void PrintTreePretty(TNode* root, string prefix, bool isLeft) {
    if (root == nullptr)
        return;
    // Определяем цвет узла
    string colorMark = (GetColor(root) == Color::Red) ? "🔴" : "⚫";
    // Выводим правого потомка
    if (root->Right != nullptr) {
        PrintTreePretty(root->Right, prefix + (isLeft ? "│   " : "    "), false);
    }

    // Выводим текущий узел
    cout << prefix;
    cout << (isLeft ? "└── " : "┌── ");
    cout << root->Data << " " << colorMark << endl;

    // Выводим левого потомка
    if (root->Left != nullptr) {
        PrintTreePretty(root->Left, prefix + (isLeft ? "    " : "│   "), true);
    }
}

void FreeTree(TNode* node) {
    if (!node)
        return;
    FreeTree(node->Left);
    FreeTree(node->Right);
    delete node;
}

// Сериализация дерева использует preorder-обход с маркерами nullptr:
// Для каждого узла записывается:
//   - bool isNull (true = узел существует, false = nullptr)
//   - int Data
//   - Color color
// Рекурсивно: корень → левое поддерево → правое поддерево
// Это позволяет однозначно восстановить структуру при десериализации.

int calculateSerializedSize(TNode* node) {
    if (!node) {
        return sizeof(bool); // false — nullptr
    }
    return sizeof(bool) + sizeof(int) + sizeof(Color) + calculateSerializedSize(node->Left) +
           calculateSerializedSize(node->Right);
}

void serializeTreeRec(TNode* node, char*& ptr) {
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

char* serializeTree(TNode* root, int& outSize) {
    outSize = calculateSerializedSize(root);
    char* buffer = new char[outSize];
    char* ptr = buffer;
    serializeTreeRec(root, ptr);
    return buffer;
}

TNode* deserializeTree(const char* data, int size, const char*& ptr) {
    if (!data || size <= 0 || ptr >= data + size) {
        return nullptr;
    }

    bool isNull;
    memcpy(&isNull, ptr, sizeof(bool));
    ptr += sizeof(bool);

    if (!isNull) {
        return nullptr; // это был nullptr в дереве
    }

    // Читаем Data
    if (ptr + sizeof(int) > data + size)
        return nullptr;
    int value;
    memcpy(&value, ptr, sizeof(int));
    ptr += sizeof(int);

    // Читаем Color
    if (ptr + sizeof(Color) > data + size)
        return nullptr;
    Color color;
    memcpy(&color, ptr, sizeof(Color));
    ptr += sizeof(Color);

    TNode* node = new TNode{value, color, nullptr, nullptr, nullptr};

    node->Left = deserializeTree(data, size, ptr);
    node->Right = deserializeTree(data, size, ptr);

    // Восстанавливаем Parent позже или игнорируем (если не критично)
    if (node->Left)
        node->Left->Parent = node;
    if (node->Right)
        node->Right->Parent = node;

    return node;
}

// Обёртка для удобства
TNode* deserializeTree(const char* data, int size) {
    if (!data || size <= 0)
        return nullptr;
    const char* ptr = data;
    TNode* root = deserializeTree(data, size, ptr);
    return root;
}
int GetTreeSize(TNode* node) {
    if (!node)
        return 0;
    return 1 + GetTreeSize(node->Left) + GetTreeSize(node->Right);
}
