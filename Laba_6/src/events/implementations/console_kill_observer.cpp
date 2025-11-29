#include "../../../include/events/implementations/console_kill_observer.h"
#include "../../../include/core/npc.h"  
#include <iostream>

namespace game::events {
    void ConsoleKillObserver::onKill(std::shared_ptr<core::Npc> killer, 
                                    std::shared_ptr<core::Npc> victim, 
                                    bool win) {
        std::cout << killer->getName() << " defeated " << victim->getName();
        if (!win) {
            std::cout << " but also died";
        }
        std::cout << "!" << std::endl;
    }
}