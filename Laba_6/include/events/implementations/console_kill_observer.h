#pragma once
#include "../kill_observer.h"

namespace game::events {
    class ConsoleKillObserver : public KillObserver {
    public:
        void onKill(std::shared_ptr<core::Npc> killer, 
                   std::shared_ptr<core::Npc> victim, 
                   bool win) override;
    };
}