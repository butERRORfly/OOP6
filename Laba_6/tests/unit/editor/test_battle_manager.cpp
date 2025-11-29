#include <gtest/gtest.h>
#include <memory>
#include "../../../include/editor/battle_manager.h"
#include "../../../include/knight_errant.h"
#include "../../../include/slaver.h"

using namespace game::core;
using namespace game::editor;

TEST(BattleManagerTest, PerformBattles) {
    BattleManager manager(50);
    
    auto knight = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    auto slaver = std::make_shared<Slaver>("Bandit", Position(105, 205));
    
    std::vector<std::shared_ptr<Npc>> npcs = {knight, slaver};
    
    EXPECT_TRUE(knight->isAlive());
    EXPECT_TRUE(slaver->isAlive());
    
    manager.performBattles(npcs);
    
    // Один должен умереть в бою
    EXPECT_TRUE(knight->isAlive() != slaver->isAlive());
}

TEST(BattleManagerTest, SetBattleRange) {
    BattleManager manager(50);
    
    // Просто проверяем что методы не падают
    EXPECT_NO_THROW({
        manager.setBattleRange(100);
    });
}