#include "open.h"
#include <gtest/gtest.h>

using namespace std;

// Базовый тест: добавление и поиск элемента
TEST(OpenHashTableTest, PutFind) {
    OpenSet<string> table(5);
    string key = "apple";
    table.put(key);
    EXPECT_TRUE(table.find(key)); // Проверяем что элемент добавлен и находится
}

// Тест на обработку дубликатов
TEST(OpenHashTableTest, Duplicates) {
    OpenSet<string> table(5);
    string key = "apple";
    table.put(key);
    table.put(key);            // Дублирующее добавление
    EXPECT_EQ(table.count, 1); // Должен остаться только один элемент
}

// Тест удаления элемента
TEST(OpenHashTableTest, Remove) {
    OpenSet<string> table(5);
    string key = "apple";
    table.put(key);
    EXPECT_TRUE(table.del(key));   // Удаление должно вернуть true
    EXPECT_FALSE(table.find(key)); // Элемент больше не должен находиться
    EXPECT_EQ(table.count, 0);     // Счетчик должен обнулиться
}

// Тест с несколькими элементами
TEST(OpenHashTableTest, MultipleElements) {
    OpenSet<string> table(5);
    table.put("apple");
    table.put("banana");
    table.put("orange");
    EXPECT_EQ(table.count, 3); // Проверяем общее количество
    // Проверяем наличие каждого элемента
    EXPECT_TRUE(table.find("apple"));
    EXPECT_TRUE(table.find("banana"));
    EXPECT_TRUE(table.find("orange"));
}

// Тест автоматического ресайза таблицы при заполнении
TEST(OpenHashTableTest, Resize) {
    OpenSet<string> table(3); // Маленький начальный размер
    table.put("a");
    table.put("b");
    table.put("c");
    EXPECT_GT(table.size, 3); // Размер должен увеличиться
    // Все элементы должны сохраниться после ресайза
    EXPECT_TRUE(table.find("a"));
    EXPECT_TRUE(table.find("b"));
    EXPECT_TRUE(table.find("c"));
}

// Тест обработки коллизий методом открытой адресации
TEST(OpenHashTableTest, Collisions) {
    OpenSet<string> table(5);
    table.put("abc");
    table.put("bca");          // Возможная коллизия
    table.put("cab");          // Возможная коллизия
    EXPECT_EQ(table.count, 3); // Все три элемента должны добавиться
    EXPECT_TRUE(table.find("abc"));
    EXPECT_TRUE(table.find("bca"));
    EXPECT_TRUE(table.find("cab"));
}

// Тест сериализации и десериализации
TEST(OpenHashTableTest, SerializeDeserialize) {
    OpenSet<string> s(7);
    s.put("one");
    s.put("two");
    s.put("three");

    int sz = 0;
    char* data = serializeOpenSet(s, sz); // Сериализуем в бинарный формат
    ASSERT_NE(data, nullptr);             // Должны получить данные
    EXPECT_GT(sz, 0);                     // Размер должен быть положительным

    OpenSet<string> s2;
    deserializeOpenSet(s2, data, sz); // Восстанавливаем из данных
    delete[] data;                    // Не забываем освободить память

    // Проверяем целостность данных
    EXPECT_EQ(s2.count, 3);
    EXPECT_TRUE(s2.find("one"));
    EXPECT_TRUE(s2.find("two"));
    EXPECT_TRUE(s2.find("three"));
}

// Тесты граничных случаев
TEST(OpenHashTableExtra, EmptyAndDeleteNonExisting) {
    OpenSet<string> s;
    EXPECT_FALSE(s.find("missing")); // Поиск в пустой таблице
    EXPECT_FALSE(s.del("missing"));  // Удаление из пустой таблицы
    EXPECT_EQ(s.count, 0);           // Счетчик должен быть 0
}

// Тест пробирования при коллизиях в маленькой таблице
TEST(OpenHashTableExtra, ProbingCollisionsSmallTable) {
    OpenSet<string> s(1); // Очень маленькая таблица - гарантированные коллизии
    s.put("alpha");
    s.put("beta");
    s.put("gamma");
    EXPECT_EQ(s.count, 3); // Все три элемента должны добавиться
    EXPECT_TRUE(s.find("alpha"));
    EXPECT_TRUE(s.find("beta"));
    EXPECT_TRUE(s.find("gamma"));
}

