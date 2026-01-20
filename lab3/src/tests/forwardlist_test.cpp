#include "forwardlist.h"
#include <gtest/gtest.h>

using namespace std;

// Тест создания односвязного списка с одним элементом
TEST(ForwardListTest, CreateFL) {
    ForwardList list;
    list.CreateFL("A");
    EXPECT_EQ(list.GetHead(), "A"); // Голова должна быть "A"
    EXPECT_EQ(list.GetTail(), "A"); // Хвост должен быть "A" (один элемент)
    EXPECT_EQ(list.GetLength(), 1); // Длина должна быть 1
}

// Тест добавления элемента в начало списка
TEST(ForwardListTest, AddBegin) {
    ForwardList list;
    list.CreateFL("B");
    list.AddBegin("A");             // Добавляем "A" в начало
    EXPECT_EQ(list.GetHead(), "A"); // Теперь голова должна быть "A"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна увеличиться до 2
}

// Тест добавления элемента в конец списка
TEST(ForwardListTest, AddEnd) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");               // Добавляем "B" в конец
    EXPECT_EQ(list.GetTail(), "B"); // Хвост должен стать "B"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна быть 2
}

// Тест поиска элементов в списке
TEST(ForwardListTest, SearchNode) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    EXPECT_TRUE(list.SearchNode("A"));  // "A" должен находиться
    EXPECT_TRUE(list.SearchNode("B"));  // "B" должен находиться
    EXPECT_FALSE(list.SearchNode("C")); // "C" не должен находиться
}

// Тест удаления головного элемента
TEST(ForwardListTest, DeleteHead) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.DeleteHead();              // Удаляем голову "A"
    EXPECT_EQ(list.GetHead(), "B"); // Теперь голова должна быть "B"
    EXPECT_EQ(list.GetLength(), 1); // Длина должна уменьшиться до 1
}

// Тест удаления хвостового элемента
TEST(ForwardListTest, DeleteTail) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.DeleteTail();              // Удаляем хвост "B"
    EXPECT_EQ(list.GetTail(), "A"); // Теперь хвост должен быть "A"
    EXPECT_EQ(list.GetLength(), 1); // Длина должна быть 1
}

// Тест удаления элемента из середины списка
TEST(ForwardListTest, DeleteNode) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.AddEnd("C");
    list.DeleteNode("B");               // Удаляем элемент "B" из середины
    EXPECT_FALSE(list.SearchNode("B")); // "B" больше не должен находиться
    EXPECT_EQ(list.GetLength(), 2);     // Длина должна быть 2
}

// Тест добавления элемента после указанного
TEST(ForwardListTest, AddAfter) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("C");
    list.AddAfter("A", "B");           // Добавляем "B" после "A"
    EXPECT_TRUE(list.SearchNode("B")); // "B" должен появиться в списке
    EXPECT_EQ(list.GetLength(), 3);    // Длина должна быть 3
}

// Тест добавления элемента перед указанным
TEST(ForwardListTest, AddBefore) {
    ForwardList list;
    list.CreateFL("B");
    list.AddBefore("B", "A");       // Добавляем "A" перед "B"
    EXPECT_EQ(list.GetHead(), "A"); // Голова должна стать "A"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна быть 2
}

// Тест сериализации и десериализации списка
TEST(ForwardListTest, Serialization) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.AddEnd("C");

    int size;
    char* data = list.serializeForwardList(size); // Сериализуем в бинарный формат

    ForwardList newList;
    newList.deserializeForwardList(data, size); // Восстанавливаем из данных

    // Проверяем целостность данных после десериализации
    EXPECT_EQ(newList.GetLength(), 3);
    EXPECT_EQ(newList.GetHead(), "A");
    EXPECT_EQ(newList.GetTail(), "C");

    delete[] data; // Освобождаем память
}

// Тест граничных случаев и методов вывода
TEST(ForwardListTest, MiscEdgeCases) {
    ForwardList empty;
    int sz = 0;
    char* d = empty.serializeForwardList(sz);
    EXPECT_EQ(d, nullptr); // Пустой список должен вернуть nullptr

    // Операции на пустом списке (должны безопасно обрабатываться)
    empty.DeleteFront();
    empty.DeleteEnd();

    // Создание и печать элемента
    empty.AddToEnd("X");
    empty.print(); // Печать списка из 1 элемента

    // Попытка добавить относительно несуществующего элемента
    ForwardList another;
    another.AddAfter("no", "val");  // Не должно добавиться
    another.AddBefore("no", "val"); // Не должно добавиться
}

// Тест исключений и полного удаления списка
TEST(ForwardListTest, HeadTailExceptionsAndDeleteAll) {
    ForwardList empty;
    // Пустой список должен бросать исключения при попытке получить голову/хвост
    EXPECT_THROW(empty.GetHead(), std::runtime_error);
    EXPECT_THROW(empty.GetTail(), std::runtime_error);

    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    EXPECT_EQ(list.GetLength(), 2);

    list.Delete(); // Полное удаление списка

    int sz = 0;
    char* d = list.serializeForwardList(sz);
    EXPECT_EQ(d, nullptr);          // Пустой список должен вернуть nullptr
    EXPECT_EQ(list.GetLength(), 0); // Длина должна быть 0
}

