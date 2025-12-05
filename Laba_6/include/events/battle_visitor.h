#pragma once

namespace game::core {
    class KnightErrant;
    class Slaver;
    class Squirrel;
    class Npc;
}

namespace game::events {
    class BattleVisitor {
    public:
        virtual ~BattleVisitor() = default;
        
        virtual void visit(core::KnightErrant& knight, core::Npc& opponent) = 0;
        virtual void visit(core::Slaver& slaver, core::Npc& opponent) = 0;
        virtual void visit(core::Squirrel& squirrel, core::Npc& opponent) = 0;
    };
    
    class StandardBattleVisitor : public BattleVisitor {
    public:
        void visit(core::KnightErrant& knight, core::Npc& opponent) override;
        void visit(core::Slaver& slaver, core::Npc& opponent) override;
        void visit(core::Squirrel& squirrel, core::Npc& opponent) override;
    };
}