#include <gtest/gtest.h>

#include <algorithm>
#include <string>
#include <vector>

#include "set_list.hpp"

TEST(StudentSetListTests, ContainsFindsHeadAndOlderValues) {
    SetList<int> values;
    EXPECT_FALSE(values.contains(11));

    values.insert(11);
    values.insert(22);
    values.insert(33);

    EXPECT_TRUE(values.contains(33));
    EXPECT_TRUE(values.contains(22));
    EXPECT_TRUE(values.contains(11));
    EXPECT_FALSE(values.contains(44));
}

TEST(StudentSetListTests, DuplicateInsertionKeepsOnlyOneCopy) {
    SetList<int> values;
    values.insert(10);
    values.insert(20);
    values.insert(10);

    std::vector<int> seen;
    for (int value : values) {
        ASSERT_LT(seen.size(), 2u);
        seen.push_back(value);
    }

    EXPECT_EQ(seen, (std::vector<int>{20, 10}));
}

TEST(StudentSetListTests, NewInsertionReturnsIteratorToNewFront) {
    SetList<int> values;

    auto first = values.insert(8);
    ASSERT_TRUE(first == values.begin());
    ASSERT_TRUE(first != values.end());
    EXPECT_EQ(*first, 8);

    auto second = values.insert(4);
    ASSERT_TRUE(second == values.begin());
    ASSERT_TRUE(second != values.end());
    EXPECT_EQ(*second, 4);
}

TEST(StudentSetListTests, EmptyListHasNoElementsToIterate) {
    SetList<int> values;

    EXPECT_TRUE(values.begin() == values.end());
}

TEST(StudentSetListTests, IteratesFromNewestToOldestAndReachesEnd) {
    SetList<int> values;
    values.insert(30);
    values.insert(10);
    values.insert(20);

    auto current = values.begin();
    ASSERT_TRUE(current != values.end());
    EXPECT_EQ(*current, 20);

    auto previous = current++;
    ASSERT_TRUE(previous != values.end());
    EXPECT_EQ(*previous, 20);

    ASSERT_TRUE(current != values.end());
    EXPECT_EQ(*current, 10);

    ++current;
    ASSERT_TRUE(current != values.end());
    EXPECT_EQ(*current, 30);

    ++current;
    EXPECT_TRUE(current == values.end());
}

TEST(StudentSetListTests, SupportsStringsIncludingAnEmptyString) {
    SetList<std::string> words;
    words.insert("pear");
    words.insert("");
    words.insert("apple");
    words.insert("");

    EXPECT_TRUE(words.contains("apple"));
    EXPECT_TRUE(words.contains(""));
    EXPECT_TRUE(words.contains("pear"));
    EXPECT_FALSE(words.contains("banana"));

    std::vector<std::string> seen;
    for (const std::string& word : words) {
        ASSERT_LT(seen.size(), 3u);
        seen.push_back(word);
    }

    EXPECT_EQ(seen, (std::vector<std::string>{"apple", "", "pear"}));
}

TEST(StudentSetListTests, KeepsOneCopyOfEachInputValue) {
    std::vector<int> input{12, 7, 12, 0, 7, -5, 12};

    auto checkContents = [](auto& values) {
        std::vector<int> seen;
        for (int value : values) {
            ASSERT_LT(seen.size(), 4u);
            seen.push_back(value);
        }

        std::sort(seen.begin(), seen.end());
        EXPECT_EQ(seen, (std::vector<int>{-5, 0, 7, 12}));
    };

    auto checkSetList = [&]<typename Set>() {
        if constexpr (requires { Set(input); }) {
            Set values(input);
            checkContents(values);
        } else {
            Set values;
            for (int value : input) {
                values.insert(value);
            }
            checkContents(values);
        }
    };

    checkSetList.template operator()<SetList<int>>();
}

TEST(StudentSetListTests, InsertingCurrentFrontAgainKeepsOneElement) {
    SetList<int> values;
    values.insert(9);
    values.insert(9);

    auto current = values.begin();
    ASSERT_TRUE(current != values.end());
    EXPECT_EQ(*current, 9);

    ++current;
    EXPECT_TRUE(current == values.end());
}

TEST(StudentSetListTests, IteratorCopiesAdvanceIndependently) {
    SetList<int> values;
    values.insert(10);
    values.insert(20);
    values.insert(30);

    auto first = values.begin();
    auto second = first;
    ASSERT_TRUE(first != values.end());
    EXPECT_TRUE(first == second);

    ++first;
    ASSERT_TRUE(first != values.end());
    ASSERT_TRUE(second != values.end());
    EXPECT_TRUE(first != second);
    EXPECT_EQ(*first, 20);
    EXPECT_EQ(*second, 30);

    ++second;
    EXPECT_TRUE(first == second);
}