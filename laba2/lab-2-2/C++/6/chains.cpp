#include "array.h"
#include "odnosvspisok.h"
#include <iostream>

using namespace std;

int operator%(const string& key, int div) {
    unsigned long sum = 0;
    for (unsigned char c : key)
        sum = (sum * 31 + c) % 1000000007;
    return static_cast<int>(sum % div);
}

int operator*(const string& key, int mul) {
    unsigned long sum = 0;
    for (unsigned char c : key)
        sum = (sum * 31 + c) % 1000000007;
    return static_cast<int>((sum * mul) % 1000000007);
}

template <class T> class Set {
  public:
    Array<ForwardList<T>>* buckets;
    int size;
    int count;

    Set(int size = 10) : size(size), count(0) { buckets = new Array<ForwardList<T>>(size); }

    ~Set() { delete buckets; }

    int hash(T& key) { return (key % size + size) % size; }

    bool contains(T& key) {
        int index = hash(key);
        return SearchNode(buckets->head[index], key);
    }

    // Получение элемента по ключу
    T* get(T& key) {
        int index = hash(key);
        Node<T>* current = buckets->head[index].head;
        while (current != nullptr) {
            if (current->value == key) {
                return &(current->value);
            }
            current = current->next;
        }
        return nullptr; // Элемент не найден
    }

    void put(T& key) {
        // Проверяем, не существует ли уже ключ
        if (contains(key)) {
            return; // Дубликаты не добавляем
        }

        if (size == count) {
            resize(2 * size);
        }

        int index = hash(key);
        AddToEnd(buckets->head[index], key);
        count++;
    }

    // Удаление элемента по ключу
    bool del(T& key) {
        int index = hash(key);
        Node<T>* current = buckets->head[index].head;
        Node<T>* prev = nullptr;

        while (current != nullptr) {
            if (current->value == key) {
                if (prev == nullptr) {
                    // Удаление из головы списка
                    buckets->head[index].head = current->next;
                } else {
                    prev->next = current->next;
                }
                delete current;
                count--;
                return true; // Успешное удаление
            }
            prev = current;
            current = current->next;
        }
        return false; // Элемент не найден
    }

    void resize(int newSize) {
        Array<ForwardList<T>>* oldBuckets = buckets;
        int oldSize = size;

        // Создаем новую таблицу
        buckets = new Array<ForwardList<T>>(newSize);
        size = newSize;
        count = 0;

        // Переносим все элементы из старой таблицы
        for (int i = 0; i < oldSize; i++) {
            Node<T>* current = oldBuckets->head[i].head;
            while (current != nullptr) {
                put(current->value);
                current = current->next;
            }
            // Очищаем старый список
            ClearList(oldBuckets->head[i]);
        }

        delete oldBuckets;
    }

    void print() {
        for (int i = 0; i < buckets->len; i++) {
            cout << "[" << i << "]: ";
            PrintList(buckets->head[i]);
        }
        cout << "Total elements: " << count << endl;
    }

  private:
    void ClearList(ForwardList<T>& flist) {
        while (flist.head != nullptr) {
            DeleteHead(flist);
        }
    }
};

int main() {
    Set<string> newSet;

    cout << "Num of queries: ";
    int Q = 0;
    cin >> Q;

    for (int i = 0; i < Q; i++) {
        cout << "Query " << i + 1 << ": ";
        string command;
        cin >> command;

        if (command == "put") {
            string key;
            cin >> key;
            newSet.put(key);
            cout << "Added: " << key << endl;
            newSet.print();

        } else if (command == "del") {
            string key;
            cin >> key;
            if (newSet.del(key)) {
                cout << "Deleted: " << key << endl;
            } else {
                cout << "Not found: " << key << endl;
            }
            newSet.print();

        } else if (command == "get") {
            string key;
            cin >> key;
            string* result = newSet.get(key);
            if (result != nullptr) {
                cout << "Found: " << *result << endl;
            } else {
                cout << "Not found: " << key << endl;
            }

        } else if (command == "find") {
            string key;
            cin >> key;
            if (newSet.contains(key)) {
                cout << "find: " << key << endl;
            } else {
                cout << "not find: " << key << endl;
            }

        } else {
            cout << "not command" << endl;
            i--;
        }
    }

    return 0;
}