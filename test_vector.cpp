#include "translator.h"
#include <gtest/gtest.h>

TEST(Vector, DefaultConstructorIsEmpty) {
    Vector<int> v;
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(0, v.size());
    EXPECT_GE(v.capacity(), 0);
}

TEST(Vector, PushBackIncreasesSize) {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    EXPECT_EQ(3, v.size());
    EXPECT_FALSE(v.empty());
    EXPECT_EQ(10, v[0]);
    EXPECT_EQ(20, v[1]);
    EXPECT_EQ(30, v[2]);
}

TEST(Vector, PopBackDecreasesSize) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    v.pop_back();
    EXPECT_EQ(2, v.size());
    EXPECT_EQ(2, v.back());

    v.pop_back();
    EXPECT_EQ(1, v.size());
    EXPECT_EQ(1, v.back());
}

TEST(Vector, PopBackOnEmptyThrows) {
    Vector<int> v;
    EXPECT_THROW(v.pop_back(), std::out_of_range);
}

TEST(Vector, BackOnEmptyThrows) {
    Vector<int> v;
    EXPECT_THROW(v.back(), std::out_of_range);
}

TEST(Vector, AtChecksBounds) {
    Vector<int> v;
    v.push_back(42);
    EXPECT_EQ(42, v.at(0));
    EXPECT_THROW(v.at(1), std::out_of_range);
    EXPECT_THROW(v.at(100), std::out_of_range);
}

TEST(Vector, OperatorBracketDoesNotCheckBounds) {
    Vector<int> v;
    v.push_back(5);
    EXPECT_EQ(5, v[0]);
}

TEST(Vector, ClearMakesEmpty) {
    Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.clear();
    EXPECT_TRUE(v.empty());
    EXPECT_EQ(0, v.size());
}

TEST(Vector, ResizeWorks) {
    Vector<int> v;
    v.resize(5, 7);
    EXPECT_EQ(5, v.size());
    for (size_t i = 0; i < 5; ++i) {
        EXPECT_EQ(7, v[i]);
    }
}

TEST(Vector, CopyConstructorWorks) {
    Vector<int> a;
    a.push_back(10);
    a.push_back(20);

    Vector<int> b(a);
    EXPECT_EQ(2, b.size());
    EXPECT_EQ(10, b[0]);
    EXPECT_EQ(20, b[1]);

    b[0] = 99;
    EXPECT_EQ(10, a[0]); 
}

TEST(Vector, AssignmentWorks) {
    Vector<int> a;
    a.push_back(1);
    a.push_back(2);

    Vector<int> b;
    b = a;

    EXPECT_EQ(2, b.size());
    EXPECT_EQ(1, b[0]);
    EXPECT_EQ(2, b[1]);
}

TEST(Vector, ManyPushBacks) {
    Vector<int> v;
    for (int i = 0; i < 1000; ++i) {
        v.push_back(i);
    }
    EXPECT_EQ(1000, v.size());
    EXPECT_EQ(999, v.back());
    EXPECT_EQ(0, v[0]);
}