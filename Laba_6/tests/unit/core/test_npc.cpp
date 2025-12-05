#include <gtest/gtest.h>
#include <memory>
#include "../../../include/core/npc.h"
#include "../../../include/knight_errant.h"
#include "../../../include/slaver.h"
#include "../../../include/squirrel.h"

using namespace game::core;

TEST(NpcTest, ConstructorAndGetters) {
    auto knight = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    
    EXPECT_EQ(knight->getType(), NpcType::KnightErrant);
    EXPECT_EQ(knight->getName(), "Arthur");
    EXPECT_EQ(knight->getPosition().x, 100);
    EXPECT_EQ(knight->getPosition().y, 200);
    EXPECT_TRUE(knight->isAlive());
}

TEST(NpcTest, DistanceCheck) {
    auto npc1 = std::make_shared<KnightErrant>("Npc1", Position(0, 0));
    auto npc2 = std::make_shared<KnightErrant>("Npc2", Position(3, 4));
    
    EXPECT_TRUE(npc1->isClose(npc2, 6));
    EXPECT_FALSE(npc1->isClose(npc2, 4));
}

TEST(NpcTest, MarkDead) {
    auto knight = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    
    EXPECT_TRUE(knight->isAlive());
    knight->markDead();
    EXPECT_FALSE(knight->isAlive());
}