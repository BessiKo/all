template <class T> Array<T>::Array(int size) : head(nullptr), len(0) {
    if (size > 0) {
        head = new T[size];
        len = size;
    }
}

template <class T> Array<T>::~Array() { delete[] head; }

template <class T> int Array<T>::getLength() const { return len; }

template <class T> void Array<T>::addToEnd(const T& element) {
    T* newHead = new T[len + 1];
    for (int i = 0; i < len; ++i) {
        newHead[i] = head[i];
    }
    newHead[len] = element;
    delete[] head;
    head = newHead;
    ++len;
}