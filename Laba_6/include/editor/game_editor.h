#pragma once
#include "../core/npc.h"
#include "../core/factory_npc.h"
#include "../events/kill_subject.h"
#include "../providers/factory_serializer.h"
#include <vector>
#include <memory>

namespace game::editor {
    class GameEditor {
    private:
        std::vector<std::shared_ptr<core::Npc>> npcs_;
        std::shared_ptr<events::KillSubject> killSubject_;
        
    public:
        GameEditor();
        
        bool addNpc(core::NpcType type, const std::string& name, const core::Position& pos);
        void removeDeadNpcs();
        
        bool saveToFile(const std::string& filename);
        bool loadFromFile(const std::string& filename);
        
        void printAll() const;
        
        void startBattleMode(int battleRange);
        
        void addKillObserver(std::shared_ptr<events::KillObserver> observer);
        void removeKillObserver(std::shared_ptr<events::KillObserver> observer); // ← ДОБАВЬТЕ ЭТО
        
        size_t getNpcCount() const { return npcs_.size(); }
        size_t getAliveCount() const;
        
    private:
        void performBattle(std::shared_ptr<core::Npc> attacker, std::shared_ptr<core::Npc> defender);
    };
}