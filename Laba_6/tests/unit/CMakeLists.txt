# Core tests
add_executable(test_core
    core/test_npc.cpp
    core/test_factory_npc.cpp
    core/test_position.cpp
)
target_link_libraries(test_core gtest gtest_main game_lib)

# Events tests
add_executable(test_events
    events/test_kill_observer.cpp
    events/test_battle_visitor.cpp
)
target_link_libraries(test_events gtest gtest_main game_lib)

# Providers tests
add_executable(test_providers
    providers/test_serializer.cpp
    providers/test_factory_serializer.cpp
)
target_link_libraries(test_providers gtest gtest_main game_lib)

# Editor tests
add_executable(test_editor
    editor/test_game_editor.cpp
    editor/test_battle_manager.cpp
)
target_link_libraries(test_editor gtest gtest_main game_lib)

# Все тесты
add_executable(run_all_tests
    core/test_npc.cpp
    core/test_factory_npc.cpp
    core/test_position.cpp
    events/test_kill_observer.cpp
    events/test_battle_visitor.cpp
    providers/test_serializer.cpp
    providers/test_factory_serializer.cpp
    editor/test_game_editor.cpp
    editor/test_battle_manager.cpp
)
target_link_libraries(run_all_tests gtest gtest_main game_lib)