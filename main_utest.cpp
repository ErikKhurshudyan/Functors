#include <headers/Functors.hpp>
#include <gtest/gtest.h>
#include <vector>
#include <algorithm>
#include <list>

void
increment(int& x)
{
    x += 1;
}

TEST(ForEachTest, IncrementAllElements)
{
    std::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.push_back(5);

    My::for_each(v.begin(), v.end(), increment);

    std::vector<int> expected;
    expected.push_back(2);
    expected.push_back(3);
    expected.push_back(4);
    expected.push_back(5);
    expected.push_back(6);

    EXPECT_EQ(v, expected);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

