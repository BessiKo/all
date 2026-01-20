#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <vector>

using namespace std;

enum class Instruments { BARABAN, BASS, GUITAR, RYTHM, VOKAL };

enum class Roles { VOKALIST, BARABANIST, GITARIST, BASIST };

const map<Instruments, string> enumToString = {{Instruments::BARABAN, "барабан"},
                                               {Instruments::BASS, "бас"},
                                               {Instruments::GUITAR, "гитара"},
                                               {Instruments::RYTHM, "ритм"},
                                               {Instruments::VOKAL, "вокал"}};

class Logger {
  public:
    static Logger& getInstance() {
        static Logger instance;
        return instance;
    }

    void log(const string& l) const { cout << "[LOG] " << l << endl; }

    void error(const string& l) const {
        cerr << "[ERROR] " << l << endl;
        exit(1);
    }
};

class Musicant {
  public:
    string name;

    Musicant(const string& n) : name(n) {}

    virtual vector<Instruments> play() const = 0;
    virtual Roles getRole() const = 0;
};

class Barabanist : public Musicant {
  public:
    Barabanist(const string& n) : Musicant(n) {}

    Roles getRole() const override { return Roles::BARABANIST; };

    vector<Instruments> play() const override {
        Logger::getInstance().log(this->name + " использует " +
                                  enumToString.at(Instruments::BARABAN) + " и " +
                                  enumToString.at(Instruments::RYTHM));
        return {Instruments::BARABAN, Instruments::RYTHM};
    }
};

class Basist : public Musicant {
  public:
    Basist(const string& n) : Musicant(n) {}

    Roles getRole() const override { return Roles::BASIST; };

    vector<Instruments> play() const override {
        Logger::getInstance().log(this->name + " использует " + enumToString.at(Instruments::BASS) +
                                  " и " + enumToString.at(Instruments::RYTHM));
        return {Instruments::BASS, Instruments::RYTHM};
    }
};

class Gitarist : public Musicant {
  public:
    Gitarist(const string& n) : Musicant(n) {}

    Roles getRole() const override { return Roles::GITARIST; };

    vector<Instruments> play() const override {
        Logger::getInstance().log(this->name + " использует " +
                                  enumToString.at(Instruments::GUITAR) + " и " +
                                  enumToString.at(Instruments::VOKAL));
        return {Instruments::GUITAR, Instruments::VOKAL};
    }
};

class Vokalist : public Musicant {
  public:
    Vokalist(const string& n) : Musicant(n) {}

    Roles getRole() const override { return Roles::VOKALIST; };

    vector<Instruments> play() const override {
        Logger::getInstance().log(this->name + " использует " +
                                  enumToString.at(Instruments::VOKAL));
        return {Instruments::VOKAL};
    }
};

class Track {
  private:
    string title;
    vector<unique_ptr<Musicant>> musicians;

  public:
    void add(unique_ptr<Musicant> m) { musicians.push_back(move(m)); }

    const vector<unique_ptr<Musicant>>& getAllMusicants() const { return musicians; }

    string getTitle() const { return title; }
};

class Compositor {
  public:
    void validate(const unique_ptr<Musicant>& actor, const vector<Instruments>& action,
                  const vector<Instruments>& need, const Logger& l) {
        auto compare = [&](const Instruments& i) {
            if (find(need.begin(), need.end(), i) == need.end())
                l.error(actor->name + " играет не на своем инструменте: " + enumToString.at(i));
        };

        int played = static_cast<int>(action.size());

        if (played < need.size())
            l.error("Сыграно меньшe чем надо");

        for (int i = 0; i < played; i++)
            compare(action[i]);
    }

    void produce(const Track& t) {
        Logger l = Logger::getInstance();

        for (const auto& actor : t.getAllMusicants()) {
            vector<Instruments> action, need;

            Roles role = actor->getRole();

            switch (role) {
            case Roles::BARABANIST: {
                l.log("--- Играет барабанист ---");

                action = actor->play();
                need = {Instruments::BARABAN, Instruments::RYTHM};

                validate(actor, action, need, l);

                break;
            }
            case Roles::BASIST: {
                l.log("--- Играет басист ---");

                action = actor->play();
                need = {Instruments::BASS, Instruments::RYTHM};

                validate(actor, action, need, l);

                break;
            }
            case Roles::GITARIST: {
                l.log("--- Играет гитарист ---");

                action = actor->play();
                need = {Instruments::GUITAR, Instruments::VOKAL};

                validate(actor, action, need, l);

                break;
            }
            case Roles::VOKALIST: {
                l.log("--- Играет вокалист ---");

                action = actor->play();
                need = {Instruments::VOKAL};

                validate(actor, action, need, l);

                break;
            }
            default:
                l.error("Неизвестный исполнитель");
            }
        }
    }
};

int main() {
    Compositor compositor;

    for (int i = 1; i <= 5; ++i) {
        Track track;
        cout << "ТРЕК " << i << endl;

        if (i == 1) {
            track.add(make_unique<Barabanist>("Lars"));
            track.add(make_unique<Basist>("Robert"));
            track.add(make_unique<Gitarist>("Kirk"));
            track.add(make_unique<Vokalist>("James"));
        } else if (i == 2) {
            track.add(make_unique<Gitarist>("Solo Singer"));
        } else if (i == 3) {
            track.add(make_unique<Barabanist>("Drummer 3"));
            track.add(make_unique<Basist>("Bassist 3"));
        } else if (i == 4) {
            track.add(make_unique<Barabanist>("Quick Drummer"));
        } else {
            track.add(make_unique<Gitarist>("Slash"));
            track.add(make_unique<Basist>("Duff"));
        }

        compositor.produce(track);
    }

    return 0;
}