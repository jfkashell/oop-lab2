#include "Money.h"
#include <gtest/gtest.h>

TEST(MoneyTest, Addition) {
    Money a("123.45");
    Money b("100.55");
    EXPECT_EQ(a.add(b).toString(), "224.00");
}

TEST(MoneyTest, Subtraction) {
    Money a("300.00");
    Money b("123.45");
    EXPECT_EQ(a.subtract(b).toString(), "176.55");
}

TEST(MoneyTest, Comparison) {
    Money a("12.34"), b("12.34"), c("11.99");
    EXPECT_TRUE(a.equals(b));
    EXPECT_TRUE(a.greater(c));
    EXPECT_TRUE(c.less(a));
}