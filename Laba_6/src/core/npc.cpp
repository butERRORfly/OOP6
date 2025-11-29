#include "../../include/core/npc.h"
#include "../../include/events/kill_observer.h"

namespace game::core {
    Npc::Npc(NpcType type, const std::string& name, const Position& pos)
        : type_(type), name_(name), position_(pos) {}
    
    void Npc::subscribe(std::shared_ptr<events::KillObserver> observer) {
        observers_.push_back(observer);
    }
    
    void Npc::notifyKill(const std::shared_ptr<Npc> defender, bool win) {
        for (auto& observer : observers_) {
            observer->onKill(shared_from_this(), defender, win);
        }
    }
    
    bool Npc::isClose(const std::shared_ptr<Npc>& other, int distance) const {
        return position_.distanceTo(other->position_) <= distance;
    }

    void Npc::fightOther(std::shared_ptr<Npc> other) {
        other->acceptFight(shared_from_this());
    }
    
    std::ostream& operator<<(std::ostream& os, const Npc& npc) {
        os << npcTypeToString(npc.type_) << " '" << npc.name_ 
           << "' at (" << npc.position_.x << ", " << npc.position_.y << ")";
        return os;
    }
}