cmake_minimum_required(VERSION 3.28)
project(Game_of_Life LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

find_package(OpenMP)

add_executable(game_of_life src/main.cpp)
target_sources(game_of_life
PRIVATE
    src/events.cpp
    src/grid.cpp
)
target_compile_features(game_of_life PRIVATE cxx_std_17)
target_link_libraries(game_of_life PRIVATE SFML::Graphics OpenMP::OpenMP_CXX)
target_compile_options(game_of_life PRIVATE -O3)

