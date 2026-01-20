#include "open.h"

int operator%(const string& key, int div) {
    unsigned long sum = 0;
    for (unsigned char c : key)
        sum = (sum * 31 + c) % 1000000007;
    return static_cast<int>(sum % div);
}

int operator%(Set<int>& s, int div) {
    int sum = 0;
    for (int i = 0; i < s.size; i++) {
        if (s.state->head[i] == SlotState::OCCUPIED) {
            sum += s.table->head[i];
        }
    }
    return sum % div;
}

int main() {
    Set<string> newSet;

    cout << "Num of queries: ";
    int Q = 0;
    cin >> Q;

    for (int i = 0; i < Q; i++) {
        cout << "Query " << i + 1 << ": ";
        string command;
        cin >> command;

        if (command == "put") {
            string key;
            cin >> key;
            newSet.put(key);
            cout << "Added: " << key << endl;
            newSet.print();

        } else if (command == "del") {
            string key;
            cin >> key;
            if (newSet.del(key)) {
                cout << "Deleted: " << key << endl;
            } else {
                cout << "Not found: " << key << endl;
            }
            newSet.print();

        } else if (command == "find") {
            string key;
            cin >> key;
            if (newSet.find(key)) {
                cout << "find: " << key << endl;
            } else {
                cout << "not find: " << key << endl;
            }

        } else {
            cout << "not command" << endl;
            i--;
        }
    }

    return 0;
}