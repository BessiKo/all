#pragma once
#include "array.h"

template <class T, class K> struct Pair {
    Pair(T first, K second) : first(first), second(second) {}
    Pair() {}
    T first;  // ключ
    K second; // значение
};

template <class T, class K> class Map {
  public:
    Array<Pair<T, K>>* pairs;

    Map() : pairs(new Array<Pair<T, K>>()) {}
    ~Map() { delete pairs; }

    void put(T key, K value) {
        // если такой ключ уже есть
        for (int i = 0; i < pairs->len; i++) {
            Pair<T, K>& current = pairs->head[i];
            if (current.first == key) {
                current.second = value;
                return;
            }
        }
        // Если ключа нет - создаем новую пару
        Pair<T, K> newPair;
        newPair.first = key;
        newPair.second = value;
        addToEnd(pairs, newPair);
    }

    K get(T key) const {
        for (int i = 0; i < pairs->len; i++) {
            if (pairs->head[i].first == key)
                return pairs->head[i].second;
        }
        return K();
    }

    // проверка наличия ключа
    bool contains(T key) const {
        for (int i = 0; i < pairs->len; i++) {
            if (pairs->head[i].first == key)
                return true;
        }
        return false;
    }

    void print() {
        for (int i = 0; i < pairs->len; i++) {
            Pair<T, K>& current = pairs->head[i];
            cout << current.first << " " << current.second << endl;
        }
    }
};