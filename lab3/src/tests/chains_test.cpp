
#include "chains.h"
#include <gtest/gtest.h>

using namespace std;

TEST(ChainsHashTableTest, PutContains) {
    Set<string> table(5);
    string key = "apple";
    table.put(key);
    EXPECT_TRUE(table.contains(key));
}

TEST(ChainsHashTableTest, Duplicates) {
    Set<string> table(5);
    string key = "apple";
    table.put(key);
    table.put(key);
    EXPECT_EQ(table.count, 1);
}

TEST(ChainsHashTableTest, Remove) {
    Set<string> table(5);
    string key = "apple";
    table.put(key);
    EXPECT_TRUE(table.del(key));
    EXPECT_FALSE(table.contains(key));
    EXPECT_EQ(table.count, 0);
}

TEST(ChainsHashTableTest, MultipleElements) {
    Set<string> table(5);
    table.put("apple");
    table.put("banana");
    table.put("orange");
    EXPECT_EQ(table.count, 3);
    EXPECT_TRUE(table.contains("apple"));
    EXPECT_TRUE(table.contains("banana"));
    EXPECT_TRUE(table.contains("orange"));
}

TEST(ChainsHashTableTest, Resize) {
    Set<string> table(3);
    table.put("a");
    table.put("b");
    table.put("c");
    EXPECT_GT(table.size, 3);
    EXPECT_TRUE(table.contains("a"));
    EXPECT_TRUE(table.contains("b"));
    EXPECT_TRUE(table.contains("c"));
}

TEST(ChainsHashTableTest, SerializeDeserialize) {
    Set<string> s(5);
    s.put("apple");
    s.put("banana");
    s.put("orange");

    int sz = 0;
    char* data = serializeSet(s, sz);
    ASSERT_NE(data, nullptr);
    EXPECT_GT(sz, 0);

    Set<string> s2;
    deserializeSet(s2, data, sz);
    delete[] data;

    EXPECT_EQ(s2.count, 3);
    EXPECT_TRUE(s2.contains("apple"));
    EXPECT_TRUE(s2.contains("banana"));
    EXPECT_TRUE(s2.contains("orange"));
}

TEST(ChainsHashTableExtra, EmptyBehaviors) {
    Set<string> s;
    EXPECT_FALSE(s.contains("nope"));
    EXPECT_FALSE(s.del("nope"));
    EXPECT_EQ(s.count, 0);
}

TEST(ChainsHashTableExtra, CollisionsInSingleBucket) {
    Set<string> s(1);
    s.put("a");
    s.put("b");
    s.put("c");
    EXPECT_EQ(s.count, 3);
    EXPECT_TRUE(s.contains("a"));
    EXPECT_TRUE(s.contains("b"));
    EXPECT_TRUE(s.contains("c"));
}

TEST(ChainsHashTableExtra, SerializeDeserializeEmpty) {
    Set<string> s;
    int sz = 0;
    char* data = serializeSet(s, sz);
    EXPECT_EQ(data, nullptr);
    EXPECT_EQ(sz, 0);

    Set<string> s2;
    deserializeSet(s2, data, sz);
    EXPECT_EQ(s2.count, 0);
}

TEST(ChainsHashTableExtra, PrintAndResizeSmall) {
    Set<string> s(2);
    s.put("one");
    s.put("two");
    s.put("three");
    s.print();
    EXPECT_EQ(s.count, 3);
}

TEST(ChainsHashTableExtra, StressTestWithCollisions) {
    Set<string> s(2);
    for (int i = 0; i < 100; i++) {
        s.put(to_string(i % 3));
    }
    EXPECT_EQ(s.count, 3);
    EXPECT_GT(s.size, 2);
    for (int i = 0; i < 3; i++) {
        EXPECT_TRUE(s.contains(to_string(i)));
    }
}

TEST(ChainsHashTableExtra, CorruptedSerialization) {
    Set<string> s(5);
    s.put("test");

    int sz = 0;
    char* data = serializeSet(s, sz);
    ASSERT_NE(data, nullptr);

    *reinterpret_cast<int*>(data) = -1;

    Set<string> s2;
    deserializeSet(s2, data, sz);
    delete[] data;

    EXPECT_EQ(s2.count, 0);
    EXPECT_EQ(s2.size, 0);
}

