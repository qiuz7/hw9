

    auto current = values.begin();
    ASSERT_TRUE(current != values.end());
    EXPECT_EQ(*current, 20);

    auto previous = current++;
    ASSERT_TRUE(previous != values.end());
    EXPECT_EQ(*previous, 20);
    ASSERT_TRUE(current != values.end());
    EXPECT_EQ(*current, 10);

    auto& advanced = ++current;
    EXPECT_EQ(&advanced, &current);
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