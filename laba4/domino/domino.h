#pragma once
#include <iostream>

using namespace std;

class Domino {
  public:
    int left;  // левая половина
    int right; // правая

    Domino() : left(0), right(0) {}
    // левая меньше правой
    Domino(int l, int r) : left(l), right(r) {
        if (left > right) {
            int tmp = left;
            left = right;
            right = tmp;
        }
    }

    bool operator==(const Domino& other) const {
        return left == other.left && right == other.right;
    }
};

ostream& operator<<(ostream& os, const Domino& d) {
    os << "(" << d.left << "," << d.right << ")";
    return os;
}