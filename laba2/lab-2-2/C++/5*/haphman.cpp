#include "map.h"
#include <fstream>
#include <iostream>

using namespace std;

struct Node {
    string s;
    int omega; // частота
    Node* left;
    Node* right;
};

struct Tree {
    Node* root;

    Tree() : root(nullptr) {}
    ~Tree() { deleteTree(root); }

    void deleteTree(Node* root) {
        if (!root)
            return;
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }
};

// Находит два узла с наименьшими частотами
// Возвращает пару указателей на эти узлы
Pair<Node*, Node*> findMins(Array<Node*>& nodes) {
    if (nodes.len < 2)
        return Pair<Node*, Node*>(nullptr, nullptr);

    int firstIdx = 0, secondIdx = 1;

    //  Сравниваем первые два узла, чтобы firstIdx указывал на меньший
    if (nodes.head[secondIdx]->omega < nodes.head[firstIdx]->omega) {
        swap(firstIdx, secondIdx); // Меняем индексы местами
    }

    for (int i = 2; i < nodes.len; i++) {
        // Нашли узел меньше текущего наименьшего
        if (nodes.head[i]->omega < nodes.head[firstIdx]->omega) {
            secondIdx = firstIdx;
            firstIdx = i;
            // Нашли узел меньше текущего второго, но больше наименьшего
        } else if (nodes.head[i]->omega < nodes.head[secondIdx]->omega) {
            secondIdx = i;
        }
    }

    return Pair<Node*, Node*>(nodes.head[firstIdx], nodes.head[secondIdx]);
}

void haphmanCodes(Node* root, Map<char, string>& codes, string currentCode = "") {
    if (!root) // Если узел пустой
        return;

    // Если строка содержит ровно один символ
    if (root->s.length() == 1) {
        codes.put(root->s[0], currentCode);
        return;
    }

    if (root->left)
        haphmanCodes(root->left, codes, currentCode + "0");
    if (root->right)
        haphmanCodes(root->right, codes, currentCode + "1");
}

// кодирования строки
string encodeString(const string& input, Map<char, string>& codes) {
    string result;
    for (char c : input) {
        result += codes.get(c); // Добавляем соответствующий код Хаффмана
    }
    return result;
}

// декодирования строки
string decodeString(const string& encoded, Tree* tree) {
    string result;
    Node* current = tree->root;

    for (char bit : encoded) {
        if (bit == '0') {
            current = current->left; // Двигаемся влево по дереву
        } else {
            current = current->right;
        }

        if (current->left == nullptr && current->right == nullptr) {
            result += current->s; // Добавляем символ из листа
            current = tree->root; // Возвращаемся к корню для следующего символа
        }
    }
    return result;
}

void updateMap(Map<char, int>& w, const string& tmp) {
    for (char c : tmp) {
        if (!w.contains(c)) { // Если символ встречается впервые
            w.put(c, 1);      // Добавляем его с частотой 1
        } else {
            w.put(c, w.get(c) + 1); // Увеличиваем частоту существующего символа
        }
    }
}
Tree* createTree(Map<char, int>& w) {
    Array<Node*> nodes; // Начинаем с пустого массива

    // Создаем начальные узлы для каждого символа
    for (int i = 0; i < w.pairs->len; i++) {
        string s(1, w.pairs->head[i].first); // Создаем строку из одного символа
        int omega = w.pairs->head[i].second; // Получаем частоту символа
        addToEnd(&nodes, new Node{s, omega, nullptr, nullptr});
    }

    // Пока в массиве больше одного узла
    while (nodes.len > 1) {
        // Находим два узла с наименьшими частотами
        Pair<Node*, Node*> mins = findMins(nodes);
        Node* min1 = mins.first;
        Node* min2 = mins.second;

        if (!min1 || !min2)
            break;

        // Создаем новый родительский узел
        Node* newRoot = new Node{min1->s + min2->s, min1->omega + min2->omega, min1, min2};

        // Удаляем два минимальных узла из массива
        deleteNode(nodes, min1);
        deleteNode(nodes, min2);

        // Добавляем новый родительский узел
        addToEnd(&nodes, newRoot);
    }

    Tree* tree = new Tree{};
    if (nodes.len > 0) {
        tree->root = nodes[0]; // Последний оставшийся узел - корень дерева
    } else {
        tree->root = new Node{"", 0, nullptr, nullptr};
    }

    return tree;
}

// чтение всего файла
string readEntireFile(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }

    streamsize size = file.tellg();
    file.seekg(0, ios::beg);

    string content(size, '\0');
    if (!file.read(&content[0], size)) {
        throw runtime_error("Error reading file: " + filename);
    }

    return content;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Usage: ./a.out [FILENAME]" << endl;
        return -1;
    }

    try {
        string original = readEntireFile(argv[1]);
        cout << "Текст: " << original << endl;

        Map<char, int> w;
        updateMap(w, original);

        cout << "Частоты:" << endl;
        w.print();

        Tree* tree = createTree(w);

        Map<char, string> codes;
        haphmanCodes(tree->root, codes);

        cout << "Коды:" << endl;
        codes.print();

        string encoded = encodeString(original, codes);
        cout << "Зашифрованная строка: " << encoded << endl;

        string decoded = decodeString(encoded, tree);
        cout << "Расшифровали: " << decoded << endl;

        delete tree;

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return -1;
    }

    return 0;
}