#include "doublelist.h"
#include <gtest/gtest.h>

using namespace std;

// Тест создания двусвязного списка с одним элементом
TEST(DoubleListTest, CreateDL) {
    DoubleList list;
    list.CreateDL("A");
    EXPECT_EQ(list.GetHead(), "A"); // Голова должна быть "A"
    EXPECT_EQ(list.GetTail(), "A"); // Хвост должен быть "A" (один элемент)
    EXPECT_EQ(list.GetLength(), 1); // Длина должна быть 1
}

// Тест добавления элемента в начало
TEST(DoubleListTest, AddBegin) {
    DoubleList list;
    list.CreateDL("B");
    list.AddBegin("A");
    EXPECT_EQ(list.GetHead(), "A");
    EXPECT_EQ(list.GetLength(), 2);
}

// Тест добавления элемента в конец
TEST(DoubleListTest, AddEnd) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    EXPECT_EQ(list.GetTail(), "B"); // Хвост должен стать "B"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна быть 2
}

// Тест поиска элементов в списке
TEST(DoubleListTest, SearchNode) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    EXPECT_TRUE(list.SearchNode("A"));  // "A" да
    EXPECT_TRUE(list.SearchNode("B"));  // "B"
    EXPECT_FALSE(list.SearchNode("C")); // "C" нет
}

// Тест удаления головного элемента
TEST(DoubleListTest, DeleteHead) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    list.DeleteHead();              // Удаляем "A"
    EXPECT_EQ(list.GetHead(), "B"); // голова должна быть "B"
    EXPECT_EQ(list.GetLength(), 1); // Длина должна уменьшиться до 1
}

// Тест удаления хвостового элемента
TEST(DoubleListTest, DeleteTail) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    list.DeleteTail();              // Удаляем хвост "B"
    EXPECT_EQ(list.GetTail(), "A"); // Теперь хвост должен быть "A"
    EXPECT_EQ(list.GetLength(), 1); // Длина должна быть 1
}

// Тест удаления элемента из середины списка
TEST(DoubleListTest, DeleteNode) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    list.AddEnd("C");
    list.DeleteNode("B");               // Удаляем элемент "B" из середины
    EXPECT_FALSE(list.SearchNode("B")); // "B" больше не должен находиться
    EXPECT_EQ(list.GetLength(), 2);     // Длина должна быть 2
}

// Тест добавления элемента после указанного
TEST(DoubleListTest, AddAfter) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("C");
    list.AddAfter("A", "B");           // Добавляем "B" после "A"
    EXPECT_TRUE(list.SearchNode("B")); // "B" должен появиться в списке
    EXPECT_EQ(list.GetLength(), 3);    // Длина должна быть 3
}

// Тест добавления элемента перед указанным
TEST(DoubleListTest, AddBefore) {
    DoubleList list;
    list.CreateDL("B");
    list.AddBefore("B", "A");       // Добавляем "A" перед "B"
    EXPECT_EQ(list.GetHead(), "A"); // Голова должна стать "A"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна быть 2
}

// Тест сериализации и десериализации списка
TEST(DoubleListTest, Serialization) {
    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    list.AddEnd("C");

    int size;
    char* data = list.serializeDoubleList(size); // Сериализуем в бинарный формат

    DoubleList newList;
    newList.deserializeDoubleList(data, size); // Восстанавливаем из данных

    // Проверяем целостность данных после десериализации
    EXPECT_EQ(newList.GetLength(), 3);
    EXPECT_EQ(newList.GetHead(), "A");
    EXPECT_EQ(newList.GetTail(), "C");

    delete[] data; // Освобождаем память
}

// Тест граничных случаев и методов вывода
TEST(DoubleListTest, MiscEdgeCases) {
    DoubleList dl;
    // Операции на пустом списке
    dl.DeleteHead();
    dl.DeleteTail();
    dl.print(); // Печать пустого списка

    // Создание и удаление элементов
    dl.AddBegin("first");
    dl.AddEnd("second");
    dl.print(); // Печать списка из 2 элементов
    dl.DeleteNode("first");
    dl.DeleteNode("second");
}

TEST(DoubleListTest, AddAfterBeforeEdgeCases) {
    DoubleList dl;
    // Попытка добавить относительно несуществующего элемента
    dl.AddAfter("no", "x"); // Не должно добавиться
    dl.AddBefore("no", "x");

    // Корректное добавление
    dl.CreateDL("A");
    dl.AddAfter("A", "B");
    EXPECT_EQ(dl.GetTail(), "B"); // Хвост должен быть "B"
}

