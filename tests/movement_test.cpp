#include "movement.h"

#include <gtest/gtest.h>

TEST(Movement, MovesAndStopsAtBounds)
{
    EXPECT_FLOAT_EQ(moveWithinBounds(30.f, 15.f, 100.f), 45.f);
    EXPECT_FLOAT_EQ(moveWithinBounds(30.f, -15.f, 100.f), 15.f);
    EXPECT_FLOAT_EQ(moveWithinBounds(10.f, -20.f, 100.f), 0.f);
    EXPECT_FLOAT_EQ(moveWithinBounds(90.f, 20.f, 100.f), 100.f);
}

// Fails on purpose, to check that the autograder scores 1 out of 2.
// Delete it once grading is confirmed.
TEST(Movement, DeliberatelyFails)
{
    EXPECT_FLOAT_EQ(moveWithinBounds(50.f, 10.f, 100.f), 70.f);
}
