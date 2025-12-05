#include "../include/slaver.h"
#include "../include/knight_errant.h"
#include "../include/squirrel.h"
#include "../include/events/battle_visitor.h"

namespace game::core {
    Slaver::Slaver(const std::string& name, const Position& pos)
        : Npc(NpcType::Slaver, name, pos) {}
    
    bool Slaver::acceptFight(std::shared_ptr<Npc> attacker) {
        return attacker->fight(std::dynamic_pointer_cast<Slaver>(shared_from_this()));
    }
    
    bool Slaver::fight(std::shared_ptr<Slaver> other) {
        std::cout << "Slavers " << getName() << " and " << other->getName() << " ignore each other" << std::endl;
        return false;
    }
    
    bool Slaver::fight(std::shared_ptr<KnightErrant> other) {
        std::cout << "Slaver " << getName() << " is killed by Knight " << other->getName() << std::endl;
        markDead();
        notifyKill(shared_from_this(), false);
        return false;
    }
    
    bool Slaver::fight(std::shared_ptr<Squirrel> other) {
        std::cout << "Slaver " << getName() << " kills Squirrel " << other->getName() << std::endl;
        other->markDead();
        notifyKill(other, true);
        return true;
    }
    
    void Slaver::accept(events::BattleVisitor& visitor, Npc& opponent) {
        visitor.visit(*this, opponent);
    }
}