// Тест сериализации пустого набора и сравнения наборов
TEST(OpenHashTableExtra, SerializeDeserializeEmptyAndEquality) {
    OpenSet<string> s;
    int sz = 0;
    char* data = serializeOpenSet(s, sz);
    EXPECT_EQ(data, nullptr); // Пустой набор должен вернуть nullptr
    EXPECT_EQ(sz, 0);

    OpenSet<string> s2;
    deserializeOpenSet(s2, data, sz); // Десериализация nullptr безопасна
    EXPECT_EQ(s2.count, 0);

    // Тест сравнения наборов (порядок добавления не должен влиять)
    OpenSet<string> a(5);
    OpenSet<string> b(5);
    a.put("x");
    a.put("y");
    b.put("y");
    b.put("x");
    EXPECT_TRUE(openSetEquals(a, b)); // Наборы должны быть равны
}

// Тест поиска индекса в пустой таблице
TEST(OpenHashTableExtra, FindIndexOnEmpty) {
    OpenSet<string> s;
    EXPECT_EQ(s.findIndex("whatever"), -1); // В пустой таблице индекс -1
}

// Дополнительные тесты граничных случаев
TEST(OpenHashTableMore, DeleteNonExistingAndEmpty) {
    OpenSet<string> s;
    EXPECT_FALSE(s.find("missing"));
    EXPECT_FALSE(s.del("missing"));
    EXPECT_EQ(s.count, 0);
}

// Тест пробирования с циклическим обходом (wraparound)
TEST(OpenHashTableMore, ProbingWraparoundAndResize) {
    OpenSet<string> s(1); // Очень маленькая таблица
    s.put("alpha");
    s.put("beta");
    s.put("gamma");
    EXPECT_EQ(s.count, 3); // Все элементы должны добавиться
    EXPECT_TRUE(s.find("alpha"));
    EXPECT_TRUE(s.find("beta"));
    EXPECT_TRUE(s.find("gamma"));
}

// Тест сериализации пустого набора и сравнения с разным порядком
TEST(OpenHashTableMore, SerializeEmptyAndEqualityShuffle) {
    OpenSet<string> s;
    int sz = 0;
    char* data = serializeOpenSet(s, sz);
    EXPECT_EQ(data, nullptr);
    EXPECT_EQ(sz, 0);

    OpenSet<string> s2;
    deserializeOpenSet(s2, data, sz);
    EXPECT_EQ(s2.count, 0);

    // Проверка что порядок добавления не влияет на равенство
    OpenSet<string> a(5);
    OpenSet<string> b(5);
    a.put("x");
    a.put("y");
    b.put("y");
    b.put("x");
    EXPECT_TRUE(openSetEquals(a, b));
}

// Тест пробирования через удаленные слоты
TEST(OpenHashTableMore, DeletedSlotProbing) {
    OpenSet<string> s(5);
    s.put("first");
    s.put("second");
    s.del("first"); // Удаляем первый элемент
    s.put("third"); // Добавляем новый - может занять место удаленного
    EXPECT_TRUE(s.find("second"));
    EXPECT_TRUE(s.find("third"));
    EXPECT_FALSE(s.find("first")); // Удаленный не должен находиться
    EXPECT_EQ(s.count, 2);
}

// Тест ресайза с удаленными слотами
TEST(OpenHashTableMore, ResizeWithDeletedSlots) {
    OpenSet<string> s(3);
    s.put("a");
    s.put("b");
    s.del("a"); // Удаляем элемент
    s.put("c");
    s.put("d");                // Должен вызвать ресайз
    EXPECT_GT(s.size, 3);      // Размер должен увеличиться
    EXPECT_FALSE(s.find("a")); // Удаленный элемент
    EXPECT_TRUE(s.find("b"));
    EXPECT_TRUE(s.find("c"));
    EXPECT_TRUE(s.find("d"));
}

// Тест вывода и проверки слотов
TEST(OpenHashTableMore, PrintAndVerifySlots) {
    OpenSet<string> s(2);
    s.put("test1");
    s.del("test1"); // Удаляем элемент
    s.put("test2"); // Добавляем новый
    s.print();      // Визуальная проверка состояния
    EXPECT_TRUE(s.find("test2"));
    EXPECT_FALSE(s.find("test1"));
}

