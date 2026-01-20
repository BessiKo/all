#include "set.h"
#include <iostream>
#include <string>

using namespace std;

// пары соответствий
struct CharPair {
    char first;  // из первой строки
    char second; // из второй

    CharPair() : first(0), second(0) {}
    CharPair(char f, char s) : first(f), second(s) {}

    bool operator==(const CharPair& other) const {
        return first == other.first && second == other.second; // 1a=1b and 2a=2b
    }
};

int operator%(const CharPair& pair, int div) { return (pair.first * 31 + pair.second) % div; }

int operator*(const CharPair& pair, int mul) {
    return ((pair.first * 31 + pair.second) * mul) % 1000000007;
}

bool areIsomorphic(const string& a, const string& b) {
    if (a.length() != b.length()) { // длина строк разная -> не изоморфны
        return false;
    }

    Set<CharPair> pairs(20);

    for (int i = 0; i < a.length(); i++) { // обрабатываем каждый символ
        char charA = a[i];
        char charB = b[i];

        bool foundpair = false; // флаг найденного соответствия

        //  ищем существующее соответствие, есть ли у charA пара
        for (int j = 0; j < pairs.size; j++) {                 // проходимся по всем парам
            if (pairs.state->head[j] == SlotState::OCCUPIED) { // если ячейка занята
                CharPair existingPair = pairs.table->head[j];  // берём пару символов из ячейки

                if (existingPair.first == charA) {
                    foundpair = true;
                    if (existingPair.second != charB) {
                        return false;
                    }
                    break;
                }
            }
        }

        // Если соответствие не найдено, не используется ли charB для другого символа
        if (!foundpair) {
            for (int j = 0; j < pairs.size; j++) {
                if (pairs.state->head[j] == SlotState::OCCUPIED) {
                    CharPair existingPair = pairs.table->head[j];

                    if (existingPair.second == charB) {
                        return false; // charB уже используется
                    }
                }
            }

            CharPair newPair(charA, charB);
            pairs.put(newPair);
        }
    }

    return true;
}

int main() {
    string str1 = "dad";
    string str2 = "ada";

    cout << "Изоморфны: " << (areIsomorphic(str1, str2) ? "Да" : "Нет") << endl;

    return 0;
}