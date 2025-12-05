#pragma once
#include "kill_observer.h"
#include <vector>
#include <memory>

namespace game::core {
    class Npc;
}

namespace game::events {
    class KillSubject {
    private:
        std::vector<std::shared_ptr<KillObserver>> observers_;
        
    public:
        void addObserver(std::shared_ptr<KillObserver> observer);
        void detachObserver(std::shared_ptr<KillObserver> observer);
        void notifyObservers(std::shared_ptr<core::Npc> killer, 
                            std::shared_ptr<core::Npc> victim, 
                            bool win);
        const std::vector<std::shared_ptr<KillObserver>>& getObservers() const { 
            return observers_; 
        }
    };
}