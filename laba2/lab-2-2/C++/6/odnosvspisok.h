#pragma once
#include <iostream>

using namespace std;

template <class T> struct Node {
    T value;
    Node<T>* next;
};

template <class T> struct ForwardList {
    Node<T>* head;
};

template <class T> void PrintList(ForwardList<T>& fList) {
    Node<T>* current = fList.head;
    while (current != nullptr) {
        cout << current->value << " -> ";
        current = current->next;
    }
    cout << endl;
}

template <class T> bool SearchNode(ForwardList<T>& flist, T& value) {
    Node<T>* current = flist.head;
    while (current != nullptr) {
        if (current->value == value) {
            return true;
        }
        current = current->next;
    }
    return false;
}

template <class T> void DeleteHead(ForwardList<T>& flist) {
    if (flist.head == nullptr)
        return;

    Node<T>* newHead = flist.head->next;
    delete flist.head;
    flist.head = newHead;
}

template <class T> void DeleteNode(ForwardList<T>& flist, T& value) {
    if (flist.head == nullptr)
        return;

    if (flist.head->value == value) {
        DeleteHead(flist);
        return;
    }

    Node<T>* current = flist.head;
    while (current->next != nullptr && current->next->value != value) {
        current = current->next;
    }

    if (current->next != nullptr && current->next->value == value) {
        Node<T>* nodeToDelete = current->next;
        current->next = nodeToDelete->next;
        delete nodeToDelete;
    }
}

template <class T> void AddToEnd(ForwardList<T>& flist, T& value) {
    Node<T>* newNode = new Node<T>{value, nullptr};

    if (flist.head == nullptr) {
        flist.head = newNode;
    } else {
        Node<T>* current = flist.head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
}

template <class T> void ClearList(ForwardList<T>& flist) {
    while (flist.head != nullptr) {
        DeleteHead(flist);
    }
}