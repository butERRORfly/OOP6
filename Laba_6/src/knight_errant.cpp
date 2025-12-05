#include "../include/knight_errant.h"
#include "../include/slaver.h"
#include "../include/squirrel.h"
#include "../include/events/battle_visitor.h"

namespace game::core {
    KnightErrant::KnightErrant(const std::string& name, const Position& pos)
        : Npc(NpcType::KnightErrant, name, pos) {}
    
    bool KnightErrant::acceptFight(std::shared_ptr<Npc> attacker) {
        return attacker->fight(std::dynamic_pointer_cast<KnightErrant>(shared_from_this()));
    }
    
    bool KnightErrant::fight(std::shared_ptr<Slaver> other) {
        std::cout << "Knight " << getName() << " kills Slaver " << other->getName() << std::endl;
        other->markDead();
        notifyKill(other, true);
        return true;
    }
    
    bool KnightErrant::fight(std::shared_ptr<KnightErrant> other) {
        std::cout << "Knights " << getName() << " and " << other->getName() << " ignore each other" << std::endl;
        return false;
    }
    
    bool KnightErrant::fight(std::shared_ptr<Squirrel> other) {
        std::cout << "Knight " << getName() << " ignores Squirrel " << other->getName() << std::endl;
        return false;
    }
    
    void KnightErrant::accept(events::BattleVisitor& visitor, Npc& opponent) {
        visitor.visit(*this, opponent);
    }
}