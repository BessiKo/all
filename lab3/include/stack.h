#pragma once

#include <cstring>
#include <iostream>
#include <nlohmann/json.hpp>

using nlohmann::json;

using namespace std;

struct SNode {
    string ingredient;
    SNode* next;

    SNode(const string& ing = "");
};

class Stack {
  private:
    SNode* head;

  public:
    Stack();

    Stack(const string& name, const json& input);

    ~Stack();

    SNode* CreateSNode(string key);
    void push(string data);
    void pop();
    void print() const;
    string peek() const;
    void EatBurger();

    char* serializeStack(int& outSize);
    void deserializeStack(const char* data, int size);

    void stackToJSON(const string& name, json& output);
};