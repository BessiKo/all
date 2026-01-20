#pragma once
#include <initializer_list>
#include <iostream>

template <class T> class Array {
  public:
    T* head;
    size_t size;
    size_t capacity;

    Array(size_t cap = 1) : head(new T[cap]), size(0), capacity(cap) {}

    Array(const Array& other)
        : head(new T[other.capacity]), size(other.size), capacity(other.capacity) {
        for (size_t i = 0; i < size; i++) {
            head[i] = other[i];
        }
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            delete[] head;
            head = new T[other.capacity];
            size = other.size;
            capacity = other.capacity;
            for (size_t i = 0; i < size; i++) {
                head[i] = other[i];
            }
        }
        return *this;
    }

    ~Array() { delete[] head; }

    T& operator[](size_t index) { return head[index]; }
    const T& operator[](size_t index) const { return head[index]; }
};
