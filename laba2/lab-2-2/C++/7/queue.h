#pragma once
#include "pair.h"
#include <iostream>

using namespace std;

template <class T, class K> struct Node {
    Pair<T, K> p;
    Node<T, K>* next;
};

template <class T, class K> class Queue {
  public:
    int cap;
    int size;
    Node<T, K>* head;
    Node<T, K>* tail;

    Queue(int size) : head(nullptr), tail(nullptr), size(size), cap(0) {}
    ~Queue() {
        while (head != nullptr)
            pop();
    }

    Node<T, K>* findBeforeNode(Node<T, K>* access) {
        Node<T, K>* current = head;

        while (current != nullptr) {
            if (current == access) {
                break;
            }
            current = current->next;
        }

        return current;
    }

    // Перемещение элемента в конец (обновление его как "недавно использованного")
    void updateTail(Node<T, K>* access) {
        if (access == tail) // в конце
            return;
        else if (access == head) { // в начале
            push(head->p.first, head->p.second);
        } else { // в середине
            Node<T, K>* beforeAccess = findBeforeNode(access);
            if (beforeAccess != nullptr) {
                Node<T, K>* AccessNode = beforeAccess->next;
                beforeAccess->next = AccessNode->next;
                push(AccessNode->p.first, AccessNode->p.second);
                delete AccessNode;
            }
        }
    }

    // Получение значения по ключу
    K get(T key) {
        Node<T, K>* current = head;
        while (current != nullptr) {
            if (current->p.first == key)
                break;
            current = current->next;
        }

        if (current != nullptr) {
            K returnValue = current->p.second;
            updateTail(current); // обновляем позицию
            return returnValue;
        } else
            return -1;
    }

    // Добавление элемента в кэш
    void push(T key, K value) {
        cap++; // Увеличиваем счетчик элементов

        Pair<T, K> newPair(key, value);
        Node<T, K>* newNode = new Node<T, K>;
        newNode->next = nullptr;
        newNode->p = newPair;

        if (tail != nullptr) {
            tail->next = newNode;
            tail = newNode;
        }

        // Если очередь была пуста
        if (head == nullptr) {
            head = tail = newNode;
        }

        if (cap > size) {
            pop();
        }
    }

    void pop() {
        cap--;
        if (head == nullptr) {
            cout << "Очередь пуста" << endl;
            return;
        }

        Node<T, K>* deleteNode = head;
        head = deleteNode->next;

        // Если удалили последний элемент, обнуляем tail
        if (head == nullptr) {
            tail = nullptr;
        }

        delete deleteNode;
    }

    void print() {
        Node<T, K>* current = head;
        cout << "LRU elements:" << endl;
        while (current != nullptr) {
            cout << current->p.first << " : " << current->p.second << endl;
            current = current->next;
        }
        cout << endl;
    }
};