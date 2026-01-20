#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

using namespace std;

class TransporsSredstv {
  public:
    string name;
    int scorost;

    TransporsSredstv(string s, int v) : name(s), scorost(v) {}

    virtual ~TransporsSredstv() = default;
};

class Car : public TransporsSredstv {
  public:
    Car(string s, int v = 150) : TransporsSredstv(s, v) {}
};

class Bike : public TransporsSredstv {
  public:
    Bike(string s, int v = 220) : TransporsSredstv(s, v) {}
};

class Race {
  public:
    vector<unique_ptr<TransporsSredstv>> cars;

    void put(unique_ptr<TransporsSredstv> transport) { cars.push_back(move(transport)); }

    vector<TransporsSredstv*> get() {
        vector<TransporsSredstv*> copy;

        for (auto& car : cars) {
            copy.push_back(car.get());
        }

        return copy;
    }

    TransporsSredstv* getOnName(string n) {
        auto it = find_if(cars.begin(), cars.end(),
                          [&](unique_ptr<TransporsSredstv>& car) { return car->name == n; });
        return it->get();
    }

    operator vector<TransporsSredstv*>() { return this->get(); }

    TransporsSredstv* getOnName(string n, int v) {
        auto it = find_if(cars.begin(), cars.end(), [&](unique_ptr<TransporsSredstv>& car) {
            return car->name == n && car->scorost == v;
        });
        return it->get();
    }

    size_t size() { return cars.size(); }
};

int main() {
    Race rase;
    rase.put(make_unique<Car>("molniz makvin", 300));
    rase.put(make_unique<Car>("chico chico", 170));
    rase.put(make_unique<Car>("def"));

    cout << rase.size() << endl;

    vector<TransporsSredstv*> vec = rase;
    auto vec2 = static_cast<vector<TransporsSredstv*>>(rase);

    cout << vec.size() << " " << vec2.size() << endl;
}