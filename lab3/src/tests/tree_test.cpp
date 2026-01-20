#include "array.h"
#include "tree.h"
#include <gtest/gtest.h>

TEST(RBTree, Constructor) {
    RBTree tree;
    EXPECT_EQ(tree.GetTreeSize(), 0);
}

// Тест имитирует ситуацию восстановления после удаления, когда «брат» (w) отсутствует,
// а удаляемый узел — левый потомок. Дерево не должно упасть, размер остаётся прежним.
TEST(RBTree, FixDelete_W_Null_LeftCase) {
    RBTree tree;
    tree.InsertValue(20);
    tree.InsertValue(10);

    tree.TestSetColor(
        10,
        Color::Black); // Принудительно делаем узел чёрным, чтобы смоделировать «двойную чёрноту»

    TNode* x = tree.GetNodePtr(10); // x — узел, заменяющий удалённый (здесь он же сам для теста)
    ASSERT_NE(x, nullptr);
    tree.TestFixDelete(x); // Вручную вызываем логику восстановления после удаления
    EXPECT_EQ(tree.GetTreeSize(), 2);
}

// Симметричный случай: «брат» отсутствует, удаляемый узел — правый потомок.
TEST(RBTree, FixDelete_W_Null_RightCase) {
    RBTree tree;
    tree.InsertValue(20);
    tree.InsertValue(30);

    tree.TestSetColor(30, Color::Black);

    TNode* x = tree.GetNodePtr(30);
    ASSERT_NE(x, nullptr);
    tree.TestFixDelete(x);
    EXPECT_EQ(tree.GetTreeSize(), 2);
}

// Тест: если «брат» w красный, то после восстановления он должен стать чёрным.
TEST(RBTree, FixDelete_W_Red_Becomes_Black) {
    RBTree tree;
    tree.InsertValue(20);
    tree.InsertValue(10);
    tree.InsertValue(30);

    tree.TestSetColor(10, Color::Black);
    tree.TestSetColor(30, Color::Red); // «Брат» w (30) — красный

    TNode* x = tree.GetNodePtr(10);
    TNode* w = tree.GetNodePtr(30);
    ASSERT_NE(x, nullptr);
    ASSERT_NE(w, nullptr);

    tree.TestFixDelete(x);

    EXPECT_EQ(w->color, Color::Black); // После восстановления красный «брат» становится чёрным
}

// Случай: оба потомка «брата» w чёрные → w становится красным («двойная чёрнота» поднимается вверх)
TEST(RBTree, FixDelete_W_BothChildrenBlack_SetsSiblingRed) {
    RBTree tree;
    tree.InsertValue(20);
    tree.InsertValue(10);
    tree.InsertValue(30);

    tree.TestSetColor(30, Color::Black);
    tree.TestSetColor(10, Color::Black);

    TNode* x = tree.GetNodePtr(10);
    TNode* w = tree.GetNodePtr(30);
    ASSERT_NE(x, nullptr);
    ASSERT_NE(w, nullptr);

    tree.TestFixDelete(x);

    EXPECT_EQ(w->color, Color::Red); // w становится красным в этом случае удаления из КЧ-дерева
}

// Левый потомок «брата» красный → выполняется внутренний поворот (вправо вокруг w)
TEST(RBTree, FixDelete_W_RightBlack_LeftRed_TriggersInnerRotation) {
    RBTree tree;
    tree.InsertValue(20);
    tree.InsertValue(10);
    tree.InsertValue(30);
    tree.InsertValue(25); // левый потомок «брата» (30)

    tree.TestSetColor(10, Color::Black);
    tree.TestSetColor(30, Color::Black);
    tree.TestSetColor(25, Color::Red); // левый потомок w — красный

    TNode* x = tree.GetNodePtr(10);
    TNode* wLeft = tree.GetNodePtr(25);
    ASSERT_NE(x, nullptr);
    ASSERT_NE(wLeft, nullptr);

    tree.TestFixDelete(x);

    // После поворота и перекраски бывший левый потомок (25) становится чёрным
    EXPECT_EQ(wLeft->color, Color::Black);
}

