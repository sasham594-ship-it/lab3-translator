#include "translator.h"
#include <gtest/gtest.h>
#include <cmath>

TEST(Translator, SimpleAddition) {
    EXPECT_DOUBLE_EQ(5.0, Translator::calculate("2+3"));
}

TEST(Translator, SimpleSubtraction) {
    EXPECT_DOUBLE_EQ(5.0, Translator::calculate("8-3"));
}

TEST(Translator, SimpleMultiplication) {
    EXPECT_DOUBLE_EQ(12.0, Translator::calculate("3*4"));
}

TEST(Translator, SimpleDivision) {
    EXPECT_DOUBLE_EQ(4.0, Translator::calculate("8/2"));
}

TEST(Translator, Priority) {
    EXPECT_DOUBLE_EQ(14.0, Translator::calculate("2+3*4"));
    EXPECT_DOUBLE_EQ(20.0, Translator::calculate("(2+3)*4"));
}

TEST(Translator, LeftAssociativity) {
    EXPECT_DOUBLE_EQ(2.0, Translator::calculate("16/4/2"));
    EXPECT_DOUBLE_EQ(3.0, Translator::calculate("10-5-2"));
}

TEST(Translator, NestedBrackets) {
    EXPECT_DOUBLE_EQ(11.0, Translator::calculate("2+(3*(4-1))"));
    EXPECT_DOUBLE_EQ(5.0, Translator::calculate("(((2+3)))"));
}

TEST(Translator, UnaryMinus) {
    EXPECT_DOUBLE_EQ(-5.0, Translator::calculate("-5"));
    EXPECT_DOUBLE_EQ(-10.0, Translator::calculate("-(3+7)"));
    EXPECT_DOUBLE_EQ(5.0, Translator::calculate("10+-5"));
}

TEST(Translator, Power) {
    EXPECT_DOUBLE_EQ(8.0, Translator::calculate("2^3"));
    EXPECT_DOUBLE_EQ(81.0, Translator::calculate("3^4"));
}

TEST(Translator, SpacesAreIgnored) {
    EXPECT_DOUBLE_EQ(14.0, Translator::calculate(" 2 + 3 * 4 "));
}

TEST(Translator, DecimalNumbers) {
    EXPECT_DOUBLE_EQ(3.5, Translator::calculate("1.5+2"));
    EXPECT_DOUBLE_EQ(0.5, Translator::calculate("1/2"));
}

TEST(Translator, DivisionByZeroThrows) {
    EXPECT_THROW(Translator::calculate("1/0"), std::domain_error);
    EXPECT_THROW(Translator::calculate("5/(3-3)"), std::domain_error);
}

TEST(Translator, EmptyExpressionThrows) {
    EXPECT_THROW(Translator::calculate(""), std::invalid_argument);
    EXPECT_THROW(Translator::calculate("   "), std::invalid_argument);
}

TEST(Translator, InvalidCharactersThrow) {
    EXPECT_THROW(Translator::calculate("2+a"), std::invalid_argument);
    EXPECT_THROW(Translator::calculate("2&3"), std::invalid_argument);
}

TEST(Translator, DoubleOperatorsThrow) {
    EXPECT_THROW(Translator::calculate("2++3"), std::invalid_argument);
    EXPECT_THROW(Translator::calculate("2**3"), std::invalid_argument);
}

TEST(Translator, UnmatchedBracketsThrow) {
    EXPECT_THROW(Translator::calculate("(2+3"), std::invalid_argument);
    EXPECT_THROW(Translator::calculate("2+3)"), std::invalid_argument);
    EXPECT_THROW(Translator::calculate("((2)"), std::invalid_argument);
}

TEST(Translator, StartsWithOperatorThrows) {
    EXPECT_THROW(Translator::calculate("*2"), std::invalid_argument);
    EXPECT_THROW(Translator::calculate("/5"), std::invalid_argument);
}

TEST(Translator, LongExpression) {
    EXPECT_DOUBLE_EQ(15.0, Translator::calculate("1+2+3+4+5"));
}

TEST(Translator, PostfixString) {
    EXPECT_EQ("2 3 +", Translator::toPostfixString("2+3"));
    EXPECT_EQ("2 3 4 * +", Translator::toPostfixString("2+3*4"));
    EXPECT_EQ("2 3 + 4 *", Translator::toPostfixString("(2+3)*4"));
}

TEST(Translator, InstanceMethod) {
    Translator t("7*8");
    EXPECT_DOUBLE_EQ(56.0, t.evaluate());
}