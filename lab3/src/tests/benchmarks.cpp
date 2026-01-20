#include "array.h"
#include "chains.h"
#include "doublelist.h"
#include "forwardlist.h"
#include "open.h"
#include "queue.h"
#include "stack.h"
#include "testing.h"

using namespace std;

// Бенчмарк для добавления элементов в конец массива
static void BM_ArrayAddEnd(benchmark::State& state) {
    for (auto _ : state) { // Google Benchmark макрос для итераций
        Array<string> arr;
        for (int i = 0; i < state.range(0); i++) { // state.range(0) - параметр размера
            arr.addToEnd("item" + to_string(i));   // O(n) операция из-за перевыделения памяти
        }
    }
}
// Запуск бенчмарка с разными размерами данных
BENCHMARK(BM_ArrayAddEnd)->Arg(100)->Arg(1000)->Arg(10000);

// Бенчмарк для односвязного списка - добавление в конец
static void BM_ForwardListAddEnd(benchmark::State& state) {
    for (auto _ : state) {
        ForwardList list;
        for (int i = 0; i < state.range(0); i++) {
            list.AddEnd("item" + to_string(i)); // O(n) - нужно пройти до конца списка
        }
    }
}
BENCHMARK(BM_ForwardListAddEnd)->Arg(100)->Arg(1000); // Меньшие размеры из-за O(n) сложности

// Бенчмарк для двусвязного списка - добавление в конец
static void BM_DoubleListAddEnd(benchmark::State& state) {
    for (auto _ : state) {
        DoubleList list;
        for (int i = 0; i < state.range(0); i++) {
            list.AddEnd("item" + to_string(i)); // O(1) если храним указатель на хвост
        }
    }
}
BENCHMARK(BM_DoubleListAddEnd)->Arg(100)->Arg(1000);

// Бенчмарк для очереди - операции push и pop
static void BM_QueuePushPop(benchmark::State& state) {
    for (auto _ : state) {
        Queue queue;
        // Измеряем полный цикл: заполнение и опустошение очереди
        for (int i = 0; i < state.range(0); i++) {
            queue.push("item" + to_string(i)); // O(1) операция
        }
        for (int i = 0; i < state.range(0); i++) {
            queue.pop(); // O(1) операция
        }
    }
}
BENCHMARK(BM_QueuePushPop)->Arg(100)->Arg(1000);

// Бенчмарк для стека - операции push и pop
static void BM_StackPushPop(benchmark::State& state) {
    for (auto _ : state) {
        Stack stack;
        for (int i = 0; i < state.range(0); i++) {
            stack.push("item" + to_string(i)); // O(1) операция
        }
        for (int i = 0; i < state.range(0); i++) {
            stack.pop(); // O(1) операция
        }
    }
}
BENCHMARK(BM_StackPushPop)->Arg(100)->Arg(1000);

// Бенчмарк для хэш-таблицы с методом цепочек - добавление элементов
static void BM_ChainingPut(benchmark::State& state) {
    for (auto _ : state) {
        Set<string> table; // Хэш-таблица с цепочками
        for (int i = 0; i < state.range(0); i++) {
            string key = "key" + to_string(i);
            table.put(key); // O(1) в среднем случае, O(n) в худшем
        }
    }
}
BENCHMARK(BM_ChainingPut)->Arg(100)->Arg(1000)->Arg(10000); // Большие размеры из-за O(1) сложности

// Бенчмарк для хэш-таблицы с открытой адресацией - добавление элементов
static void BM_OpenAddressingPut(benchmark::State& state) {
    for (auto _ : state) {
        OpenSet<string> table; // Хэш-таблица с открытой адресацией
        for (int i = 0; i < state.range(0); i++) {
            string key = "key" + to_string(i);
            table.put(key); // O(1) в среднем случае, зависит от коэффициента заполнения
        }
    }
}
BENCHMARK(BM_OpenAddressingPut)->Arg(100)->Arg(1000)->Arg(10000);

// Бенчмарк поиска в хэш-таблице с цепочками
static void BM_ChainingSearch(benchmark::State& state) {
    // Подготовка: заполняем таблицу один раз перед измерениями
    Set<string> table;
    for (int i = 0; i < state.range(0); i++) {
        string key = "key" + to_string(i);
        table.put(key);
    }

    // Измеряем только операции поиска
    for (auto _ : state) {
        for (int i = 0; i < state.range(0); i++) {
            string key = "key" + to_string(i % state.range(0)); // Обеспечиваем существующие ключи
            benchmark::DoNotOptimize(table.contains(key));      // Запрещаем оптимизацию компилятора
        }
    }
}
BENCHMARK(BM_ChainingSearch)->Arg(100)->Arg(1000);

// Бенчмарк поиска в хэш-таблице с открытой адресацией
static void BM_OpenAddressingSearch(benchmark::State& state) {
    OpenSet<string> table;
    for (int i = 0; i < state.range(0); i++) {
        string key = "key" + to_string(i);
        table.put(key);
    }

    for (auto _ : state) {
        for (int i = 0; i < state.range(0); i++) {
            string key = "key" + to_string(i % state.range(0));
            benchmark::DoNotOptimize(table.find(key)); // Предотвращает удаление "бесполезного" кода
        }
    }
}
BENCHMARK(BM_OpenAddressingSearch)->Arg(100)->Arg(1000);

// BENCHMARK_MAIN();  // Точка входа для бенчмарков )