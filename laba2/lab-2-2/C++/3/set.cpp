#include "set.h"

int operator%(const string& key, int div) {
    unsigned long sum = 0;
    for (unsigned char c : key)
        sum = (sum * 31 + c) % 1000000007;
    return static_cast<int>(sum % div);
}

int operator*(const string& key, int mul) {
    unsigned long sum = 0;
    for (unsigned char c : key)
        sum = (sum * 31 + c) % 1000000007;
    return static_cast<int>((sum * mul) % 1000000007);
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