// Тест исключений и полного удаления списка
TEST(DoubleListTest, HeadTailExceptionsAndDeleteAll) {
    DoubleList empty;
    // Пустой список должен бросать исключения при попытке получить голову/хвост
    EXPECT_THROW(empty.GetHead(), std::runtime_error);
    EXPECT_THROW(empty.GetTail(), std::runtime_error);

    DoubleList list;
    list.CreateDL("A");
    list.AddEnd("B");
    EXPECT_EQ(list.GetLength(), 2);

    list.Delete(); // Полное удаление списка

    int sz = 0;
    char* d = list.serializeDoubleList(sz);
    EXPECT_EQ(d, nullptr);          // Пустой список должен вернуть nullptr
    EXPECT_EQ(list.GetLength(), 0); // Длина должна быть 0
}

// Тест десериализации поврежденных данных
TEST(DoubleListTest, DeserializeMalformed) {
    DoubleList list;

    // Создаем тестовые данные с указанием длины 3, но реально только 1 элемент
    int totalSize = sizeof(int) + (sizeof(int) + 4);
    char* buf = new char[totalSize];
    char* p = buf;

    int len = 3; // Указываем длину 3
    memcpy(p, &len, sizeof(int));
    p += sizeof(int);

    int s1 = 4;
    memcpy(p, &s1, sizeof(int));
    p += sizeof(int);
    memcpy(p, "test", 4);
    p += 4;
    // Остальные 2 элемента отсутствуют - данные неполные

    list.deserializeDoubleList(buf, totalSize);
    EXPECT_GE(list.GetLength(), 1); // >= 1

    delete[] buf;
}

// Тест добавления перед элементом и обработка не найденного элемента
TEST(DoubleListTest, AddBeforeMiddleAndNotFound) {
    DoubleList dl;
    dl.CreateDL("A");
    dl.AddEnd("C");
    dl.AddBefore("C", "B");          // Добавляем "B" перед "C"
    EXPECT_TRUE(dl.SearchNode("B")); // "B" должен быть в списке
    EXPECT_EQ(dl.GetLength(), 3);    // Длина должна быть 3

    // Попытка добавить перед несуществующим элементом
    int lenBefore = dl.GetLength();
    dl.AddBefore("Z", "X");               // "Z" не существует
    EXPECT_EQ(dl.GetLength(), lenBefore); // Длина не должна измениться
}

// Тесты работы с JSON форматом
TEST(DoubleListJSON, BasicSerialization) {
    json test_json = {
        {"doublelists", {{"testDoubleList", {{"elements", {"street1", "street2", "street3"}}}}}}};

    DoubleList dlist("testDoubleList", test_json); // Создание из JSON

    // Проверяем корректность создания
    EXPECT_EQ(dlist.GetLength(), 3);
    EXPECT_EQ(dlist.GetHead(), "street1");
    EXPECT_EQ(dlist.GetTail(), "street3");
    EXPECT_TRUE(dlist.SearchNode("street2"));

    json output;
    dlist.doubleListToJSON("testDoubleList", output); // Обратно в JSON

    // Проверяем структуру JSON
    EXPECT_EQ(output["doublelists"]["testDoubleList"]["elements"].size(), 3);
    EXPECT_EQ(output["doublelists"]["testDoubleList"]["elements"][0], "street1");
    EXPECT_EQ(output["doublelists"]["testDoubleList"]["elements"][1], "street2");
    EXPECT_EQ(output["doublelists"]["testDoubleList"]["elements"][2], "street3");
}

// Тест пустого списка из JSON
TEST(DoubleListJSON, EmptyList) {
    json empty_json;
    DoubleList dlist("nonExistent", empty_json); // Несуществующее имя

    EXPECT_EQ(dlist.GetLength(), 0);
    EXPECT_THROW(dlist.GetHead(), runtime_error); // Должен бросать исключения
    EXPECT_THROW(dlist.GetTail(), runtime_error);
}

// Тест списка с одним элементом из JSON
TEST(DoubleListJSON, SingleElement) {
    json single_json = {{"doublelists", {{"singleList", {{"elements", {"onlyStreet"}}}}}}};

    DoubleList dlist("singleList", single_json);

    EXPECT_EQ(dlist.GetLength(), 1);
    EXPECT_EQ(dlist.GetHead(), "onlyStreet"); // Голова и хвост одинаковы
    EXPECT_EQ(dlist.GetTail(), "onlyStreet");
}

// Тест сохранения порядка элементов при работе с JSON
TEST(DoubleListJSON, OrderPreservation) {
    DoubleList dlist;
    dlist.CreateDL("first");
    dlist.AddEnd("second");
    dlist.AddEnd("third");

    json output;
    dlist.doubleListToJSON("testList", output);

    // Порядок элементов должен сохраниться
    EXPECT_EQ(output["doublelists"]["testList"]["elements"].size(), 3);
    EXPECT_EQ(output["doublelists"]["testList"]["elements"][0], "first");
    EXPECT_EQ(output["doublelists"]["testList"]["elements"][1], "second");
    EXPECT_EQ(output["doublelists"]["testList"]["elements"][2], "third");
}