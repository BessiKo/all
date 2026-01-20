#include "array.h"
#include "domino.h"
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

using namespace std;

// Возвращает текущее время в микросекундах
long long getTimeMicroseconds() {
    return chrono::duration_cast<chrono::microseconds>(
               chrono::high_resolution_clock::now().time_since_epoch())
        .count();
}

// Однопоточная версия поиска недостающих костей
// Перебираем все возможные кости [i|j] и проверяем их наличие во входных данных
Array<Domino> findMissingDominoes(const Array<Domino>& input, size_t maxSide) {
    Array<Domino> missing; // массив недостающих костей

    // Полный перебор всех уникальных костей домино: i <= j
    for (size_t i = 0; i <= maxSide; ++i) {
        for (size_t j = i; j <= maxSide; ++j) {
            Domino candidate(static_cast<int>(i), static_cast<int>(j));

            // Ищем кость в исходном наборе
            bool found = false;
            for (size_t k = 0; k < input.size; ++k) {
                if (input[k] == candidate) {
                    found = true;
                    break;
                }
            }

            // Если не найдена — добавляем в результат
            if (!found) {
                missing.pushBack(candidate);
            }
        }
    }

    return missing;
}

// Многопоточная версия поиска недостающих костей домино
// Вместо генерации полного набора — перебираем все возможные кости напрямую
// Это позволяет работать с большими maxSide (например, 1000000), не исчерпывая память
Array<Domino> findMissingDominoesParallel(const Array<Domino>& input, size_t maxSide) {
    Array<Domino> result; // массив недостающих костей
    mutex mtx;            // мьютекс для защиты общего результата

    // Определяем количество потоков — обычно по числу ядер CPU
    size_t numThreads = thread::hardware_concurrency();
    if (numThreads == 0)
        numThreads = 4; // если система не поддерживает hardware_concurrency

    // Ограничиваем число потоков размером задачи (по значению i)
    if (numThreads > maxSide + 1)
        numThreads = maxSide + 1;

    // Разбиваем внешний цикл (по i) на блоки для каждого потока
    size_t iChunk = (maxSide + 1 + numThreads - 1) / numThreads; // округление вверх

    Array<thread*> threads(numThreads); // массив указателей на потоки

    // Запускаем потоки
    for (size_t t = 0; t < numThreads; ++t) {
        size_t iStart = t * iChunk;                      // начало диапазона i для потока
        size_t iEnd = min(iStart + iChunk, maxSide + 1); // конец диапазона

        // Пропускаем пустые диапазоны (если maxSide+1 не делится нацело)
        if (iStart > maxSide)
            break;

        // Создаём поток, передавая ему свой диапазон и ссылки на общие данные
        thread* th = new thread([&input, &result, &mtx, iStart, iEnd, maxSide]() {
            Array<Domino> localMissing; // локальный буфер недостающих костей

            // Перебираем все возможные кости [i|j], где i <= j
            for (size_t i = iStart; i < iEnd; ++i) {
                for (size_t j = i; j <= maxSide; ++j) {
                    Domino candidate(static_cast<int>(i), static_cast<int>(j));

                    // Проверяем, есть ли такая кость во входном наборе
                    bool found = false;
                    for (size_t k = 0; k < input.size; ++k) {
                        if (input[k] == candidate) {
                            found = true;
                            break;
                        }
                    }

                    // Если не найдена — добавляем в локальный результат
                    if (!found) {
                        localMissing.pushBack(candidate);
                    }
                }
            }

            // Защищённо добавляем локальные результаты в общий массив
            lock_guard<mutex> lock(mtx);
            for (size_t k = 0; k < localMissing.size; ++k) {
                result.pushBack(localMissing[k]);
            }
        });

        threads.pushBack(th); // сохраняем указатель на поток
    }

    // Ждём завершения всех потоков и освобождаем память
    for (size_t i = 0; i < threads.size; ++i) {
        threads[i]->join(); // дождаться завершения потока
        delete threads[i];  // освободить память под объект потока
    }

    return result;
}

// Вспомогательная функция времени
long long getTimeMicroseconds() {
    return chrono::duration_cast<chrono::microseconds>(
               chrono::high_resolution_clock::now().time_since_epoch())
        .count();
}

int main() {
    // Пример входных данных
    Array<Domino> input{{1, 6}, {2, 3}};

    cout << "Входной набор: ";
    input.print();

    cout << "Максимум на домино (например, 1000000): ";
    size_t sz = 0;
    cin >> sz;

    // Защита от отрицательных значений — не нужно, size_t беззнаковый
    // при sz = 1e6 будет ~5e11 костей → много

    cout << endl << "Запуск обработки для maxSide = " << sz << "..." << endl;
    cout << "Количество ожидаемых костей: ~"
         << (static_cast<unsigned long long>(sz) + 1) * (sz + 2) / 2 << endl;

    // Однопоточный
    long long start = getTimeMicroseconds();
    Array<Domino> missing1 = findMissingDominoes(input, sz);
    long long time1 = getTimeMicroseconds() - start;

    // Многопоточный
    start = getTimeMicroseconds();
    Array<Domino> missing2 = findMissingDominoesParallel(input, sz);
    long long time2 = getTimeMicroseconds() - start;

    cout << endl << "Результаты:" << endl;
    cout << "Однопоточно: " << time1 << " мкс, найдено недостающих: " << missing1.size << endl;
    cout << "Многопоточно: " << time2 << " мкс, найдено недостающих: " << missing2.size << endl;

    // Не выводим все кости, если их миллиарды
    if (missing1.size <= 20) {
        cout << "Недостающие: ";
        missing1.print();
    } else {
        cout << "Слишком много недостающих костей для вывода" << endl;
    }

    return 0;
}