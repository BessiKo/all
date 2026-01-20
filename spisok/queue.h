#pragma once
#include <iostream>

using namespace std;

struct QNode {
    string film;
    QNode* next;
};

struct Queue {
    QNode* head;
    QNode* tail;
};

QNode* CreateQNode(string key);

Queue* CreateQueue();

void push(Queue* cinema, string data);

void pop(Queue* cinema);

void print(Queue* cinema);

// Чтение первого элемента
string front(const Queue* cinema);

void DeleteQueue(Queue*& cinema);

char* serializeQueue(const Queue* q, int& outSize);

Queue* deserializeQueue(const char* data, int size);