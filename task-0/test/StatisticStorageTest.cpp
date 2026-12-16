#include <gtest/gtest.h>
#include <list>
#include <string>

#include "StatisticStorage.h"

using std::list;
using std::string;

TEST(StatisticStorageTest, EmptyStorage) {
    StatisticStorage storage;
    EXPECT_EQ(0, storage.getCount("word"));
    EXPECT_DOUBLE_EQ(0.0, storage.getPercent("word"));
    EXPECT_TRUE(storage.getSortedStatistics().empty());
}

TEST(StatisticStorageTest, CountsWordsCorrectly) {
    StatisticStorage storage;
    storage.addWords({"apple", "banana", "apple", "cherry", "apple"});

    EXPECT_EQ(3, storage.getCount("apple"));
    EXPECT_EQ(1, storage.getCount("banana"));
    EXPECT_EQ(1, storage.getCount("cherry"));
    EXPECT_EQ(0, storage.getCount("unknown"));
}

TEST(StatisticStorageTest, AccumulatesMultipleLines) {
    StatisticStorage storage;
    storage.addWords({"hello", "world"});
    storage.addWords({"hello", "cpp"});

    EXPECT_EQ(2, storage.getCount("hello"));
    EXPECT_EQ(1, storage.getCount("world"));
    EXPECT_EQ(1, storage.getCount("cpp"));
}

TEST(StatisticStorageTest, CalculatesPercentages) {
    StatisticStorage storage;
    storage.addWords({"a", "b", "a", "c"});

    EXPECT_DOUBLE_EQ(50.0, storage.getPercent("a"));
    EXPECT_DOUBLE_EQ(25.0, storage.getPercent("b"));
    EXPECT_DOUBLE_EQ(25.0, storage.getPercent("c"));
    EXPECT_DOUBLE_EQ(0.0, storage.getPercent("missing"));
}

TEST(StatisticStorageTest, SortsByFrequencyDescAndAlphabetAsc) {
    StatisticStorage storage;
    storage.addWords({"banana", "apple", "cherry", "banana", "apple", "date", "date", "date"});

    auto sorted = storage.getSortedStatistics();
    ASSERT_EQ(4, sorted.size());

    auto it = sorted.begin();
    EXPECT_EQ("date", it->first);
    EXPECT_EQ(3, it->second);

    ++it;
    EXPECT_EQ("apple", it->first);
    EXPECT_EQ(2, it->second);

    ++it;
    EXPECT_EQ("banana", it->first);
    EXPECT_EQ(2, it->second);

    ++it;
    EXPECT_EQ("cherry", it->first);
    EXPECT_EQ(1, it->second);
}
