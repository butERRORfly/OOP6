#include <gtest/gtest.h>
#include <memory>
#include "../../../include/events/battle_visitor.h"
#include "../../../include/knight_errant.h"
#include "../../../include/slaver.h"
#include "../../../include/squirrel.h"

using namespace game::core;
using namespace game::events;

TEST(BattleVisitorTest, KnightVsSlaver) {
    auto knight = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    auto slaver = std::make_shared<Slaver>("Bandit", Position(150, 180));
    StandardBattleVisitor visitor;
    
    EXPECT_TRUE(knight->isAlive());
    EXPECT_TRUE(slaver->isAlive());
    
    visitor.visit(*knight, *slaver);
    
    EXPECT_TRUE(knight->isAlive());
    EXPECT_FALSE(slaver->isAlive());
}

TEST(BattleVisitorTest, SlaverVsSquirrel) {
    auto slaver = std::make_shared<Slaver>("Bandit", Position(150, 180));
    auto squirrel = std::make_shared<Squirrel>("Rocky", Position(120, 190));
    StandardBattleVisitor visitor;
    
    EXPECT_TRUE(slaver->isAlive());
    EXPECT_TRUE(squirrel->isAlive());
    
    visitor.visit(*slaver, *squirrel);
    
    EXPECT_TRUE(slaver->isAlive());
    EXPECT_FALSE(squirrel->isAlive());
}