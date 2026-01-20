#include "open.h"
#include <cstring>

using namespace std;

inline ostream& operator<<(ostream& os, SlotState s) {
    switch (s) {
    case SlotState::EMPTY:
        os << "EMPTY";
        break;
    case SlotState::OCCUPIED:
        os << "OCCUPIED";
        break;
    case SlotState::DELETED:
        os << "DELETED";
        break;
    }
    return os;
}

char* serializeOpenSet(const OpenSet<string>& s, int& outSize) {
    if (s.count == 0) {
        outSize = 0;
        return nullptr;
    }

    Array<string> items;

    for (int i = 0; i < s.size; ++i) {
        if (s.state->head[i] == SlotState::OCCUPIED) {
            items.addToEnd(s.table->head[i]);
        }
    }

    if (items.getLength() == 0) {
        outSize = 0;
        return nullptr;
    }

    int totalSize = sizeof(int);
    for (int i = 0; i < items.getLength(); ++i) {
        totalSize += sizeof(int) + static_cast<int>(items.head[i].size());
    }

    char* buffer = new char[totalSize];
    char* ptr = buffer;

    int cnt = items.getLength();
    memcpy(ptr, &cnt, sizeof(int));
    ptr += sizeof(int);

    for (int i = 0; i < items.getLength(); ++i) {
        const string& val = items.head[i];
        int sl = static_cast<int>(val.size());
        memcpy(ptr, &sl, sizeof(int));
        ptr += sizeof(int);
        memcpy(ptr, val.data(), sl);
        ptr += sl;
    }

    outSize = totalSize;
    return buffer;
}

void deserializeOpenSet(OpenSet<string>& s, const char* data, int size) {
    if (s.table != nullptr) {
        delete s.table;
        s.table = nullptr;
    }
    if (s.state != nullptr) {
        delete s.state;
        s.state = nullptr;
    }
    s.count = 0;
    s.size = 0;

    if (!data || size == 0)
        return;

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end)
        return;

    int cnt = 0;
    memcpy(&cnt, ptr, sizeof(int));
    ptr += sizeof(int);

    if (cnt <= 0)
        return;

    int newSize = max(1, cnt);
    s.table = new Array<string>(newSize);
    s.state = new Array<SlotState>(newSize);
    s.size = newSize;
    s.count = 0;

    for (int i = 0; i < newSize; ++i) {
        s.state->head[i] = SlotState::EMPTY;
    }

    for (int i = 0; i < cnt; ++i) {
        if (ptr + sizeof(int) > end) {
            delete s.table;
            delete s.state;
            s.table = nullptr;
            s.state = nullptr;
            s.size = 0;
            s.count = 0;
            return;
        }
        int sl = 0;
        memcpy(&sl, ptr, sizeof(int));
        ptr += sizeof(int);
        if (sl < 0 || ptr + sl > end) {
            delete s.table;
            delete s.state;
            s.table = nullptr;
            s.state = nullptr;
            s.size = 0;
            s.count = 0;
            return;
        }
        string val(ptr, sl);
        ptr += sl;
        s.put(val);
    }
}

template <class T> OpenSet<T>::OpenSet(int sz) : size(sz), count(0) {
    table = new Array<T>(sz);
    state = new Array<SlotState>(sz);
    for (int i = 0; i < size; ++i) {
        state->head[i] = SlotState::EMPTY;
    }
}

template <class T> OpenSet<T>::OpenSet(const string& name, const json& input) : size(10), count(0) {
    table = new Array<T>(size);
    state = new Array<SlotState>(size);

    for (int i = 0; i < size; ++i) {
        state->head[i] = SlotState::EMPTY;
    }

    if (input.contains("opensets") && input["opensets"].contains(name)) {
        auto& elements = input["opensets"][name]["elements"];
        for (auto& element : elements) {
            put(element);
        }
    }
}

template <class T> OpenSet<T>::~OpenSet() {
    delete table;
    delete state;
}

