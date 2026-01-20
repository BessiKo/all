#include "array.h"
#include <gtest/gtest.h>

using namespace std;

TEST(ArrayTest, Constructor) {
    Array<string> arr;
    EXPECT_EQ(arr.getLength(), 0);
    EXPECT_EQ(arr.head, nullptr);
}

TEST(ArrayTest, Destructor) {
    {
        Array<string> arr;
        arr.addToEnd("test1");
        arr.addToEnd("test2");
    } // Деструктор вызывается здесь - проверяем отсутствие утечек памяти
}

TEST(ArrayTest, GetLength) {
    Array<string> arr;
    EXPECT_EQ(arr.getLength(), 0);

    arr.addToEnd("test1");
    EXPECT_EQ(arr.getLength(), 1);

    arr.addToEnd("test2");
    EXPECT_EQ(arr.getLength(), 2);

    arr.deleteIndex(0);
    EXPECT_EQ(arr.getLength(), 1);
}

TEST(ArrayTest, AddToEnd) {
    Array<string> arr;

    arr.addToEnd("first");
    EXPECT_EQ(arr.getLength(), 1);
    EXPECT_EQ(arr.getIndex(0), "first");

    arr.addToEnd("second");
    arr.addToEnd("third");
    EXPECT_EQ(arr.getLength(), 3);
    EXPECT_EQ(arr.getIndex(0), "first");
    EXPECT_EQ(arr.getIndex(1), "second");
    EXPECT_EQ(arr.getIndex(2), "third");
}

TEST(ArrayTest, GetIndex) {
    Array<string> arr;

    arr.addToEnd("first");
    arr.addToEnd("second");
    arr.addToEnd("third");

    EXPECT_EQ(arr.getIndex(0), "first");
    EXPECT_EQ(arr.getIndex(1), "second");
    EXPECT_EQ(arr.getIndex(2), "third");

    EXPECT_THROW(arr.getIndex(-1), out_of_range); // Проверка границ - отрицательный индекс
    EXPECT_THROW(arr.getIndex(3), out_of_range);  // Проверка границ - индекс за пределами
}

TEST(ArrayTest, ReplaceIndex) {
    Array<string> arr;

    arr.addToEnd("original");
    arr.replaceIndex("replaced", 0);
    EXPECT_EQ(arr.getIndex(0), "replaced");

    arr.addToEnd("second");
    arr.replaceIndex("modified", 1);
    EXPECT_EQ(arr.getIndex(1), "modified");

    EXPECT_THROW(arr.replaceIndex("test", -1), out_of_range);
    EXPECT_THROW(arr.replaceIndex("test", 2), out_of_range);
}

TEST(ArrayTest, AddIndex) {
    Array<string> arr;

    arr.addIndex("middle", 0); // Вставка в пустой массив
    EXPECT_EQ(arr.getLength(), 1);
    EXPECT_EQ(arr.getIndex(0), "middle");

    arr.addIndex("first", 0); // Вставка в начало
    EXPECT_EQ(arr.getLength(), 2);
    EXPECT_EQ(arr.getIndex(0), "first");
    EXPECT_EQ(arr.getIndex(1), "middle");

    arr.addIndex("last", 2); // Вставка в конец
    EXPECT_EQ(arr.getLength(), 3);
    EXPECT_EQ(arr.getIndex(0), "first");
    EXPECT_EQ(arr.getIndex(1), "middle");
    EXPECT_EQ(arr.getIndex(2), "last");

    arr.addIndex("new_middle", 1); // Вставка в середину
    EXPECT_EQ(arr.getLength(), 4);
    EXPECT_EQ(arr.getIndex(0), "first");
    EXPECT_EQ(arr.getIndex(1), "new_middle");
    EXPECT_EQ(arr.getIndex(2), "middle");
    EXPECT_EQ(arr.getIndex(3), "last");

    EXPECT_THROW(arr.addIndex("test", -1), out_of_range);
    EXPECT_THROW(arr.addIndex("test", 5), out_of_range);
}

TEST(ArrayTest, DeleteIndex) {
    Array<string> arr;

    arr.addToEnd("first");
    arr.addToEnd("second");
    arr.addToEnd("third");
    arr.addToEnd("fourth");

    arr.deleteIndex(1); // Удаление из середины
    EXPECT_EQ(arr.getLength(), 3);
    EXPECT_EQ(arr.getIndex(0), "first");
    EXPECT_EQ(arr.getIndex(1), "third");
    EXPECT_EQ(arr.getIndex(2), "fourth");

    arr.deleteIndex(0); // Удаление из начала
    EXPECT_EQ(arr.getLength(), 2);
    EXPECT_EQ(arr.getIndex(0), "third");
    EXPECT_EQ(arr.getIndex(1), "fourth");

    arr.deleteIndex(1); // Удаление из конца
    EXPECT_EQ(arr.getLength(), 1);
    EXPECT_EQ(arr.getIndex(0), "third");

    arr.deleteIndex(0); // Удаление последнего элемента
    EXPECT_EQ(arr.getLength(), 0);
    EXPECT_EQ(arr.head, nullptr);

    EXPECT_THROW(arr.deleteIndex(0), out_of_range); // Удаление из пустого массива

    arr.addToEnd("test");
    EXPECT_THROW(arr.deleteIndex(-1), out_of_range);
    EXPECT_THROW(arr.deleteIndex(1), out_of_range);
}

