#include <gtest/gtest.h>
#include <memory>
#include "../../../include/editor/game_editor.h"

using namespace game::core;
using namespace game::editor;

TEST(GameEditorTest, AddNpc) {
    GameEditor editor;
    
    EXPECT_TRUE(editor.addNpc(NpcType::KnightErrant, "Arthur", Position(100, 200)));
    EXPECT_GE(editor.getNpcCount(), 1);
}

TEST(GameEditorTest, AddNpcInvalidPosition) {
    GameEditor editor;
    
    EXPECT_FALSE(editor.addNpc(NpcType::KnightErrant, "Arthur", Position(-10, 200)));
    EXPECT_EQ(editor.getNpcCount(), 0);
}

TEST(GameEditorTest, SaveToFile) {
    GameEditor editor;
    editor.addNpc(NpcType::KnightErrant, "Arthur", Position(100, 200));
    
    EXPECT_TRUE(editor.saveToFile("test_save.txt"));
    std::remove("test_save.txt");
}

TEST(GameEditorTest, StartBattleMode) {
    GameEditor editor;
    editor.addNpc(NpcType::KnightErrant, "Arthur", Position(100, 200));
    editor.addNpc(NpcType::Slaver, "Bandit", Position(105, 205));
    
    // Просто проверяем что не падает
    EXPECT_NO_THROW({
        editor.startBattleMode(50);
    });
}