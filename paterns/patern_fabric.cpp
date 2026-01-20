#include <iostream>
#include <memory>
#include <vector>

using namespace std;

class Transport {
  public:
    virtual void dostavka() = 0;
};

class Track : public Transport {
    void dostavka() override { cout << "грузовик везёт груз"; };
};

class Train : public Transport {
    void dostavka() override { cout << "поезд везёт груз"; };
};

class Logistic {
  public:
    virtual unique_ptr<Transport> createTransport() = 0;
};

class RGD : public Logistic {
    unique_ptr<Transport> createTransport() override { return make_unique<Train>(); }
};

class SDEK : public Logistic {
    unique_ptr<Transport> createTransport() override { return make_unique<Track>(); }
};

int main() {

    Logistic* l = new SDEK;
    auto t = l->createTransport();

    t->dostavka();
}

// .get() из уникального указателя обычный