#include "queue.h"
#include <gtest/gtest.h>

using namespace std;

// Тест добавления элементов в очередь и проверки первого элемента
TEST(QueueTest, PushFront) {
    Queue queue;
    queue.push("A");
    queue.push("B");
    EXPECT_EQ(queue.front(), "A"); // Первый элемент должен остаться "A" (FIFO)
}

// Тест удаления элемента из очереди
TEST(QueueTest, Pop) {
    Queue queue;
    queue.push("A");
    queue.push("B");
    queue.pop();                   // Удаляем первый элемент
    EXPECT_EQ(queue.front(), "B"); // Теперь первый элемент должен быть "B"
}

// Тест множественных операций добавления и удаления
TEST(QueueTest, MultipleOperations) {
    Queue queue;
    // Добавляем 5 элементов
    for (int i = 0; i < 5; i++) {
        queue.push("Film " + to_string(i));
    }
    // Проверяем что элементы извлекаются в правильном порядке (FIFO)
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(queue.front(), "Film " + to_string(i)); // Очередь: Film 0, Film 1, ...
        queue.pop();
    }
}

// Тест поведения пустой очереди
TEST(QueueTest, EmptyQueue) {
    Queue queue;
    EXPECT_THROW(queue.front(), runtime_error); // Пустая очередь должна бросать исключение

    queue.push("A");
    queue.pop(); // Удаляем единственный элемент

    EXPECT_THROW(queue.front(), runtime_error); // Снова пустая - должно бросать исключение
}

// Тест создания узла очереди
TEST(QueueTest, CreateQNode) {
    Queue queue;
    QNode* node = queue.CreateQNode("Test"); // Создаем узел напрямую
    EXPECT_EQ(node->film, "Test");           // Проверяем данные узла
    delete node;                             // Не забываем освободить память
}

// Тест сериализации и десериализации очереди
TEST(QueueTest, Serialization) {
    Queue queue;
    queue.push("A");
    queue.push("B");
    queue.push("C");

    int size;
    char* data = queue.serializeQueue(size); // Сериализуем очередь в бинарный формат

    Queue newQueue;
    newQueue.deserializeQueue(data, size); // Восстанавливаем из данных

    // Проверяем что порядок сохранился
    EXPECT_EQ(newQueue.front(), "A"); // Первый элемент должен быть "A"
    newQueue.pop();
    EXPECT_EQ(newQueue.front(), "B"); // Затем "B"

    delete[] data; // Освобождаем память
}

// Тесты работы с JSON форматом
TEST(QueueJSON, BasicSerialization) {
    json test_json = {{"queues", {{"testQueue", {{"elements", {"film1", "film2", "film3"}}}}}}};

    Queue queue("testQueue", test_json); // Создание очереди из JSON

    // Проверяем что элементы добавились в правильном порядке
    EXPECT_EQ(queue.front(), "film1"); // Первый элемент
    queue.pop();
    EXPECT_EQ(queue.front(), "film2"); // Второй элемент
    queue.pop();
    EXPECT_EQ(queue.front(), "film3"); // Третий элемент

    json output;
    queue.queueToJSON("testQueue", output); // Обратно в JSON

    // В JSON должны остаться только не извлеченные элементы
    EXPECT_EQ(output["queues"]["testQueue"]["elements"].size(), 1);
    EXPECT_EQ(output["queues"]["testQueue"]["elements"][0], "film3");
}

// Тест сохранения порядка элементов при работе с JSON
TEST(QueueJSON, OrderPreservation) {
    Queue queue;
    queue.push("first");
    queue.push("second");
    queue.push("third");

    json output;
    queue.queueToJSON("testQueue", output);

    // Порядок элементов в JSON должен соответствовать порядку в очереди
    EXPECT_EQ(output["queues"]["testQueue"]["elements"].size(), 3);
    EXPECT_EQ(output["queues"]["testQueue"]["elements"][0], "first");
    EXPECT_EQ(output["queues"]["testQueue"]["elements"][1], "second");
    EXPECT_EQ(output["queues"]["testQueue"]["elements"][2], "third");
}

// Тест пустой очереди из JSON
TEST(QueueJSON, EmptyQueue) {
    json empty_json;
    Queue queue("nonExistent", empty_json); // Несуществующее имя в JSON

    EXPECT_THROW(queue.front(), runtime_error); // Должна быть пустой
}

// Тест очереди с одним элементом из JSON
TEST(QueueJSON, SingleElement) {
    json single_json = {{"queues", {{"singleQueue", {{"elements", {"onlyFilm"}}}}}}};

    Queue queue("singleQueue", single_json);

    EXPECT_EQ(queue.front(), "onlyFilm"); // Должен быть один элемент
    queue.pop();
    EXPECT_THROW(queue.front(), runtime_error); // После извлечения - пустая
}

// Тесты безопасного поведения (не должно падать)
TEST(QueueSafe, PopEmptyQueue) {
    Queue queue;
    testing::internal::CaptureStdout(); // Перехватываем вывод
    queue.pop();                        // Попытка удалить из пустой очереди
    std::string output = testing::internal::GetCapturedStdout();
    // Главное что не упало - тест проходит
    SUCCEED();
}

// Тест сериализации пустой очереди
TEST(QueueSafe, SerializeEmptyQueue) {
    Queue queue;
    int outSize;
    char* data = queue.serializeQueue(outSize);
    EXPECT_EQ(data, nullptr); // Пустая очередь должна вернуть nullptr
    EXPECT_EQ(outSize, 0);    // Размер должен быть 0
}

// Тест десериализации пустых данных
TEST(QueueSafe, DeserializeEmptyData) {
    Queue queue;
    queue.deserializeQueue(nullptr, 0);         // Передаем nullptr
    EXPECT_THROW(queue.front(), runtime_error); // Очередь должна остаться пустой
}

// Тест создания очереди из пустого JSON
TEST(QueueSafe, JSONEmptyQueue) {
    json empty_json;
    Queue queue("none", empty_json);
    EXPECT_THROW(queue.front(), runtime_error); // Должна быть пустой
}

// Тест корректных операций с очередью
TEST(QueueSafe, ValidOperations) {
    Queue queue;
    queue.push("test");
    EXPECT_EQ(queue.front(), "test"); // Проверяем добавление
    queue.pop();                      // Удаляем

    // Проверяем что pop на пустой очереди не падает
    testing::internal::CaptureStdout();
    queue.pop(); // Второй pop на пустой очереди
    std::string output = testing::internal::GetCapturedStdout();
    SUCCEED(); // Главное - не упало
}

// Тест вывода пустой очереди
TEST(QueueCoverage, PrintEmptyQueue) {
    Queue queue;
    testing::internal::CaptureStdout();
    queue.print(); // Печать пустой очереди
    std::string output = testing::internal::GetCapturedStdout();
    // Проверяем что вывод либо пустой, либо содержит только перевод строки
    EXPECT_TRUE(output.empty() || output == "\n" || output == "\r\n");
}

// Тест вывода непустой очереди
TEST(QueueCoverage, PrintNonEmptyQueue) {
    Queue queue;
    queue.push("Фильм 1");
    queue.push("Фильм 2");
    queue.push("Фильм 3");

    testing::internal::CaptureStdout();
    queue.print(); // Печать очереди с элементами
    std::string output = testing::internal::GetCapturedStdout();

    // Проверяем что все элементы присутствуют в выводе
    EXPECT_NE(output.find("Фильм 1"), std::string::npos);
    EXPECT_NE(output.find("Фильм 2"), std::string::npos);
    EXPECT_NE(output.find("Фильм 3"), std::string::npos);
}