#include "set.h"
#include <iostream>

using namespace std;

// сумма всех эл множества
int sumOfSet(Set<int>& s) {
    int sum = 0;
    for (int i = 0; i < s.size; i++) {
        if (s.state->head[i] == SlotState::OCCUPIED)
            sum += s.table->head[i];
    }
    return sum;
}

// элементы множества в обычный массив
void getElements(Set<int>& s, int* elements, int& count) {
    count = 0;
    for (int i = 0; i < s.size; i++) {
        if (s.state->head[i] == SlotState::OCCUPIED) {
            elements[count++] = s.table->head[i];
        }
    }
}

// поиск разбиения
bool findPartition(int* elements, int n, int* subsetAssignment, int* currentSubsetSum, int k,
                   int targetSum, int index) {
    // все элементы распределены
    if (index == n) {
        // все подмножества имеют нужную сумму
        for (int i = 0; i < k; i++) {
            if (currentSubsetSum[i] != targetSum) {
                return false;
            }
        }
        return true;
    }

    int current = elements[index];

    // добавляем элемент в каждое подмножество, пропускаем,
    // если добавление элемента превысит целевую сумму
    for (int i = 0; i < k; i++) {
        if (currentSubsetSum[i] + current > targetSum) {
            continue;
        }

        currentSubsetSum[i] += current; // Добавляем элемент
        subsetAssignment[index] = i;

        // следующий элемент
        if (findPartition(elements, n, subsetAssignment, currentSubsetSum, k, targetSum,
                          index + 1)) {
            return true;
        }

        // убираем элемент из подмножества
        currentSubsetSum[i] -= current;
        subsetAssignment[index] = -1;

        if (currentSubsetSum[i] == 0) {
            break;
        }
    }

    return false;
}

// создание множества из массива элементов
void createSetFromElements(Set<int>& result, int* elements, bool* mask, int n) {
    for (int i = 0; i < n; i++) {
        if (mask[i]) { // Если элемент включен в маску
            result.put(elements[i]);
        }
    }
}

// разбиение
void partitionSet(Set<int>& origin, int targetSum) {
    int totalSum = sumOfSet(origin);

    // Проверяем возможность разбиения
    if (totalSum % targetSum != 0 || targetSum <= 0) {
        cout << "невозможно разбить множество на подмножества с суммой " << targetSum << endl;
        return;
    }

    int k = totalSum / targetSum; // кол-во подмножеств

    // Преобразуем множество в массив
    int elementCount;
    int* elements = new int[origin.count];
    getElements(origin, elements, elementCount);

    cout << "Нужно найти " << k << " подмножеств с суммой " << targetSum << endl;

    int* subsetAssignment = new int[elementCount]; // какой элемент в какое подмножество
    int* currentSubsetSum = new int[k];            // текущие суммы подмножеств

    // Инициализация
    for (int i = 0; i < elementCount; i++) {
        subsetAssignment[i] = -1; // Элемент еще не распределен
    }
    for (int i = 0; i < k; i++) {
        currentSubsetSum[i] = 0; // Начальные суммы = 0
    }

    // Сортируем элементы по убыванию
    for (int i = 0; i < elementCount - 1; i++) {
        for (int j = i + 1; j < elementCount; j++) {
            if (elements[i] < elements[j]) {
                int temp = elements[i];
                elements[i] = elements[j];
                elements[j] = temp;
            }
        }
    }

    // Ищем разбиение
    bool found =
        findPartition(elements, elementCount, subsetAssignment, currentSubsetSum, k, targetSum, 0);

    if (found) {
        cout << "Разбиение возможно:" << endl;

        // Создаем маски для каждого подмножества
        bool** subsetMasks = new bool*[k]; // двумерный массив
        for (int i = 0; i < k; i++) {
            subsetMasks[i] = new bool[elementCount](); // все false
        }

        // Заполняем маски на основе распределения
        for (int i = 0; i < elementCount; i++) {
            int subsetIndex = subsetAssignment[i];
            subsetMasks[subsetIndex][i] = true;
        }

        // Создаем и выводим подмножества
        for (int i = 0; i < k; i++) {
            Set<int> subset(elementCount);
            createSetFromElements(subset, elements, subsetMasks[i], elementCount);

            cout << "{";
            bool first = true;
            for (int j = 0; j < subset.size; j++) {
                if (subset.state->head[j] == SlotState::OCCUPIED) {
                    if (!first)
                        cout << ", ";
                    cout << subset.table->head[j];
                    first = false;
                }
            }
            cout << "}";
            if (i < k - 1)
                cout << " ";
        }
        cout << endl;

        // Очищаем память
        for (int i = 0; i < k; i++) {
            delete[] subsetMasks[i];
        }
        delete[] subsetMasks;
    } else {
        cout << "невозможно разбить множество на подмножества с суммой " << targetSum << endl;
    }

    delete[] elements;
    delete[] subsetAssignment;
    delete[] currentSubsetSum;
}

int main() {
    Set<int> newSet(20);
    int key = 0, num = 0, targetSum = 0;

    cout << "Введите количество элементов: ";
    cin >> num;
    cout << "Введите элементы: ";
    for (int i = 0; i < num; i++) {
        cin >> key;
        newSet.put(key);
    }
    cout << "Введите целевую сумму подмножества: ";
    cin >> targetSum;

    cout << "Исходное множество: ";
    newSet.print();
    cout << "Общая сумма: " << sumOfSet(newSet) << endl;
    cout << endl;

    int totalSum = sumOfSet(newSet);
    if (totalSum % targetSum == 0) {
        int k = totalSum / targetSum;
        partitionSet(newSet, targetSum);

    } else {
        cout << "невозможно разбить множество на подмножества с суммой " << targetSum << endl;
    }

    return 0;
}