// Симметричный случай на правой стороне: правый потомок «брата» красный → внутренний поворот
// (влево)
TEST(RBTree, FixDelete_Symmetric_RightSideInnerRotation) {
    RBTree tree;
    tree.InsertValue(20);
    tree.InsertValue(30);
    tree.InsertValue(10);
    tree.InsertValue(15); // правый потомок «брата» (10)

    tree.TestSetColor(30, Color::Black);
    tree.TestSetColor(10, Color::Black);
    tree.TestSetColor(15, Color::Red); // правый потомок w — красный

    TNode* x = tree.GetNodePtr(30);
    TNode* wRight = tree.GetNodePtr(15);
    ASSERT_NE(x, nullptr);
    ASSERT_NE(wRight, nullptr);

    tree.TestFixDelete(x);

    EXPECT_EQ(wRight->color, Color::Black);
}

// Проверка безопасности: вызов FixDelete с nullptr не должен приводить к падению
TEST(RBTree, TestFixDelete_NullInput_NoCrash) {
    RBTree tree;
    tree.TestFixDelete(nullptr); // Должен безопасно завершиться
    SUCCEED();
}

// Тест деструктора — просто убедиться, что при удалении объекта после вставок не происходит сбоя
TEST(RBTree, DestructorBasic) {
    RBTree tree;
    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);
}

TEST(RBTree, InsertValue) {
    RBTree tree;

    tree.InsertValue(10);
    EXPECT_EQ(tree.GetTreeSize(), 1);
    EXPECT_TRUE(tree.IsFind(10));

    tree.InsertValue(5);
    EXPECT_EQ(tree.GetTreeSize(), 2);
    EXPECT_TRUE(tree.IsFind(5));

    tree.InsertValue(15);
    EXPECT_EQ(tree.GetTreeSize(), 3);
    EXPECT_TRUE(tree.IsFind(15));
}

TEST(RBTree, DeleteValueSimple) {
    RBTree tree;

    tree.DeleteValue(10); // Удаление несуществующего узла → без изменений
    EXPECT_EQ(tree.GetTreeSize(), 0);

    tree.InsertValue(10);
    tree.DeleteValue(10);
    EXPECT_EQ(tree.GetTreeSize(), 0);
    EXPECT_FALSE(tree.IsFind(10));

    tree.InsertValue(20);
    tree.DeleteValue(30); // Удаление несуществующего → размер не меняется
    EXPECT_EQ(tree.GetTreeSize(), 1);
    EXPECT_TRUE(tree.IsFind(20));
}

TEST(RBTree, DeleteValueBasic) {
    RBTree tree;

    tree.InsertValue(50);
    tree.InsertValue(25);
    tree.InsertValue(75);

    int initialSize = tree.GetTreeSize();

    tree.DeleteValue(25);
    EXPECT_EQ(tree.GetTreeSize(), initialSize - 1);
    EXPECT_FALSE(tree.IsFind(25));
    EXPECT_TRUE(tree.IsFind(50));
    EXPECT_TRUE(tree.IsFind(75));

    tree.DeleteValue(75);
    EXPECT_EQ(tree.GetTreeSize(), initialSize - 2);
    EXPECT_FALSE(tree.IsFind(75));
    EXPECT_TRUE(tree.IsFind(50));
}

TEST(RBTree, IsFind) {
    RBTree tree;

    EXPECT_FALSE(tree.IsFind(10));

    tree.InsertValue(10);
    EXPECT_TRUE(tree.IsFind(10));
    EXPECT_FALSE(tree.IsFind(5));

    tree.InsertValue(5);
    tree.InsertValue(15);
    EXPECT_TRUE(tree.IsFind(5));
    EXPECT_TRUE(tree.IsFind(15));
    EXPECT_FALSE(tree.IsFind(20));

    tree.DeleteValue(5);
    EXPECT_FALSE(tree.IsFind(5));
}

TEST(RBTree, MergeTrees) {
    RBTree tree1;
    tree1.InsertValue(10);
    tree1.InsertValue(5);
    tree1.InsertValue(15);

    RBTree tree2;
    tree2.InsertValue(20);
    tree2.InsertValue(25);
    tree2.InsertValue(18);

    tree1.MergeTrees(tree2); // Все значения из tree2 вставляются в tree1

    EXPECT_TRUE(tree1.IsFind(10));
    EXPECT_TRUE(tree1.IsFind(5));
    EXPECT_TRUE(tree1.IsFind(15));
    EXPECT_TRUE(tree1.IsFind(20));
    EXPECT_TRUE(tree1.IsFind(25));
    EXPECT_TRUE(tree1.IsFind(18));
}

