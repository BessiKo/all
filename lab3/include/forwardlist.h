#pragma once

#include <cstring>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

struct Node {
    string person;
    Node* next;
};

class ForwardList {
  private:
    Node* head;

  public:
    ForwardList();

    ForwardList(const string& name, const json& input);

    ~ForwardList();

    void CreateFL(string keyBegin);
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
    void AddToEnd(const string& value);
    void DeleteFront();
    void DeleteEnd();
    void AddAfter(const string& targetValue, const string& newValue);
    void AddBefore(const string& targetValue, const string& newValue);

    char* serializeForwardList(int& outSize) const;
    void deserializeForwardList(const char* data, int size);

    void forwardListToJSON(const string& name, json& output);

    friend ostream& operator<<(ostream& os, const ForwardList& fl);
};

ostream& operator<<(ostream& os, const ForwardList& fl);