#pragma once

#include "cell.h"
#include <iostream>

using namespace std;

struct Node {
    Point data;
    Node* next;

    Node(const Point& pt) : data(pt), next(nullptr) {}
};

class Queue {
  public:
    Node* head;
    Node* tail;

    Queue();
    ~Queue();

    void push(const Point& pt);
    void pop();
    Point front() const;
    bool empty() const;
    void print() const;
};