// Просто проверяем, что методы обхода не падают (вывод не проверяется)
TEST(RBTree, TraversalOrders) {
    RBTree tree;

    tree.PreoderPrint();
    tree.InorderPrint();
    tree.PostorderPrint();

    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);

    tree.PreoderPrint();
    tree.InorderPrint();
    tree.PostorderPrint();
}

// Проверка печати дерева по уровням (в ширину) — не должно падать
TEST(RBTree, PrintWidth) {
    RBTree tree;
    tree.PrintWidth();
    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);
    tree.PrintWidth();
}

// Красивая печать для отладки; просто проверяем отсутствие сбоев
TEST(RBTree, PrintTreePretty) {
    RBTree tree;
    tree.PrintTreePretty();
    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);
    tree.PrintTreePretty();
}

// Базовое тестирование сериализации/десериализации
TEST(RBTree, SerializeDeserializeSimple) {
    RBTree tree1;
    int size1;
    char* data1 = tree1.serializeTree(size1); // Сериализация пустого дерева
    EXPECT_NE(data1, nullptr);

    RBTree tree2;
    tree2.deserializeTree(data1, size1);
    EXPECT_EQ(tree2.GetTreeSize(), 0);
    delete[] data1;

    RBTree tree3;
    tree3.InsertValue(42);
    int size3;
    char* data3 = tree3.serializeTree(size3);

    RBTree tree4;
    tree4.deserializeTree(data3, size3);
    EXPECT_EQ(tree4.GetTreeSize(), 1);
    EXPECT_TRUE(tree4.IsFind(42));
    delete[] data3;
}

// Сериализация и восстановление сложного дерева
TEST(RBTree, SerializeDeserializeComplex) {
    RBTree tree5;
    tree5.InsertValue(50);
    tree5.InsertValue(25);
    tree5.InsertValue(75);
    tree5.InsertValue(10);
    tree5.InsertValue(30);

    int originalSize = tree5.GetTreeSize();
    int size5;
    char* data5 = tree5.serializeTree(size5); // Пользовательская бинарная сериализация

    RBTree tree6;
    tree6.deserializeTree(data5, size5);
    EXPECT_EQ(tree6.GetTreeSize(), originalSize);
    EXPECT_TRUE(tree6.IsFind(50));
    EXPECT_TRUE(tree6.IsFind(25));
    EXPECT_TRUE(tree6.IsFind(75));
    EXPECT_TRUE(tree6.IsFind(10));
    EXPECT_TRUE(tree6.IsFind(30));

    delete[] data5;
}

// Тест десериализации с повреждёнными или нулевыми данными — не должно падать
TEST(RBTree, SerializeDeserializeEdgeCases) {
    char corruptedData[] = {0x01}; // Некорректные данные
    RBTree tree7;
    tree7.deserializeTree(corruptedData, sizeof(corruptedData));
    EXPECT_EQ(tree7.GetTreeSize(), 0);

    RBTree tree8;
    tree8.deserializeTree(nullptr, 0); // Нулевой указатель
    EXPECT_EQ(tree8.GetTreeSize(), 0);
}

TEST(RBTree, GetTreeSize) {
    RBTree tree;

    EXPECT_EQ(tree.GetTreeSize(), 0);

    tree.InsertValue(10);
    EXPECT_EQ(tree.GetTreeSize(), 1);

    tree.InsertValue(5);
    tree.InsertValue(15);
    EXPECT_EQ(tree.GetTreeSize(), 3);

    tree.DeleteValue(5);
    EXPECT_EQ(tree.GetTreeSize(), 2);

    tree.DeleteValue(10);
    tree.DeleteValue(15);
    EXPECT_EQ(tree.GetTreeSize(), 0);
}

// Используем пользовательский Array для множественной вставки
TEST(RBTree, RBTreePropertiesSimple) {
    RBTree tree;

    Array<int> values;
    values.addToEnd(10);
    values.addToEnd(5);
    values.addToEnd(15);
    values.addToEnd(3);
    values.addToEnd(7);

    for (size_t i = 0; i < values.len; i++) {
        tree.InsertValue(values.head[i]);
    }

    EXPECT_EQ(tree.GetTreeSize(), static_cast<int>(values.len));

    for (size_t i = 0; i < values.len; i++) {
        EXPECT_TRUE(tree.IsFind(values.head[i]));
    }
}

