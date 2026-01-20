#include "chains.h"
#include <cstring>

using namespace std;

template <class T> Set<T>::Set(int sz) : size(sz), count(0) {
    buckets = new Array<ForwardList>(sz); // Создаем массив бакетов (списков)
}

template <class T> Set<T>::Set(const string& name, const json& input) : size(10), count(0) {
    buckets = new Array<ForwardList>(size);

    if (input.contains("sets") && input["sets"].contains(name)) {
        auto& elements = input["sets"][name]["elements"];
        for (auto& element : elements) {
            put(element); // Добавляем элементы через put для правильного хэширования
        }
    }
}

template <class T> Set<T>::~Set() { delete buckets; }

template <class T> bool Set<T>::contains(const string& key) const {
    return buckets->head[hash(key)].SearchNode(key); // Ищем в соответствующем бакете
}

template <class T> void Set<T>::put(const string& key) {
    if (contains(key))
        return; // Дубликаты не допускаются

    // Проверка необходимости ресайза перед добавлением
    if (count + 1 > size) {
        resize(std::max(2, size * 2));
    }

    int idx = hash(key);
    buckets->head[idx].AddToEnd(key);
    ++count;

    // Дополнительная проверка после добавления
    if (count >= size) {
        resize(std::max(2, size * 2));
    }
}

template <class T> bool Set<T>::del(const string& key) {
    if (!contains(key))
        return false;
    int idx = hash(key);
    buckets->head[idx].DeleteNode(key);
    --count;
    return true;
}

template <class T> void Set<T>::resize(int newSize) {
    Array<ForwardList>* old = buckets; // Сохраняем старые бакеты
    int oldSize = size;
    buckets = new Array<ForwardList>(newSize); // Создаем новые бакеты
    size = newSize;
    count = 0;

    // Перехэширование всех элементов из старых бакетов
    for (int i = 0; i < oldSize; ++i) {
        ForwardList& fl = old->head[i];
        int len = fl.GetLength();
        int bufSize = 0;
        // Сериализуем список для получения данных
        char* data = fl.serializeForwardList(bufSize);
        if (data && bufSize > 0) {
            ForwardList tmp;
            tmp.deserializeForwardList(data, bufSize); // Восстанавливаем список
            delete[] data;
            int l = tmp.GetLength();
            int bs = 0;
            char* d2 = tmp.serializeForwardList(bs); // Снова сериализуем для обхода
            if (d2 && bs > 0) {
                const char* ptr = d2 + sizeof(int); // Пропускаем поле длины
                for (int j = 0; j < l; ++j) {
                    int sl = 0;
                    memcpy(&sl, ptr, sizeof(int)); // Читаем длину строки
                    ptr += sizeof(int);
                    string val(ptr, sl); // Создаем строку из данных
                    ptr += sl;
                    put(val); // Добавляем в новый набор
                }
                delete[] d2;
            }
        }
    }

    delete old; // Освобождаем старые бакеты
}

template <class T> void Set<T>::print() const {
    for (int i = 0; i < size; ++i) {
        cout << "[" << i << "]: ";
        buckets->head[i].print(); // Печатаем каждый бакет
    }
    cout << "Total elements: " << count << endl;
}

template <class T> int Set<T>::hash(const string& key) const {
    if (size <= 0)
        return 0;
    return static_cast<int>(std::hash<string>{}(key) % size); // Хэш-функция
}

template class Set<std::string>;

