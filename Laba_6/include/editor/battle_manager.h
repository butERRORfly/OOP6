#pragma once
#include "../core/npc.h"
#include "../events/battle_visitor.h"
#include <vector>
#include <memory>

namespace game::editor {
    class BattleManager {
    private:
        int battleRange_;
        std::unique_ptr<events::BattleVisitor> visitor_;
        
    public:
        BattleManager(int range = 100);
        
        void setBattleRange(int range) { battleRange_ = range; }
        void setVisitor(std::unique_ptr<events::BattleVisitor> visitor);
        
        void performBattles(std::vector<std::shared_ptr<core::Npc>>& npcs);
        
    private:
        bool shouldFight(const std::shared_ptr<core::Npc>& a, const std::shared_ptr<core::Npc>& b) const;
    };
}