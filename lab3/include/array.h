#pragma once

#include <cstring>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>

using nlohmann::json;

using namespace std;

template <class T> class Array {
  public:
    T* head;
    int len;

    Array(int size = 0);

    Array(const string& name, const json& input);

    ~Array();

    int getLength() const;
    bool isHeadNull() const;
    void addToEnd(const T& element);
    T getIndex(int index) const;
    void replaceIndex(const T& element, int index);
    void addIndex(const T& element, int index);
    void deleteIndex(int index);
    void print() const;

    char* serializeArray(int& outSize) const;
    void deserializeArray(const char* data, int size);

    void arrayToJSON(const string& name, json& output);
};

#include "../src/structures/array.tpp"