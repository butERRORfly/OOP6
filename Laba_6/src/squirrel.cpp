#include "../include/squirrel.h"
#include "../include/knight_errant.h"
#include "../include/slaver.h"
#include "../include/events/battle_visitor.h"
#include <cstdlib>
#include <ctime>

namespace game::core {
    Squirrel::Squirrel(const std::string& name, const Position& pos)
        : Npc(NpcType::Squirrel, name, pos) {
        std::srand(std::time(0));
    }
    
    bool Squirrel::acceptFight(std::shared_ptr<Npc> attacker) {
        return attacker->fight(std::dynamic_pointer_cast<Squirrel>(shared_from_this()));
    }
    
    bool Squirrel::fight(std::shared_ptr<Slaver> other) {
        std::cout << "Squirrel " << getName() << " is killed by Slaver " << other->getName() << std::endl;
        markDead();
        notifyKill(shared_from_this(), false);
        return false;
    }
    
    bool Squirrel::fight(std::shared_ptr<KnightErrant> other) {
        std::cout << "Squirrel " << getName() << " ignores Knight " << other->getName() << std::endl;
        return false;
    }
    
    bool Squirrel::fight(std::shared_ptr<Squirrel> other) {
        if (shared_from_this() == other) return false;
        
        bool iWin = (std::rand() % 2 == 0);
        if (iWin) {
            other->markDead();
            notifyKill(other, true);
            return true;
        } else {
            markDead();
            notifyKill(shared_from_this(), false);
            return false;
        }
    }
    
    void Squirrel::accept(events::BattleVisitor& visitor, Npc& opponent) {
        visitor.visit(*this, opponent);
    }
}