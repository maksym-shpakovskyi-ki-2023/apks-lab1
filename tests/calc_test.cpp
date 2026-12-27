#include "calc/calc.hpp"

#include <gtest/gtest.h>

TEST(Calculator, BasicAddition)
{
    EXPECT_EQ(calc::add(2, 3), 5);
}

TEST(Calculator, NegativeNumbers)
{
    EXPECT_EQ(calc::add(-4, 2), -2);
}
