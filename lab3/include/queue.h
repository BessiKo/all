#pragma once

#include <cstring>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

struct QNode {
    string film;
    QNode* next;

    QNode(const string& fil = "");
};

class Queue {
  private:
    QNode* head;
    QNode* tail;

  public:
    Queue();

    Queue(const string& name, const json& input);

    ~Queue();

    QNode* CreateQNode(string key);
    void push(string data);
    void pop();
    void print();
    string front();
    void DeleteQueue();

    char* serializeQueue(int& outSize);
    void deserializeQueue(const char* data, int size);

    void queueToJSON(const string& name, json& output);
};