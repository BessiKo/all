#include "array.h"
#include <atomic>
#include <benchmark/benchmark.h>
#include <cassert>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <random>
#include <thread>

using namespace std;

constexpr int NUM_THREADS = 8;   // потоки
constexpr int ITERATIONS = 1000; // раз генерируется символ

char randomAscii() {
    static thread_local random_device rd;
    // thread_local — каждая переменная принадлежит одному
    // потоку и не конфликтует с другими.
    static thread_local mt19937 gen(rd());
    static thread_local uniform_int_distribution<int> dis(33, 126);
    return static_cast<char>(dis(gen));
}

// запуск потоков и замера времени
template <typename Func> double runWithThreads(Func threadFunc) {
    Array<thread*> threads(NUM_THREADS);

    auto start = chrono::high_resolution_clock::now(); // Запоминаем время начала

    for (int t = 0; t < NUM_THREADS; ++t) {
        thread* th = new thread(threadFunc); // Создаём новый поток
        threads.pushBack(th);
    }

    // ждём завершения всех потоков join(), затем освобождаем память delete
    for (size_t i = 0; i < threads.size; ++i) {
        threads[i]->join();
        delete threads[i];
    }

    // Возвращаем время выполнения в миллисекундах
    auto end = chrono::high_resolution_clock::now();
    return chrono::duration<double, milli>(end - start).count();
}

// Мьютекс
// Позволяет только одному потоку одновременно входить в критическую секцию
double testMutex() {
    string output;
    mutex mtx;

    auto func = [&output, &mtx]() {
        for (int i = 0; i < ITERATIONS; ++i) {
            char c = randomAscii();      // Генерирует символ
            lock_guard<mutex> lock(mtx); // Блокирует мьютекс с помощью lock_guard
            output += c;                 //  только один поток может находиться в критической секции
        }
    };

    double time = runWithThreads(func);

    return time;
}

// Google Benchmark для Mutex
static void BM_Mutex(benchmark::State& state) {
    for (auto _ : state) {
        string output;
        mutex mtx;
        Array<thread*> threads(NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; ++t) {
            thread* th = new thread([&output, &mtx]() {
                for (int i = 0; i < ITERATIONS; ++i) {
                    char c = randomAscii();
                    lock_guard<mutex> lock(mtx);
                    output += c;
                }
            });
            threads.pushBack(th);
        }

        for (size_t i = 0; i < threads.size; ++i) {
            threads[i]->join();
            delete threads[i];
        }
        benchmark::DoNotOptimize(output);
    }
}
BENCHMARK(BM_Mutex);

//  Спин-лок на atomic_flag — примитив, при котором поток активно ждёт, постоянно опрашивая состояни
double testSpinLock() {
    string output;
    atomic_flag lock = ATOMIC_FLAG_INIT; // Изначально разблокирован

    // Активное ожидание: поток крутится в цикле, пока не захватит лок
    auto func = [&output, &lock]() {
        for (int i = 0; i < ITERATIONS; ++i) {
            char c = randomAscii();
            // test_and_set() возвращает true, если лок уже занят
            while (lock.test_and_set(memory_order_acquire)) {
            }
            output += c;
            lock.clear(memory_order_release);
        }
    };

    return runWithThreads(func);
}

// Google Benchmark для SpinLock
static void BM_SpinLock(benchmark::State& state) {
    for (auto _ : state) {
        string output;
        atomic_flag lock = ATOMIC_FLAG_INIT;
        Array<thread*> threads(NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; ++t) {
            thread* th = new thread([&output, &lock]() {
                for (int i = 0; i < ITERATIONS; ++i) {
                    char c = randomAscii();
                    while (lock.test_and_set(memory_order_acquire)) {
                    }
                    output += c;
                    lock.clear(memory_order_release);
                }
            });
            threads.pushBack(th);
        }

        for (size_t i = 0; i < threads.size; ++i) {
            threads[i]->join();
            delete threads[i];
        }
        benchmark::DoNotOptimize(output);
    }
}
BENCHMARK(BM_SpinLock);