char* serializeSet(const Set<string>& s, int& outSize) {
    if (s.count == 0) {
        outSize = 0;
        return nullptr;
    }

    Array<string> items; // Временный массив для всех элементов

    // Собираем все элементы из всех бакетов
    for (int i = 0; i < s.size; ++i) {
        const ForwardList& fl = s.buckets->head[i];
        int bufSize = 0;
        char* buf = const_cast<ForwardList&>(fl).serializeForwardList(
            bufSize); // const_cast для сериализации
        if (!buf || bufSize == 0)
            continue;

        const char* ptr = buf;
        const char* end = buf + bufSize;

        // Десериализация данных из формата ForwardList
        if (ptr + sizeof(int) > end) {
            delete[] buf;
            continue;
        }
        int n = 0;
        memcpy(&n, ptr, sizeof(int)); // Количество элементов в списке
        ptr += sizeof(int);
        for (int j = 0; j < n; ++j) {
            if (ptr + sizeof(int) > end)
                break;
            int sl = 0;
            memcpy(&sl, ptr, sizeof(int)); // Длина строки
            ptr += sizeof(int);
            if (ptr + sl > end)
                break;
            items.addToEnd(string(ptr, sl)); // Добавляем строку в массив
            ptr += sl;
        }
        delete[] buf;
    }

    if (items.getLength() == 0) {
        outSize = 0;
        return nullptr;
    }

    // Вычисляем общий размер буфера
    int totalSize = sizeof(int); // Для количества элементов
    for (int i = 0; i < items.getLength(); ++i) {
        totalSize += sizeof(int) + static_cast<int>(items.head[i].size()); // Размеры строк
    }

    // Сериализуем в плоский формат
    char* buffer = new char[totalSize];
    char* out = buffer;

    int cnt = items.getLength();
    memcpy(out, &cnt, sizeof(int)); // Записываем количество элементов
    out += sizeof(int);

    for (int i = 0; i < items.getLength(); ++i) {
        const string& sitem = items.head[i];
        int sl = static_cast<int>(sitem.size());
        memcpy(out, &sl, sizeof(int)); // Длина строки
        out += sizeof(int);
        memcpy(out, sitem.data(), sl); // Данные строки
        out += sl;
    }

    outSize = totalSize;
    return buffer;
}

void deserializeSet(Set<string>& s, const char* data, int size) {
    // Очищаем текущее состояние
    if (s.buckets != nullptr) {
        delete s.buckets;
        s.buckets = nullptr;
    }
    s.count = 0;
    s.size = 0;

    if (!data || size == 0)
        return;

    const char* ptr = data;
    const char* end = data + size;

    if (ptr + sizeof(int) > end)
        return;

    int cnt = 0;
    memcpy(&cnt, ptr, sizeof(int)); // Читаем количество элементов
    ptr += sizeof(int);

    if (cnt <= 0)
        return;

    // Создаем новый набор подходящего размера
    int newSize = max(1, cnt);
    s.buckets = new Array<ForwardList>(newSize);
    s.size = newSize;
    s.count = 0;

    // Восстанавливаем элементы
    for (int i = 0; i < cnt; ++i) {
        if (ptr + sizeof(int) > end) {
            // Аварийная очистка при ошибке данных
            delete s.buckets;
            s.buckets = nullptr;
            s.size = 0;
            s.count = 0;
            return;
        }
        int sl = 0;
        memcpy(&sl, ptr, sizeof(int)); // Длина строки
        ptr += sizeof(int);
        if (sl < 0 || ptr + sl > end) {
            delete s.buckets;
            s.buckets = nullptr;
            s.size = 0;
            s.count = 0;
            return;
        }
        string val(ptr, sl); // Восстанавливаем строку
        ptr += sl;
        s.put(val); // Добавляем в набор
    }
}

template <class T> void Set<T>::setToJSON(const string& name, json& output) {
    output["sets"][name]["elements"] = json::array();

    // Обходим все бакеты и собираем элементы
    for (int i = 0; i < size; ++i) {
        ForwardList& fl = buckets->head[i];
        int bufSize = 0;
        char* data = fl.serializeForwardList(bufSize); // Сериализуем для обхода
        if (!data || bufSize == 0)
            continue;

        const char* ptr = data;
        const char* end = data + bufSize;

        if (ptr + sizeof(int) > end) {
            delete[] data;
            continue;
        }

        int n = 0;
        memcpy(&n, ptr, sizeof(int)); // Количество элементов в бакете
        ptr += sizeof(int);

        for (int j = 0; j < n; ++j) {
            if (ptr + sizeof(int) > end)
                break;
            int sl = 0;
            memcpy(&sl, ptr, sizeof(int)); // Длина строки
            ptr += sizeof(int);
            if (ptr + sl > end)
                break;
            output["sets"][name]["elements"].push_back(string(ptr, sl)); // Добавляем в JSON
            ptr += sl;
        }
        delete[] data;
    }
}