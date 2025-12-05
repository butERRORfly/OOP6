#include "../../include/editor/game_editor.h"
#include "../../include/events/kill_observer.h"
#include <algorithm>

static bool isNpcAlive(const std::shared_ptr<game::core::Npc>& npc) {
    return npc->isAlive();
}

namespace game::editor {
    GameEditor::GameEditor() 
        : killSubject_(std::make_shared<events::KillSubject>()) {}
    
    bool GameEditor::addNpc(core::NpcType type, const std::string& name, const core::Position& pos) {
        if (!pos.isValid()) {
            std::cout << "Error: Position out of bounds (0-500)" << std::endl;
            return false;
        }
        
        for (const auto& npc : npcs_) {
            if (npc->getName() == name) {
                std::cout << "Error: NPC with name '" << name << "' already exists" << std::endl;
                return false;
            }
        }
        
        auto newNpc = core::NpcFactory::createNpc(type, name, pos);
        if (newNpc) {
            // Подключаем всех наблюдателей к NPC
            for (auto& observer : killSubject_->getObservers()) {
                newNpc->subscribe(observer);
            }
            npcs_.push_back(newNpc);
            std::cout << "Added: " << *newNpc << std::endl;
            return true;
        }
        
        return false;
    }
    
    void GameEditor::removeDeadNpcs() {
        auto it = npcs_.begin();
        while (it != npcs_.end()) {
            if (!(*it)->isAlive()) {
                it = npcs_.erase(it);
            } else {
                ++it;
            }
        }
    }
    
    bool GameEditor::saveToFile(const std::string& filename) {
        auto serializer = providers::SerializerFactory::createFileSerializer(filename);
        
        for (const auto& npc : npcs_) {
            if (npc->isAlive()) {
                serializer->serialize(*npc);
            }
        }
        
        std::cout << "Saved " << getAliveCount() << " NPCs to " << filename << std::endl;
        return true;
    }
    
    bool GameEditor::loadFromFile(const std::string& filename) {
        auto serializer = providers::SerializerFactory::createFileSerializer(filename);
        
        npcs_.clear();
        
        size_t loadedCount = 0;
        while (serializer->hasData()) {
            auto npc = serializer->deserialize();
            if (npc) {
                for (auto& observer : killSubject_->getObservers()) {
                    npc->subscribe(observer);
                }
                npcs_.push_back(npc);
                loadedCount++;
            }
        }
        
        std::cout << "Loaded " << loadedCount << " NPCs from " << filename << std::endl;
        return loadedCount > 0;
    }
    
    void GameEditor::printAll() const {
        std::cout << "=== NPC List (" << getAliveCount() << "/" << npcs_.size() << " alive) ===" << std::endl;
        
        for (const auto& npc : npcs_) {
            std::cout << *npc;
            if (!npc->isAlive()) {
                std::cout << " [DEAD]";
            }
            std::cout << std::endl;
        }
    }
    
    void GameEditor::startBattleMode(int battleRange) {
        std::cout << "=== BATTLE MODE STARTED (Range: " << battleRange << ") ===" << std::endl;
        
        for (size_t i = 0; i < npcs_.size(); ++i) {
            for (size_t j = i + 1; j < npcs_.size(); ++j) {
                auto& npc1 = npcs_[i];
                auto& npc2 = npcs_[j];
                
                if (npc1->isAlive() && npc2->isAlive() && 
                    npc1->isClose(npc2, battleRange)) {
                    
                    performBattle(npc1, npc2);
                }
            }
        }
        
        removeDeadNpcs();
        std::cout << "=== BATTLE MODE FINISHED ===" << std::endl;
    }
    
    void GameEditor::addKillObserver(std::shared_ptr<events::KillObserver> observer) {
        killSubject_->addObserver(observer);
    }
    
    void GameEditor::removeKillObserver(std::shared_ptr<events::KillObserver> observer) {
        killSubject_->detachObserver(observer);
    }
    
    size_t GameEditor::getAliveCount() const {
        size_t count = 0;
        for (const auto& npc : npcs_) {
            if (npc->isAlive()) {
                count++;
            }
        }
        return count;
    }
    
    void GameEditor::performBattle(std::shared_ptr<core::Npc> attacker, std::shared_ptr<core::Npc> defender) {
        if (attacker->isAlive() && defender->isAlive()) {
            attacker->fightOther(defender);
        }
    }
}