// Вставка по возрастанию — проверяет работу поворотов при сильном перекосе
TEST(RBTree, OrderedInsert) {
    RBTree tree;

    for (int i = 1; i <= 5; ++i)
        tree.InsertValue(i);

    EXPECT_EQ(tree.GetTreeSize(), 5);
    for (int i = 1; i <= 5; ++i)
        EXPECT_TRUE(tree.IsFind(i));
}

TEST(RBTree, FindMethodSafe) {
    RBTree tree;
    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);

    EXPECT_TRUE(tree.IsFind(10));
    EXPECT_TRUE(tree.IsFind(5));
    EXPECT_TRUE(tree.IsFind(15));
    EXPECT_FALSE(tree.IsFind(20));

    tree.DeleteValue(5);
    EXPECT_FALSE(tree.IsFind(5));
}

// Проверка, что последовательная вставка по возрастанию/убыванию не ломает дерево
TEST(RBTree, RotateScenariosSafe) {
    RBTree tree;
    tree.InsertValue(10);
    tree.InsertValue(20);
    tree.InsertValue(30);
    EXPECT_EQ(tree.GetTreeSize(), 3);

    RBTree tree2;
    tree2.InsertValue(30);
    tree2.InsertValue(20);
    tree2.InsertValue(10);
    EXPECT_EQ(tree2.GetTreeSize(), 3);
}

// Общий стресс-тест для цветовых инвариантов (явно не проверяются, но дерево должно оставаться
// корректным)
TEST(RBTree, ColorScenariosSafe) {
    RBTree tree;
    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);
    tree.InsertValue(3);
    tree.InsertValue(7);

    EXPECT_EQ(tree.GetTreeSize(), 5);
    EXPECT_TRUE(tree.IsFind(10));
    EXPECT_TRUE(tree.IsFind(5));
    EXPECT_TRUE(tree.IsFind(15));
    EXPECT_TRUE(tree.IsFind(3));
    EXPECT_TRUE(tree.IsFind(7));
}

TEST(RBTree, EdgeCaseDeletionsSafe) {
    RBTree tree;
    tree.InsertValue(50);
    tree.DeleteValue(50);
    EXPECT_EQ(tree.GetTreeSize(), 0);
    EXPECT_FALSE(tree.IsFind(50));

    tree.InsertValue(50);
    tree.InsertValue(25);
    tree.DeleteValue(50);
    EXPECT_EQ(tree.GetTreeSize(), 1);
    EXPECT_FALSE(tree.IsFind(50));
    EXPECT_TRUE(tree.IsFind(25));
}

TEST(RBTree, SerializationEdgeCasesSafe) {
    RBTree tree;
    tree.InsertValue(50);
    tree.InsertValue(25);
    tree.InsertValue(75);

    int size;
    char* data = tree.serializeTree(size);
    EXPECT_NE(data, nullptr);
    EXPECT_GT(size, 0);

    RBTree tree2;
    tree2.deserializeTree(data, size);
    EXPECT_EQ(tree2.GetTreeSize(), tree.GetTreeSize());
    EXPECT_TRUE(tree2.IsFind(50));
    EXPECT_TRUE(tree2.IsFind(25));
    EXPECT_TRUE(tree2.IsFind(75));

    delete[] data;
}

TEST(RBTree, ComplexScenariosSafe) {
    RBTree tree;

    Array<int> values;
    values.addToEnd(41);
    values.addToEnd(38);
    values.addToEnd(31);
    values.addToEnd(19);
    values.addToEnd(8);

    for (size_t i = 0; i < values.len; i++)
        tree.InsertValue(values.head[i]);

    for (int v : {8, 19}) {
        if (tree.IsFind(v))
            tree.DeleteValue(v);
    }

    EXPECT_EQ(tree.GetTreeSize(), 3);
    EXPECT_TRUE(tree.IsFind(41));
    EXPECT_TRUE(tree.IsFind(38));
    EXPECT_TRUE(tree.IsFind(31));
}

// Убедиться, что восстановление после вставки (повороты + перекраска) не нарушает работу поиска
TEST(RBTree, FixInsertScenarios) {
    RBTree tree;
    tree.InsertValue(10);
    tree.InsertValue(5);
    tree.InsertValue(15);
    tree.InsertValue(3);

    EXPECT_EQ(tree.GetTreeSize(), 4);
    EXPECT_TRUE(tree.IsFind(10));
    EXPECT_TRUE(tree.IsFind(5));
    EXPECT_TRUE(tree.IsFind(15));
    EXPECT_TRUE(tree.IsFind(3));
}

