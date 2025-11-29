#include <iostream>
#include <memory>
#include <fstream>

#include "include/editor/game_editor.h"
#include "include/events/implementations/file_kill_observer.h"
#include "include/events/implementations/console_kill_observer.h"

void demonstrateLogFile(const std::string& filename = "log.txt") {
    std::cout << "\n=== DEMONSTRATING LOG FILE: " << filename << " ===" << std::endl;
    
    std::ifstream logFile(filename);
    if (logFile.is_open()) {
        std::cout << "Contents of " << filename << ":" << std::endl;
        std::cout << "-------------------" << std::endl;
        std::string line;
        while (std::getline(logFile, line)) {
            std::cout << line << std::endl;
        }
        logFile.close();
        std::cout << "-------------------" << std::endl;
    } else {
        std::cout << filename << " not found or empty" << std::endl;
    }
}

void demonstrateSaveAndLoad() {
    using namespace game;
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "=== DEMONSTRATING SAVE/LOAD FUNCTIONALITY ===" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    editor::GameEditor editor1;
    editor1.addKillObserver(std::make_shared<events::FileKillObserver>("save_load_log.txt"));
    editor1.addKillObserver(std::make_shared<events::ConsoleKillObserver>());
    
    std::cout << "\n--- Creating and saving NPCs ---" << std::endl;
    editor1.addNpc(core::NpcType::KnightErrant, "Lancelot", {50, 50});
    editor1.addNpc(core::NpcType::Slaver, "Rogue", {250, 250});
    editor1.addNpc(core::NpcType::Squirrel, "Chip", {400, 400});
    
    std::cout << "\nBEFORE SAVING:" << std::endl;
    editor1.printAll();
    
    editor1.saveToFile("npc_save.txt");
    
    editor::GameEditor editor2;
    editor2.addKillObserver(std::make_shared<events::FileKillObserver>("save_load_log.txt"));
    editor2.addKillObserver(std::make_shared<events::ConsoleKillObserver>());
    
    std::cout << "\n--- Loading NPCs from file ---" << std::endl;
    if (editor2.loadFromFile("npc_save.txt")) {
        std::cout << "AFTER LOADING:" << std::endl;
        editor2.printAll();
        
        std::cout << "\n--- Battle with loaded NPCs ---" << std::endl;
        editor2.startBattleMode(300);
        
        std::cout << "\nAFTER BATTLE WITH LOADED NPCS:" << std::endl;
        editor2.printAll();
    } else {
        std::cout << "Failed to load NPCs from file!" << std::endl;
    }
    
    demonstrateLogFile("save_load_log.txt");
    
    std::cout << "\n--- Additional demonstration ---" << std::endl;
    editor::GameEditor editor3;
    editor3.addKillObserver(std::make_shared<events::FileKillObserver>("save_load_log.txt"));
    editor3.addKillObserver(std::make_shared<events::ConsoleKillObserver>());
    
    editor3.addNpc(core::NpcType::Slaver, "SlaveMaster", {100, 100});
    editor3.addNpc(core::NpcType::Squirrel, "Acorn", {105, 105});
    
    std::cout << "BATTLE between close NPCs:" << std::endl;
    editor3.startBattleMode(10);
    demonstrateLogFile("save_load_log.txt");
}

int main() {
    using namespace game;
    
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "=== MAIN DEMONSTRATION ===" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    editor::GameEditor editor;
    
    editor.addKillObserver(std::make_shared<events::FileKillObserver>());
    editor.addKillObserver(std::make_shared<events::ConsoleKillObserver>());
    
    std::cout << "\n=== ADDING NPCs ===" << std::endl;
    editor.addNpc(core::NpcType::KnightErrant, "Arthur", {100, 200});
    editor.addNpc(core::NpcType::Slaver, "Bandit", {150, 180});
    editor.addNpc(core::NpcType::Squirrel, "Rocky", {120, 190});
    editor.addNpc(core::NpcType::Squirrel, "Nuts", {130, 200});
    editor.addNpc(core::NpcType::Slaver, "Pirate", {140, 170});
    
    std::cout << "\n=== BEFORE BATTLE ===" << std::endl;
    editor.printAll();
    
    std::cout << "\n=== SAVING ===" << std::endl;
    editor.saveToFile("game_save.txt");
    
    std::cout << "\n=== BATTLE ===" << std::endl;
    editor.startBattleMode(100);
    
    std::cout << "\n=== AFTER BATTLE ===" << std::endl;
    editor.printAll();
    
    demonstrateLogFile();
    
    demonstrateSaveAndLoad();
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "=== DEMONSTRATION COMPLETE ===" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    return 0;
}