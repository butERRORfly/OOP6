#include "../../include/events/kill_subject.h"
#include "../../include/core/npc.h"
#include <algorithm>

namespace game::events {
    void KillSubject::addObserver(std::shared_ptr<KillObserver> observer) {
        observers_.push_back(observer);
    }
    
    void KillSubject::detachObserver(std::shared_ptr<KillObserver> observer) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), observer),
            observers_.end()
        );
    }
    
    void KillSubject::notifyObservers(std::shared_ptr<core::Npc> killer, 
                                     std::shared_ptr<core::Npc> victim, 
                                     bool win) {
        for (auto& observer : observers_) {
            observer->onKill(killer, victim, win);
        }
    }
}