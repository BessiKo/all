#include <chrono>
#include <iostream>
#include <map>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

using namespace std;

//  компьютер, ноутбук, планшет, смартфон

struct Message {
    string whoSend;
    string msg;
    string whoResive;
};

ostream& operator<<(ostream& os, queue<Message>& q) {
    queue<Message> qq = q;
    while (!qq.empty()) {
        Message curMes = qq.front();
        os << "Сообщение от: " << curMes.whoSend << ". Сообщение: " << curMes.msg
           << ". Сообщение для: " << curMes.whoResive << "\n";
        qq.pop();
    }
    return os;
}

class Server {
  private:
    map<string, queue<Message>> mail; // имя пользователя, его сообщения
    mutex Mutex;

    friend void addMess(const Message& m, Server& s);
    friend queue<Message> getMess(Server& s, const string& name);
};

void addMess(const Message& m, Server& s) {
    unique_lock<mutex> unqlck(s.Mutex);
    s.mail[m.whoResive].push(m);
    cout << "сообщение положено в ящик" << endl;
}

queue<Message> getMess(Server& s, const string& name) {
    unique_lock<mutex> unqlck(s.Mutex);
    return s.mail[name];
}

class SetevInterface {
  protected:
    mutex Mutex;
    string nameInterf;

    SetevInterface(string s) : nameInterf(s) {}

    virtual void send(Server& s, Message& m) = 0;
    virtual void take(Server& s, const string& m) = 0;
};

class WiFi : protected SetevInterface {
  public:
    WiFi(const string& nameInterf) : SetevInterface(nameInterf) {}

    void send(Server& s, Message& m) override {

        thread th([this, &s, m]() {
            unique_lock<mutex> unmtx(this->Mutex);
            addMess(m, s);
        });

        th.detach();
    };

    void take(Server& s, const string& name) override {

        thread th([this, &s, name]() {
            unique_lock<mutex> unmtx(this->Mutex);
            queue<Message> need = getMess(s, name);
            cout << need;
        });

        th.detach();
    };
};

class Wired : protected SetevInterface {
  public:
    Wired(const string& nameInterf) : SetevInterface(nameInterf) {}

    void send(Server& s, Message& m) override {

        thread th([this, &s, m]() {
            unique_lock<mutex> unmtx(this->Mutex);
            addMess(m, s);
        });

        th.detach();
    };

    void take(Server& s, const string& name) override {

        thread th([this, &s, name]() {
            unique_lock<mutex> unmtx(this->Mutex);
            queue<Message> need = getMess(s, name);
            cout << need;
        });

        th.detach();
    };
};

class MobileInternet : protected SetevInterface {
  public:
    MobileInternet(const string& nameInterf) : SetevInterface(nameInterf) {}

    void send(Server& s, Message& m) override {

        thread th([this, &s, m]() {
            unique_lock<mutex> unmtx(this->Mutex);
            addMess(m, s);
        });

        th.detach();
    };

    void take(Server& s, const string& name) override {

        thread th([this, &s, name]() {
            unique_lock<mutex> unmtx(this->Mutex);
            queue<Message> need = getMess(s, name);
            cout << need;
        });

        th.detach();
    };
};

class Devas {
  public:
    string name;

    Devas(string n) : name(n) {}

    string getName() const { return name; };
};

class Compiter : public Devas {
  public:
    Compiter(string n) : Devas(n) {}

    void sendMessage(Server& s, Wired& w, Message& mes) { w.send(s, mes); }
    void takeMessage(Server& s, Wired& w) { w.take(s, name); }
};

class Telefon : public Devas {
  public:
    Telefon(string n) : Devas(n) {}

    void sendMessage(Server& s, WiFi& w, Message& mes) { w.send(s, mes); }
    void takeMessage(Server& s, WiFi& w) { w.take(s, name); }

    void sendMessage(Server& s, MobileInternet& w, Message& mes) { w.send(s, mes); }
    void takeMessage(Server& s, MobileInternet& w) { w.take(s, name); }
};

class Planshet : public Devas {
  public:
    Planshet(string n) : Devas(n) {}

    void sendMessage(Server& s, WiFi& w, Message& mes) { w.send(s, mes); }
    void takeMessage(Server& s, WiFi& w) { w.take(s, name); }
};

int main() {
    Server s;

    WiFi wifi("WiFi");
    Wired wired("Wired");
    MobileInternet mobile("Mobile");

    Compiter comp("Asus Gaming");
    Telefon telik("Pixel 7");

    Message msg = {comp.getName(), "Привет", telik.getName()};

    // Отправляем
    comp.sendMessage(s, wired, msg);

    // Даем время серверу принять сообщение (0.5 сек)
    this_thread::sleep_for(chrono::milliseconds(500));

    // Проверяем почту
    telik.takeMessage(s, mobile);

    // Даем время потоку вывода напечатать текст (0.5 сек)
    this_thread::sleep_for(chrono::milliseconds(500));

    return 0;
}