#include "stack.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

bool isCorrect(const string& xml) {
    Stack* stack = CreateStack();
    int i = 0;
    int len = xml.length();

    while (i < len) {
        if (xml[i] != '<') {
            i++;
            continue;
        }

        i++;
        if (i >= len) { // Если строка закончилась после '<' - неверно
            EatBurger(stack);
            return false;
        }

        bool isClosing = (xml[i] == '/'); // закрытый тег
        if (isClosing)
            i++;

        string name = "";
        while (i < len && xml[i] != '>') {
            if (xml[i] < 'a' || xml[i] > 'z') { // символы только маленькие латинские
                EatBurger(stack);
                return false;
            }
            name += xml[i];
            i++;
        }

        if (i >= len || xml[i] != '>' || name.empty()) { // корректность окончания тега
            EatBurger(stack);
            return false;
        }
        i++;

        if (isClosing) {
            if (stack->head == nullptr ||
                peek(stack) != name) { // соответствует ли последнему открытому
                EatBurger(stack);
                return false;
            }
            pop(stack); // Удаляем соответствующий открытый тег из стека
        } else {
            push(stack, name); // открывающийся в стэк
        }
    }

    bool result = (stack->head == nullptr);
    EatBurger(stack);
    return result;
}

// перебираем все позиции, создаем копию строки с заменой одного символа и проверяем ее корректность
string fixXML(const string& xml) {
    string sim = "abcdefghijklmnopqrstuvwxyz</>";

    if (isCorrect(xml)) {
        return xml;
    }

    for (int i = 0; i < xml.size(); ++i) {
        char original = xml[i];
        for (char replacement : sim) {
            if (original == replacement)
                continue;

            string candidate = xml;
            candidate[i] = replacement;

            if (isCorrect(candidate)) {
                return candidate;
            }
        }
    }

    return "";
}

int main() {
    string filename;
    getline(cin, filename);

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Не удалось открыть файл: " << filename << endl;
        return 1;
    }

    string xml;
    getline(file, xml);
    file.close();

    string fixed = fixXML(xml);
    if (!fixed.empty()) {
        cout << fixed << endl;
    } else {
        cout << "Не удалось восстановить XML-строку" << endl;
        return 1;
    }

    return 0;
}

// <hello></hello> catik <how><ab> </ab><you> </you></how> dog and ping <goodbue></goodbue>