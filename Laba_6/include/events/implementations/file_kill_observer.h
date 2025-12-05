#pragma once
#include "../kill_observer.h"
#include <fstream>
#include <string>

namespace game::events {
    class FileKillObserver : public KillObserver {
    private:
        std::ofstream logFile_;
        
    public:
        FileKillObserver(const std::string& filename = "log.txt");
        ~FileKillObserver();
        
        void onKill(std::shared_ptr<core::Npc> killer, 
                   std::shared_ptr<core::Npc> victim, 
                   bool win) override;
    };
}