cmake_minimum_required(VERSION 3.15)
project(laba_7 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(game_lib STATIC
    src/core/npc.cpp
    src/core/factory_npc.cpp
    src/core/position.cpp
    src/core/types_npc.cpp
    src/knight_errant.cpp
    src/slaver.cpp
    src/squirrel.cpp
    src/events/kill_subject.cpp
    src/events/battle_visitor.cpp
    src/events/implementations/file_kill_observer.cpp
    src/events/implementations/console_kill_observer.cpp
    src/providers/factory_serializer.cpp
    src/providers/implementations/file_txt_serializer.cpp
    src/providers/implementations/stream_std_serializer.cpp
    src/editor/game_editor.cpp
    src/editor/battle_manager.cpp
)
target_include_directories(game_lib PUBLIC include)

add_executable(game_editor main.cpp)
target_link_libraries(game_editor game_lib)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests" AND BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()