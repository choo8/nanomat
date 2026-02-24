#include <gtest/gtest.h>
#include <limits>
#include <iostream>

TEST(HelloTest, BasicAssertions) {
    EXPECT_STRNE("hello", "world");

    EXPECT_EQ(7 * 6, 42);
}

TEST(SanitizerTrigger, TriggerASan) {
    const int arraySize = 10;
    int* array = new int[arraySize];

    int overflow_value = array[arraySize];

    std::cout << "Value: " << overflow_value << "\n";

    delete[] array;
    EXPECT_TRUE(true);
}

TEST(SanitizerTrigger, TriggerUBSan) {
    int max_signed_int = std::numeric_limits<int>::max();

    max_signed_int += 1;

    EXPECT_LT(max_signed_int, 0);
}