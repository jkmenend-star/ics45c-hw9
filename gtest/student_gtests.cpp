// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for SetList. It is graded: the autograder runs it against a correct
// SetList and against several with one bug each. A test is worth something only when it passes
// on the correct SetList and fails on a broken one, so a test that always fails (or that tests
// nothing) earns nothing.
//
// Two examples are given. Add tests of your own for contains, for inserting a value twice, for
// what insert returns, for iterating, and for a SetList of something other than int.
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <iterator>
#include <string>
#include <vector>

#include "set_list.hpp"

TEST(SetListTests, NewSetContainsNothing) {
    SetList<int> s;
    EXPECT_FALSE(s.contains(1));
}

TEST(SetListTests, InsertedValuesAreFound) {
    SetList<int> s;
    s.insert(4);
    EXPECT_TRUE(s.contains(4));
}

// ADD YOUR TESTS HERE:

TEST(SetListTests, ContainsPresentAndAbsent) {
    SetList<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    // first middle and last node
    EXPECT_TRUE(s.contains(1));
    EXPECT_TRUE(s.contains(2));
    EXPECT_TRUE(s.contains(3));
    EXPECT_FALSE(s.contains(0));
    EXPECT_FALSE(s.contains(4));
}

TEST(SetListTests, InsertTwiceKeepsOne) {
    SetList<int> s;
    s.insert(5);
    s.insert(5);
    EXPECT_TRUE(s.contains(5));
    EXPECT_EQ(std::distance(s.begin(), s.end()), 1);
}

TEST(SetListTests, DuplicateAmongOthers) {
    SetList<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    // duplicate is not at the front
    s.insert(1);
    EXPECT_EQ(std::distance(s.begin(), s.end()), 3);
    EXPECT_EQ(*s.begin(), 3);
}

TEST(SetListTests, InsertReturnsNewValue) {
    SetList<int> s;
    EXPECT_EQ(*s.insert(7), 7);
    EXPECT_EQ(*s.insert(9), 9);
}

TEST(SetListTests, InsertReturnsBegin) {
    SetList<int> s;
    s.insert(1);
    auto it = s.insert(2);
    EXPECT_EQ(it, s.begin());
    EXPECT_NE(it, s.end());
}

TEST(SetListTests, EmptySetIteratesNothing) {
    SetList<int> s;
    EXPECT_EQ(s.begin(), s.end());
    int count = 0;
    for (auto it = s.begin(); it != s.end(); ++it)
        ++count;
    EXPECT_EQ(count, 0);
}

TEST(SetListTests, IteratesNewestFirst) {
    SetList<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    std::vector<int> seen;
    for (int x : s)
        seen.push_back(x);
    EXPECT_EQ(seen, (std::vector<int>{3, 2, 1}));
}

TEST(SetListTests, IteratorIncrement) {
    SetList<int> s;
    s.insert(1);
    s.insert(2);
    auto it = s.begin();
    EXPECT_EQ(*it++, 2);
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(it, s.end());
}

TEST(SetListTests, WriteThroughIterator) {
    SetList<int> s;
    s.insert(1);
    *s.begin() = 8;
    EXPECT_TRUE(s.contains(8));
    EXPECT_FALSE(s.contains(1));
}

TEST(SetListTests, StringSet) {
    SetList<std::string> s;
    s.insert("the");
    s.insert("and");
    s.insert("the");
    EXPECT_TRUE(s.contains("the"));
    EXPECT_TRUE(s.contains("and"));
    EXPECT_FALSE(s.contains("The"));
    EXPECT_FALSE(s.contains(""));
    EXPECT_EQ(std::distance(s.begin(), s.end()), 2);
    // arrow reaches the string
    EXPECT_EQ(s.begin()->size(), 3u);
    EXPECT_EQ(*s.begin(), "and");
}

TEST(SetListTests, RangeConstructor) {
    std::vector<std::string> words{"a", "b", "a", "c"};
    SetList<std::string> s{words};
    EXPECT_TRUE(s.contains("a"));
    EXPECT_TRUE(s.contains("b"));
    EXPECT_TRUE(s.contains("c"));
    EXPECT_FALSE(s.contains("d"));
    EXPECT_EQ(std::distance(s.begin(), s.end()), 3);
    EXPECT_EQ(*s.begin(), "c");
}

