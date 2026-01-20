#include "array.h"
#include "queue.h"
#include <iostream>
#include <string>

using namespace std;

// находится ли система в безопасном состоянии, то есть существует ли такая последовательность
// выполнения процессов, при которой все они смогут завершиться без возникновения тупика.

// Проверяет, может ли процесс с заданным вектором быть выполнен
// при текущем состоянии ресурсов
bool canExecuteProcess(const Array<int>& needRow, const Array<int>& work) {
    for (size_t j = 0; j < needRow.size; ++j) {
        if (needRow[j] > work[j]) {
            return false; // Недостаточно ресурсов хотя бы по одному типу
        }
    }
    return true; // Все запросы могут быть удовлетворены
}

int main() {
    int P, R;
    cout << "Введите число процессов: ";
    cin >> P;
    cout << "Введите количество типов ресурсов: ";
    cin >> R;

    // Матрицы: P строк, R столбцов
    Array<Array<int>> allocation(P); // Выделенные ресурсы
    Array<Array<int>> maximum(P);    // Максимальные требования
    Array<Array<int>> need(P);       // Потребность = Max - Allocation

    // Инициализация внутренних массивов
    for (int i = 0; i < P; ++i) {
        allocation[i] = Array<int>(R);
        allocation[i].size = R;

        maximum[i] = Array<int>(R);
        maximum[i].size = R;

        need[i] = Array<int>(R);
        need[i].size = R;
    }

    // Allocation
    cout << "Введите матрицу выделенных ресурсов:" << endl;
    for (int i = 0; i < P; ++i) {
        cout << "Процесс P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cin >> allocation[i][j];
        }
    }

    // Max и вычисление Need
    cout << "Введите матрицу максимальных требований:" << endl;
    for (int i = 0; i < P; ++i) {
        cout << "Процесс P" << i << ": ";
        for (int j = 0; j < R; ++j) {
            cin >> maximum[i][j];
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    // Available
    Array<int> available(R);
    available.size = R;
    cout << "Введите вектор доступных ресурсов: ";
    for (int j = 0; j < R; ++j) {
        cin >> available[j];
    }

    // finish[i] = true, если процесс i может завершиться
    Array<bool> finish(P);
    for (int i = 0; i < P; ++i) {
        finish[i] = false; // Изначально никто не завершён, все false.
    }

    // work — рабочая копия вектора available
    Array<int> work(R);
    work.size = R;
    for (int j = 0; j < R; ++j) {
        work[j] = available[j];
    }

    // последовательность
    Queue safeSeq;

    // Пытаемся найти безопасную последовательность из P процессов
    for (int count = 0; count < P; ++count) {
        bool found = false;
        for (int i = 0; i < P; ++i) {
            // процесс ещё не завершён !finish[i],
            // Его потребности need[i] не превышают доступных ресурсов work
            if (!finish[i] && canExecuteProcess(need[i], work)) {
                // Симулируем завершение процесса:
                // он освобождает все выделенные ему ресурсы
                for (int j = 0; j < R; ++j) {
                    work[j] += allocation[i][j];
                }
                safeSeq.push("P" + to_string(i));
                finish[i] = true;
                found = true;
                break; // начинаем сначала
            }
        }
        if (!found) {
            cout << endl << "не безопасное состояние" << endl;
            return 1;
        }
    }

    cout << endl << "Последовательность выполнения процессов:" << endl;
    safeSeq.print();

    return 0;
}