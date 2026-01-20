#pragma once

#include "array.h"
#include "forwardlist.h"
#include <functional>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

template <class T> class Set {
  public:
    Array<ForwardList>* buckets;
    int size;
    int count;

    Set(int sz = 10);

    Set(const string& name, const json& input);

    ~Set();

    bool contains(const string& key) const;
    void put(const string& key);
    bool del(const string& key);
    void resize(int newSize);
    void print() const;

    void setToJSON(const string& name, json& output);

  private:
    int hash(const string& key) const;
};

inline int operator%(const string& key, int div) { return std::hash<string>{}(key) % div; }

inline int operator*(const string& key, int mul) { return std::hash<string>{}(key)*mul; }

char* serializeSet(const Set<std::string>& s, int& outSize);
void deserializeSet(Set<std::string>& s, const char* data, int size);