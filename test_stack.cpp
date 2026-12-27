#include "translator.h"
#include <gtest/gtest.h>

TEST(Stack, DefaultIsEmpty) {
    Stack<int> s;
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(0, s.size());
}

TEST(Stack, PushAndTop) {
    Stack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);

    EXPECT_FALSE(s.empty());
    EXPECT_EQ(3, s.size());
    EXPECT_EQ(30, s.top());
}

TEST(Stack, PopReturnsValueAndRemoves) {
    Stack<int> s;
    s.push(5);
    s.push(15);

    EXPECT_EQ(15, s.pop());
    EXPECT_EQ(1, s.size());
    EXPECT_EQ(5, s.top());

    EXPECT_EQ(5, s.pop());
    EXPECT_TRUE(s.empty());
}

TEST(Stack, PopOnEmptyThrows) {
    Stack<int> s;
    EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(Stack, TopOnEmptyThrows) {
    Stack<int> s;
    EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(Stack, LIFOOrder) {
    Stack<int> s;
    for (int i = 0; i < 100; ++i) {
        s.push(i);
    }

    for (int i = 99; i >= 0; --i) {
        EXPECT_EQ(i, s.pop());
    }
    EXPECT_TRUE(s.empty());
}

TEST(Stack, ClearWorks) {
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.clear();
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(0, s.size());
}

TEST(Stack, ManyPushes) {
    Stack<int> s;
    for (int i = 0; i < 1000; ++i) {
        s.push(i);
    }
    EXPECT_EQ(1000, s.size());
    EXPECT_EQ(999, s.top());
}