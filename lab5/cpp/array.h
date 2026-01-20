#pragma once

#include <cstring>
#include <iostream>

template <class T> class Array {
  public:
    T* head;
    int len;

    Array(int size = 0);

    ~Array();

    int getLength() const;

    void addToEnd(const T& element);
};

#include "array.tpp"