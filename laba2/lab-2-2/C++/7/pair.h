#pragma once

template <class T, class K> struct Pair {
    Pair(T first, K second) : first(first), second(second) {}
    Pair() {}
    T first;
    K second;
};