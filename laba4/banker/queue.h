#include <string>
using namespace std;

struct QNode {
    string film;
    QNode* next;
    QNode(const string& fil = "") : film(fil), next(nullptr) {}
};

class Queue {
  private:
    QNode* head;
    QNode* tail;

  public:
    Queue() : head(nullptr), tail(nullptr) {}
    ~Queue() { DeleteQueue(); }

    void push(string data) {
        QNode* node = new QNode(data);
        if (tail)
            tail->next = node;
        tail = node;
        if (!head)
            head = node;
    }

    void print() {
        QNode* cur = head;
        while (cur) {
            cout << cur->film << endl;
            cur = cur->next;
        }
        cout << endl;
    }

    void DeleteQueue() {
        while (head) {
            QNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
    }
};