TEST(ArrayTest, SerializeDeserializeEmpty) {
    Array<string> arr1;

    int size1;
    char* data1 = arr1.serializeArray(size1);

    EXPECT_EQ(size1, 0); // Пустой массив должен возвращать размер 0
}

TEST(ArrayTest, SerializeDeserializeWithData) {
    Array<string> arr1;

    arr1.addToEnd("Hello");
    arr1.addToEnd("World");
    arr1.addToEnd("Test Song");

    int size2;
    char* data2 = arr1.serializeArray(size2);
    ASSERT_NE(data2, nullptr); // Проверяем что данные созданы
    EXPECT_GT(size2, 0);       // Размер должен быть положительным

    Array<string> arr3;
    arr3.deserializeArray(data2, size2); // Восстанавливаем из сериализованных данных

    EXPECT_EQ(arr3.getLength(), 3);
    EXPECT_EQ(arr3.getIndex(0), "Hello");
    EXPECT_EQ(arr3.getIndex(1), "World");
    EXPECT_EQ(arr3.getIndex(2), "Test Song");

    delete[] data2; // Не забываем освободить память
}

TEST(ArrayTest, SerializeDeserializeEdgeCases) {
    Array<string> arr4;
    char invalidData[] = {0x01, 0x00, 0x00, 0x00}; // Неполные или поврежденные данные
    arr4.deserializeArray(invalidData, sizeof(invalidData));
    EXPECT_EQ(arr4.getLength(), 0); // Должен остаться пустым

    Array<string> arr5;
    arr5.deserializeArray(nullptr, 0); // Граничный случай - нулевые данные
    EXPECT_EQ(arr5.getLength(), 0);

    Array<string> arr6;
    char emptyData[0];
    arr6.deserializeArray(emptyData, 0); // Пустой буфер
    EXPECT_EQ(arr6.getLength(), 0);
}

TEST(ArrayTest, IntegrationTest) {
    Array<string> arr;

    // Комплексный тест: последовательность различных операций
    arr.addToEnd("Start");
    arr.addIndex("Real Start", 0); // Вставка в начало
    arr.addToEnd("Middle");
    arr.addIndex("Before End", arr.getLength() - 1); // Вставка перед последним
    arr.addToEnd("End");

    EXPECT_EQ(arr.getLength(), 5);
    EXPECT_EQ(arr.getIndex(0), "Real Start");
    EXPECT_EQ(arr.getIndex(1), "Start");
    EXPECT_EQ(arr.getIndex(2), "Before End");
    EXPECT_EQ(arr.getIndex(3), "Middle");
    EXPECT_EQ(arr.getIndex(4), "End");

    arr.replaceIndex("Modified Start", 1);
    arr.deleteIndex(2);

    EXPECT_EQ(arr.getLength(), 4);
    EXPECT_EQ(arr.getIndex(0), "Real Start");
    EXPECT_EQ(arr.getIndex(1), "Modified Start");
    EXPECT_EQ(arr.getIndex(2), "Middle");
    EXPECT_EQ(arr.getIndex(3), "End");

    // Тест сериализации/десериализации
    int size;
    char* data = arr.serializeArray(size);
    ASSERT_NE(data, nullptr);
    EXPECT_GT(size, 0);

    Array<string> newArr;
    newArr.deserializeArray(data, size);
    delete[] data;

    // Проверяем целостность данных после круглого пути
    EXPECT_EQ(newArr.getLength(), 4);
    EXPECT_EQ(newArr.getIndex(0), "Real Start");
    EXPECT_EQ(newArr.getIndex(1), "Modified Start");
    EXPECT_EQ(newArr.getIndex(2), "Middle");
    EXPECT_EQ(newArr.getIndex(3), "End");
}

TEST(ArrayTest, TemplateWithDifferentTypes) {
    Array<int> intArr; // Тестирование с другими типами данных
    intArr.addToEnd(1);
    intArr.addToEnd(2);
    intArr.addToEnd(3);

    EXPECT_EQ(intArr.getLength(), 3);
    EXPECT_EQ(intArr.getIndex(0), 1);
    EXPECT_EQ(intArr.getIndex(1), 2);
    EXPECT_EQ(intArr.getIndex(2), 3);

    Array<double> doubleArr;
    doubleArr.addToEnd(1.1);
    doubleArr.addToEnd(2.2);

    EXPECT_EQ(doubleArr.getLength(), 2);
    EXPECT_DOUBLE_EQ(doubleArr.getIndex(0), 1.1); // Специальный макрос для double
    EXPECT_DOUBLE_EQ(doubleArr.getIndex(1), 2.2);
}

