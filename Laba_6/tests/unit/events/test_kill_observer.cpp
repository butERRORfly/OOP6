#include <gtest/gtest.h>
#include <fstream>
#include "../../../include/events/kill_observer.h"
#include "../../../include/events/kill_subject.h"
#include "../../../include/knight_errant.h"
#include "../../../include/slaver.h"
#include "../../../include/events/implementations/file_kill_observer.h"
#include "../../../include/events/implementations/console_kill_observer.h"

using namespace game::core;
using namespace game::events;

TEST(KillObserverTest, SubjectBasicFunctionality) {
    KillSubject subject;
    
    auto killer = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    auto victim = std::make_shared<Slaver>("Bandit", Position(150, 180));
    
    // Просто проверяем что не падает
    EXPECT_NO_THROW({
        subject.notifyObservers(killer, victim, true);
    });
}

TEST(KillObserverTest, FileObserverCreatesFile) {
    const std::string testFile = "test_log.txt";
    
    auto killer = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    auto victim = std::make_shared<Slaver>("Bandit", Position(150, 180));
    
    {
        FileKillObserver observer(testFile);
        observer.onKill(killer, victim, true);
    }
    
    std::ifstream file(testFile);
    EXPECT_TRUE(file.is_open());
    file.close();
    std::remove(testFile.c_str());
}

TEST(KillObserverTest, ConsoleObserverNoCrash) {
    ConsoleKillObserver observer;
    auto killer = std::make_shared<KnightErrant>("Arthur", Position(100, 200));
    auto victim = std::make_shared<Slaver>("Bandit", Position(150, 180));
    
    EXPECT_NO_THROW({
        observer.onKill(killer, victim, true);
    });
}