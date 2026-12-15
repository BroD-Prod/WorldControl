cmake_minimum_required(VERSION 3.23)

project(WorldControl)

add_executable(WorldControl)

set_target_properties(WorldControl PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}
)

#For Window Machine

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(SFML)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

target_compile_features(WorldControl PRIVATE cxx_std_23)

target_link_libraries(
    WorldControl PRIVATE SFML::Graphics SFML::Window SFML::System
)

target_sources(
    WorldControl
    PRIVATE
        src/main.cpp
        src/scenes/scenes.cpp
        src/IsoMap/IsoMap.cpp
)