// SpinWait - обычно включает короткие паузы, чтобы снизить нагрузку на CPU
double testSpinWait() {
    string output;
    atomic<bool> lock{false};

    auto func = [&output, &lock]() {
        for (int i = 0; i < ITERATIONS; ++i) {
            char c = randomAscii();
            while (true) {
                bool expected = false;
                // compare_exchange_weak — пытается атомарно заменить false на true
                if (lock.compare_exchange_weak(expected, true, memory_order_acquire)) {
                    break;
                }
                // Если не получилось (кто-то уже занял), вызываем this_thread::yield() — отдаём CPU
                // другому потоку
                this_thread::yield();
            }
            output += c;
            lock.store(false, memory_order_release); // Освобождаем лок
        }
    };

    return runWithThreads(func);
}

// Google Benchmark для SpinWait
static void BM_SpinWait(benchmark::State& state) {
    for (auto _ : state) {
        string output;
        atomic<bool> lock{false};
        Array<thread*> threads(NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; ++t) {
            thread* th = new thread([&output, &lock]() {
                for (int i = 0; i < ITERATIONS; ++i) {
                    char c = randomAscii();
                    while (true) {
                        bool expected = false;
                        if (lock.compare_exchange_weak(expected, true, memory_order_acquire)) {
                            break;
                        }
                        this_thread::yield();
                    }
                    output += c;
                    lock.store(false, memory_order_release);
                }
            });
            threads.pushBack(th);
        }

        for (size_t i = 0; i < threads.size; ++i) {
            threads[i]->join();
            delete threads[i];
        }
        benchmark::DoNotOptimize(output);
    }
}
BENCHMARK(BM_SpinWait);

// Semaphore (семафор)
// Семафор — счётчик, ограничивающий число потоков в ресурсе
class Semaphore {
    mutex mtx;             // mutex — для защиты внутреннего count
    condition_variable cv; // condition_variable — чтобы ждать, когда count > 0
    int count;

  public:
    Semaphore(int c = 0) : count(c) {}

    void release() { // увеличивает счётчик и пробуждает один ждущий поток.
        lock_guard<mutex> lock(mtx);
        ++count;
        cv.notify_one();
    }

    void acquire() { // уменьшает счётчик, но ждёт, если он ≤ 0
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [this] { return count > 0; }); // блокирует поток, не тратя CPU
        --count;
    }
};

double testSemaphore() {
    string output;
    Semaphore sem(1);

    // потоки спят, а не крутятся
    auto func = [&output, &sem]() {
        for (int i = 0; i < ITERATIONS; ++i) {
            char c = randomAscii();
            sem.acquire();
            output += c;
            sem.release();
        }
    };

    return runWithThreads(func);
}

// Google Benchmark для Semaphore
static void BM_Semaphore(benchmark::State& state) {
    for (auto _ : state) {
        string output;
        Semaphore sem(1);
        Array<thread*> threads(NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; ++t) {
            thread* th = new thread([&output, &sem]() {
                for (int i = 0; i < ITERATIONS; ++i) {
                    char c = randomAscii();
                    sem.acquire();
                    output += c;
                    sem.release();
                }
            });
            threads.pushBack(th);
        }

        for (size_t i = 0; i < threads.size; ++i) {
            threads[i]->join();
            delete threads[i];
        }
        benchmark::DoNotOptimize(output);
    }
}
BENCHMARK(BM_Semaphore);

// Барьер
// Барьер — не для защиты данных, а для синхронизации этапов.
// Все потоки работают пошагово: сначала все сгенерировали символ, затем все записали.
class Barrier {
    mutex mtx;
    condition_variable cv;
    int count;
    int total;
    bool phase; // избегаем повторное использование

  public:
    explicit Barrier(int n) : count(0), total(n), phase(false) {}

    void wait() {
        unique_lock<mutex> lock(mtx);
        bool current_phase = phase;
        ++count;

        if (count == total) {
            count = 0;
            phase = !phase;
            cv.notify_all(); // последний поток переключает фазу и пробуждает всех
        } else {
            cv.wait(lock, [this, current_phase] {
                return phase != current_phase;
            }); // остальные ждут смены фазы
        }
    }
};

