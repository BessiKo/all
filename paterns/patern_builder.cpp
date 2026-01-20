#include <iostream>
#include <vector>

using namespace std;

class Pizza {
  public:
    string testo;
    string sous;

    void print() { cout << testo << " " << sous; }
};

class PizzaBilder {
  public:
    Pizza* pizza;

    PizzaBilder() : pizza(new Pizza) {}

    PizzaBilder* setTesto(const string& testo) {
        pizza->testo = testo;
        return this;
    }

    PizzaBilder* setSous(const string& sous) {
        pizza->sous = sous;
        return this;
    }

    Pizza* Bild() { return pizza; }
};

int main() {
    PizzaBilder pb;
    Pizza* p = pb.setSous("pesto")->setTesto("drosg")->Bild();

    p->print();
}