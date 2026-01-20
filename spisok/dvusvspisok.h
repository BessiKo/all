#pragma once
#include <iostream>

using namespace std;

struct DNode {
    string street;
    DNode* prev;
    DNode* next;
};

struct DoubleList {
    DNode* head;
    DNode* tail;
};

void CreateDL(DoubleList& dList, string keyBegin);
void AddBegin(DoubleList& dList, string key);
void AddEnd(DoubleList& dList, string key);
void print(DoubleList& dList);
void printReverse(DoubleList& dList);
string GetHead(const DoubleList& dList);
string GetTail(const DoubleList& dList);
int GetLength(const DoubleList& dList);
bool SearchNode(DoubleList& dList, const string& name);
void DeleteHead(DoubleList& dList);
void DeleteTail(DoubleList& dList);
void DeleteNode(DoubleList& dList, const string& name);
void Delete(DoubleList& dList);
void AddAfter(DoubleList& list, const string& targetValue, const string& newValue);
void AddBefore(DoubleList& list, const string& targetValue, const string& newValue);
char* serializeDoubleList(const DoubleList* dList, int& outSize);
DoubleList* deserializeDoubleList(const char* data, int size);