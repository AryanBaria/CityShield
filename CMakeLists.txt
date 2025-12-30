cmake_minimum_required(VERSION 3.16)
project(CityShield LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---------- Core Library ----------
add_library(cityshield_core
    core/Tile.cpp
    core/Map.cpp
    core/Unit.cpp
    core/Firefighter.cpp
    core/Medic.cpp
    core/Electrician.cpp
    core/MoveCommand.cpp
    core/ExtinguishCommand.cpp
    core/HealCommand.cpp
    core/RepairCommand.cpp
    core/GameController.cpp
    core/UnitFactory.cpp
    core/GameState.cpp
    core/FireIncident.cpp
    core/BasicFireSpreadStrategy.cpp
    core/AggressiveFireSpreadStrategy.cpp
    core/EventBus.cpp
)

target_include_directories(cityshield_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core
)

# ---------- Core Source Files (shared by executables) ----------
set(CORE_SRC
    core/Tile.cpp
    core/Map.cpp
    core/Unit.cpp
    core/Firefighter.cpp
    core/Medic.cpp
    core/Electrician.cpp
    core/MoveCommand.cpp
    core/ExtinguishCommand.cpp
    core/HealCommand.cpp
    core/RepairCommand.cpp
    core/GameController.cpp
    core/UnitFactory.cpp
    core/GameState.cpp
    core/FireIncident.cpp
    core/BasicFireSpreadStrategy.cpp
    core/AggressiveFireSpreadStrategy.cpp
    core/EventBus.cpp
)

# ---------- Console Executable ----------
add_executable(cityshield_console
    main.cpp
    ${CORE_SRC}
)

target_include_directories(cityshield_console PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/core
)

# ---------- Qt GUI Executable ----------
set(CMAKE_AUTOMOC ON)

find_package(Qt6 COMPONENTS Widgets QUIET)
if(NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
endif()

add_executable(cityshield_gui
    ui/main_qt.cpp
    ui/MainWindow.cpp
    ${CORE_SRC}
)

target_include_directories(cityshield_gui PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

if(Qt6_FOUND)
    target_link_libraries(cityshield_gui PRIVATE Qt6::Widgets)
else()
    target_link_libraries(cityshield_gui PRIVATE Qt5::Widgets)
endif()

# ---------- Testing ----------
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_subdirectory(tests)
