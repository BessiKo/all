#ifndef ARRAY_H
#define ARRAY_H
#include <iostream>

using namespace std;

struct ANode {
    string name;
    bool type;
};

template <class T> struct Array {
    T* head;
    int len;
    Array(int size) : len(size), head(new T[size]) {}
    Array() : len(0), head(nullptr) {}
    ~Array() { delete[] head; }
};

template <class T> void addToEnd(Array<T>* PlayList, T value) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    T* newNode = new T[PlayList->len + 1];

    for (int i = 0; i < PlayList->len; i++) {
        newNode[i] = PlayList->head[i];
    }

    newNode[PlayList->len] = value;

    delete[] PlayList->head;

    PlayList->head = newNode;
    PlayList->len++;
}

template <class T> void addIndex(Array<T>* PlayList, int index, T value) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    if (index < 0 || index > PlayList->len) {
        throw out_of_range("Неверный индекс");
    }
    T* newArray = new T[PlayList->len + 1];

    int i = 0;
    for (; i < index; i++) {
        newArray[i] = PlayList->head[i];
    }

    newArray[index] = value;

    for (; i < PlayList->len; i++) {
        newArray[i + 1] = PlayList->head[i];
    }

    delete[] PlayList->head;
    PlayList->head = newArray;
    PlayList->len++;
}

void addToEnd(Array<ANode>* PlayList, const string& nameOfSong, bool type);
void print(Array<ANode>* PlayList);

#endif