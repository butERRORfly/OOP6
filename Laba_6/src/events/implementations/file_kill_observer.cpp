#include "../../../include/events/implementations/file_kill_observer.h"
#include "../../../include/core/npc.h"  

namespace game::events {
    FileKillObserver::FileKillObserver(const std::string& filename) {
        logFile_.open(filename, std::ios::app);
    }
    
    FileKillObserver::~FileKillObserver() {
        if (logFile_.is_open()) {
            logFile_.close();
        }
    }
    
    void FileKillObserver::onKill(std::shared_ptr<core::Npc> killer, 
                                 std::shared_ptr<core::Npc> victim, 
                                 bool win) {
        if (logFile_.is_open()) {
            logFile_ << "KILL: " << killer->getName() << " killed " << victim->getName();
            if (!win) {
                logFile_ << " (but died)";
            }
            logFile_ << std::endl;
        }
    }
}