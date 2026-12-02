
cmake_minimum_required(VERSION 3.23)

project(NoGoNoLife)

# find_package(SFML 3.1 CONFIG REQUIRED COMPONENTS Graphics Window System)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Enable SFML audio (needed by ui/assets) and disable unused network module.
set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

# copy assets to build folder
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_LIST_DIR}/assets ${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/assets
)

add_subdirectory(vendored/SFML EXCLUDE_FROM_ALL)

add_executable(NoGoNoLife)

add_library(DebugUtil
    debug/log.hpp
    debug/log.cpp
) 

add_library(Engine
    engine/engine.hpp
    engine/engine.cpp
    engine/handler.hpp
    engine/handler.cpp
    engine/MCTSRandomAI.hpp
    engine/MCTSRandomAI.cpp
    engine/MinimaxAI.hpp
    engine/MinimaxAI.cpp
    engine/AlphaBetaPrune.hpp
    engine/AlphaBetaPrune.cpp
) 

target_sources(NoGoNoLife
  PRIVATE
    controller/main.hpp
    controller/main.cpp
    controller/systemutil.hpp
    controller/systemutil.cpp
    ui/game_window.hpp
    ui/game_window.cpp
    ui/assets.hpp
    ui/assets.cpp
)

add_dependencies(NoGoNoLife copy_assets)

target_link_libraries(NoGoNoLife
  PRIVATE
    DebugUtil
    Engine
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

# add_custom_command(TARGET NoGoNoLife POST_BUILD
#   COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     $<TARGET_RUNTIME_DLLS:NoGoNoLife>
#     $<TARGET_FILE_DIR:NoGoNoLife>
#   COMMAND_EXPAND_LISTS
# )

target_include_directories(NoGoNoLife
  PUBLIC ./
)

target_include_directories(Engine
  PUBLIC ./
)