// Удаление корня с двумя детьми — использует логику поиска inorder-преемника
TEST(RBTree, MinValueNodeScenarios) {
    RBTree tree;
    tree.InsertValue(50);
    tree.InsertValue(25);
    tree.InsertValue(75);
    tree.InsertValue(10);
    tree.InsertValue(30);
    tree.InsertValue(60);
    tree.InsertValue(90);

    tree.DeleteValue(50); // Удаление корня → замена на inorder-преемника

    EXPECT_FALSE(tree.IsFind(50));
    EXPECT_EQ(tree.GetTreeSize(), 6);
}

// Конструктор на основе JSON: загружает дерево из JSON-структуры
TEST(RBTreeJSON, BasicSerialization) {
    json test_json = {{"trees", {{"testTree", {{"elements", {10, 20, 30, 15, 25}}}}}}};

    RBTree tree("testTree", test_json); // Конструктор парсит JSON и вставляет элементы

    EXPECT_TRUE(tree.IsFind(10));
    EXPECT_TRUE(tree.IsFind(20));
    EXPECT_TRUE(tree.IsFind(30));
    EXPECT_TRUE(tree.IsFind(15));
    EXPECT_TRUE(tree.IsFind(25));
    EXPECT_FALSE(tree.IsFind(100));

    json output;
    tree.treeToJSON("testTree", output); // Сериализует дерево обратно в JSON

    EXPECT_EQ(output["trees"]["testTree"]["elements"].size(), 5);

    bool found10 = false, found20 = false, found30 = false, found15 = false, found25 = false;
    for (auto& elem : output["trees"]["testTree"]["elements"]) {
        if (elem == 10)
            found10 = true;
        if (elem == 20)
            found20 = true;
        if (elem == 30)
            found30 = true;
        if (elem == 15)
            found15 = true;
        if (elem == 25)
            found25 = true;
    }

    EXPECT_TRUE(found10);
    EXPECT_TRUE(found20);
    EXPECT_TRUE(found30);
    EXPECT_TRUE(found15);
    EXPECT_TRUE(found25);
}

// Загрузка сбалансированного дерева из JSON
TEST(RBTreeJSON, BalancedStructure) {
    json tree_json = {{"trees", {{"balancedTree", {{"elements", {50, 25, 75, 10, 35, 60, 90}}}}}}};

    RBTree tree("balancedTree", tree_json);

    EXPECT_GT(tree.GetTreeSize(), 0);
    EXPECT_TRUE(tree.IsFind(50));
    EXPECT_TRUE(tree.IsFind(25));
    EXPECT_TRUE(tree.IsFind(75));
    EXPECT_TRUE(tree.IsFind(10));
    EXPECT_TRUE(tree.IsFind(35));
    EXPECT_TRUE(tree.IsFind(60));
    EXPECT_TRUE(tree.IsFind(90));
}

// JSON не содержит нужного ключа → дерево остаётся пустым
TEST(RBTreeJSON, EmptyTree) {
    json empty_json;
    RBTree tree("nonExistent", empty_json); // Ключ "nonExistent" отсутствует в JSON

    EXPECT_FALSE(tree.IsFind(1));
    EXPECT_EQ(tree.GetTreeSize(), 0);
}

// Тест JSON round-trip после удаления узла
TEST(RBTreeJSON, DeleteOperations) {
    RBTree tree;
    tree.InsertValue(10);
    tree.InsertValue(20);
    tree.InsertValue(30);

    EXPECT_TRUE(tree.IsFind(20));
    tree.DeleteValue(20);
    EXPECT_FALSE(tree.IsFind(20));

    json output;
    tree.treeToJSON("testTree", output);

    bool found10 = false, found20 = false, found30 = false;
    for (auto& elem : output["trees"]["testTree"]["elements"]) {
        if (elem == 10)
            found10 = true;
        if (elem == 20)
            found20 = true;
        if (elem == 30)
            found30 = true;
    }

    EXPECT_TRUE(found10);
    EXPECT_FALSE(found20);
    EXPECT_TRUE(found30);
}