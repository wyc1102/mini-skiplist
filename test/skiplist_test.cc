#include "SkipList.hpp"

#include <climits>
#include <random>
#include <unordered_set>
#include <vector>

#include <gtest/gtest.h>

namespace {

TEST(SkipListTest, NewListIsEmpty)
{
    Mini::SkipList<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0);
    EXPECT_FALSE(list.contains(0));
}

TEST(SkipListTest, InsertOneValue)
{
    Mini::SkipList<int> list;

    list.insert(42);

    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 1);
    EXPECT_TRUE(list.contains(42));
    EXPECT_FALSE(list.contains(41));
    EXPECT_FALSE(list.contains(43));
}

TEST(SkipListTest, DuplicateInsertDoesNotChangeSize)
{
    Mini::SkipList<int> list;

    list.insert(7);
    list.insert(7);
    list.insert(7);

    EXPECT_EQ(list.size(), 1);
    EXPECT_TRUE(list.contains(7));
}

TEST(SkipListTest, ContainsValuesInsertedOutOfOrder)
{
    Mini::SkipList<int> list;
    const std::vector<int> values {
        17, -3, 100, 0, INT_MAX, 42, INT_MIN, 8, -100, 55
    };

    for (int value : values) {
        list.insert(value);
    }

    EXPECT_EQ(list.size(), static_cast<int>(values.size()));
    for (int value : values) {
        EXPECT_TRUE(list.contains(value)) << "value: " << value;
    }
    EXPECT_FALSE(list.contains(1));
    EXPECT_FALSE(list.contains(99));
}

TEST(SkipListTest, RemoveExistingValues)
{
    Mini::SkipList<int> list;
    const std::vector<int> values { 10, 20, 30, 40, 50 };

    for (int value : values) {
        list.insert(value);
    }

    EXPECT_TRUE(list.remove(10));
    EXPECT_FALSE(list.contains(10));
    EXPECT_EQ(list.size(), 4);

    EXPECT_TRUE(list.remove(30));
    EXPECT_FALSE(list.contains(30));
    EXPECT_EQ(list.size(), 3);

    EXPECT_TRUE(list.remove(50));
    EXPECT_FALSE(list.contains(50));
    EXPECT_EQ(list.size(), 2);

    EXPECT_TRUE(list.contains(20));
    EXPECT_TRUE(list.contains(40));
}

TEST(SkipListTest, RemoveMissingValueChangesNothing)
{
    Mini::SkipList<int> list;
    list.insert(1);
    list.insert(3);
    list.insert(5);

    EXPECT_FALSE(list.remove(0));
    EXPECT_FALSE(list.remove(2));
    EXPECT_FALSE(list.remove(4));
    EXPECT_FALSE(list.remove(6));
    EXPECT_EQ(list.size(), 3);
    EXPECT_TRUE(list.contains(1));
    EXPECT_TRUE(list.contains(3));
    EXPECT_TRUE(list.contains(5));
}

TEST(SkipListTest, RemovedValueCanBeInsertedAgain)
{
    Mini::SkipList<int> list;

    list.insert(9);
    ASSERT_TRUE(list.remove(9));
    EXPECT_TRUE(list.empty());

    list.insert(9);

    EXPECT_EQ(list.size(), 1);
    EXPECT_TRUE(list.contains(9));
}

TEST(SkipListTest, MatchesReferenceModelUnderRandomOperations)
{
    Mini::SkipList<int> list;
    std::unordered_set<int> reference;
    std::mt19937 generator(20261203);
    std::uniform_int_distribution<int> operation(0, 1);
    std::uniform_int_distribution<int> value_distribution(-100, 100);

    for (int step = 0; step < 2000; ++step) {
        const int value = value_distribution(generator);
        if (operation(generator) == 0) {
            list.insert(value);
            reference.insert(value);
        } else {
            EXPECT_EQ(list.remove(value), reference.erase(value) == 1);
        }
    }

    EXPECT_EQ(list.size(), static_cast<int>(reference.size()));
    EXPECT_EQ(list.empty(), reference.empty());
    for (int value = -110; value <= 110; ++value) {
        EXPECT_EQ(list.contains(value), reference.count(value) == 1)
            << "value: " << value;
    }
}

} // namespace
