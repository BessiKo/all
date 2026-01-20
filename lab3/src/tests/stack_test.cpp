#include "stack.h"
#include <gtest/gtest.h>

using namespace std;

// Тест добавления элементов в стек и проверки верхнего элемента
TEST(StackTest, PushPeek) {
    Stack stack;
    stack.push("A");
    stack.push("B");
    EXPECT_EQ(stack.peek(), "B"); // Верхний элемент должен быть "B" (LIFO)
}

// Тест удаления элемента из стека
TEST(StackTest, Pop) {
    Stack stack;
    stack.push("A");
    stack.push("B");
    stack.pop();                  // Удаляем верхний элемент
    EXPECT_EQ(stack.peek(), "A"); // Теперь верхний элемент должен быть "A"
}

// Тест множественных операций добавления и удаления
TEST(StackTest, MultipleOperations) {
    Stack stack;
    // Добавляем 5 элементов в стек
    for (int i = 0; i < 5; i++) {
        stack.push("Ingredient " + to_string(i));
    }
    // Проверяем что элементы извлекаются в обратном порядке (LIFO)
    for (int i = 4; i >= 0; i--) {
        EXPECT_EQ(stack.peek(), "Ingredient " + to_string(i)); // Стек: 4, 3, 2, 1, 0
        stack.pop();
    }
}

// Тест поведения пустого стека
TEST(StackTest, EmptyStack) {
    Stack stack;
    EXPECT_THROW(stack.peek(), runtime_error); // Пустой стек должен бросать исключение

    stack.push("A");
    stack.pop(); // Удаляем единственный элемент

    EXPECT_THROW(stack.peek(), runtime_error); // Снова пустой - должно бросать исключение
}

// Тест специального метода EatBurger (полное очищение стека)
TEST(StackTest, EatBurger) {
    Stack stack;
    stack.push("A");
    stack.push("B");
    stack.EatBurger();                         // Должен полностью очистить стек
    EXPECT_THROW(stack.peek(), runtime_error); // Стек должен быть пустым
}

// Тест создания узла стека
TEST(StackTest, CreateSNode) {
    Stack stack;
    SNode* node = stack.CreateSNode("Test"); // Создаем узел напрямую
    EXPECT_EQ(node->ingredient, "Test");     // Проверяем данные узла
    delete node;                             // Не забываем освободить память
}

// Тест сериализации и десериализации стека
TEST(StackTest, Serialization) {
    Stack stack;
    stack.push("A");
    stack.push("B");
    stack.push("C");

    int size;
    char* data = stack.serializeStack(size); // Сериализуем стек в бинарный формат

    Stack newStack;
    newStack.deserializeStack(data, size); // Восстанавливаем из данных

    // Проверяем что порядок сохранился (LIFO)
    EXPECT_EQ(newStack.peek(), "C"); // Верхний элемент должен быть "C"
    newStack.pop();
    EXPECT_EQ(newStack.peek(), "B"); // Затем "B"

    delete[] data; // Освобождаем память
}

// Тесты работы с JSON форматом
TEST(StackJSON, BasicSerialization) {
    json test_json = {
        {"stacks", {{"testStack", {{"elements", {"ingredient1", "ingredient2", "ingredient3"}}}}}}};

    Stack stack("testStack", test_json); // Создание стека из JSON

    // Проверяем что элементы добавились в правильном порядке (LIFO)
    EXPECT_EQ(stack.peek(), "ingredient3"); // Верхний элемент - последний в JSON
    stack.pop();
    EXPECT_EQ(stack.peek(), "ingredient2"); // Следующий элемент
    stack.pop();
    EXPECT_EQ(stack.peek(), "ingredient1"); // Нижний элемент

    json output;
    stack.stackToJSON("testStack", output); // Обратно в JSON

    // В JSON должны остаться только не извлеченные элементы
    EXPECT_EQ(output["stacks"]["testStack"]["elements"].size(), 1);
    EXPECT_EQ(output["stacks"]["testStack"]["elements"][0], "ingredient1");
}

