#pragma once
#include "array.h"
#include <iostream>

using namespace std;

int operator%(const string& key, int div);
int operator*(const string& key, int mul);

enum class SlotState { EMPTY, OCCUPIED, DELETED };

template <class T> struct Set {
    Array<T>* table;
    Array<SlotState>* state;
    int size;
    int count;

    Set(int size = 10) : size(size), count(0) {
        table = new Array<T>(size);
        state = new Array<SlotState>(size);
        for (int i = 0; i < size; ++i) {
            state->head[i] = SlotState::EMPTY;
        }
    }

    ~Set() {
        delete table;
        delete state;
    }

    int hash1(T& key) { return (key % size + size) % size; }

    int hash2(T& key) {
        if (size <= 2)
            return 1;

        int h = (key % (size - 1) + size - 1) % (size - 1);
        return (h % 2 == 0) ? h + 1 : h;
    }

    int findIndex(T& key) {
        int h1 = hash1(key);
        int h2 = hash2(key);

        for (int i = 0; i < size; ++i) {
            int index = (h1 + i * h2) % size; // Двойное хэширование

            if (state->head[index] == SlotState::EMPTY) {
                return -1;
            }
            if (state->head[index] == SlotState::OCCUPIED && table->head[index] == key) {
                return index;
            }
        }
        return -1;
    }

    // Поиск свободного слота для вставки
    int findSlot(T& key) {
        int h1 = hash1(key);
        int h2 = hash2(key);
        int firstDeleted = -1; // первая удаленную ячейку

        for (int i = 0; i < size; ++i) {
            int index = (h1 + i * h2) % size;

            // Если нашли такой же элемент - дубликат
            if (state->head[index] == SlotState::OCCUPIED && table->head[index] == key) {
                return -1;
            }
            if (state->head[index] == SlotState::EMPTY) { // пустая ячейка
                return (firstDeleted != -1) ? firstDeleted : index;
            }
            if (state->head[index] == SlotState::DELETED && firstDeleted == -1) {
                firstDeleted = index;
            }
        }
        return -2; // Нет свободных мест - нужно увеличить таблицу
    }

    void put(T& key) {
        while (true) {
            int slot = findSlot(key);
            if (slot >= 0) { // Нашли свободный слот
                table->head[slot] = key;
                state->head[slot] = SlotState::OCCUPIED;
                ++count;
                return;
            } else if (slot == -2) { // увеличиваем таблицу
                resize(size * 2);
            } else {
                return;
            }
        }
    }

    bool find(T& key) { return findIndex(key) != -1; }

    void del(T& key) {
        int index = findIndex(key);
        if (index != -1) {
            state->head[index] = SlotState::DELETED;
            --count;
        }
    }

    void resize(int newSize) {
        // Сохраняем старые данные
        Array<T>* oldTable = table;
        Array<SlotState>* oldState = state;
        int oldSize = size;

        // Создаем новую таблицу
        table = new Array<T>(newSize);
        state = new Array<SlotState>(newSize);
        size = newSize;
        count = 0;

        for (int i = 0; i < size; ++i) {
            state->head[i] = SlotState::EMPTY;
        }

        for (int i = 0; i < oldSize; ++i) {
            if (oldState->head[i] == SlotState::OCCUPIED) {
                T& key = oldTable->head[i];
                int slot = findSlot(key);
                table->head[slot] = key;
                state->head[slot] = SlotState::OCCUPIED;
                ++count;
            }
        }

        delete oldTable;
        delete oldState;
    }

    void print() {
        for (int i = 0; i < size; ++i) {
            cout << i << ": ";
            if (state->head[i] == SlotState::OCCUPIED) {
                cout << "[" << table->head[i] << "]";
            } else if (state->head[i] == SlotState::DELETED) {
                cout << "[DELETED]";
            } else {
                cout << "[EMPTY]";
            }
            cout << endl;
        }
    }
};

template <class T> ostream& operator<<(ostream& os, Set<T>& s) {
    for (int i = 0; i < s.size; i++) {
        os << s.table->head[i] << " ";
    }
    os << endl;
    return os;
};

template <class T> bool operator==(Set<T>& s1, Set<T>& s2) {
    if (s1.count != s2.count)
        return false;

    for (int i = 0; i < s1.size; i++) {
        if (s1.state->head[i] == SlotState::OCCUPIED) {
            if (!s2.find(s1.table->head[i])) {
                return false;
            }
        }
    }
    return true;
}

int operator%(Set<int>& s, int div);