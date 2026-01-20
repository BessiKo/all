#include "array.h"

// Сериализация массива
template <> char* Array<string>::serializeArray(int& outSize) const {
    // Проверка на пустой массив
    if (!head) {
        outSize = 0;
        return nullptr;
    }

    // Вычисление общего размера буфера:
    // sizeof(int) - для хранения количества элементов
    // для каждой строки: sizeof(int) (длина строки) + размер самой строки
    int totalSize = sizeof(int);
    for (int i = 0; i < len; ++i) {
        totalSize += sizeof(int) + static_cast<int>(head[i].size());
    }

    // Выделение памяти под буфер для сериализованных данных
    char* buffer = new char[totalSize];
    char* ptr = buffer; // Указатель для перемещения по буферу

    // Запись количества элементов в массиве
    std::memcpy(ptr, &len, sizeof(int));
    ptr += sizeof(int); // Сдвиг указателя на размер записанных данных

    // Сериализация каждой строки массива
    for (int i = 0; i < len; ++i) {
        const string& s = head[i];
        int strLen = static_cast<int>(s.size()); // Длина текущей строки

        // Запись длины строки
        std::memcpy(ptr, &strLen, sizeof(int));
        ptr += sizeof(int);

        // Запись содержимого строки
        std::memcpy(ptr, s.data(), strLen);
        ptr += strLen;
    }

    outSize = totalSize; // Возврат размера буфера через параметр
    return buffer;       // Возврат указателя на буфер
}

// Десериализация массива строк
template <> void Array<string>::deserializeArray(const char* data, int size) {
    // Очистка текущего состояния массива
    if (head != nullptr) {
        delete[] head;
        head = nullptr;
        len = 0;
    }

    if (!data || size == 0)
        return;

    const char* ptr = data;        // Указатель для чтения данных
    const char* end = data + size; // Конец буфера для проверки границ

    // Проверка, что в буфере достаточно данных для чтения длины массива
    if (ptr + sizeof(int) > end)
        return;

    // Чтение количества элементов в массиве
    int arrayLen;
    std::memcpy(&arrayLen, ptr, sizeof(int));
    ptr += sizeof(int);

    if (arrayLen == 0)
        return;

    // Выделение памяти под массив строк
    head = new string[arrayLen];
    len = arrayLen;

    // Десериализация каждой строки
    for (int i = 0; i < arrayLen; ++i) {
        // Проверка, что осталось достаточно данных для чтения длины строки
        if (ptr + sizeof(int) > end) {
            // Аварийное восстановление состояния при ошибке
            delete[] head;
            head = nullptr;
            len = 0;
            return;
        }

        // Чтение длины строки
        int strLen;
        std::memcpy(&strLen, ptr, sizeof(int));
        ptr += sizeof(int);

        // Проверка, что осталось достаточно данных для чтения самой строки
        if (ptr + strLen > end) {
            // Аварийное восстановление состояния при ошибке
            delete[] head;
            head = nullptr;
            len = 0;
            return;
        }

        // Создание строки из данных буфера
        head[i].assign(ptr, strLen);
        ptr += strLen;
    }
}

template class Array<string>;