// Тест сохранения порядка элементов при работе с JSON
TEST(StackJSON, OrderPreservation) {
    Stack stack;
    stack.push("bottom"); // Первый элемент - внизу стека
    stack.push("middle");
    stack.push("top"); // Последний элемент - наверху

    json output;
    stack.stackToJSON("testStack", output);

    // В JSON порядок должен быть снизу вверх
    EXPECT_EQ(output["stacks"]["testStack"]["elements"].size(), 3);
    EXPECT_EQ(output["stacks"]["testStack"]["elements"][0], "bottom"); // Нижний
    EXPECT_EQ(output["stacks"]["testStack"]["elements"][1], "middle"); // Средний
    EXPECT_EQ(output["stacks"]["testStack"]["elements"][2], "top");    // Верхний
}

// Тест пустого стека из JSON
TEST(StackJSON, EmptyStack) {
    json empty_json;
    Stack stack("nonExistent", empty_json); // Несуществующее имя в JSON

    EXPECT_THROW(stack.peek(), runtime_error); // Должен быть пустым
}

// Тест стека с одним элементом из JSON
TEST(StackJSON, SingleElement) {
    json single_json = {{"stacks", {{"singleStack", {{"elements", {"onlyIngredient"}}}}}}};

    Stack stack("singleStack", single_json);

    EXPECT_EQ(stack.peek(), "onlyIngredient"); // Должен быть один элемент
    stack.pop();
    EXPECT_THROW(stack.peek(), runtime_error); // После извлечения - пустой
}

// Тесты безопасного поведения (не должно падать)
TEST(StackSafe, PopEmptyStack) {
    Stack stack;
    testing::internal::CaptureStdout(); // Перехватываем вывод
    stack.pop();                        // Попытка удалить из пустого стека
    std::string output = testing::internal::GetCapturedStdout();
    // Главное что не упало - тест проходит
    SUCCEED();
}

// Тест сериализации пустого стека
TEST(StackSafe, SerializeEmptyStack) {
    Stack stack;
    int outSize;
    char* data = stack.serializeStack(outSize);
    EXPECT_EQ(data, nullptr); // Пустой стек должен вернуть nullptr
    EXPECT_EQ(outSize, 0);    // Размер должен быть 0
}

// Тест десериализации пустых данных
TEST(StackSafe, DeserializeEmptyData) {
    Stack stack;
    stack.deserializeStack(nullptr, 0);        // Передаем nullptr
    EXPECT_THROW(stack.peek(), runtime_error); // Стек должен остаться пустым
}

// Тест создания стека из пустого JSON
TEST(StackSafe, JSONEmptyStack) {
    json empty_json;
    Stack stack("none", empty_json);
    EXPECT_THROW(stack.peek(), runtime_error); // Должен быть пустым
}

// Тест корректных операций со стеком
TEST(StackSafe, ValidOperations) {
    Stack stack;
    stack.push("test");
    EXPECT_EQ(stack.peek(), "test"); // Проверяем добавление
    stack.pop();                     // Удаляем

    // Проверяем что pop на пустом стеке не падает
    testing::internal::CaptureStdout();
    stack.pop(); // Второй pop на пустом стеке
    std::string output = testing::internal::GetCapturedStdout();
    SUCCEED(); // Главное - не упало
}

// Тест EatBurger на пустом стеке
TEST(StackSafe, EatBurgerEmpty) {
    Stack stack;
    stack.EatBurger(); // Должен безопасно обработать пустой стек
    SUCCEED();         // Не должно быть падения
}

// Тест вывода пустого стека
TEST(StackCoverage, PrintEmptyStack) {
    Stack stack;
    testing::internal::CaptureStdout();
    stack.print(); // Печать пустого стека
    std::string output = testing::internal::GetCapturedStdout();
    // Проверяем что вывод либо пустой, либо содержит только перевод строки
    EXPECT_TRUE(output.empty() || output == "\n" || output == "\r\n");
}

// Тест вывода непустого стека
TEST(StackCoverage, PrintNonEmptyStack) {
    Stack stack;
    stack.push("Булочка"); // Нижний элемент
    stack.push("Котлета"); // Средний элемент
    stack.push("Сыр");     // Верхний элемент

    testing::internal::CaptureStdout();
    stack.print(); // Печать стека с элементами
    std::string output = testing::internal::GetCapturedStdout();

    // Проверяем что все элементы присутствуют в выводе
    EXPECT_NE(output.find("Сыр"), std::string::npos);     // Верхний
    EXPECT_NE(output.find("Котлета"), std::string::npos); // Средний
    EXPECT_NE(output.find("Булочка"), std::string::npos); // Нижний
}