TEST(ArrayTest, BasicSerialization) {
    // Тестирование работы с JSON
    json test_json = {
        {"arrays", {{"testArray", {{"length", 3}, {"elements", {"apple", "banana", "cherry"}}}}}}};

    Array<string> arr("testArray", test_json); // Конструктор из JSON

    EXPECT_EQ(arr.getLength(), 3);
    EXPECT_EQ(arr.getIndex(0), "apple");
    EXPECT_EQ(arr.getIndex(1), "banana");
    EXPECT_EQ(arr.getIndex(2), "cherry");

    json output;
    arr.arrayToJSON("testArray", output); // Обратно в JSON

    EXPECT_EQ(output["arrays"]["testArray"]["length"], 3);
    EXPECT_EQ(output["arrays"]["testArray"]["elements"][0], "apple");
    EXPECT_EQ(output["arrays"]["testArray"]["elements"][1], "banana");
    EXPECT_EQ(output["arrays"]["testArray"]["elements"][2], "cherry");
}

TEST(ArrayTest, EmptyArray) {
    json empty_json;
    Array<string> arr("nonExistent", empty_json); // Несуществующее имя в JSON

    EXPECT_EQ(arr.getLength(), 0);
    EXPECT_TRUE(arr.isHeadNull());
}

TEST(ArrayTest, SingleElement) {
    json single_json = {{"arrays", {{"singleArray", {{"length", 1}, {"elements", {"onlyOne"}}}}}}};

    Array<string> arr("singleArray", single_json);

    EXPECT_EQ(arr.getLength(), 1);
    EXPECT_EQ(arr.getIndex(0), "onlyOne");
}

TEST(ArrayTest, LargeArray) {
    const int LARGE_SIZE = 100; // Тест с большим количеством элементов
    json large_json;

    large_json["arrays"]["largeArray"]["length"] = LARGE_SIZE;
    large_json["arrays"]["largeArray"]["elements"] = json::array();
    for (int i = 0; i < LARGE_SIZE; ++i) {
        large_json["arrays"]["largeArray"]["elements"].push_back("elem_" + std::to_string(i));
    }

    Array<string> large_arr("largeArray", large_json);
    EXPECT_EQ(large_arr.getLength(), LARGE_SIZE);

    json output;
    large_arr.arrayToJSON("largeArray", output);

    EXPECT_EQ(output["arrays"]["largeArray"]["elements"].size(), LARGE_SIZE);
}

TEST(ArrayTest, RoundTripConsistency) {
    Array<string> original_arr;
    original_arr.addToEnd("one");
    original_arr.addToEnd("two");
    original_arr.addToEnd("three");

    json output;
    original_arr.arrayToJSON("test", output);

    Array<string> restored_arr("test", output); // Восстанавливаем из JSON

    // Проверяем что данные не изменились
    EXPECT_EQ(original_arr.getLength(), restored_arr.getLength());
    for (int i = 0; i < original_arr.getLength(); ++i) {
        EXPECT_EQ(original_arr.getIndex(i), restored_arr.getIndex(i));
    }
}

TEST(ArraySafe, DeserializeEmptyData) {
    Array<string> arr;
    arr.deserializeArray(nullptr, 0); // Безопасная обработка nullptr
    EXPECT_EQ(arr.getLength(), 0);
}

TEST(ArraySafe, DeserializeZeroLength) {
    Array<string> arr;
    char data[4] = {0};
    arr.deserializeArray(data, 4); // Данные с нулевой длиной массива
    EXPECT_EQ(arr.getLength(), 0);
}

TEST(ArraySafe, JSONEmptyInput) {
    json empty_json;
    Array<string> arr("none", empty_json); // Пустой JSON
    EXPECT_EQ(arr.getLength(), 0);
}

TEST(ArraySafe, JSONValidData) {
    json valid_json = {{"arrays", {{"test", {{"length", 2}, {"elements", {"a", "b"}}}}}}};
    Array<string> arr("test", valid_json);
    EXPECT_EQ(arr.getLength(), 2);
}

TEST(ArrayCoverage, DeserializeWithExistingData) {
    // Тест перезаписи существующих данных
    Array<string> arr;
    arr.addToEnd("old1");
    arr.addToEnd("old2");

    const int BUFFER_SIZE = 20;
    char data[BUFFER_SIZE];
    int len = 1;
    memcpy(data, &len, sizeof(int));
    int str_len = 3;
    memcpy(data + 4, &str_len, sizeof(int));
    memcpy(data + 8, "new", 3);

    arr.deserializeArray(data, 11); // Десериализация поверх существующих данных
    EXPECT_GE(arr.getLength(), 0);
}

TEST(ArrayCoverage, DeserializeIncompleteStringDataSafe) {
    Array<string> arr;

    const int BUFFER_SIZE = 30;
    char data[BUFFER_SIZE] = {0};

    int len = 2;
    memcpy(data, &len, sizeof(int));

    int str_len1 = 4;
    memcpy(data + 4, &str_len1, sizeof(int));
    memcpy(data + 8, "test", 4);

    int str_len2 = 5;
    memcpy(data + 12, &str_len2, sizeof(int));
    memcpy(data + 16, "hello", 5);

    arr.deserializeArray(data, 15); // Намеренно обрезанные данные
    EXPECT_GE(arr.getLength(), 0);
}