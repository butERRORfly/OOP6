#include <gtest/gtest.h>
#include "../../../include/core/position.h"

using namespace game::core;

TEST(PositionTest, DefaultConstructor) {
    Position pos;
    EXPECT_EQ(pos.x, 0);
    EXPECT_EQ(pos.y, 0);
}

TEST(PositionTest, ParameterizedConstructor) {
    Position pos(10, 20);
    EXPECT_EQ(pos.x, 10);
    EXPECT_EQ(pos.y, 20);
}

TEST(PositionTest, DistanceCalculation) {
    Position pos1(0, 0);
    Position pos2(3, 4);
    
    EXPECT_DOUBLE_EQ(pos1.distanceTo(pos2), 5.0);
}

TEST(PositionTest, ValidityCheck) {
    Position valid1(0, 0);
    Position valid2(500, 500);
    Position invalid1(-1, 100);
    Position invalid2(100, 501);
    
    EXPECT_TRUE(valid1.isValid());
    EXPECT_TRUE(valid2.isValid());
    EXPECT_FALSE(invalid1.isValid());
    EXPECT_FALSE(invalid2.isValid());
}