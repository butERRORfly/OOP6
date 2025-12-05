#pragma once
#include "core/npc.h"

namespace game::core {
    class KnightErrant : public Npc {
    public:
        KnightErrant(const std::string& name, const Position& pos);
        
        bool acceptFight(std::shared_ptr<Npc> attacker) override;
        bool fight(std::shared_ptr<Slaver> other) override;
        bool fight(std::shared_ptr<KnightErrant> other) override;
        bool fight(std::shared_ptr<Squirrel> other) override;
        
        void accept(events::BattleVisitor& visitor, Npc& opponent) override;
    };
}