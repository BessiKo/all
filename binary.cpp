#include <iostream>

using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node* parent;

    Node(int k) : key(k), left(nullptr), right(nullptr), parent(nullptr) {}
};

class Tree {
  public:
    Node* root;

    Tree() : root(nullptr) {}

    ~Tree() { deleteTree(root); }

    void deleteTree(Node* current) {
        if (current == nullptr)
            return;
        deleteTree(current->left);
        deleteTree(current->right);
        delete current;
    };

    void addNode(int value) {
        if (root == nullptr) {
            root = new Node(value);
            return;
        }

        Node* next = root;
        Node* parent = nullptr;

        while (next != nullptr) {
            parent = next;
            if (value < next->key)
                next = next->left;
            else
                next = next->right;
        }

        Node* newNode = new Node(value);
        newNode->parent = parent;
        if (value < parent->key)
            parent->left = newNode;
        else
            parent->right = newNode;
    }

    void recursive(Node* current) {
        if (current == nullptr)
            return;
        cout << current->key << " ";
        recursive(current->left);
        recursive(current->right);
    };

    void print() {
        if (!root)
            cout << "Дерево пусто";
        else
            recursive(root);
        cout << endl;
    }

    Node* findMin(Node* current) {
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    void deleteNode(int value) {
        Node* find = root;

        while (find != nullptr && find->key != value) {
            if (value < find->key)
                find = find->left;
            else
                find = find->right;
        }

        if (find == nullptr)
            return;

        if (find->left == nullptr || find->right == nullptr) {
            Node* child = (find->left != nullptr) ? find->left : find->right;
            Node* findParent = find->parent;

            if (findParent == nullptr) {
                root = child;
            } else {
                if (findParent->left == find)
                    findParent->left = child;
                else
                    findParent->right = child;
            }

            if (child != nullptr)
                child->parent = findParent;
            delete find;
        } else {
            Node* successor = findMin(find->right);
            int successorKey = successor->key;

            deleteNode(successorKey);

            find->key = successorKey;
        }
    }
};

int main() {
    Tree tree;

    // Формируем дерево
    tree.addNode(10);
    tree.addNode(5);
    tree.addNode(15);
    tree.addNode(3);
    tree.addNode(7);
    tree.addNode(12);
    tree.addNode(20);

    cout << "Исходное дерево: ";
    tree.print();

    cout << "Удаление листа (3): ";
    tree.deleteNode(3);
    tree.print();

    cout << "Удаление узла с одним потомком (12): ";
    tree.deleteNode(12);
    tree.print();

    cout << "Удаление узла с двумя потомками (10 - корень): ";
    tree.deleteNode(10);
    tree.print();

    return 0;
}