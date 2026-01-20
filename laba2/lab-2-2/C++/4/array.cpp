#include "array.h"
#include <cstring>

// создание
Array* createEmptyArray() {
    Array* newArray = new Array;
    newArray->head = nullptr;
    newArray->len = 0;
    return newArray;
}

// удаление
void deleteArray(Array* arrToDel) {
    if (arrToDel == nullptr)
        return;
    if (arrToDel->head != nullptr) {
        delete[] arrToDel->head;
    }
    delete arrToDel;
}

// получение длинны
int getLength(const Array* PlayList) {
    if (PlayList == nullptr)
        return 0;
    return PlayList->len;
}

// изнаяально память, достигли *2

// добавление в конец
void addToEnd(Array* PlayList, const string& nameOfSong) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    ANode* newNode = new ANode[PlayList->len + 1];

    for (int i = 0; i < PlayList->len; i++) {
        newNode[i] = PlayList->head[i];
    }

    newNode[PlayList->len].songname = nameOfSong;

    delete[] PlayList->head;

    PlayList->head = newNode;
    PlayList->len++;
}

// получить элемент по индексу
string getIndex(Array* PlayList, int index) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    if (index < 0 || index >= PlayList->len) {
        throw out_of_range("Неверный индекс");
    }
    return PlayList->head[index].songname;
}

// заменить элемент по  индексу
void replaceIndex(Array* PlayList, const string& nameOfSong, int index) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    if (index < 0 || index >= PlayList->len) {
        throw out_of_range("Неверный индекс");
    }

    PlayList->head[index].songname = nameOfSong;
}

// добавить элемент по индексу
void addIndex(Array* PlayList, const string& nameOfSong, int index) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    if (index < 0 || index > PlayList->len) {
        throw out_of_range("Неверный индекс");
    }
    ANode* newArray = new ANode[PlayList->len + 1];

    int i = 0;
    for (; i < index; i++) {
        newArray[i] = PlayList->head[i];
    }

    newArray[index].songname = nameOfSong;

    for (; i < PlayList->len; i++) {
        newArray[i + 1] = PlayList->head[i];
    }

    delete[] PlayList->head;
    PlayList->head = newArray;
    PlayList->len++;
}

// удалить элемент по индексу
void deleteIndex(Array* PlayList, int index) {
    if (PlayList == nullptr) {
        throw invalid_argument("PlayList не может быть nullptr");
    }
    if (index < 0 || index >= PlayList->len) {
        throw out_of_range("Неверный индекс");
    }
    if (PlayList->len == 0) {
        throw logic_error("Нельзя удалить из пустого массива");
    }
    ANode* newArray = new ANode[PlayList->len - 1];

    for (int i = 0; i < index; i++) {
        newArray[i] = PlayList->head[i];
    }

    for (int i = index; i < PlayList->len - 1; i++) {
        newArray[i] = PlayList->head[i + 1];
    }

    delete[] PlayList->head;
    PlayList->head = newArray;
    PlayList->len--;
}

// напечатать
void print(Array* PlayList) {
    if (PlayList == nullptr) {
        cout << "Плейлист не существует (nullptr)" << endl;
        return;
    }
    if (PlayList->len == 0) {
        cout << "Плейлист пуст" << endl;
        return;
    }

    for (int i = 0; i < PlayList->len; i++) {
        cout << i + 1 << ") " << PlayList->head[i].songname << endl;
    }
    cout << endl;
}

// — упаковка в буфер
char* serializeArray(const Array* arr, int& outSize) {
    if (!arr) {
        outSize = 0;
        return nullptr;
    }

    // Подсчёт общего размера буфера
    int totalSize = sizeof(int);
    for (int i = 0; i < arr->len; ++i) {
        totalSize += sizeof(int) + static_cast<int>(arr->head[i].songname.size());
    }
    // Создаём буфер нужного размера
    char* buffer = new char[totalSize];
    char* ptr = buffer;
    // Запись длины массива
    memcpy(ptr, &arr->len, sizeof(int));
    ptr += sizeof(int);
    // Запись каждой строки
    for (int i = 0; i < arr->len; ++i) {
        const string& s = arr->head[i].songname;
        int len = static_cast<int>(s.size());
        memcpy(ptr, &len, sizeof(int)); // длина строки
        ptr += sizeof(int);
        memcpy(ptr, s.data(), len); // сырые байты строки
        ptr += len;
    }
    outSize = totalSize; // outSize — размер буфера в байтах (нужен для записи в файл).
    return buffer;
}

// распаковка из буфера
Array* deserializeArray(const char* data, int size) {
    if (!data || size == 0)
        return createEmptyArray();
    const char* ptr = data;        // текущая позиция чтения
    const char* end = data + size; // конец

    // Чтение длины массива
    if (ptr + sizeof(int) > end)
        return createEmptyArray();
    int len;
    memcpy(&len, ptr, sizeof(int));
    ptr += sizeof(int);
    Array* arr = createEmptyArray();
    arr->len = len;
    if (len == 0)
        return arr;
    arr->head = new ANode[len];
    // Чтение каждой строки
    for (int i = 0; i < len; ++i) {
        // Проверка: хватает ли места на длину строки?

        if (ptr + sizeof(int) > end) {
            deleteArray(arr); // // откат: освобождаем частично созданный массив
            return createEmptyArray();
        }
        int strLen;
        memcpy(&strLen, ptr, sizeof(int));
        ptr += sizeof(int);
        // Проверка: хватает ли места на саму строку?

        if (ptr + strLen > end) {
            deleteArray(arr);
            return createEmptyArray();
        }
        // Восстанавливаем строку из сырых байтов

        arr->head[i].songname.assign(ptr, strLen);
        ptr += strLen;
    }
    return arr;
}
