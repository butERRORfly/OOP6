#include "../../include/events/battle_visitor.h"
#include "../../include/knight_errant.h"
#include "../../include/slaver.h"
#include "../../include/squirrel.h"

namespace game::events {
    void StandardBattleVisitor::visit(core::KnightErrant& knight, core::Npc& opponent) {
        knight.acceptFight(opponent.shared_from_this());
    }
    
    void StandardBattleVisitor::visit(core::Slaver& slaver, core::Npc& opponent) {
        slaver.acceptFight(opponent.shared_from_this());
    }
    
    void StandardBattleVisitor::visit(core::Squirrel& squirrel, core::Npc& opponent) {
        squirrel.acceptFight(opponent.shared_from_this());
    }
}