// Тест обработки поврежденных данных при десериализации
TEST(OpenHashTableSerialize, InvalidData) {
    OpenSet<string> s(5);
    s.put("test");

    int sz = 0;
    char* data = serializeOpenSet(s, sz);
    EXPECT_NE(data, nullptr);
    EXPECT_GT(sz, 0);

    // Тест 1: недостаточно данных для чтения заголовка
    OpenSet<string> s2;
    deserializeOpenSet(s2, data, sizeof(int) - 1); // Меньше чем размер int
    EXPECT_EQ(s2.count, 0);
    EXPECT_EQ(s2.table, nullptr);

    // Тест 2: отрицательная длина строки
    char* corruptData = new char[sz];
    memcpy(corruptData, data, sz);
    *reinterpret_cast<int*>(corruptData + sizeof(int)) = -1; // Отрицательная длина
    OpenSet<string> s3;
    deserializeOpenSet(s3, corruptData, sz);
    EXPECT_EQ(s3.count, 0);
    EXPECT_EQ(s3.table, nullptr);

    // Тест 3: слишком большая длина строки
    *reinterpret_cast<int*>(corruptData + sizeof(int)) = sz * 2; // Длина больше буфера
    OpenSet<string> s4;
    deserializeOpenSet(s4, corruptData, sz);
    EXPECT_EQ(s4.count, 0);
    EXPECT_EQ(s4.table, nullptr);

    delete[] data;
    delete[] corruptData;
}

// Тесты работы с JSON форматом
TEST(OpenSetJSON, BasicSerialization) {
    json test_json = {
        {"opensets", {{"testOpenSet", {{"elements", {"value1", "value2", "value3"}}}}}}};

    OpenSet<string> openSet("testOpenSet", test_json); // Создание из JSON

    // Проверяем что все элементы добавились
    EXPECT_TRUE(openSet.find("value1"));
    EXPECT_TRUE(openSet.find("value2"));
    EXPECT_TRUE(openSet.find("value3"));
    EXPECT_FALSE(openSet.find("value4"));

    json output;
    openSet.openSetToJSON("testOpenSet", output); // Обратно в JSON

    // Проверяем структуру JSON
    EXPECT_TRUE(output.contains("opensets"));
    EXPECT_TRUE(output["opensets"].contains("testOpenSet"));

    // Проверяем наличие всех элементов в выходном JSON
    bool found1 = false, found2 = false, found3 = false;
    for (auto& elem : output["opensets"]["testOpenSet"]["elements"]) {
        if (elem == "value1")
            found1 = true;
        if (elem == "value2")
            found2 = true;
        if (elem == "value3")
            found3 = true;
    }

    EXPECT_TRUE(found1);
    EXPECT_TRUE(found2);
    EXPECT_TRUE(found3);
}

// Тест пустого набора из JSON
TEST(OpenSetJSON, EmptySet) {
    json empty_json;
    OpenSet<string> openSet("nonExistent", empty_json); // Несуществующее имя

    EXPECT_FALSE(openSet.find("anything")); // Должен быть пустым
}

// Тест операций удаления и их отражения в JSON
TEST(OpenSetJSON, DeleteOperations) {
    OpenSet<string> openSet(10);
    openSet.put("one");
    openSet.put("two");
    openSet.put("three");

    EXPECT_TRUE(openSet.del("two"));   // Удаляем элемент
    EXPECT_FALSE(openSet.find("two")); // Проверяем что удален

    json output;
    openSet.openSetToJSON("testSet", output);

    // Проверяем что в JSON только оставшиеся элементы
    bool found_one = false, found_three = false, found_two = false;
    for (auto& elem : output["opensets"]["testSet"]["elements"]) {
        if (elem == "one")
            found_one = true;
        if (elem == "three")
            found_three = true;
        if (elem == "two")
            found_two = true;
    }

    EXPECT_TRUE(found_one);
    EXPECT_TRUE(found_three);
    EXPECT_FALSE(found_two); // Удаленный элемент не должен быть в JSON
}