TEST(ChainsHashTableExtra, EmptyBucketResize) {
    Set<string> s(1);
    s.put("key1");
    s.del("key1");
    s.resize(4);
    EXPECT_EQ(s.count, 0);
    EXPECT_EQ(s.size, 4);
}

TEST(ChainsHashTableExtra, InvalidSerializationData) {
    Set<string> s(5);
    s.put("test1");
    s.put("test2");

    int sz = 0;
    char* data = serializeSet(s, sz);
    EXPECT_NE(data, nullptr);
    EXPECT_GT(sz, 0);

    Set<string> s2;
    deserializeSet(s2, data, sizeof(int) - 1);
    EXPECT_EQ(s2.count, 0);
    EXPECT_EQ(s2.buckets, nullptr);

    char* corruptData = new char[sz];
    memcpy(corruptData, data, sz);
    *reinterpret_cast<int*>(corruptData + sizeof(int)) = -1;
    Set<string> s3;
    deserializeSet(s3, corruptData, sz);
    EXPECT_EQ(s3.count, 0);
    EXPECT_EQ(s3.buckets, nullptr);

    *reinterpret_cast<int*>(corruptData + sizeof(int)) = sz * 2;
    Set<string> s4;
    deserializeSet(s4, corruptData, sz);
    EXPECT_EQ(s4.count, 0);
    EXPECT_EQ(s4.buckets, nullptr);

    delete[] data;
    delete[] corruptData;
}

TEST(SetJSON, BasicSerialization) {
    json test_json = {{"sets", {{"testSet", {{"elements", {"item1", "item2", "item3"}}}}}}};

    Set<string> set("testSet", test_json);

    EXPECT_TRUE(set.contains("item1"));
    EXPECT_TRUE(set.contains("item2"));
    EXPECT_TRUE(set.contains("item3"));
    EXPECT_FALSE(set.contains("item4"));

    json output;
    set.setToJSON("testSet", output);

    EXPECT_TRUE(output.contains("sets"));
    EXPECT_TRUE(output["sets"].contains("testSet"));

    bool found1 = false, found2 = false, found3 = false;
    for (auto& elem : output["sets"]["testSet"]["elements"]) {
        if (elem == "item1")
            found1 = true;
        if (elem == "item2")
            found2 = true;
        if (elem == "item3")
            found3 = true;
    }

    EXPECT_TRUE(found1);
    EXPECT_TRUE(found2);
    EXPECT_TRUE(found3);
}

TEST(SetJSON, DuplicateHandling) {
    json dup_json = {{"sets", {{"dupSet", {{"elements", {"a", "b", "a", "c", "b"}}}}}}};

    Set<string> set("dupSet", dup_json);

    json output;
    set.setToJSON("dupSet", output);

    int count_a = 0, count_b = 0, count_c = 0;
    for (auto& elem : output["sets"]["dupSet"]["elements"]) {
        if (elem == "a")
            count_a++;
        if (elem == "b")
            count_b++;
        if (elem == "c")
            count_c++;
    }

    EXPECT_EQ(count_a, 1);
    EXPECT_EQ(count_b, 1);
    EXPECT_EQ(count_c, 1);
}

TEST(SetJSON, EmptySet) {
    json empty_json;
    Set<string> set("nonExistent", empty_json);

    EXPECT_FALSE(set.contains("anything"));
}

TEST(SetJSON, LargeSet) {
    const int LARGE_SIZE = 50;
    json large_json;

    large_json["sets"]["largeSet"]["elements"] = json::array();
    for (int i = 0; i < LARGE_SIZE; ++i) {
        large_json["sets"]["largeSet"]["elements"].push_back("set_elem_" + std::to_string(i));
    }

    Set<string> set("largeSet", large_json);

    json output;
    set.setToJSON("largeSet", output);

    EXPECT_GE(output["sets"]["largeSet"]["elements"].size(), LARGE_SIZE);
}