#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

template <class T> struct Array {
    T* head;
    int len;
    int capacity; // вместимость

    Array(int size = 0) : len(0), capacity(size), head(size > 0 ? new T[size] : nullptr) {}

    ~Array() { delete[] head; }

    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    T& operator[](int index) {
        if (index < 0 || index >= len)
            throw out_of_range("Index out of range");
        return head[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= len)
            throw out_of_range("Index out of range");
        return head[index];
    }
};

template <class T> void addToEnd(Array<T>* arr, const T& value) {
    if (arr == nullptr) {
        throw invalid_argument("Array не может быть nullptr");
    }

    // Если места нет, увеличиваем capacity
    if (arr->len >= arr->capacity) {
        int newCapacity = (arr->capacity == 0) ? 1 : arr->capacity * 2;
        T* newArray = new T[newCapacity];

        // Копируем существующие элементы
        for (int i = 0; i < arr->len; i++) {
            newArray[i] = arr->head[i];
        }

        delete[] arr->head;
        arr->head = newArray;
        arr->capacity = newCapacity;
    }

    // Добавляем новый элемент
    arr->head[arr->len] = value;
    arr->len++;
}

template <class T> void deleteNode(Array<T>& nodes, T nodeToRemove) {
    int index = -1;
    for (int i = 0; i < nodes.len; i++) {
        if (nodes[i] == nodeToRemove) {
            index = i;
            break;
        }
    }
    if (index == -1)
        return;

    // Сдвигаем элементы
    for (int i = index; i < nodes.len - 1; i++) {
        nodes[i] = nodes[i + 1];
    }
    nodes.len--;
}