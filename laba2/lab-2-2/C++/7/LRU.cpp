#include "queue.h"
#include <sstream>

int main() {
    cout << "Enter capacity: ";
    int cap = 0;
    cin >> cap;

    Queue<int, int> q(cap);

    cout << "Num of queries: ";
    int Q = 0;
    cin >> Q;

    for (int i = 0; i < Q; i++) {
        cout << "Query " << i + 1 << ": ";
        string input;
        cin >> input;

        if (input == "SET") {
            int key = 0, value = 0;
            cin >> key >> value;
            q.push(key, value);
            q.print();

        } else if (input == "GET") {
            int key = 0;
            cin >> key;
            cout << q.get(key) << endl;
            q.print();
        } else {
            cout << "Try again" << endl;
            i--;
        }
    }
}