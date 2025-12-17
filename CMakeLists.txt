cmake_minimum_required(VERSION 3.16)
project(oop_lab6 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(dungeon
    src/npc.cpp
    src/observer.cpp
    src/factory.cpp
    src/battle.cpp
)

target_include_directories(dungeon PUBLIC include)

add_executable(editor src/main.cpp)
target_link_libraries(editor PRIVATE dungeon)

include(FetchContent)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(gtest_disable_pthreads ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(unit_tests tests/battle_tests.cpp)
target_link_libraries(unit_tests PRIVATE dungeon GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