// Тест десериализации поврежденных данных
TEST(ForwardListTest, DeserializeMalformed) {
    ForwardList list;

    // Создаем тестовые данные с указанием длины 2, но реально только 1 элемент
    int totalSize = sizeof(int) + (sizeof(int) + 3);
    char* buf = new char[totalSize];
    char* p = buf;

    int len = 2; // Указываем длину 2
    memcpy(p, &len, sizeof(int));
    p += sizeof(int);

    int s1 = 3;
    memcpy(p, &s1, sizeof(int));
    p += sizeof(int);
    memcpy(p, "abc", 3);
    p += 3;
    // Второй элемент отсутствует - данные неполные

    list.deserializeForwardList(buf, totalSize);
    EXPECT_GE(list.GetLength(), 1); // Должен обработать то, что может

    delete[] buf;
}

// Тест удаления из конца списка с одним элементом
TEST(ForwardListTest, DeleteEndSingleElement) {
    ForwardList list;
    list.CreateFL("only");
    list.DeleteEnd();                                 // Удаляем единственный элемент
    EXPECT_EQ(list.GetLength(), 0);                   // Должен стать пустым
    EXPECT_THROW(list.GetHead(), std::runtime_error); // Должен бросать исключение
}

// Тест добавления перед/после несуществующего элемента
TEST(ForwardListTest, AddBeforeAfterNotFound) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    int lenBefore = list.GetLength(); // Запоминаем текущую длину

    // Попытка добавить относительно несуществующих элементов
    list.AddAfter("Z", "X");                // "Z" не существует
    list.AddBefore("Y", "X");               // "Y" не существует
    EXPECT_EQ(list.GetLength(), lenBefore); // Длина не должна измениться
}

// Тест удаления из начала непустого списка
TEST(ForwardListTest, DeleteFrontNonEmpty) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.DeleteFront();             // Удаляем из начала
    EXPECT_EQ(list.GetHead(), "B"); // Голова должна стать "B"
    EXPECT_EQ(list.GetLength(), 1); // Длина должна быть 1
}

// Тест удаления хвоста в списке из нескольких элементов
TEST(ForwardListTest, DeleteTailMultipleElements) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.AddEnd("C");
    list.DeleteTail();              // Удаляем хвост "C"
    EXPECT_EQ(list.GetTail(), "B"); // Хвост должен стать "B"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна быть 2
}

// Тест удаления хвоста в списке с одним элементом
TEST(ForwardListTest, DeleteTailSingleElement) {
    ForwardList list;
    list.CreateFL("solo");
    list.DeleteTail();                                // Удаляем единственный элемент
    EXPECT_EQ(list.GetLength(), 0);                   // Должен стать пустым
    EXPECT_THROW(list.GetHead(), std::runtime_error); // Должен бросать исключение
}

// Тест удаления из конца списка с несколькими элементами
TEST(ForwardListTest, DeleteEndMultipleElements) {
    ForwardList list;
    list.CreateFL("A");
    list.AddEnd("B");
    list.AddEnd("C");
    list.DeleteEnd();               // Удаляем из конца
    EXPECT_EQ(list.GetTail(), "B"); // Хвост должен стать "B"
    EXPECT_EQ(list.GetLength(), 2); // Длина должна быть 2
}

// Тесты работы с JSON форматом
TEST(ForwardListJSON, BasicSerialization) {
    json test_json = {
        {"forwardlists", {{"testForwardList", {{"elements", {"person1", "person2", "person3"}}}}}}};

    ForwardList flist("testForwardList", test_json); // Создание из JSON

    // Проверяем корректность создания
    EXPECT_EQ(flist.GetLength(), 3);
    EXPECT_EQ(flist.GetHead(), "person1");
    EXPECT_EQ(flist.GetTail(), "person3");
    EXPECT_TRUE(flist.SearchNode("person2"));

    json output;
    flist.forwardListToJSON("testForwardList", output); // Обратно в JSON

    // Проверяем структуру JSON
    EXPECT_EQ(output["forwardlists"]["testForwardList"]["elements"].size(), 3);
    EXPECT_EQ(output["forwardlists"]["testForwardList"]["elements"][0], "person1");
    EXPECT_EQ(output["forwardlists"]["testForwardList"]["elements"][1], "person2");
    EXPECT_EQ(output["forwardlists"]["testForwardList"]["elements"][2], "person3");
}

// Тест пустого списка из JSON
TEST(ForwardListJSON, EmptyList) {
    json empty_json;
    ForwardList flist("nonExistent", empty_json); // Несуществующее имя

    EXPECT_EQ(flist.GetLength(), 0);
    EXPECT_THROW(flist.GetHead(), runtime_error); // Должен бросать исключение
}

// Тест списка с одним элементом из JSON
TEST(ForwardListJSON, SingleElement) {
    json single_json = {{"forwardlists", {{"singleList", {{"elements", {"onlyPerson"}}}}}}};

    ForwardList flist("singleList", single_json);

    EXPECT_EQ(flist.GetLength(), 1);
    EXPECT_EQ(flist.GetHead(), "onlyPerson"); // Голова и хвост одинаковы
    EXPECT_EQ(flist.GetTail(), "onlyPerson");
}

// Тест сохранения порядка элементов при различных операциях добавления
TEST(ForwardListJSON, AddOperations) {
    ForwardList flist;
    flist.CreateFL("first");
    flist.AddEnd("second");
    flist.AddBegin("zero"); // Добавляем в начало

    json output;
    flist.forwardListToJSON("testList", output);

    // Проверяем что порядок сохранился корректно
    EXPECT_EQ(output["forwardlists"]["testList"]["elements"].size(), 3);
    EXPECT_EQ(output["forwardlists"]["testList"]["elements"][0], "zero");
    EXPECT_EQ(output["forwardlists"]["testList"]["elements"][1], "first");
    EXPECT_EQ(output["forwardlists"]["testList"]["elements"][2], "second");
}