#include <gtest/gtest.h>
#include <sstream>
#include "../../../include/core/factory_npc.h"

using namespace game::core;

TEST(NpcFactoryTest, CreateAllTypes) {
    auto knight = NpcFactory::createNpc(NpcType::KnightErrant, "Arthur", Position(100, 200));
    auto slaver = NpcFactory::createNpc(NpcType::Slaver, "Bandit", Position(150, 180));
    auto squirrel = NpcFactory::createNpc(NpcType::Squirrel, "Rocky", Position(120, 190));
    
    EXPECT_NE(knight, nullptr);
    EXPECT_NE(slaver, nullptr);
    EXPECT_NE(squirrel, nullptr);
}

TEST(NpcFactoryTest, CreateFromStream) {
    std::istringstream stream("KnightErrant Arthur 100 200");
    auto npc = NpcFactory::createFromStream(stream);
    
    EXPECT_NE(npc, nullptr);
    EXPECT_EQ(npc->getType(), NpcType::KnightErrant);
    EXPECT_EQ(npc->getName(), "Arthur");
}

TEST(NpcFactoryTest, TypeConversion) {
    EXPECT_EQ(npcTypeToString(NpcType::KnightErrant), "KnightErrant");
    EXPECT_EQ(stringToNpcType("KnightErrant"), NpcType::KnightErrant);
}