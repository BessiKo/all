#include "array.h"
#include <cmath>
#include <cstring>

// массив массивов
struct ArrayOfArrays {
    Array** arrays;
    int count;
};

ArrayOfArrays* createArrayOfArrays() {
    ArrayOfArrays* all = new ArrayOfArrays;
    all->arrays = nullptr;
    all->count = 0;
    return all;
}

void deleteArrayOfArrays(ArrayOfArrays* all) {
    if (all == nullptr)
        return;

    if (all->arrays != nullptr) {
        for (int i = 0; i < all->count; i++) {
            deleteArray(all->arrays[i]);
        }
        delete[] all->arrays;
    }
    delete all;
}

// Добавление массива
void addArrayToAll(ArrayOfArrays* all, Array* arr) {
    if (all == nullptr)
        return;

    Array** newArrays = new Array*[all->count + 1];

    for (int i = 0; i < all->count; i++) {
        newArrays[i] = all->arrays[i];
    }

    newArrays[all->count] = arr;

    if (all->arrays != nullptr) {
        delete[] all->arrays;
    }
    all->arrays = newArrays;
    all->count++;
}

// получение всех различных подмассивов
ArrayOfArrays* getAllArrays(const Array* arr) {
    ArrayOfArrays* result = createArrayOfArrays();

    if (arr == nullptr || arr->len == 0) {
        addArrayToAll(result, createEmptyArray());
        return result;
    }

    int n = arr->len; // кол-во элементов в масиве

    // Используем битовые маски для генерации всех подмножеств
    for (int mask = 0; mask < pow(2, n);
         mask++) { // количество всех подмножеств множества из n элементов равно 2^n
        Array* subarray = createEmptyArray();

        // для n=3: 000, 001, 010, 011, 100, 101, 110, 111
        // (1 << i) создает число, где только i-й бит установлен в 1 (001, 010, 100)
        // mask & (1 << i) проверяет, установлен ли i-й бит в маске
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                addToEnd(subarray, arr->head[i].songname);
            }
        }

        addArrayToAll(result, subarray);
    }

    return result;
}

void printAll(const Array* arr) {
    if (arr == nullptr) {
        cout << "Массив не существует" << endl;
        return;
    }

    ArrayOfArrays* allSubarrays = getAllArrays(arr);

    cout << "Всего подмассивов: " << allSubarrays->count << endl << endl;

    for (int i = 0; i < allSubarrays->count; i++) {
        cout << i + 1 << ": {";
        Array* sub = allSubarrays->arrays[i];

        for (int j = 0; j < sub->len; j++) {
            cout << sub->head[j].songname;
            if (j < sub->len - 1) {
                cout << ", ";
            }
        }

        cout << "}" << endl;
    }

    deleteArrayOfArrays(allSubarrays);
}

int main() {
    Array* arr = createEmptyArray();
    addToEnd(arr, "x");
    addToEnd(arr, "y");
    addToEnd(arr, "y");

    print(arr);

    printAll(arr);

    deleteArray(arr);
    return 0;
}