template <class T> int OpenSet<T>::findIndex(const T& key) const {
    int h = hash(key);

    for (int i = 0; i < size; ++i) {
        int index = (h + i) % size;

        if (state->head[index] == SlotState::EMPTY) {
            return -1;
        }
        if (state->head[index] == SlotState::OCCUPIED && table->head[index] == key) {
            return index;
        }
    }
    return -1;
}

template <class T> int OpenSet<T>::findSlot(const T& key) const {
    int h = hash(key);
    int firstDeleted = -1;

    for (int i = 0; i < size; ++i) {
        int index = (h + i) % size;

        if (state->head[index] == SlotState::OCCUPIED && table->head[index] == key) {
            return -1;
        }
        if (state->head[index] == SlotState::EMPTY) {
            return (firstDeleted != -1) ? firstDeleted : index;
        }
        if (state->head[index] == SlotState::DELETED && firstDeleted == -1) {
            firstDeleted = index;
        }
    }
    return -2;
}

template <class T> void OpenSet<T>::put(const T& key) {
    if (count + 1 > size) {
        resize(std::max(2, size * 2));
    }

    while (true) {
        int slot = findSlot(key);
        if (slot >= 0) {
            table->head[slot] = key;
            state->head[slot] = SlotState::OCCUPIED;
            ++count;

            if (count >= size) {
                resize(std::max(2, size * 2));
            }

            return;
        } else if (slot == -2) {
            resize(std::max(2, size * 2));
        } else {
            return;
        }
    }
}

template <class T> bool OpenSet<T>::find(const T& key) const { return findIndex(key) != -1; }

template <class T> bool OpenSet<T>::del(const T& key) {
    int index = findIndex(key);
    if (index != -1) {
        state->head[index] = SlotState::DELETED;
        --count;
        return true;
    }
    return false;
}

template <class T> void OpenSet<T>::resize(int newSize) {
    Array<T>* oldTable = table;
    Array<SlotState>* oldState = state;
    int oldSize = size;

    table = new Array<T>(newSize);
    state = new Array<SlotState>(newSize);
    size = newSize;
    count = 0;

    for (int i = 0; i < size; ++i) {
        state->head[i] = SlotState::EMPTY;
    }

    for (int i = 0; i < oldSize; ++i) {
        if (oldState->head[i] == SlotState::OCCUPIED) {
            T& key = oldTable->head[i];
            put(key);
        }
    }

    delete oldTable;
    delete oldState;
}

template <class T> void OpenSet<T>::print() const {
    for (int i = 0; i < size; ++i) {
        cout << i << ": ";
        if (state->head[i] == SlotState::OCCUPIED) {
            cout << "[" << table->head[i] << "]";
        } else if (state->head[i] == SlotState::DELETED) {
            cout << "[DELETED]";
        } else {
            cout << "[EMPTY]";
        }
        cout << endl;
    }
}

template <class T> int OpenSet<T>::hash(const T& key) const {
    if (size <= 0)
        return 0;
    return static_cast<int>(std::hash<T>{}(key) % size);
}

template <class T> ostream& operator<<(ostream& os, OpenSet<T>& s) {
    for (int i = 0; i < s.size; i++) {
        os << s.table->head[i] << " ";
    }
    os << endl;
    return os;
}

template <class T> bool operator==(OpenSet<T>& s1, OpenSet<T>& s2) {
    if (s1.count != s2.count)
        return false;

    for (int i = 0; i < s1.size; i++) {
        if (s1.state->head[i] == SlotState::OCCUPIED) {
            if (!s2.find(s1.table->head[i])) {
                return false;
            }
        }
    }
    return true;
}

template class OpenSet<std::string>;

bool openSetEquals(OpenSet<std::string>& s1, OpenSet<std::string>& s2) {
    return operator==(s1, s2);
}

template <class T> void OpenSet<T>::openSetToJSON(const string& name, json& output) {
    output["opensets"][name]["elements"] = json::array();

    for (int i = 0; i < size; ++i) {
        if (state->head[i] == SlotState::OCCUPIED) {
            output["opensets"][name]["elements"].push_back(table->head[i]);
        }
    }
}