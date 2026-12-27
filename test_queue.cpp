#include "translator.h"
#include <gtest/gtest.h>

TEST(Queue, DefaultIsEmpty) {
    Queue<int> q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(0, q.size());
    EXPECT_GE(q.capacity(), 0);
}

TEST(Queue, PushAndFront) {
    Queue<int> q;
    q.push(10);
    q.push(20);
    q.push(30);

    EXPECT_FALSE(q.empty());
    EXPECT_EQ(3, q.size());
    EXPECT_EQ(10, q.front());
    EXPECT_EQ(30, q.back());
}

TEST(Queue, PopReturnsValueAndRemoves) {
    Queue<int> q;
    q.push(5);
    q.push(15);
    q.push(25);

    EXPECT_EQ(5, q.pop());
    EXPECT_EQ(2, q.size());
    EXPECT_EQ(15, q.front());

    EXPECT_EQ(15, q.pop());
    EXPECT_EQ(25, q.front());

    EXPECT_EQ(25, q.pop());
    EXPECT_TRUE(q.empty());
}

TEST(Queue, PopOnEmptyThrows) {
    Queue<int> q;
    EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(Queue, FrontOnEmptyThrows) {
    Queue<int> q;
    EXPECT_THROW(q.front(), std::out_of_range);
}

TEST(Queue, BackOnEmptyThrows) {
    Queue<int> q;
    EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(Queue, FIFOOrder) {
    Queue<int> q;
    for (int i = 0; i < 100; ++i) {
        q.push(i);
    }

    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(i, q.pop());
    }
    EXPECT_TRUE(q.empty());
}

TEST(Queue, ClearWorks) {
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    q.clear();
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(0, q.size());
}

TEST(Queue, ManyPushesAndPops) {
    Queue<int> q;
    for (int i = 0; i < 500; ++i) {
        q.push(i);
    }
    EXPECT_EQ(500, q.size());

    for (int i = 0; i < 300; ++i) {
        EXPECT_EQ(i, q.pop());
    }
    EXPECT_EQ(200, q.size());
    EXPECT_EQ(300, q.front());
}

TEST(Queue, CircularBehavior) {
    Queue<int> q(4); 

    q.push(1);
    q.push(2);
    q.push(3);
    q.push(4);

    EXPECT_EQ(1, q.pop());
    EXPECT_EQ(2, q.pop());

    q.push(5);
    q.push(6);

    EXPECT_EQ(3, q.front());
    EXPECT_EQ(6, q.back());
    EXPECT_EQ(4, q.size());
}