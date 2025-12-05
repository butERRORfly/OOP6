#pragma once
#include "types_npc.h"
#include "position.h"
#include "../events/kill_observer.h"
#include <memory>
#include <iostream>
#include <vector>

namespace game::events {
    class BattleVisitor;
}

namespace game::core {
    class KnightErrant;
    class Slaver;
    class Squirrel;
    
    class Npc : public std::enable_shared_from_this<Npc> {
    private:
        NpcType type_;
        Position position_;
        std::string name_;
        std::vector<std::shared_ptr<events::KillObserver>> observers_;
        bool alive_{true};
    
    public:
        Npc(NpcType type, const std::string& name, const Position& pos);
        virtual ~Npc() = default;
        
        void subscribe(std::shared_ptr<events::KillObserver> observer);
        void notifyKill(const std::shared_ptr<Npc> defender, bool win);
        
        bool isClose(const std::shared_ptr<Npc>& other, int distance) const;
        bool isAlive() const { return alive_; }
        void markDead() { alive_ = false; }
        void fightOther(std::shared_ptr<Npc> other);
        
        virtual bool acceptFight(std::shared_ptr<Npc> attacker) = 0;
        virtual bool fight(std::shared_ptr<Slaver> other) = 0;
        virtual bool fight(std::shared_ptr<KnightErrant> other) = 0;
        virtual bool fight(std::shared_ptr<Squirrel> other) = 0;
        
        virtual void accept(events::BattleVisitor& visitor, Npc& opponent) = 0;
        
        NpcType getType() const { return type_; }
        const Position& getPosition() const { return position_; }
        const std::string& getName() const { return name_; }
        
        friend std::ostream& operator<<(std::ostream& os, const Npc& npc);
    };
}