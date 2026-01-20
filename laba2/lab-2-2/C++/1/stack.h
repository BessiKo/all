#pragma once
#include <iostream>

using namespace std;

struct SNode {
    string ingridient;
    SNode* next;
};

struct Stack {
    SNode* head;
};

Stack* CreateStack();

SNode* CreateSNode(string key);

void push(Stack* st, string data);

void pop(Stack* gamburger);

void print(Stack* gamburger);

string peek(const Stack* gamburger);

void EatBurger(Stack*& gamburger);

char* serializeStack(const Stack* st, int& outSize);

Stack* deserializeStack(const char* data, int size);