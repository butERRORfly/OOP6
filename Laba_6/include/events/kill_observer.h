#pragma once
#include <memory>

namespace game::core {
    class Npc;
}

namespace game::events {
    class KillObserver {
    public:
        virtual ~KillObserver() = default;
        virtual void onKill(std::shared_ptr<core::Npc> killer, 
                           std::shared_ptr<core::Npc> victim, 
                           bool win) = 0;
    };
}