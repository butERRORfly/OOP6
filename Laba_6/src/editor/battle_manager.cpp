#include "../../include/editor/battle_manager.h"

namespace game::editor {
    BattleManager::BattleManager(int range) 
        : battleRange_(range), 
          visitor_(std::make_unique<events::StandardBattleVisitor>()) {}
    
    void BattleManager::setVisitor(std::unique_ptr<events::BattleVisitor> visitor) {
        visitor_ = std::move(visitor);
    }
    
    void BattleManager::performBattles(std::vector<std::shared_ptr<core::Npc>>& npcs) {
        for (size_t i = 0; i < npcs.size(); ++i) {
            for (size_t j = i + 1; j < npcs.size(); ++j) {
                auto& npc1 = npcs[i];
                auto& npc2 = npcs[j];
                
                if (shouldFight(npc1, npc2)) {
                    npc1->acceptFight(npc2);
                }
            }
        }
    }
    
    bool BattleManager::shouldFight(const std::shared_ptr<core::Npc>& a, 
                                   const std::shared_ptr<core::Npc>& b) const {
        return a->isAlive() && b->isAlive() && a->isClose(b, battleRange_);
    }
}