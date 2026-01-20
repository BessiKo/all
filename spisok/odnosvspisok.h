#pragma once
#include <iostream>

using namespace std;

// одна ячейка
struct Node {
    string person;
    Node* next;
};

// односвязный список
struct ForwardList {
    Node* head;
};

// создание
void CreateFL(ForwardList& fList, string keyBegin);

// добаление после
void AddAfterNode(Node* ptr, string key);

// добаление до
void AddBeforNode(ForwardList& fList, Node* ptr, string key);

// до головы
void AddBegin(ForwardList& fList, string key);

// после хвоста
void AddEnd(ForwardList& fList, string key);

// вывод
void print(ForwardList& fList);

// Чтение головы списка
string GetHead(const ForwardList& flist);

// Чтение хвоста списка
string GetTail(const ForwardList& flist);

// Получение длины списка
int GetLength(const ForwardList& flist);

// поиск элемента
// Node* SearchNode(ForwardList& flist, const string& name);

void DeleteHead(ForwardList& flist);

void DeleteTail(ForwardList& flist);

void DeleteAfterNode(ForwardList& flist, Node* ptr);

void DeleteBeforeNode(ForwardList& flist, Node* ptr);

void DeleteNode(ForwardList& flist, const string& name);

void Delete(ForwardList& flist);

char* serializeForwardList(const ForwardList* flist, int& outSize);

ForwardList* deserializeForwardList(const char* data, int size);
void AddBefore(ForwardList& list, const string& targetValue, const string& newValue);
// В odnosvspisok.h
void AddToEnd(ForwardList& list, const string& value);

// Удаление с начала
void DeleteFront(ForwardList& list);
void DeleteEnd(ForwardList& list);

bool SearchNode(ForwardList& flist, const string& name);
void AddAfter(ForwardList& list, const string& targetValue, const string& newValue);