double testBarrier() {
    string output;
    mutex output_mtx;
    Barrier barrier(NUM_THREADS);

    auto func = [&output, &output_mtx, &barrier]() {
        for (int i = 0; i < ITERATIONS; ++i) {
            char c = randomAscii();

            barrier.wait();

            lock_guard<mutex> lock(output_mtx);
            output += c;
        }
    };

    return runWithThreads(func);
}

// Google Benchmark для Barrier
static void BM_Barrier(benchmark::State& state) {
    for (auto _ : state) {
        string output;
        mutex output_mtx;
        Barrier barrier(NUM_THREADS);
        Array<thread*> threads(NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; ++t) {
            thread* th = new thread([&output, &output_mtx, &barrier]() {
                for (int i = 0; i < ITERATIONS; ++i) {
                    char c = randomAscii();
                    barrier.wait();
                    lock_guard<mutex> lock(output_mtx);
                    output += c;
                }
            });
            threads.pushBack(th);
        }

        for (size_t i = 0; i < threads.size; ++i) {
            threads[i]->join();
            delete threads[i];
        }
        benchmark::DoNotOptimize(output);
    }
}
BENCHMARK(BM_Barrier);

// Монитор — объект, инкапсулирующий защищённые данные, мьютекс и условную переменную
class Monitor {
  private:
    mutable mutex mtx_;
    condition_variable cv_not_full_;
    string buffer_;
    static constexpr size_t MAX_BUFFER_SIZE = 10000; // ограничение, чтобы показать ожидание

  public:
    void append(char c) {
        unique_lock<std::mutex> lock(mtx_);
        // Ждём, пока буфер не станет не полным
        cv_not_full_.wait(lock, [this] { return buffer_.size() < MAX_BUFFER_SIZE; });
        buffer_ += c;
        // В продюсер-онли сценарии notify не обязателен, но на будущее:
        // cv_not_empty_.notify_one(); // если бы были consumer'ы
    }

    string get() const {
        lock_guard<mutex> lock(mtx_);
        return buffer_;
    }
};

// позволяет потоку ждать, пока буфер не освободится, с помощью condition_variable
double testMonitor() {
    Monitor monitor;

    auto func = [&monitor]() {
        for (int i = 0; i < ITERATIONS; ++i) {
            char c = randomAscii();
            monitor.append(c);
        }
    };

    return runWithThreads(func);
}

static void BM_Monitor(benchmark::State& state) {
    for (auto _ : state) {
        Monitor monitor;
        Array<thread*> threads(NUM_THREADS);

        for (int t = 0; t < NUM_THREADS; ++t) {
            thread* th = new thread([&monitor]() {
                for (int i = 0; i < ITERATIONS; ++i) {
                    char c = randomAscii();
                    monitor.append(c);
                }
            });
            threads.pushBack(th);
        }

        for (size_t i = 0; i < threads.size; ++i) {
            threads[i]->join();
            delete threads[i];
        }

        auto result = monitor.get();
        benchmark::DoNotOptimize(result);
    }
}
BENCHMARK(BM_Monitor);

int main(int argc, char** argv) {
    ::benchmark::Initialize(&argc, argv);

    cout << "Потоков: " << NUM_THREADS << ", итераций на поток: " << ITERATIONS << endl << endl;

    cout << "SpinWait:           " << testSpinWait() << " мс" << endl;
    // эффективно ждёт короткие блокировки без переключения контекста
    cout << "Mutex (Monitor):    " << testMutex() << " мс" << endl;
    // надёжный, но тратит время на системные вызовы при входе/выходе из критической секции
    cout << "SpinLock:           " << testSpinLock() << " мс" << endl;
    // крутится вхолостую, мешает другим потокам, особенно если критическая секция не мгновенная
    cout << "Semaphore:          " << testSemaphore() << " мс" << endl;
    // тяжёлый примитив, избыточен для защиты одной секции (работает через ядро)
    cout << "Barrier (фазовый):  " << testBarrier() << " мс" << endl;
    // заставляет все потоки ждать друг друга на каждом шаге
    cout << "Monitor:            " << testMonitor() << " мс" << endl;

    ::benchmark::RunSpecifiedBenchmarks();
    ::benchmark::Shutdown();

    return 0;
}
