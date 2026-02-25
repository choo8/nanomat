#include <gtest/gtest.h>

TEST(HelloTest, BasicAssertions) {
#ifdef NANOMAT_USE_ASAN
    std::cout << "Running with AddressSanitizer (ASan)!\n";
#elif defined(NANOMAT_USE_UBSAN)
    std::cout << "Running with UndefinedBehaviourSanitizer (UBSan)!\n";
#endif

    EXPECT_STRNE("hello", "world");

    EXPECT_EQ(7 * 6, 42);
}