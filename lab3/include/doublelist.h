#pragma once

#include <cstring>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

struct DNode {
    string street;
    DNode* prev;
    DNode* next;
};

class DoubleList {
  private:
    DNode* head;
    DNode* tail;

  public:
    DoubleList();

    DoubleList(const string& name, const json& input);

    ~DoubleList();

    void CreateDL(string keyBegin);
    void AddBegin(string key);
    void AddEnd(string key);

    void print();

    string GetHead() const;
    string GetTail() const;
    int GetLength() const;

    bool SearchNode(const string& name);
    void DeleteHead();
    void DeleteTail();
    void DeleteNode(const string& name);
    void Delete();
    void AddAfter(const string& targetValue, const string& newValue);
    void AddBefore(const string& targetValue, const string& newValue);

    char* serializeDoubleList(int& outSize) const;
    void deserializeDoubleList(const char* data, int size);

    void doubleListToJSON(const string& name, json& output);
};