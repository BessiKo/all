#pragma once

#include "array.h"
#include <functional>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

enum class SlotState { EMPTY, OCCUPIED, DELETED };

inline ostream& operator<<(ostream& os, SlotState s);

template <class T> struct OpenSet {
    Array<T>* table;
    Array<SlotState>* state;
    int size;
    int count;

    OpenSet(int sz = 10);

    OpenSet(const string& name, const json& input);

    ~OpenSet();

    int findIndex(const T& key) const;
    int findSlot(const T& key) const;
    void put(const T& key);
    bool find(const T& key) const;
    bool del(const T& key);
    void resize(int newSize);
    void print() const;

    void openSetToJSON(const string& name, json& output);

  private:
    int hash(const T& key) const;
};

template <class T> ostream& operator<<(ostream& os, OpenSet<T>& s);

template <class T> bool operator==(OpenSet<T>& s1, OpenSet<T>& s2);

char* serializeOpenSet(const OpenSet<std::string>& s, int& outSize);
void deserializeOpenSet(OpenSet<std::string>& s, const char* data, int size);
bool openSetEquals(OpenSet<std::string>& s1, OpenSet<std::string>& s2);